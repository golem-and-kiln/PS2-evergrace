/*
 * Canonical 32-bit PS2 Guest RDRAM Offsets & Safe Accessors for Evergrace (SLUS_200.16).
 *
 * IMPORTANT (64-bit Windows PC Port vs. 32-bit PS2 EE Guest RDRAM):
 * Golem's PC port (eg.exe) is a 64-bit (x64) Windows binary hosting a 32-bit PS2 RDRAM
 * buffer (32 MiB, masked with 0x01FFFFFFu). Because host `void *` is 8 bytes on x64 while
 * PS2 pointers are 4 bytes, NEVER cast `rdram + guest_addr` to a decomp struct that
 * contains native C pointer members (`T *` / `void *`) — every field after a pointer shifts
 * by +4/+8+ bytes on x64 and corrupts memory.
 *
 * Use these verified 32-bit byte-offset constants + `eg_rdram_read_*`/`eg_rdram_write_*`
 * helpers (and `EgGuestPtr32` = uint32_t) whenever reading or modifying guest RDRAM.
 */
#ifndef EG_PS2_LAYOUTS_H
#define EG_PS2_LAYOUTS_H

#include <stdint.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef uint32_t EgGuestPtr32;

#ifndef EG_RDRAM_MASK
#define EG_RDRAM_MASK 0x01FFFFFFu
#endif

#if defined(__cplusplus)
static_assert(sizeof(EgGuestPtr32) == 4u, "PS2 guest pointers must remain 32-bit (4 bytes)");
#elif defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
_Static_assert(sizeof(EgGuestPtr32) == 4u, "PS2 guest pointers must remain 32-bit (4 bytes)");
#endif

/* Safe PS2 RDRAM byte-offset read/write helpers (endian-clean, unaligned-safe on x64) */
static inline uint8_t eg_rdram_read_u8(const uint8_t *rdram, EgGuestPtr32 base, uint32_t off) {
    return rdram[(base + off) & EG_RDRAM_MASK];
}

static inline int8_t eg_rdram_read_s8(const uint8_t *rdram, EgGuestPtr32 base, uint32_t off) {
    return (int8_t)rdram[(base + off) & EG_RDRAM_MASK];
}

static inline uint16_t eg_rdram_read_u16(const uint8_t *rdram, EgGuestPtr32 base, uint32_t off) {
    uint16_t v = 0u;
    memcpy(&v, rdram + ((base + off) & EG_RDRAM_MASK), sizeof(v));
    return v;
}

static inline int16_t eg_rdram_read_s16(const uint8_t *rdram, EgGuestPtr32 base, uint32_t off) {
    int16_t v = 0;
    memcpy(&v, rdram + ((base + off) & EG_RDRAM_MASK), sizeof(v));
    return v;
}

static inline uint32_t eg_rdram_read_u32(const uint8_t *rdram, EgGuestPtr32 base, uint32_t off) {
    uint32_t v = 0u;
    memcpy(&v, rdram + ((base + off) & EG_RDRAM_MASK), sizeof(v));
    return v;
}

static inline int32_t eg_rdram_read_s32(const uint8_t *rdram, EgGuestPtr32 base, uint32_t off) {
    int32_t v = 0;
    memcpy(&v, rdram + ((base + off) & EG_RDRAM_MASK), sizeof(v));
    return v;
}

static inline float eg_rdram_read_f32(const uint8_t *rdram, EgGuestPtr32 base, uint32_t off) {
    float v = 0.0f;
    memcpy(&v, rdram + ((base + off) & EG_RDRAM_MASK), sizeof(v));
    return v;
}

static inline void eg_rdram_write_u8(uint8_t *rdram, EgGuestPtr32 base, uint32_t off, uint8_t v) {
    rdram[(base + off) & EG_RDRAM_MASK] = v;
}

static inline void eg_rdram_write_u16(uint8_t *rdram, EgGuestPtr32 base, uint32_t off, uint16_t v) {
    memcpy(rdram + ((base + off) & EG_RDRAM_MASK), &v, sizeof(v));
}

