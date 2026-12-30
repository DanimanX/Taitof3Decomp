/* ROM 0x005980: copy 0x800 longs from ROM 0x080E7C to 0x61E000..0x61FFFF, word-swapping each long, returning via jmp (A6). */
#include "pb_auto.h"

int Pb_005980(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = 0x00080E7Cu;                          /* 0x005980 lea.l $80e7c.l,a3 */
    uint16_t d5 = 0x07FFu;                              /* 0x005986 move.w #$7ff,d5 */
    uint32_t a4 = 0x0061E000u;                          /* 0x00598A lea.l $61e000.l,a4 */
    uint32_t d6 = r->d[6];

    do {                                                /* 0x005990..0x005996 */
        uint32_t v = rd32(m, a3);                       /* 0x005990 move.l (a3)+,d6 */
        a3 += 4u;
        d6 = (v << 16) | (v >> 16);                     /* 0x005992 swap d6 */
        wr32(m, a4, d6);                                /* 0x005994 move.l d6,(a4)+ */
        a4 += 4u;
    } while (d5-- != 0u);                               /* 0x005996 dbra d5,$5990 */

    r->a[3] = a3;
    r->a[4] = a4;
    r->d[5] = set_word(r->d[5], d5);
    r->d[6] = d6;
    r->pc = r->a[6];                                    /* 0x00599A jmp (a6) */
    return 0;
}
