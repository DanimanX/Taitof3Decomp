/* ROM 0x04D024: wait until both DMA ticket words at (A0) (if D0.w != 0) and (A4) (if D7.w != 0) change, yielding via 0x000A86 between polls. */
#include "kk_auto.h"

int Kk_04D024(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x04D024u: goto L_04D024;
    case 0x04D032u: goto L_04D032;
    case 0x04D044u:                                                  /* 0x04D044 rts */
        r->pc = rd32(m, r->a[7]);
        r->a[7] += 4u;
        return 0;
    default: return -1;
    }

L_04D024:
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                  /* 0x04D024 move.w d0, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] | r->d[7]));      /* 0x04D026 or.w d7, d1 */
    if ((uint16_t)r->d[1] == 0u) {                                   /* 0x04D028 beq.b $4d044 */
        r->pc = 0x04D044u;                                           /* 0x04D044 rts (exit PC) */
        return 0;
    }

L_04D02A:
    push_word(m, r, 0x0001u);                                        /* 0x04D02A move.w #$1, -(a7) */
    push_long(m, r, 0x0004D032u);                                    /* 0x04D02E jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_04D032:
    r->a[7] += 2u;                                                   /* 0x04D032 addq.l #$2, a7 */
    if ((uint16_t)r->d[0] != 0u) {                                   /* 0x04D034 tst.w d0; 0x04D036 beq.b $4d03c */
        if (rd16(m, r->a[0]) == (uint16_t)r->d[0]) {                 /* 0x04D038 cmp.w (a0), d0; 0x04D03A beq.b $4d02a */
            goto L_04D02A;
        }
    }
    if ((uint16_t)r->d[7] != 0u) {                                   /* 0x04D03C tst.w d7; 0x04D03E beq.b $4d044 */
        if (rd16(m, r->a[4]) == (uint16_t)r->d[7]) {                 /* 0x04D040 cmp.w (a4), d7; 0x04D042 beq.b $4d02a */
            goto L_04D02A;
        }
    }
    r->pc = 0x04D044u;                                               /* 0x04D044 rts (exit PC) */
    return 0;
}
