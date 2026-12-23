/* ROM 0x00200E: D0.w = integer square root of D0.w (Newton steps, D2.w saved; 0xFFFF overflows and divides by 0). Nothing known calls it. */
#include "kk_auto.h"

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_00200E(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                  /* 0x00200E move.w d0, d1 */
    if ((uint16_t)r->d[1] == 0u) return rts(m, r);                   /* 0x002010 beq.b $2030 */
    r->d[0] &= 0xFFFFu;                                              /* 0x002012 swap d0 ; 0x002014 clr.w d0 ; 0x002016 swap d0 */
    push_word(m, r, (uint16_t)r->d[2]);                              /* 0x002018 move.w d2, -(a7) */
    do {
        uint32_t n, s = (uint16_t)r->d[0];
        r->d[2] = set_word(r->d[2], (uint16_t)s);                    /* 0x00201A move.w d0, d2 */
        n = set_word(r->d[0], (uint16_t)r->d[1]);                    /* 0x00201C move.w d1, d0 */
        r->d[0] = ((n % s) << 16) | (n / s);                         /* 0x00201E divu.w d2, d0 (the high word is 0: no overflow) */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + s));        /* 0x002020 add.w d2, d0 */
        r->d[0] = (uint16_t)r->d[0] >> 1;                            /* 0x002022 lsr.w #$1, d0 ; 0x002024 ext.l d0 */
        r->d[2] = set_word(r->d[2], (uint16_t)(s - r->d[0]));        /* 0x002026 sub.w d0, d2 */
        if ((uint16_t)r->d[2] == 0u) break;                          /* 0x002028 beq.b $202e */
        r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - 1u));       /* 0x00202A subq.w #$1, d2 */
    } while ((uint16_t)r->d[2] != 0u);                               /* 0x00202C bne.b $201a */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[7]));                   /* 0x00202E move.w (a7)+, d2 */
    r->a[7] += 2u;
    return rts(m, r);                                                /* 0x002030 rts */
}
