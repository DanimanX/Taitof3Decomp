/* ROM 0x006900: clear a rectangle of longs in tile RAM — arg0 points at a
 * {rows, cols} word pair, arg1 at the destination. For each of `rows` rows it
 * writes `cols` zero longs (cols*4 bytes), then skips
 * (0x100 - 4*cols) bytes to the next 0x100-byte row pitch. All registers are
 * saved, so only the cleared longs change.
 *
 *   006900  link.w A6,#0 ; movem.l {D1-D7 A0 A1},-(SP)
 *   006908  A0 = arg0 (8(a6)), A1 = arg1 (0xc(a6))
 *   006910  D2 = rows = (A0)+, D7 = cols = (A0)+
 *   006914  D5.w = D7 ; lsl.w #2 ; neg.w ; addi.w #$100  (= 0x100 - 4*cols)
 *   00691E  D2 -= 1 ; blt -> 0x6930 (rows loop; subq.w sets N)
 *   006922  D1 = D7
 *   006924  D1 -= 1 ; blt -> 0x692C (cols loop)
 *   006928  (A1)+ = 0 (long) ; bra 0x6924
 *   00692C  A1 += (int16)D5 ; bra 0x691E (adda.w sign-extends D5)
 *   006930  movem.l (SP)+ ; unlk A6 ; rts
 *
 * No callers exist in the ROM (a jsr/bsr/lea/pea sweep finds none), so the
 * capture injects the {rows,cols} descriptor and destination explicitly. */
#include "ea_auto.h"

int Ea_006900(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];                             /* SP at entry, args at SP+4.. */
    uint32_t a6 = sp - 4u;                             /* 0x006900 link.w a6,#0 */
    uint32_t sp2 = a6 - 36u;                           /* 0x006904 movem.l d1-d7/a0-a1 (9 longs) */
    uint32_t a0, a1;
    uint16_t d2, d7, d5, d1;

    wr32(m, a6, r->a[6]);                              /* 0x006900 */
    /* predecrement MOVEM stores A1,A0,D7..D1 at descending addresses */
    wr32(m, sp2 + 32u, r->a[1]);                       /* 0x006904 */
    wr32(m, sp2 + 28u, r->a[0]);
    wr32(m, sp2 + 24u, r->d[7]);
    wr32(m, sp2 + 20u, r->d[6]);
    wr32(m, sp2 + 16u, r->d[5]);
    wr32(m, sp2 + 12u, r->d[4]);
    wr32(m, sp2 + 8u, r->d[3]);
    wr32(m, sp2 + 4u, r->d[2]);
    wr32(m, sp2 + 0u, r->d[1]);

    a0 = rd32(m, a6 + 8u);                             /* 0x006908 movea.l 8(a6),a0 */
    a1 = rd32(m, a6 + 12u);                            /* 0x00690C movea.l $c(a6),a1 */
    d2 = rd16(m, a0); a0 += 2u;                        /* 0x006910 move.w (a0)+,d2 */
    d7 = rd16(m, a0);                                  /* 0x006912 move.w (a0)+,d7 */

    d5 = d7;                                           /* 0x006914 move.w d7,d5 */
    d5 = (uint16_t)(d5 << 2);                          /* 0x006916 lsl.w #2,d5 */
    d5 = (uint16_t)(0u - d5);                          /* 0x006918 neg.w */
    d5 = (uint16_t)(d5 + 0x0100u);                     /* 0x00691A addi.w #$100,d5 */

    for (;;) {
        d2 = (uint16_t)(d2 - 1u);                      /* 0x00691E subq.w #1,d2 */
        if ((int16_t)d2 < 0)                           /* 0x006920 blt 0x6930 */
            break;
        d1 = d7;                                       /* 0x006922 move.w d7,d1 */
        for (;;) {
            d1 = (uint16_t)(d1 - 1u);                  /* 0x006924 subq.w #1,d1 */
            if ((int16_t)d1 < 0)                       /* 0x006926 blt 0x692C */
                break;
            wr32(m, a1, 0u);                           /* 0x006928 clr.l (a1)+ */
            a1 += 4u;
        }
        a1 += (uint32_t)(int32_t)(int16_t)d5;          /* 0x00692C adda.w d5,a1 */
    }

    r->d[1] = rd32(m, sp2 + 0u);                       /* 0x006930 movem.l (a7)+,d1-d7/a0-a1 */
    r->d[2] = rd32(m, sp2 + 4u);
    r->d[3] = rd32(m, sp2 + 8u);
    r->d[4] = rd32(m, sp2 + 12u);
    r->d[5] = rd32(m, sp2 + 16u);
    r->d[6] = rd32(m, sp2 + 20u);
    r->d[7] = rd32(m, sp2 + 24u);
    r->a[0] = rd32(m, sp2 + 28u);
    r->a[1] = rd32(m, sp2 + 32u);

    r->a[6] = rd32(m, a6);                             /* 0x006934 unlk a6 */
    r->a[7] = sp + 4u;                                 /* 0x006936 rts pops the return address */
    return 0;
}
