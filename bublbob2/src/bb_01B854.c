/* ROM 0x01B854: freeze every live enemy (A5-0x3EB8, 16 x 0x80) without bit 7
 * of +3 whose +0x3E is non-zero by setting +0x58 = 4 and calling 0x01BE54(enemy, 0).
 * d0-d1/a6 are saved and restored. */
#include "bb_auto.h"

int Bb_01B854(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a6 = r->a[5] - 0x3EB8u;
    uint32_t sv0 = r->d[0], sv1 = r->d[1], sv6 = r->a[6];
    int i;

    wr32(m, sp - 12u, sv0); wr32(m, sp - 8u, sv1); wr32(m, sp - 4u, sv6); /* 0x01B854 movem.l */
    r->a[7] = sp - 12u;
    for (i = 0x0F; i >= 0; i--) {                         /* 0x01B85C move.w #$f,d1 ... dbra */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)i;
        if ((rd8(m, a6) & 0x80u) && !(rd8(m, a6 + 3u) & 0x80u) && rd16(m, a6 + 0x3Eu) != 0u) { /* 0x01B860-0x01B874 */
            r->a[6] = a6;
            wr16(m, a6 + 0x58u, 4u);                      /* 0x01B876 */
            push_long(m, r, a6);                          /* 0x01B87C */
            push_word(m, r, 0u);                          /* 0x01B87E */
            push_long(m, r, 0x0001B888u);                 /* 0x01B882 */
            Bb_01BE54(m, r);
            r->a[7] += 6u;                                /* 0x01B888 */
        }
        a6 += 0x80u;                                      /* 0x01B88C */
    }
    r->d[0] = sv0; r->d[1] = sv1; r->a[6] = sv6;          /* 0x01B894 movem.l (a7)+ */
    r->a[7] = sp + 4u;                                    /* 0x01B898 rts */
    return 0;
}
