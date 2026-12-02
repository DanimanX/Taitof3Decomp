/* ROM 0x00E284: per-player bubble-trap / timer state machine selected by
 * low byte of A5+0x184+player*2 (0 = enter trapped state 0x00E29A; 1 = tick
 * timer +0x38, update sprite and status via 0x00E824, 0x00E4CA, 0x00E596,
 * 0x00E648, 0x00E60A). */
#include "bb_auto.h"

#define SX(x) ((uint32_t)(int32_t)(int16_t)(uint16_t)(x))

/* ROM 0x00E3DE: active player state tick. */
static int h_00E3DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], a0;
    uint16_t d7 = (uint16_t)r->d[7], t;

    r->d[1] = 0u;                              /* 0x00E3DE moveq #0,d1 */
    t = (uint16_t)(rd16(m, a6 + 0x38u) - 1u);
    wr16(m, a6 + 0x38u, t);                    /* 0x00E3E0 subq.w #1,$38(a6) */
    if (t & 0x8000u) {                         /* 0x00E3E4 bmi.w 0x00E484 */
        /* 0x00E484 (no capture reaches it yet, not counted) */
        return -1;
    }
    a0 = rd32(m, 0x0000E6D2u + SX(d7) * 4u);   /* 0x00E3E8 */
    r->a[0] = a0;
    if (rd8(m, a0 + 2u) & 0x10u) {             /* 0x00E3EE btst #4,$2(a0) */
        uint32_t d1 = rd16(m, a6 + 0x38u);     /* 0x00E3F6 */
        uint16_t q = (uint16_t)(d1 / 0x3Cu);   /* 0x00E3FA divu.w #$3c,d1 */
        uint16_t rem = (uint16_t)(d1 % 0x3Cu);
        d1 = ((uint32_t)rem << 16) | q;
        d1 = (uint32_t)((int16_t)q * 0x3C);    /* 0x00E3FE mulu.w #$3c,d1 */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)(d1 - 1u); /* 0x00E402 subq.w #1,d1 */
        r->d[1] = d1;
        wr16(m, a6 + 0x38u, (uint16_t)d1);     /* 0x00E404 */
    }
    if (rd8(m, a0 + 2u) & 0x80u) {             /* 0x00E408 btst #7,$2(a0) */
        /* 0x00E412 (no capture reaches it yet, not counted) */
        push_long(m, r, 0x0000E418u);
        if (Bb_0ED5CC(m, r) < 0) return -1;
        if ((uint8_t)r->d[0] == 0u) {
            return -1;
        }
    }
    (void)a5;
    push_long(m, r, 0x0000E4B8u);              /* 0x00E4B4 bsr.w 0x00E824 */
    if (Bb_00E824(m, r) < 0) return -1;
    push_long(m, r, 0x0000E4BCu);              /* 0x00E4B8 bsr.w 0x00E4CA */
    if (Bb_00E4CA(m, r) < 0) return -1;
    push_long(m, r, 0x0000E4C0u);              /* 0x00E4BC bsr.w 0x00E596 */
    if (Bb_00E596(m, r) < 0) return -1;
    push_long(m, r, 0x0000E4C4u);              /* 0x00E4C0 bsr.w 0x00E648 */
    if (Bb_00E648(m, r) < 0) return -1;
    push_long(m, r, 0x0000E4C8u);              /* 0x00E4C4 bsr.w 0x00E60A */
    if (Bb_00E60A(m, r) < 0) return -1;
    r->a[7] += 4u;                             /* 0x00E4C8 rts */
    return 0;
}

int Bb_00E284(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = rd8(m, r->a[5] + 0x0185u + SX(r->d[7]) * 2u); /* 0x00E284-0x00E286 */

    r->d[0] = d0;
    switch (rd32(m, 0x0000E292u + SX(d0) * 4u)) { /* 0x00E28C jmp ([$e292,pc,d0.w*4]) */
    case 0x0000E29Au:                          /* 0x00E29A (no capture reaches it yet, not counted) */
        return -1;
    case 0x0000E3DEu:
        return h_00E3DE(m, r);
    default:
        return -1;
    }
}
