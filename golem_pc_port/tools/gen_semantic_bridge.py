#!/usr/bin/env python3
"""Generate evergrace-pc C++20 ABI bridge + EG_VERIFY_SEMANTIC oracle harness.

    tools/gen_semantic_bridge.py --manifest game/semantic_pure_overrides.json --repo-root ../decomp --out-dir <dir>
"""
from __future__ import annotations

import argparse
import json
from pathlib import Path
import re
from typing import Any

VALID_RETURNS = ("void", "s32", "u32", "f32", "ptr")
VALID_REG_KINDS = ("gpr", "fpr", "ptr")
VALID_VERIFY_MODES = ("shadow_pure", "shadow_struct", "trace_only", "skip")


def c_return_type(ret_kind: str, fn: dict[str, Any]) -> str:
    if ret_kind == "void":
        return "void"
    if ret_kind == "s32":
        return "int32_t"
    if ret_kind == "u32":
        return "uint32_t"
    if ret_kind == "f32":
        return "float"
    return str(fn.get("c_return_type", "void *"))


def resolve_oracle_symbol(fn: dict[str, Any]) -> str:
    oracle = str(fn["oracle_symbol"])
    if re.search(r"_0x[0-9a-fA-F]+$", oracle):
        return oracle
    addr_val = int(str(fn["address"]), 0)
    return f"{oracle}_0x{addr_val:x}"


SCALAR_C_TYPES = {
    "void", "char", "short", "int", "long", "float", "double",
    "s8", "u8", "s16", "u16", "s32", "u32", "s64", "u64", "f32", "f64",
    "int8_t", "uint8_t", "int16_t", "uint16_t", "int32_t", "uint32_t", "int64_t", "uint64_t",
}


def collect_struct_forward_decls(funcs: list[dict[str, Any]]) -> list[str]:
    tags: list[str] = []
    seen: set[str] = set()
    for fn in funcs:
        type_strs = [str(a.get("type", "")) for a in fn.get("args", [])]
        if fn.get("return_type") == "ptr":
            type_strs.append(str(fn.get("c_return_type", "")))
        for raw in type_strs:
            if "*" not in raw:
                continue
            cleaned = re.sub(r"\b(?:const|volatile|struct)\b", " ", raw)
            cleaned = cleaned.replace("*", " ").strip()
            for tok in cleaned.split():
                if tok not in SCALAR_C_TYPES and re.match(r"^[A-Za-z_]\w*$", tok) and tok not in seen:
                    seen.add(tok)
                    tags.append(tok)
    return tags


def extract_c_function(source_text: str, fn_name: str) -> tuple[int, str]:
    pattern = re.compile(
        rf"^[^\S\n]*(?:static\s+)?[A-Za-z_][\w\s\*]*?\b{re.escape(fn_name)}\s*\(",
        re.M,
    )
    for m in pattern.finditer(source_text):
        i = m.end() - 1
        paren_depth = 0
        n = len(source_text)
        while i < n:
            ch = source_text[i]
            if ch == "(":
                paren_depth += 1
            elif ch == ")":
                paren_depth -= 1
                if paren_depth == 0:
                    i += 1
                    break
            i += 1
        while i < n and source_text[i] in " \t\r\n":
            i += 1
        if i >= n or source_text[i] != "{":
            continue
        brace_depth = 0
        j = i
        while j < n:
            c = source_text[j]
            if c == "/" and j + 1 < n and source_text[j + 1] == "/":
                nl = source_text.find("\n", j + 2)
                j = n if nl == -1 else nl + 1
                continue
            if c == "/" and j + 1 < n and source_text[j + 1] == "*":
                end_c = source_text.find("*/", j + 2)
                j = n if end_c == -1 else end_c + 2
                continue
            if c in ('"', "'"):
                q = c
                j += 1
                while j < n:
                    if source_text[j] == "\\":
                        j += 2
                        continue
                    if source_text[j] == q:
                        j += 1
                        break
                    j += 1
                continue
            if c == "{":
                brace_depth += 1
            elif c == "}":
                brace_depth -= 1
                if brace_depth == 0:
                    start_line = source_text.count("\n", 0, m.start()) + 1
                    return start_line, source_text[m.start():j + 1]
            j += 1
    raise ValueError(f"Could not extract C function definition for {fn_name!r}")


