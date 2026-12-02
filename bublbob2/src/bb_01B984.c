/* ROM 0x01B984: turn every live enemy (A5-0x3EB8, 16 x 0x80) into item SP+4
 * (+0x5C = item, +0x58 = 2, 0x01BE54(enemy, 0)) and set A5+0x21D6 = 0x20.
 * d1-d2/a6 are saved and restored. */
#include "bb_auto.h"

int Bb_01B984(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7], a6 = a5 - 0x3EB8u;
    uint32_t sv1 = r->d[1], sv2 = r->d[2], sv6 = r->a[6];
    uint16_t d2 = rd16(m, sp + 4u);                       /* 0x01B990 move.w $10(a7),d2 */
    int i;

    wr32(m, sp - 12u, sv1); wr32(m, sp - 8u, sv2); wr32(m, sp - 4u, sv6); /* 0x01B984 movem.l */
    r->a[7] = sp - 12u;
    for (i = 0x0F; i >= 0; i--) {                         /* 0x01B98C move.w #$f,d1 ... dbra */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)i;
        if (rd8(m, a6) & 0x80u) {                         /* 0x01B994 */
            r->a[6] = a6;
            wr16(m, a6 + 0x5Cu, d2);                      /* 0x01B99A */
            wr16(m, a6 + 0x58u, 2u);                      /* 0x01B99E */
            push_long(m, r, a6);                          /* 0x01B9A4 */
            push_word(m, r, 0u);                          /* 0x01B9A6 */
            push_long(m, r, 0x0001B9B0u);                 /* 0x01B9AA */
            Bb_01BE54(m, r);
            r->a[7] += 6u;                                /* 0x01B9B0 */
        }
        a6 += 0x80u;                                      /* 0x01B9B4 */
    }
    wr16(m, a5 + 0x21D6u, 0x0020u);                       /* 0x01B9BC */
    r->d[1] = sv1; r->d[2] = sv2; r->a[6] = sv6;          /* 0x01B9C2 movem.l (a7)+ */
    r->a[7] = sp + 4u;                                    /* 0x01B9C6 rts */
    return 0;
}