static inline void eg_rdram_write_s16(uint8_t *rdram, EgGuestPtr32 base, uint32_t off, int16_t v) {
    memcpy(rdram + ((base + off) & EG_RDRAM_MASK), &v, sizeof(v));
}

static inline void eg_rdram_write_u32(uint8_t *rdram, EgGuestPtr32 base, uint32_t off, uint32_t v) {
    memcpy(rdram + ((base + off) & EG_RDRAM_MASK), &v, sizeof(v));
}

static inline void eg_rdram_write_s32(uint8_t *rdram, EgGuestPtr32 base, uint32_t off, int32_t v) {
    memcpy(rdram + ((base + off) & EG_RDRAM_MASK), &v, sizeof(v));
}

static inline void eg_rdram_write_f32(uint8_t *rdram, EgGuestPtr32 base, uint32_t off, float v) {
    memcpy(rdram + ((base + off) & EG_RDRAM_MASK), &v, sizeof(v));
}

/* -------------------------------------------------------------------------
 * EntityData (32-bit PS2 offsets merged across EgActor*EntityData / EgRender*)
 * ------------------------------------------------------------------------- */
#define EG_ENTITY_DATA_OFF_HEADER_BYTE     0x000u /* u8 */
#define EG_ENTITY_DATA_OFF_FLAGS_01        0x001u /* u8 */
#define EG_ENTITY_DATA_OFF_ID              0x002u /* s16 */
#define EG_ENTITY_DATA_OFF_INFO_PTR        0x024u /* EgGuestPtr32 -> EntityInfo */

/* -------------------------------------------------------------------------
 * EntityInfo (32-bit PS2 offsets merged across EgActor*EntityInfo / EgField* / EgAi*)
 * ------------------------------------------------------------------------- */
#define EG_ENTITY_INFO_OFF_DAMAGE_FLAG     0x004u /* u8 */
#define EG_ENTITY_INFO_OFF_FLAGS_10        0x010u /* u8 */
#define EG_ENTITY_INFO_OFF_FLAGS_11        0x011u /* u8 */
#define EG_ENTITY_INFO_OFF_KIND_12         0x012u /* u8 */
#define EG_ENTITY_INFO_OFF_KIND_40         0x040u /* u8 */
#define EG_ENTITY_INFO_OFF_TARGET_RANGE    0x04Au /* u16 */
#define EG_ENTITY_INFO_OFF_TARGET_FOV      0x04Eu /* u16 */
#define EG_ENTITY_INFO_OFF_DETECT_RANGE    0x052u /* u16 */
#define EG_ENTITY_INFO_OFF_CHANCE_FACTOR   0x06Fu /* u8 */
#define EG_ENTITY_INFO_OFF_SUB_PARAM_80    0x080u /* u8[24] */
#define EG_ENTITY_INFO_OFF_RESIST_92       0x092u /* u16 */
#define EG_ENTITY_INFO_OFF_SUB_PARAM_98    0x098u /* u8[24] */
#define EG_ENTITY_INFO_OFF_SUB_PARAM_B0    0x0B0u /* u8[24] */
#define EG_ENTITY_INFO_OFF_SUB_PARAM_C8    0x0C8u /* u8[24] */
#define EG_ENTITY_INFO_OFF_DEF_A_0         0x0F8u /* s16 */
#define EG_ENTITY_INFO_OFF_DEF_A_1         0x0FAu /* s16 */
#define EG_ENTITY_INFO_OFF_DEF_A_2         0x0FCu /* s16 */
#define EG_ENTITY_INFO_OFF_DEF_B_0         0x0FEu /* s16 */
#define EG_ENTITY_INFO_OFF_DEF_B_1         0x100u /* s16 */
#define EG_ENTITY_INFO_OFF_DEF_B_2         0x102u /* s16 */
#define EG_ENTITY_INFO_OFF_DEF_B_3         0x104u /* s16 */
#define EG_ENTITY_INFO_OFF_Y_OFFSET        0x128u /* f32 */
#define EG_ENTITY_INFO_OFF_RANGE_MODE      0x134u /* u8 */

/* -------------------------------------------------------------------------
 * PartyStatus (32-bit PS2 offsets merged across EgActor* / EgAnim* / EgCombat* / EgMenu*)
 * ------------------------------------------------------------------------- */