def emit_extracted_sources(manifest: dict[str, Any], repo_root: Path, out_dir: Path) -> tuple[list[Path], list[Path]]:
    generated_paths: list[Path] = []
    depend_paths: list[Path] = []
    for item in manifest.get("extracted_sources", []):
        rel_path = str(item["file"])
        orig_path = (repo_root / rel_path).resolve()
        src_text = orig_path.read_text(encoding="utf-8")
        orig_posix = orig_path.as_posix()
        includes = [line for line in src_text.splitlines() if re.match(r"^\s*#\s*include\b", line)]

        chunks: list[str] = [
            f"/* Generated from {rel_path} by tools/gen_semantic_bridge.py */",
            *includes,
            "",
        ]
        for sname in item.get("statics", []):
            line_no, body = extract_c_function(src_text, str(sname))
            chunks.append(f'#line {line_no} "{orig_posix}"')
            chunks.append(body)
            chunks.append("")
        for fname in item.get("functions", []):
            line_no, body = extract_c_function(src_text, str(fname))
            chunks.append(f'#line {line_no} "{orig_posix}"')
            chunks.append(body)
            chunks.append("")

        out_file = (out_dir / f"extracted_{orig_path.stem}.c").resolve()
        out_file.write_text("\n".join(chunks), encoding="utf-8")
        generated_paths.append(out_file)
        depend_paths.append(orig_path)
    return generated_paths, depend_paths


def emit_header() -> str:
    return """#ifndef EG_SEMANTIC_BRIDGE_H
#define EG_SEMANTIC_BRIDGE_H

#include <cstdint>
#include "ps2_runtime.h"

void eg_install_semantic_overrides(void (*installer)(uint32_t addr, PS2Runtime::RecompiledFunction fn));

extern "C" {
uint64_t eg_semantic_verify_calls(void);
uint64_t eg_semantic_verify_mismatches(void);
}

#endif /* EG_SEMANTIC_BRIDGE_H */
"""


