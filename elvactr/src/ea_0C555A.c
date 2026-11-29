/* ROM 0x0C555A: follow the memory-indirect pointer in the Work RAM slot 0x9C(A4)
 * (plus the D0.w index) to a long in a ROM record table, take that record's
 * first two words and turn each into value*16+15 in D7 (first word) and D6
 * (second word); A0 ends past the two words. */
#include "ea_auto.h"

int Ea_0C555A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;
    uint16_t d7, d6;

    /* 0x0C555A  movea.l (0x9C,A4,D0.w*1),A0  -- full-format extension word
     * 0x0161 + word base displacement 0x009C: the Work RAM slot 0x9C(A4)
     * holds a pointer into a ROM record table, and A0 is the long stored
     * there at the D0.w (scale 1) offset (memory-indirect EA). */
    {
        uint32_t p = rd32(m, a4 + 0x009Cu);
        a0 = rd32(m, p + (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu));
    }

    /* 0x0C5560  move.w (A0)+,D7 ; 0x0C5562  move.w (A0)+,D6 */
    d7 = rd16(m, a0);
    a0 += 2u;
    d6 = rd16(m, a0);
    a0 += 2u;

    /* 0x0C5564  lsl.w #4,D7 ; 0x0C5568  addi.w #0xF,D7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) |
              (uint32_t)(uint16_t)((uint16_t)(d7 << 4) + 0x000Fu);

    /* 0x0C5566  lsl.w #4,D6 ; 0x0C556C  addi.w #0xF,D6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) |
              (uint32_t)(uint16_t)((uint16_t)(d6 << 4) + 0x000Fu);

    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x0C5570  rts */
    return 0;
}