#define EG_PARTY_STATUS_OFF_FLAGS          0x000u /* u32 */
#define EG_PARTY_STATUS_OFF_BGM_VOL        0x004u /* u8 */
#define EG_PARTY_STATUS_OFF_SE_VOL         0x005u /* u8 */
#define EG_PARTY_STATUS_OFF_BASE_STATS     0x018u /* s16[5] */
#define EG_PARTY_STATUS_OFF_CUR_HP         0x024u /* s16 / u16 */
#define EG_PARTY_STATUS_OFF_MAX_DISP_HP    0x026u /* s16 */
#define EG_PARTY_STATUS_OFF_OWNER_SLOT_ID  0x034u /* s16 */
#define EG_PARTY_STATUS_OFF_ATK_VALS       0x036u /* u16[7] */
#define EG_PARTY_STATUS_OFF_DEF_VALS       0x048u /* u16[7] */
#define EG_PARTY_STATUS_OFF_EQUIP_FLAGS_56 0x056u /* u16 */
#define EG_PARTY_STATUS_OFF_STATUS_A       0x060u /* u16[2] */
#define EG_PARTY_STATUS_OFF_STATUS_B       0x064u /* u16[2] */
#define EG_PARTY_STATUS_OFF_STATUS_C       0x068u /* u16[2] */
#define EG_PARTY_STATUS_OFF_STATUS_D       0x06Cu /* u16[2] */
#define EG_PARTY_STATUS_OFF_SCORES         0x074u /* s32[2] */
#define EG_PARTY_STATUS_OFF_TINT_RGB       0x08Cu /* u8[3] */

/* -------------------------------------------------------------------------
 * PlayerStatus (32-bit PS2 offsets — pointer fields at 0x080, 0x0F8..0x100, 0x118, 0x214
 * cause +4..+16 byte drift on x64 if overlaid as native C structs; use these offsets!)
 * ------------------------------------------------------------------------- */