def emit_source(manifest: dict[str, Any]) -> str:
    eps = float(manifest.get("float_epsilon", 0.0001))
    funcs = manifest.get("functions", [])

    lines: list[str] = [
        '#include "semantic_bridge.h"',
        "#include <ps2_recompiled_functions.h>",
        "#include <atomic>",
        "#include <cmath>",
        "#include <cstdio>",
        "#include <cstring>",
        "#include <vector>",
        "",
        "using s8 = int8_t;",
        "using u8 = uint8_t;",
        "using s16 = int16_t;",
        "using u16 = uint16_t;",
        "using s32 = int32_t;",
        "using u32 = uint32_t;",
        "using s64 = int64_t;",
        "using u64 = uint64_t;",
        "using f32 = float;",
        "using f64 = double;",
        *[f"struct {tag};" for tag in collect_struct_forward_decls(funcs)],
        "",
        'extern "C" {',
    ]

    for fn in funcs:
        name = fn["name"]
        ret_kind = fn.get("return_type", "void")
        c_ret = c_return_type(ret_kind, fn)
        params = [f"{a['type']} {a['name']}" for a in fn.get("args", [])]
        param_sig = ", ".join(params) if params else "void"
        lines.append(f"{c_ret} {name}({param_sig});")

    lines.extend([
        "}",
        "",
        "namespace {",
        "",
        "std::atomic<uint64_t> g_semantic_calls{0};",
        "std::atomic<uint64_t> g_semantic_mismatches{0};",
        "",
        "inline uint32_t ptrToGuest(uint8_t *rdram, const void *ptr) noexcept {",
        "    if (ptr == nullptr) return 0u;",
        "    auto u = reinterpret_cast<uintptr_t>(ptr);",
        "    auto base = reinterpret_cast<uintptr_t>(rdram);",
        "    if (u >= base && u < base + PS2_RAM_SIZE) {",
        "        return static_cast<uint32_t>(u - base);",
        "    }",
        "    if (ee_scratchpad != nullptr) {",
        "        auto sbase = reinterpret_cast<uintptr_t>(ee_scratchpad);",
        "        if (u >= sbase && u < sbase + PS2_SCRATCHPAD_SIZE) {",
        "            return PS2_SCRATCHPAD_BASE + static_cast<uint32_t>(u - sbase);",
        "        }",
        "    }",
        "    return 0u;",
        "}",
        "",
        "inline size_t firstDiffOffset(const uint8_t *a, const uint8_t *b, size_t size) noexcept {",
        "    for (size_t i = 0; i < size; ++i) {",
        "        if (a[i] != b[i]) return i;",
        "    }",
        "    return size;",
        "}",
        "",
    ])

    for fn in funcs:
        name = fn["name"]
        addr = fn["address"]
        oracle = resolve_oracle_symbol(fn)
        ret_kind = fn.get("return_type", "void")
        vmode = fn.get("verify_mode", "shadow_pure")
        args = fn.get("args", [])
        if ret_kind not in VALID_RETURNS:
            raise ValueError(f"{name}: unsupported return_type {ret_kind!r}")
        if vmode not in VALID_VERIFY_MODES:
            raise ValueError(f"{name}: unsupported verify_mode {vmode!r}")

        lines.append(f"void semantic_wrap_{name}(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime) {{")

        gpr_idx = 4
        fpr_idx = 12
        stack_idx = 0
        arg_exprs: list[str] = []
        inout_structs: list[tuple[int, dict[str, Any]]] = []

        for idx, arg in enumerate(args):
            aname = arg["name"]
            atype = arg["type"]
            rk = arg["reg_kind"]
            if rk not in VALID_REG_KINDS:
                raise ValueError(f"{name}.{aname}: unsupported reg_kind {rk!r}")
            if rk == "gpr":
                if gpr_idx <= 11:
                    lines.append(f"    {atype} {aname} = ({atype})getRegS32(ctx, {gpr_idx});")
                    gpr_idx += 1
                else:
                    lines.append(
                        f"    {atype} {aname} = ({atype})static_cast<int32_t>(er_bridge::guestReadU32(rdram, getRegU32(ctx, 29) + {stack_idx * 4}u));"
                    )
                    stack_idx += 1
            elif rk == "fpr":
                if fpr_idx <= 19:
                    lines.append(f"    {atype} {aname} = ({atype})ctx->f[{fpr_idx}];")
                    fpr_idx += 1
                else:
                    lines.append(f"    uint32_t raw_f_{idx} = er_bridge::guestReadU32(rdram, getRegU32(ctx, 29) + {stack_idx * 4}u);")
                    lines.append(f"    float tmp_f_{idx} = 0.0f; std::memcpy(&tmp_f_{idx}, &raw_f_{idx}, 4);")
                    lines.append(f"    {atype} {aname} = ({atype})tmp_f_{idx};")
                    stack_idx += 1
            elif rk == "ptr":
                if gpr_idx <= 11:
                    lines.append(f"    {atype} {aname} = ({atype})er_bridge::guestPtr(rdram, getRegU32(ctx, {gpr_idx}));")
                    gpr_idx += 1
                else:
                    lines.append(
                        f"    {atype} {aname} = ({atype})er_bridge::guestPtr(rdram, er_bridge::guestReadU32(rdram, getRegU32(ctx, 29) + {stack_idx * 4}u));"
                    )
                    stack_idx += 1
                if arg.get("inout") and arg.get("struct_size", 0) > 0:
                    inout_structs.append((idx, arg))
            arg_exprs.append(aname)

        c_ret = c_return_type(ret_kind, fn)
        call_expr = f"::{name}({', '.join(arg_exprs)})"

        if vmode in ("shadow_pure", "shadow_struct"):
            lines.append("#ifdef EG_VERIFY_SEMANTIC")
            lines.append("    {")
            lines.append("        g_semantic_calls.fetch_add(1, std::memory_order_relaxed);")
            lines.append("        R5900Context oracle_ctx = *ctx;")
            for idx, arg in inout_structs:
                sz = int(arg["struct_size"])
                aname = arg["name"]
                lines.append(f"        std::vector<uint8_t> snap_{idx};")
                lines.append(f"        std::vector<uint8_t> oracle_{idx};")
                lines.append(f"        if ({aname} != nullptr) {{ snap_{idx}.resize({sz}u); std::memcpy(snap_{idx}.data(), {aname}, {sz}u); }}")
            lines.append(f"        {oracle}(rdram, &oracle_ctx, runtime);")
            for idx, arg in inout_structs:
                sz = int(arg["struct_size"])
                aname = arg["name"]
                lines.append(f"        if (!snap_{idx}.empty()) {{")
                lines.append(f"            oracle_{idx}.resize({sz}u);")
                lines.append(f"            std::memcpy(oracle_{idx}.data(), {aname}, {sz}u);")
                lines.append(f"            std::memcpy({aname}, snap_{idx}.data(), {sz}u);")
                lines.append("        }")
            if ret_kind == "void":
                lines.append(f"        {call_expr};")
            else:
                lines.append(f"        {c_ret} sem_ret = {call_expr};")
            if ret_kind in ("s32", "u32"):
                lines.append("        uint32_t oret = getRegU32(&oracle_ctx, 2);")
                lines.append("        if (oret != static_cast<uint32_t>(sem_ret)) {")
                lines.append("            g_semantic_mismatches.fetch_add(1, std::memory_order_relaxed);")
                lines.append(f'            std::fprintf(stderr, "[eg-semantic-verify] MISMATCH {name} ({addr}): oracle=%u sem=%u\\n", oret, static_cast<uint32_t>(sem_ret));')
                lines.append("        }")
            elif ret_kind == "f32":
                lines.append("        float oret = oracle_ctx.f[0];")
                lines.append(f"        if (std::fabs(oret - static_cast<float>(sem_ret)) > {eps:.9g}f) {{")
                lines.append("            g_semantic_mismatches.fetch_add(1, std::memory_order_relaxed);")
                lines.append(f'            std::fprintf(stderr, "[eg-semantic-verify] MISMATCH {name} ({addr}): oracle=%g sem=%g\\n", oret, static_cast<float>(sem_ret));')
                lines.append("        }")
            elif ret_kind == "ptr":
                lines.append("        uint32_t oret = getRegU32(&oracle_ctx, 2) & PS2_RAM_MASK;")
                lines.append("        uint32_t sret = ptrToGuest(rdram, sem_ret) & PS2_RAM_MASK;")
                lines.append("        if (oret != sret) {")
                lines.append("            g_semantic_mismatches.fetch_add(1, std::memory_order_relaxed);")
                lines.append(f'            std::fprintf(stderr, "[eg-semantic-verify] MISMATCH {name} ({addr}): oracle_ptr=0x%08X sem_ptr=0x%08X\\n", oret, sret);')
                lines.append("        }")
            for idx, arg in inout_structs:
                sz = int(arg["struct_size"])
                aname = arg["name"]
                lines.append(f"        if (!oracle_{idx}.empty()) {{")
                lines.append(f"            size_t diff_off = firstDiffOffset(oracle_{idx}.data(), reinterpret_cast<const uint8_t *>({aname}), {sz}u);")
                lines.append(f"            if (diff_off < {sz}u) {{")
                lines.append("                g_semantic_mismatches.fetch_add(1, std::memory_order_relaxed);")
                lines.append(
                    f'                std::fprintf(stderr, "[eg-semantic-verify] MISMATCH {name} ({addr}) inout {aname}+0x%zx: oracle=0x%02X sem=0x%02X\\n", '
                    f"diff_off, oracle_{idx}[diff_off], reinterpret_cast<const uint8_t *>({aname})[diff_off]);"
                )
                lines.append("            }")
                lines.append("        }")
            if ret_kind == "s32":
                lines.append("        setReturnS32(ctx, static_cast<int32_t>(sem_ret));")
            elif ret_kind == "u32":
                lines.append("        setReturnU32(ctx, static_cast<uint32_t>(sem_ret));")
            elif ret_kind == "f32":
                lines.append("        setReturnF32(ctx, static_cast<float>(sem_ret));")
            elif ret_kind == "ptr":
                lines.append("        setReturnU32(ctx, ptrToGuest(rdram, sem_ret));")
            lines.append("        ctx->pc = getRegU32(ctx, 31);")
            lines.append("        return;")
            lines.append("    }")
            lines.append("#endif /* EG_VERIFY_SEMANTIC */")

        lines.append("    (void)runtime;")
        if not arg_exprs and ret_kind == "void":
            lines.append("    (void)rdram;")
        if ret_kind == "void":
            lines.append(f"    {call_expr};")
        else:
            lines.append(f"    {c_ret} ret = {call_expr};")
            if ret_kind == "s32":
                lines.append("    setReturnS32(ctx, static_cast<int32_t>(ret));")
            elif ret_kind == "u32":
                lines.append("    setReturnU32(ctx, static_cast<uint32_t>(ret));")
            elif ret_kind == "f32":
                lines.append("    setReturnF32(ctx, static_cast<float>(ret));")
            elif ret_kind == "ptr":
                lines.append("    setReturnU32(ctx, ptrToGuest(rdram, ret));")
        lines.append("    ctx->pc = getRegU32(ctx, 31);")
        lines.append("}")
        lines.append("")

    lines.extend([
        "} // namespace",
        "",
        "void eg_install_semantic_overrides(void (*installer)(uint32_t addr, PS2Runtime::RecompiledFunction fn)) {",
        "    if (installer == nullptr) return;",
    ])
    for fn in funcs:
        lines.append(f"    installer({fn['address']}u, semantic_wrap_{fn['name']});")
    lines.extend([
        "}",
        "",
        'extern "C" uint64_t eg_semantic_verify_calls(void) {',
        "    return g_semantic_calls.load(std::memory_order_relaxed);",
        "}",
        "",
        'extern "C" uint64_t eg_semantic_verify_mismatches(void) {',
        "    return g_semantic_mismatches.load(std::memory_order_relaxed);",
        "}",
        "",
    ])
    return "\n".join(lines)


