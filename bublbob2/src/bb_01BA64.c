/* ROM 0x01BA64: dispatch enemy state +0x58 via jump table 0x01BA70, storing
 * the target in (A4) and tail-jumping to it. */
#include "bb_auto.h"

static int call_enemy_fn(const f3mem_t *m, f3regs_t *r, uint32_t fn)
{
    switch (fn) {
    case 0x000BD5A8u: return Bb_0BD5A8(m, r);
    case 0x000BEA6Cu: return Bb_0BEA6C(m, r);
    case 0x000BEEE8u: return Bb_0BEEE8(m, r);
    case 0x000BF25Cu: return Bb_0BF25C(m, r);
    case 0x000C1504u: return Bb_0C1504(m, r);
    case 0x000C1C50u: return Bb_0C1C50(m, r);
    case 0x000C219Cu: return Bb_0C219C(m, r);
    case 0x000C2900u: return Bb_0C2900(m, r);
    default: return -1;
    }
}

/* 0x01BAFA / 0x01BB64 (no capture reaches it yet, not counted): re-init via
 * [-4, *(+0x32)], step script 0x01B34E, and enter mode +0x54 via 0x01BE54. */
static int reinit_and_enter(const f3mem_t *m, f3regs_t *r, uint32_t a6,
                            uint32_t ret_init, uint32_t ret_step, uint32_t ret_mode)
{
    uint32_t a0 = rd32(m, a6 + 0x32u);
    uint32_t fn = rd32(m, a0 - 4u);

    r->a[0] = a0;
    push_long(m, r, ret_init);                             /* jsr ([-4,a0]) */
    if (call_enemy_fn(m, r, fn) < 0)
        return -1;
    wr16(m, a6 + 0x12u, 0x0100u);                          /* move.w #$100,$12(a6) */
    push_long(m, r, a6);                                   /* pea (a6) */
    push_long(m, r, ret_step);                             /* jsr 0x01B34E */
    if (Bb_01B34E(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                         /* adda.w #4,a7 */
    push_long(m, r, a6);                                   /* pea (a6) */
    push_word(m, r, rd16(m, a6 + 0x54u));                  /* move.w $54(a6),-(a7) */
    push_long(m, r, ret_mode);                             /* jsr 0x01BE54 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                         /* adda.w #6,a7 */
    return 0;
}

/* ROM 0x01BAAC: set hold bit 6 / clear bit 4 of +2, start action 7, re-arm (A4)
 * to 0x01BACE; once bit 6 of +1 clears, either enter mode 0 (if A5+0x1B0) or
 * re-init via [-4, *(+0x32)]. */
static int h_01BAAC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];

    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x40u));  /* 0x01BAAC */
    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) & ~0x10u)); /* 0x01BAB2 */
    push_long(m, r, a6);                                   /* 0x01BAB8 pea (a6) */
    push_word(m, r, 7u);                                   /* 0x01BABA move.w #7,-(a7) */
    push_long(m, r, 0x0001BAC4u);                          /* 0x01BABE jsr 0x01B308 */
    if (Bb_01B308(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                         /* 0x01BAC4 adda.w #6,a7 */
    wr32(m, r->a[4], 0x0001BACEu);                         /* 0x01BAC8 */
    if (!(rd8(m, a6 + 1u) & 0x40u)) {                      /* 0x01BACE (no capture reaches it yet, not counted) */
        wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) & ~0x40u)); /* 0x01BAD6 */
        if (rd16(m, a5 + 0x01B0u) != 0u) {                 /* 0x01BADC */
            wr16(m, a6 + 0x58u, 4u);                       /* 0x01BAE2 */
            push_long(m, r, a6);                           /* 0x01BAE8 */
            push_word(m, r, 0u);                           /* 0x01BAEA */
            push_long(m, r, 0x0001BAF4u);                  /* 0x01BAEE jsr 0x01BE54 */
            if (Bb_01BE54(m, r) < 0)
                return -1;
            r->a[7] += 6u;                                 /* 0x01BAF4 */
        } else if (reinit_and_enter(m, r, a6, 0x0001BB04u, 0x0001BB12u, 0x0001BB22u) < 0) { /* 0x01BAFA */
            return -1;
        }
    }
    r->a[7] += 4u;                                         /* 0x01BAF8 / 0x01BB26 rts */
    return 0;
}

/* 0x01BB28 (no capture reaches it yet, not counted): clear bit 6 of +2,
 * hitbox 0, action 0, re-arm (A4) to 0x01BB4A; fall +1.0/frame until bit 1
 * of +2 or bit 5 of +3 is set, then re-init via [-4, *(+0x32)] and enter +0x54. */
static int h_01BB28(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) & ~0x40u)); /* 0x01BB28 */
    wr16(m, a6 + 0x16u, 0u);                               /* 0x01BB2E */
    push_long(m, r, a6);                                   /* 0x01BB34 */
    push_word(m, r, 0u);                                   /* 0x01BB36 */
    push_long(m, r, 0x0001BB40u);                          /* 0x01BB3A jsr 0x01B308 */
    if (Bb_01B308(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                         /* 0x01BB40 */
    wr32(m, r->a[4], 0x0001BB4Au);                         /* 0x01BB44 */
    if ((rd8(m, a6 + 2u) & 0x02u) || (rd8(m, a6 + 3u) & 0x20u)) { /* 0x01BB4A / 0x01BB52 */
        if (reinit_and_enter(m, r, a6, 0x0001BB6Eu, 0x0001BB7Cu, 0x0001BB8Cu) < 0) /* 0x01BB64 */
            return -1;
    } else {
        wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + 0x00010000u); /* 0x01BB5A */
    }
    r->a[7] += 4u;                                         /* 0x01BB62 / 0x01BB90 rts */
    return 0;
}

int Bb_01BA64(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t d0 = rd16(m, a6 + 0x58u);                     /* 0x01BA64 move.w $58(a6),d0 */
    uint32_t a0 = rd32(m, 0x0001BA70u + (uint32_t)(int32_t)(int16_t)d0 * 4u); /* 0x01BA68 */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[0] = a0;
    wr32(m, r->a[4], a0);                                  /* 0x01BA6C move.l a0,(a4) */
    switch (a0) {                                          /* 0x01BA6E jmp (a0) */
    case 0x0001BA8Eu: return Bb_01BA8E(m, r);              /* 0x01BA8E (no capture reaches it yet, not counted) */
    case 0x0001BAACu: return h_01BAAC(m, r);
    case 0x000C0F16u: return Bb_0C0F16(m, r);
    case 0x000C1280u: return Bb_0C1280(m, r);              /* 0x0C1280 (no capture reaches it yet, not counted) */
    case 0x000C135Au: return Bb_0C135A(m, r);              /* 0x0C135A (no capture reaches it yet, not counted) */
    case 0x0001BB28u: return h_01BB28(m, r);               /* 0x01BB28 (no capture reaches it yet, not counted) */
    default: return -1;
    }
}
