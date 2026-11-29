/* ROM 0x132448: per-element step of the A5-0x4F70 array (stride D0). The
 * first element enters here and runs the phase decrement +2 (wrapping to 1)
 * then the +0xE/+0x12 velocity integration; the remaining D1 elements re-enter
 * 0x132422 first, which skips dead entries, retires entries whose +6 <= -0x30,
 * and runs the phase decrement only when the +4 reload counter reaches zero. */
#include "ea_auto.h"

/* 0x132448..0x132450: decrement the phase word +2, wrapping -1 up to 1. */
static void phase_448(const f3mem_t *m, uint32_t a0)
{
    uint16_t w2 = (uint16_t)(rd16(m, a0 + 0x0002u) - 1u);

    wr16(m, a0 + 0x0002u, w2);                     /* 0x132448 subq.w #1,$2(a0) */
    if ((int16_t)w2 < 0)                           /* 0x13244C bpl */
        wr16(m, a0 + 0x0002u, 0x0001u);            /* 0x132450 move.w #$1,$2(a0) */
}

/* 0x132456..0x132466: integrate +0xE into +6 and +0x12 into +0xA, then grow
 * +0x12 by 0x4000. Returns the new D7. */
static uint32_t physics_456(const f3mem_t *m, uint32_t a0, uint32_t d7)
{
    d7 = rd32(m, a0 + 0x000Eu);                    /* 0x132456 move.l $e(a0),d7 */
    wr32(m, a0 + 0x0006u, rd32(m, a0 + 0x0006u) + d7); /* 0x13245A add.l d7,$6(a0) */
    d7 = rd32(m, a0 + 0x0012u);                    /* 0x13245E move.l $12(a0),d7 */
    wr32(m, a0 + 0x000Au, rd32(m, a0 + 0x000Au) + d7); /* 0x132462 add.l d7,$a(a0) */
    wr32(m, a0 + 0x0012u, rd32(m, a0 + 0x0012u) + 0x4000u); /* 0x132466 addi.l */
    return d7;
}

int Ea_132448(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d7 = r->d[7];
    uint16_t cnt = (uint16_t)d1;

    /* First element: the caller already ran the 0x132422 guard block. */
    phase_448(m, a0);                              /* 0x132448..0x132450 */
    d7 = physics_456(m, a0, d7);                   /* 0x132456..0x132466 */
    a0 += d0;                                      /* 0x13246E adda.l d0,a0 */
    cnt = (uint16_t)(cnt - 1u);                    /* 0x132470 dbra d1 */
    if (cnt == 0xFFFFu)
        goto done;

    for (;;) {
        if (rd16(m, a0) != 0u) {                   /* 0x132422 tst.w (a0) */
            if ((int16_t)rd16(m, a0 + 0x0006u)         /* 0x132428 cmpi.w #$ffd0 */
                <= (int16_t)0xFFD0) {
                wr16(m, a0, 0u);                   /* 0x132432 move.w #$0,(a0) */
            } else {
                uint16_t w4 = (uint16_t)(rd16(m, a0 + 0x0004u) - 1u);
                wr16(m, a0 + 0x0004u, w4);         /* 0x13243A subq.w #1,$4(a0) */
                if ((int16_t)w4 > 0) {             /* 0x13243E bgt $132456 */
                    d7 = physics_456(m, a0, d7);   /* phase skipped */
                } else {
                    wr16(m, a0 + 0x0004u, 0x0002u); /* 0x132442 move.w #$2,$4(a0) */
                    phase_448(m, a0);              /* 0x132448..0x132450 */
                    d7 = physics_456(m, a0, d7);   /* 0x132456..0x132466 */
                }
            }
        }
        a0 += d0;                                  /* 0x13246E adda.l d0,a0 */
        cnt = (uint16_t)(cnt - 1u);                /* 0x132470 dbra d1 */
        if (cnt == 0xFFFFu)
            break;
    }

done:
    r->d[7] = d7;
    r->d[1] = (d1 & 0xFFFF0000u) | cnt;
    r->a[0] = a0;
    r->a[7] += 4u;                                 /* 0x132474 rts */
    return 0;
}
