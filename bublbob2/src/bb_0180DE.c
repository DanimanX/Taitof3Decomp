/* ROM 0x0180DE: player vs bonus items: for each player in play (state 2)
 * with +0x3E set or action +0x58 >= 2, the first
 * of the 72 items at A5-0x55B8 (0x40 apart, live and not taken) whose box
 * touches the player (0x016ADE) gets the collector's code (1 / 3) in the low
 * 3 bits of +0x25. */
#include "bb_auto.h"

int Bb_0180DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int p, i;

    r->d[4] = 1u;                              /* 0x0180DE moveq #1,d4 */
    r->a[0] = a5 - 0x36B8u;                    /* 0x0180E0 */
    r->d[6] = 0u;                              /* 0x0180E8 moveq #0,d6 */
    for (p = 1; p >= 0; p--) {                 /* 0x0180E4 move.w #1,d1 ... dbra */
        uint32_t a0 = r->a[0];

        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)p;
        if (rd8(m, a5 - 0x3280u + (uint32_t)(int32_t)(int16_t)r->d[6]) == 2u && /* 0x0180EA */
            (rd16(m, a0 + 0x3Eu) != 0u || !((uint16_t)(rd16(m, a0 + 0x58u) - 2u) & 0x8000u))) { /* 0x0180F4 / 0x0180FC */
            r->a[1] = a5 - 0x55B8u;            /* 0x018104 */
            for (i = 0x47; ; i--) {            /* 0x018108 move.w #$47,d2 ... dbra */
                uint32_t a1 = r->a[1];

                r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)i;
                if ((rd8(m, a1) & 0x80u) && !(rd8(m, a1 + 1u) & 0x80u)) { /* 0x01810C / 0x018112 */
                    uint32_t sp;

                    r->a[7] -= 4u; wr32(m, r->a[7], a0); /* 0x01811A pea (a0) */
                    r->a[7] -= 4u; wr32(m, r->a[7], a1); /* 0x01811C pea (a1) */
                    r->a[7] -= 2u; wr16(m, r->a[7], 0u); /* 0x01811E */
                    sp = r->a[7];
                    push_long(m, r, 0x00018128u); /* 0x018122 jsr 0x016ADE */
                    Bb_016ADE(m, r);
                    r->a[7] += 0x0Au;          /* 0x018128 */
                    if (rd16(m, sp) != 0u) {   /* 0x01812C tst.w -$a(a7) */
                        uint8_t d5 = (uint8_t)((rd8(m, a1 + 0x25u) & 0xF8u) + (uint8_t)r->d[4]); /* 0x018132-0x01813A */

                        r->d[5] = (r->d[5] & 0xFFFFFF00u) | d5;
                        wr8(m, a1 + 0x25u, d5); /* 0x01813C */
                        break;                 /* 0x018140 bra 0x01814A */
                    }
                }
                r->a[1] = a1 + 0x40u;          /* 0x018142 */
                if (i == 0) {
                    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0xFFFFu;
                    break;
                }
            }
        }
        r->d[4] += 2u;                         /* 0x01814A addq.l #2,d4 */
        r->d[6] += 1u;                         /* 0x01814C */
        r->a[0] = a0 + 0x80u;                  /* 0x01814E */
        if (p == 0)
            r->d[1] = (r->d[1] & 0xFFFF0000u) | 0xFFFFu;
    }
    r->a[7] += 4u;                             /* 0x018156 rts */
    return 0;
}