#define EG_PLAYER_STATUS_OFF_FLAGS         0x000u /* u32 */
#define EG_PLAYER_STATUS_OFF_MOVE_SPEED    0x004u /* f32 */
#define EG_PLAYER_STATUS_OFF_STAT_B        0x008u /* f32 */
#define EG_PLAYER_STATUS_OFF_HIT_MODE      0x011u /* u8 */
#define EG_PLAYER_STATUS_OFF_ANIM_SPEED    0x014u /* f32 */
#define EG_PLAYER_STATUS_OFF_TIMER_18      0x018u /* s32 */
#define EG_PLAYER_STATUS_OFF_TIMER_1C      0x01Cu /* s32 */
#define EG_PLAYER_STATUS_OFF_STAT_24       0x024u /* s16 */
#define EG_PLAYER_STATUS_OFF_ACTION_MODE   0x040u /* u8 */
#define EG_PLAYER_STATUS_OFF_IDLE_FRAMES   0x041u /* u8 */
#define EG_PLAYER_STATUS_OFF_SCATTER_ANG   0x044u /* f32 */
#define EG_PLAYER_STATUS_OFF_FACING_YAW    0x048u /* f32 */
#define EG_PLAYER_STATUS_OFF_STEP_SPEED    0x050u /* f32 */
#define EG_PLAYER_STATUS_OFF_DASH_FRAMES   0x060u /* u8 */
#define EG_PLAYER_STATUS_OFF_STATE_70      0x070u /* s8 */
#define EG_PLAYER_STATUS_OFF_CUR_ACTION    0x071u /* u8 */
#define EG_PLAYER_STATUS_OFF_QUEUED_ACT    0x072u /* s8 */
#define EG_PLAYER_STATUS_OFF_STATE_73      0x073u /* s8 */
#define EG_PLAYER_STATUS_OFF_ACTION_STATE  0x07Cu /* u32 */
#define EG_PLAYER_STATUS_OFF_TARGET_80_PTR 0x080u /* EgGuestPtr32 */
#define EG_PLAYER_STATUS_OFF_ACTION_QUEUE  0x084u /* s8[5] */
#define EG_PLAYER_STATUS_OFF_ACTION_PARAM  0x090u /* u32 */
#define EG_PLAYER_STATUS_OFF_CHARGE_RATIO  0x094u /* f32 / u32 */
#define EG_PLAYER_STATUS_OFF_CROUCH_FLAG   0x0D0u /* u8 */
#define EG_PLAYER_STATUS_OFF_CROUCH_TIMER  0x0D4u /* u32 */
#define EG_PLAYER_STATUS_OFF_LOCK_FLAG_E0  0x0E0u /* u8 */
#define EG_PLAYER_STATUS_OFF_TARGET_DIST   0x0E4u /* f32 */
#define EG_PLAYER_STATUS_OFF_TARGET_PITCH  0x0E8u /* f32 */
#define EG_PLAYER_STATUS_OFF_TARGET_YAW    0x0ECu /* f32 */
#define EG_PLAYER_STATUS_OFF_CAM_PITCH     0x0F0u /* f32 */
#define EG_PLAYER_STATUS_OFF_TARGET_F8_PTR 0x0F8u /* EgGuestPtr32 */
#define EG_PLAYER_STATUS_OFF_TARGET_FC_PTR 0x0FCu /* EgGuestPtr32 */
#define EG_PLAYER_STATUS_OFF_CAM_TGT_PTR   0x100u /* EgGuestPtr32 */
#define EG_PLAYER_STATUS_OFF_TARGET_MODE   0x110u /* u8 */
#define EG_PLAYER_STATUS_OFF_TARGET_NODE   0x118u /* EgGuestPtr32 */
#define EG_PLAYER_STATUS_OFF_FALL_LOCK     0x140u /* u8 */
#define EG_PLAYER_STATUS_OFF_FALL_STATE    0x141u /* u8 */
#define EG_PLAYER_STATUS_OFF_PREV_Y        0x148u /* f32 */
#define EG_PLAYER_STATUS_OFF_CAM_LOCK_173  0x173u /* u8 */
#define EG_PLAYER_STATUS_OFF_SPECIAL_1C6   0x1C6u /* s8 */
#define EG_PLAYER_STATUS_OFF_WARP_FLAG_210 0x210u /* u8 */
#define EG_PLAYER_STATUS_OFF_WARP_TGT_PTR  0x214u /* EgGuestPtr32 */
#define EG_PLAYER_STATUS_OFF_VOICE_ID_292  0x292u /* u8 */

/* -------------------------------------------------------------------------
 * InvItem (32-bit PS2 offsets merged across EgActor*InvItem / EgEquip* / EgStage*)
 * ------------------------------------------------------------------------- */
#define EG_INV_ITEM_OFF_EQUIP_SLOT         0x003u /* u8 (effect_tier / equip_slot_03) */
#define EG_INV_ITEM_OFF_TEX_COUNT_18       0x018u /* u8 */
#define EG_INV_ITEM_OFF_TEX_SHIFT_19       0x019u /* u8 */
#define EG_INV_ITEM_OFF_LOCK_FLAG_25       0x025u /* u8 */
#define EG_INV_ITEM_OFF_FIELD_40           0x040u /* u8 */
#define EG_INV_ITEM_OFF_PARAM_41           0x041u /* u8 */
#define EG_INV_ITEM_OFF_STAT_42            0x042u /* u16 */
#define EG_INV_ITEM_OFF_FLAGS_44           0x044u /* u16 */
#define EG_INV_ITEM_OFF_NAME_PTR           0x058u /* EgGuestPtr32 -> string */

/* -------------------------------------------------------------------------
 * PlayerState (32-bit PS2 offsets)
 * ------------------------------------------------------------------------- */
#define EG_PLAYER_STATE_OFF_ACTION_STATE   0x004u /* u8 */

/* Fixed-size PS2 EgBootEntityFlags24 flags_24 check (0x1B + 0x118 = 0x133) */
#define EG_ENTITY_FLAGS24_OFF_FLAG_1A      0x01Au
#define EG_ENTITY_FLAGS24_OFF_FLAG_133     0x133u
#define EG_ENTITY_FLAGS24_OFF_FLAG_13B     0x13Bu

#ifdef __cplusplus
}
#endif

#endif /* EG_PS2_LAYOUTS_H */
