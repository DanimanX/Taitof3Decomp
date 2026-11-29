/* ROM 0x006168: copy 60 bytes from A5+0x400270 to A5+0x400210 and call 0x6354 */
#include "ea_auto.h"

int Ea_006168(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d2 = r->d[2];
    uint32_t d1, a0, a1;

    push_long(m, r, d2);                    /* 0x006168 move.l D2,-(SP) */

    d2 = 0;                                 /* 0x00616A moveq #$0,D2 */
    for (int i = 0; i < 5; ++i) {           /* 0x00616C..0x006192 */
        d1 = d2 * 12u;                      /* 0x00616C..0x006172 */
        a0 = d1 + 0x00400210u;              /* 0x006174..0x006176 */
        a1 = d1 + 0x00400270u;              /* 0x00617C..0x006184 */
        wr32(m, a0, rd32(m, a1)); a0 += 4; a1 += 4; /* 0x006186 */
        wr32(m, a0, rd32(m, a1)); a0 += 4; a1 += 4; /* 0x006188 */
        wr32(m, a0, rd32(m, a1)); a0 += 4; a1 += 4; /* 0x00618A */
        d2++;                               /* 0x00618C addq.l #$1,D2 */
    }

    push_long(m, r, 0x00619Au);             /* 0x006194 jsr $6354.l */
    Ea_006354(m, r);                        /* 0x006194 */

    r->d[2] = rd32(m, r->a[7]);             /* 0x00619A move.l (SP)+,D2 */
    r->a[7] = sp + 4u;                      /* 0x00619C rts */
    return 0;
}
