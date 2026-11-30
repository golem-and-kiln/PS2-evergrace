#ifndef EG_UTIL_SEND_SOUND_RPC_H
#define EG_UTIL_SEND_SOUND_RPC_H

#include "common.h"

#define EGUTIL_W17_SND_RPC_EXT_BUF_FLAG   0x80000U
#define EGUTIL_W17_SND_RPC_PTR_SEND_FLAG  0x40000U
#define EGUTIL_W17_SND_RPC_EXT_BUF_SIZE   0xA0
#define EGUTIL_W17_SND_RPC_SEND_SIZE      0x40
#define EGUTIL_W17_SND_RPC_RECV_SIZE      0x10

typedef struct EgUtilW17SifRpcClientData {
    u8 raw_bytes[0x24];
    u32 server;
} EgUtilW17SifRpcClientData;

_Static_assert(sizeof(EgUtilW17SifRpcClientData) == 0x28U, "EgUtilW17SifRpcClientData size");

extern EgUtilW17SifRpcClientData g_egutil_w9_snd_rpc_client;
extern s32 g_egutil_w11_snd_rpc_recv_buf[];

extern s32 SCE__sceSifCallRpc(
    EgUtilW17SifRpcClientData *client,
    u32 rpc_number,
    u32 mode,
    void *send,
    s32 ssize,
    void *receive,
    s32 rsize,
    void (*end_function)(void *),
    void *end_param);

static inline s32 egutil_w17_ptr_to_s32(const void *ptr) {
    return (s32)(uintptr_t)ptr;
}

static inline void *egutil_w17_u32_to_ptr(u32 addr) {
    return (void *)(uintptr_t)addr;
}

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
    u32 p7);

#endif /* EG_UTIL_SEND_SOUND_RPC_H */
