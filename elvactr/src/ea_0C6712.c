/* ROM 0x0C6712: clear a rectangle of longs (4-byte tile entries) in the map
 * pointed to by the long at SP+4:
 *
 *   col start = low 6 bits of the word at SP+8,    each column step +4
 *   row start = low 5 bits of the word at SP+0x0A, each row step +0x100
 *   columns   = word at SP+0x0C (inner DBRA count)
 *   rows      = word at SP+0x0E (outer DBRA count)
 *
 * The index register D4 is rebuilt per row: bfins d1,d4{19:5} puts D1's low
 * 5 bits into bits 12..8 and bfins d0,d4{24:6} puts D0's low 6 bits into
 * bits 7..2, so clr.l (a0,d4.w) hits A0 + (row<<8) + (col<<2).
 *
 *   0C6712  movem.l d0-d4/a0,-(a7)
 *   0C6716  movea.l $1c(a7),a0 ; move.w $22(a7),d1 ; move.w $26(a7),d3
 *   0C6722  move.l $24(a7),d2 ; move.w $24(a7),d2 ; subi.l #$10001,d2
 *   0C6730  subq.w #1,d3
 *   0C6732  move.w $20(a7),d0 ; moveq #0,d4 ; bfins d1,d4{19:5}
 *   0C673C  bfins d0,d4{24:6} ; clr.l (a0,d4.w) ; addq.w #1,d0 ; dbra d2
 *   0C674A  move.l d2,d0 ; swap d0 ; move.w d0,d2
 *   0C6750  addq.w #1,d1 ; dbra d3
 *   0C6756  movem.l (a7)+,d0-d4/a0 ; rts
 *
 * Only the longs through A0 change; all six registers are restored. */
#include "ea_auto.h"

int Ea_0C6712(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0, d0, d1, d2, d3, d4;
    uint16_t col0, w;

    push_movem(m, r, 0x011F);                      /* 0x0C6712 d0-d4/a0 */

    a0   = rd32(m, sp + 0x04u);                    /* 0x0C6716 $1c(a7) */
    d1   = set_word(r->d[1], rd16(m, sp + 0x0Au)); /* 0x0C671A $22(a7) */
    d3   = set_word(r->d[3], rd16(m, sp + 0x0Eu)); /* 0x0C671E $26(a7) */
    d2   = rd32(m, sp + 0x0Cu);                    /* 0x0C6722 $24(a7) */
    d2   = set_word(d2, rd16(m, sp + 0x0Cu));      /* 0x0C6726 $24(a7).w */
    d2  -= 0x00010001u;                            /* 0x0C672A subi.l #$10001 */
    d3   = set_word(d3, (uint16_t)((uint16_t)d3 - 1u)); /* 0x0C6730 subq.w #1,d3 */

    col0 = rd16(m, sp + 0x08u);                    /* 0x0C6732 $20(a7) */

    for (;;) {
        d0 = set_word(r->d[0], col0);              /* 0x0C6732 move.w $20(a7),d0 */
        d4 = 0u;                                   /* 0x0C6736 moveq #0,d4 */
        d4 = (d4 & ~0x1F00u) | (((uint32_t)d1 & 0x1Fu) << 8); /* 0x0C6738 bfins d1,d4{19:5} */
        for (;;) {
            /* 0x0C673C bfins d0,d4{24:6}: D0 bits 5..0 -> D4 bits 7..2 */
            d4 = (d4 & ~(0x3Fu << 2)) | (((uint32_t)d0 & 0x3Fu) << 2);
            /* 0x0C6740 clr.l (a0,d4.w), D4.w sign-extended */
            wr32(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d4, 0u);
            d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 1u)); /* 0x0C6744 addq.w #1,d0 */
            w  = (uint16_t)((uint16_t)d2 - 1u);    /* 0x0C6746 dbra d2 */
            d2 = set_word(d2, w);
            if (w == 0xFFFFu)
                break;
        }
        /* 0x0C674A move.l d2,d0 ; swap d0 ; move.w d0,d2: reload count from high word */
        d2 = set_word(d2, (uint16_t)(d2 >> 16));
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 1u)); /* 0x0C6750 addq.w #1,d1 */
        w  = (uint16_t)((uint16_t)d3 - 1u);        /* 0x0C6752 dbra d3 */
        d3 = set_word(d3, w);
        if (w == 0xFFFFu)
            break;
    }

    /* 0x0C6756 movem.l (a7)+,d0-d4/a0 */
    r->d[0] = rd32(m, sp - 24u + 0u);
    r->d[1] = rd32(m, sp - 24u + 4u);
    r->d[2] = rd32(m, sp - 24u + 8u);
    r->d[3] = rd32(m, sp - 24u + 12u);
    r->d[4] = rd32(m, sp - 24u + 16u);
    r->a[0] = rd32(m, sp - 24u + 20u);
    r->a[7] = sp + 4u;                             /* 0x0C675A rts */
    return 0;
}
