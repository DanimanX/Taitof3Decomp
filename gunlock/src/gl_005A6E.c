/* ROM 0x005A6E: record music/BGM track index D0.w (1..14) at A5-0x5CEA/A5-0x5CE8 and dispatch sound id from 0x005A3C[D0.w]. */
#include "gl_auto.h"

/* ROM 0x0B562A: sound command dispatcher gate (early-exit path checked; full body undecompiled if reached). */
static int s0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((int8_t)rd8(m, a5 - 0x5D1Cu) < 0) {     /* 0x0B562A tst.b -$5d1c(a5) ; bmi.b $b563e */
        /* 0x0B563E (no capture reaches it yet, not counted) */
        if ((int8_t)rd8(m, a5 - 0x7F5Cu) < 0) {
            r->a[7] += 4u;
            return 0;
        }
        return -1;
    }
    if (rd8(m, a5 - 0x5D50u) != 0u && rd8(m, a5 - 0x5CF7u) != 0u) { /* 0x0B5630..0x0B563A */
        /* 0x0B563E (no capture reaches it yet, not counted) */
        if ((int8_t)rd8(m, a5 - 0x7F5Cu) < 0) {
            r->a[7] += 4u;
            return 0;
        }
        return -1;
    }
    r->a[7] += 4u;                              /* 0x0B563C rts */
    return 0;
}

int Gl_005A6E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = (uint16_t)r->d[0];

    /* 0x005A6E  tst.w d0 ; beq.b $5a8e ; cmpi.w #$e, d0 ; bhi.b $5a8e */
    if (d0w == 0u || d0w > 0x000Eu) {
        /* 0x005A8E (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }

    wr16(m, a5 - 0x5CEAu, d0w);                 /* 0x005A78 move.w d0, -$5cea(a5) */
    wr16(m, a5 - 0x5CE8u, d0w);                 /* 0x005A7C move.w d0, -$5ce8(a5) */
    /* 0x005A80  lea.l $5a3c(pc, d0.w*2), a0 */
    r->a[0] = 0x00005A3Cu + (uint32_t)(int32_t)(int16_t)d0w * 2u;
    push_word(m, r, rd16(m, r->a[0]));          /* 0x005A84 move.w (a0), -(a7) */

    push_long(m, r, 0x005A8Cu);                 /* 0x005A86 jsr $b562a.l */
    if (s0B562A(m, r) < 0)
        return -1;

    r->a[7] += 2u;                              /* 0x005A8C addq.l #$2, a7 */
    r->a[7] += 4u;                              /* 0x005A8E rts */
    return 0;
}
