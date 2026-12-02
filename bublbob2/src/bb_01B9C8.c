/* ROM 0x01B9C8: turn every live enemy (A5-0x3EB8, 16 x 0x80) into item SP+4
 * (+0x5C = item, +0x58 = 2, 0x01BE54(enemy, 0)). d1-d2/a6 saved/restored. */
#include "bb_auto.h"

int Bb_01B9C8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a6 = r->a[5] - 0x3EB8u;
    uint32_t sv1 = r->d[1], sv2 = r->d[2], sv6 = r->a[6];
    uint16_t d2 = rd16(m, sp + 4u);                       /* 0x01B9D4 move.w $10(a7),d2 */
    int i;

    wr32(m, sp - 12u, sv1); wr32(m, sp - 8u, sv2); wr32(m, sp - 4u, sv6); /* 0x01B9C8 movem.l */
    r->a[7] = sp - 12u;
    for (i = 0x0F; i >= 0; i--) {                         /* 0x01B9D0 move.w #$f,d1 ... dbra */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)i;
        if (rd8(m, a6) & 0x80u) {                         /* 0x01B9D8 */
            r->a[6] = a6;
            wr16(m, a6 + 0x5Cu, d2);                      /* 0x01B9DE */
            wr16(m, a6 + 0x58u, 2u);                      /* 0x01B9E2 */
            push_long(m, r, a6);                          /* 0x01B9E8 */
            push_word(m, r, 0u);                          /* 0x01B9EA */
            push_long(m, r, 0x0001B9F4u);                 /* 0x01B9EE */
            Bb_01BE54(m, r);
            r->a[7] += 6u;                                /* 0x01B9F4 */
        }
        a6 += 0x80u;                                      /* 0x01B9F8 */
    }
    r->d[1] = sv1; r->d[2] = sv2; r->a[6] = sv6;          /* 0x01BA00 movem.l (a7)+ */
    r->a[7] = sp + 4u;                                    /* 0x01BA04 rts */
    return 0;
}
