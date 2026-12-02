/* ROM 0x01B89A: unfreeze every live enemy (A5-0x3EB8, 16 x 0x80) without bit 7
 * of +3 that has +0x3E == 0 and +0x58 == 4 by calling 0x01BE54(enemy, +0x54).
 * d0-d1/a6 are saved and restored. */
#include "bb_auto.h"

int Bb_01B89A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a6 = r->a[5] - 0x3EB8u;
    uint32_t sv0 = r->d[0], sv1 = r->d[1], sv6 = r->a[6];
    int i;

    wr32(m, sp - 12u, sv0); wr32(m, sp - 8u, sv1); wr32(m, sp - 4u, sv6); /* 0x01B89A movem.l */
    r->a[7] = sp - 12u;
    for (i = 0x0F; i >= 0; i--) {                         /* 0x01B8A2 move.w #$f,d1 ... dbra */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)i;
        if ((rd8(m, a6) & 0x80u) && !(rd8(m, a6 + 3u) & 0x80u) &&
            rd16(m, a6 + 0x3Eu) == 0u && rd16(m, a6 + 0x58u) == 4u) { /* 0x01B8A6-0x01B8C2 */
            r->a[6] = a6;
            push_long(m, r, a6);                          /* 0x01B8C4 */
            push_word(m, r, rd16(m, a6 + 0x54u));         /* 0x01B8C6 */
            push_long(m, r, 0x0001B8D0u);                 /* 0x01B8CA */
            Bb_01BE54(m, r);
            r->a[7] += 6u;                                /* 0x01B8D0 */
        }
        a6 += 0x80u;                                      /* 0x01B8D4 */
    }
    r->d[0] = sv0; r->d[1] = sv1; r->a[6] = sv6;          /* 0x01B8DC movem.l (a7)+ */
    r->a[7] = sp + 4u;                                    /* 0x01B8E0 rts */
    return 0;
}
