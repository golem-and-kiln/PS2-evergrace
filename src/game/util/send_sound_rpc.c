#include "util/send_sound_rpc.h"

s32 EgUtil_SendSoundRpcCmd(
    s32 sync_mode,
    s32 rpc_cmd,
    u32 p0,
    u32 p1,
    u32 p2,
    u32 p3,
    u32 p4,
    u32 p5,
    u32 p6,
    u32 p7) {
    s32 ret;
    u32 rpc_mode;
    u32 cmd_bits;
    u32 params[8];
    s32 i;

    params[0] = p0;
    params[1] = p1;
    params[2] = p2;
    params[3] = p3;
    params[4] = p4;
    params[5] = p5;
    params[6] = p6;
    params[7] = p7;

    g_egutil_w11_snd_rpc_recv_buf[0] = egutil_w17_ptr_to_s32(g_egutil_w11_snd_rpc_recv_buf);
    for (i = 0; i < 8; i++) {
        g_egutil_w11_snd_rpc_recv_buf[1 + i] = (s32)params[i];
    }

    ret = 0;
    rpc_mode = (sync_mode == 0) ? 1U : 0U;
    cmd_bits = (u32)rpc_cmd;

    if ((cmd_bits & EGUTIL_W17_SND_RPC_EXT_BUF_FLAG) != 0U) {
        void *recv_ptr = egutil_w17_u32_to_ptr((u32)g_egutil_w11_snd_rpc_recv_buf[1]);

        SCE__sceSifCallRpc(
            &g_egutil_w9_snd_rpc_client,
            cmd_bits,
            rpc_mode,
            g_egutil_w11_snd_rpc_recv_buf,
            EGUTIL_W17_SND_RPC_EXT_BUF_SIZE,
            recv_ptr,
            EGUTIL_W17_SND_RPC_EXT_BUF_SIZE,
            NULL,
            recv_ptr);
    } else if ((cmd_bits & EGUTIL_W17_SND_RPC_PTR_SEND_FLAG) != 0U) {
        void *send_ptr = egutil_w17_u32_to_ptr((u32)g_egutil_w11_snd_rpc_recv_buf[1]);
        void *end_param = egutil_w17_u32_to_ptr((u32)g_egutil_w11_snd_rpc_recv_buf[0]);

        SCE__sceSifCallRpc(
            &g_egutil_w9_snd_rpc_client,
            cmd_bits,
            rpc_mode,
            send_ptr,
            EGUTIL_W17_SND_RPC_SEND_SIZE,
            g_egutil_w11_snd_rpc_recv_buf,
            EGUTIL_W17_SND_RPC_RECV_SIZE,
            NULL,
            end_param);
        ret = g_egutil_w11_snd_rpc_recv_buf[0];
    } else {
        SCE__sceSifCallRpc(
            &g_egutil_w9_snd_rpc_client,
            cmd_bits,
            rpc_mode,
            g_egutil_w11_snd_rpc_recv_buf,
            EGUTIL_W17_SND_RPC_SEND_SIZE,
            g_egutil_w11_snd_rpc_recv_buf,
            EGUTIL_W17_SND_RPC_RECV_SIZE,
            NULL,
            g_egutil_w11_snd_rpc_recv_buf);
        ret = g_egutil_w11_snd_rpc_recv_buf[0];
    }

    return ret;
}
