#!/usr/bin/env python3
"""Generate deterministic C++ unity translation units for out-of-tree PS2Recomp sources."""

import argparse
import re
from pathlib import Path

_COMMENT_RE = re.compile(r"//\s*0x[0-9a-fA-F]+:\s*0x([0-9a-fA-F]+)")
_SQRT_RE = re.compile(r"^(\s*)ctx->f\[(\d+)\]\s*=\s*FPU_SQRT_S\(ctx->f\[0\]\);(\s*)$")
_VDIV_Q_STR = "ctx->vu0_q = (ft != 0.0f) ? (fs / ft) : 0.0f;"
_VSQRT_Q_STR = "ctx->vu0_q = sqrtf(std::max(0.0f, ft));"
_VMAX_STR = "{ __m128 res = _mm_max_ps("
_VMIN_STR = "{ __m128 res = _mm_min_ps("


def patch_r5900_sqrt(text: str) -> tuple[str, int]:
    """Fix PS2Recomp R5900 COP1 SQRT.S operand decoding (uses ft, not fs)."""
    if "FPU_SQRT_S" not in text:
        return text, 0

    lines = text.splitlines(keepends=True)
    patched = 0
    for idx, line in enumerate(lines):
        m = _SQRT_RE.match(line.rstrip("\r\n"))
        if not m:
            continue
        indent, fd_str, trailing = m.group(1), m.group(2), m.group(3)
        fd = int(fd_str)
        word = None
        for back in range(idx - 1, max(-1, idx - 5), -1):
            cm = _COMMENT_RE.search(lines[back])
            if cm:
                word = int(cm.group(1), 16)
                break
        if word is None:
            continue
        if ((word >> 21) & 0x7FF) != 0x230 or (word & 0x3F) != 0x04:
            continue
        ft = (word >> 16) & 0x1F
        dec_fd = (word >> 6) & 0x1F
        if dec_fd != fd:
            continue
        eol = "\r\n" if line.endswith("\r\n") else ("\n" if line.endswith("\n") else "")
        lines[idx] = f"{indent}ctx->f[{fd}] = FPU_SQRT_S(ctx->f[{ft}]);{trailing}{eol}"
        patched += 1

    return "".join(lines), patched


def patch_vu0_q_ops(text: str) -> tuple[str, int, int]:
    """Fix PS2Recomp VU0 VDIV/VSQRT divide-by-zero and negative-sqrt semantics."""
    vdiv_count = text.count(_VDIV_Q_STR)
    vsqrt_count = text.count(_VSQRT_Q_STR)
    if vdiv_count > 0:
        text = text.replace(_VDIV_Q_STR, "ctx->vu0_q = ps2_fdiv(fs, ft);")
    if vsqrt_count > 0:
        text = text.replace(_VSQRT_Q_STR, "ctx->vu0_q = ps2_fsqrt(ft);")
    return text, vdiv_count, vsqrt_count


def patch_vu0_minmax(text: str) -> tuple[str, int, int]:
    """Fix PS2Recomp VU0 VMAX/VMINI so PS2 finite-max (0x7FFFFFFF) does not behave as x86 NaN."""
    vmax_count = text.count(_VMAX_STR)
    vmin_count = text.count(_VMIN_STR)
    if vmax_count > 0:
        text = text.replace(_VMAX_STR, "{ __m128 res = ps2_vmax(")
    if vmin_count > 0:
        text = text.replace(_VMIN_STR, "{ __m128 res = ps2_vmin(")
    return text, vmax_count, vmin_count


def write_if_changed(path: Path, text: str) -> None:
    if path.exists():
        try:
            if path.read_text(encoding="utf-8") == text:
                return
        except OSError:
            pass
    path.write_text(text, encoding="utf-8")


def main() -> int:
    parser = argparse.ArgumentParser(description="Generate unity C++ shards from recompiled PS2 sources.")
    parser.add_argument("--src", required=True, help="Directory containing recompiled .cpp files")
    parser.add_argument("--out", required=True, help="Output directory for generated unity shards")
    parser.add_argument("--shards", type=int, default=32, help="Number of unity shards to generate")
    args = parser.parse_args()

    src_dir = Path(args.src).resolve()
    out_dir = Path(args.out).resolve()
    out_dir.mkdir(parents=True, exist_ok=True)

    if not src_dir.is_dir():
        raise SystemExit(f"Recomp source directory not found: {src_dir}")

    cpp_files = sorted(
        p for p in src_dir.glob("*.cpp")
        if p.name.lower() != "register_functions.cpp"
    )
    if not cpp_files:
        raise SystemExit(f"No recompiled .cpp files found in: {src_dir}")

    patched_dir = out_dir / "patched"
    patched_dir.mkdir(parents=True, exist_ok=True)
    total_patches = 0
    total_vdiv = 0
    total_vsqrt = 0
    total_vmax = 0
    total_vmin = 0
    patched_files = 0
    include_paths: dict[Path, Path] = {}
    for cpp in cpp_files:
        raw_text = cpp.read_text(encoding="utf-8")
        new_text, count = patch_r5900_sqrt(raw_text)
        new_text, vdiv_cnt, vsqrt_cnt = patch_vu0_q_ops(new_text)
        new_text, vmax_cnt, vmin_cnt = patch_vu0_minmax(new_text)
        if count > 0 or vdiv_cnt > 0 or vsqrt_cnt > 0 or vmax_cnt > 0 or vmin_cnt > 0:
            out_cpp = patched_dir / cpp.name
            write_if_changed(out_cpp, new_text)
            include_paths[cpp] = out_cpp
            total_patches += count
            total_vdiv += vdiv_cnt
            total_vsqrt += vsqrt_cnt
            total_vmax += vmax_cnt
            total_vmin += vmin_cnt
            patched_files += 1
        else:
            include_paths[cpp] = cpp

    shard_count = max(1, min(args.shards, len(cpp_files)))
    buckets: list[list[Path]] = [[] for _ in range(shard_count)]
    for idx, path in enumerate(cpp_files):
        buckets[idx % shard_count].append(path)

    for shard_idx in range(args.shards):
        shard_path = out_dir / f"recomp_unity_{shard_idx:02d}.cpp"
        lines = [
            f"// Auto-generated unity shard {shard_idx:02d}/{args.shards:02d}\n",
            "#include <algorithm>\n",
        ]
        if shard_idx < shard_count:
            for cpp in buckets[shard_idx]:
                lines.append(f'#include "{include_paths[cpp].as_posix()}"\n')
        write_if_changed(shard_path, "".join(lines))

    print(
        f"gen_recomp_unity: patched {total_patches} R5900 SQRT.S, {total_vdiv} VU0 VDIV, "
        f"{total_vsqrt} VU0 VSQRT, {total_vmax} VU0 VMAX, {total_vmin} VU0 VMINI sites across {patched_files} files"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
