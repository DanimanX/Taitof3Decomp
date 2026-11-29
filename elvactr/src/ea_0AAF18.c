/* ROM 0x0AAF18: draw one of eight variants -- take the next pseudo-random
 * value (0x001338), mask it to 3 bits and store the long from the 8-entry
 * table at 0x0AAF30 into the object's +0x1C field (its next-script word):
 *
 *   0AAF18  jsr $1338.l
 *   0AAF1E  andi.w #$7,d0
 *   0AAF22  move.l $AAF30(pc,d0.w*4),d0   ; ext word at 0AAF24, disp +0x0C
 *   0AAF2A  move.l d0,$1C(a4)
 *   0AAF2E  rts
 *
 * Table (0x0AAF30): 0AC6AA 0AC6C4 0AC6D8 0AC6F2 0AC706 0AC720 0AC734 0AC74E. */
#include "ea_auto.h"

int Ea_0AAF18(const f3mem_t *m, f3regs_t *r)
{
    uint32_t idx;

    push_long(m, r, 0x0AAF1Eu);                     /* 0x0AAF18 jsr $1338.l */
    Ea_001338(m, r);

    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0x00000007u); /* 0x0AAF1E */
    idx = (uint16_t)r->d[0];                        /* sign-extended .w index, 0..7 */
    r->d[0] = rd32(m, 0x0AAF30u + idx * 4u);        /* 0x0AAF22 move.l (tbl,pc,d0.w) */
    wr32(m, r->a[4] + 0x1Cu, r->d[0]);              /* 0x0AAF2A move.l d0,$1C(a4) */
    r->a[7] += 4u;                                  /* rts */
    return 0;
}