def emit_cmake(
    manifest: dict[str, Any],
    repo_root: Path,
    extracted_paths: list[Path],
    extracted_depends: list[Path],
) -> str:
    direct_sources = [
        (repo_root / s).resolve()
        for s in manifest.get("sources", [])
    ]
    sources = [p.as_posix() for p in [*direct_sources, *extracted_paths]]
    depends = [p.as_posix() for p in [*direct_sources, *extracted_depends]]
    inc_dirs: list[str] = [
        (repo_root / d).resolve().as_posix()
        for d in manifest.get("include_dirs", ["include", "src/game"])
    ]
    src_lines = "\n".join(f'    "{p}"' for p in sources)
    dep_lines = "\n".join(f'    "{p}"' for p in depends)
    inc_lines = "\n".join(f'    "{p}"' for p in inc_dirs)
    return (
        "set(EG_SEMANTIC_C_SOURCES\n"
        f"{src_lines}\n"
        ")\n"
        "set(EG_SEMANTIC_C_DEPENDS\n"
        f"{dep_lines}\n"
        ")\n"
        "set(EG_SEMANTIC_C_INCLUDES\n"
        f"{inc_lines}\n"
        ")\n"
    )


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--manifest", type=Path, required=True)
    ap.add_argument("--repo-root", type=Path, default=None)
    ap.add_argument("--out-dir", type=Path, required=True)
    args = ap.parse_args()

    manifest_path = args.manifest.resolve()
    repo_root = args.repo_root.resolve() if args.repo_root is not None else manifest_path.parent.parent
    manifest = json.loads(manifest_path.read_text(encoding="utf-8"))
    args.out_dir.mkdir(parents=True, exist_ok=True)
    extracted_paths, extracted_depends = emit_extracted_sources(manifest, repo_root, args.out_dir)
    (args.out_dir / "semantic_bridge.h").write_text(emit_header(), encoding="utf-8")
    (args.out_dir / "semantic_bridge.cpp").write_text(emit_source(manifest), encoding="utf-8")
    (args.out_dir / "semantic_sources.cmake").write_text(
        emit_cmake(manifest, repo_root, extracted_paths, extracted_depends), encoding="utf-8"
    )
    print(f"Generated semantic_bridge.h/.cpp + semantic_sources.cmake ({len(manifest.get('functions', []))} overrides) in {args.out_dir}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
