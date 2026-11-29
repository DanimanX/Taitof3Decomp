/* ROM 0x171878: clear the six playfield/text layers (jsr 0x6D96) and repaint
 * the 40-column x 29-row cell grid at 0x61C000.  Cell (row, col) is the word
 * at 0x61C000 + row*0x80 + col*2 and comes from three ROM tables indexed by
 * the cell's column and row parity:
 *   0x174774 {1010 1011 1012 1013}  interior  + 2*(col&1) + 4*(row&1)
 *   0x17477C {0410 0411 0412 0413}  border    + 2*(col&1) + 4*(row&1)
 *   0x174784 {1014 1015}            row 0xE   + 2*(col&1)
 * Rows 0..1: interior for columns 2..0x25, border outside that window.
 * Rows 2..0xD: always interior.  Row 0xE: the two-word alternating pair.
 * Rows 0xF..0x1C: interior for rows <= 0x1A, otherwise the same 2..0x25
 * column window, with the row parity taken from row+1.
 * The loops end after row 0x1C, column 0x27, so on return D0=0x1D, D1=1,
 * A0=2, A1=0xE4E; D2/D3/A2 are restored and SP = entry SP + 4.
 *
 *   171878  movem.l d2-d3/a2,-(a7)
 *   17187C  movea.l #$61c000,a2 ; 171882 jsr $6d96.l
 *   171888  rows 0..0xD: 0x171890 bge => interior, for rows 0..1 the 0x171896
 *           blt (col < 2) and 0x17189C ble (col <= 0x25) gate the border
 *   1718F0  row 0xE from the alternating pair
 *   17191C  rows 0xF..0x1C: 0x171924 ble => interior for rows <= 0x1A
 *   17198C  movem.l (a7)+,d2/d3/a2 ; 171992 rts
 *
 * The routine does not yield: it runs to its rts inside one frame. */
#include "ea_auto.h"

int Ea_171878(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t tbl_inside = 0x00174774u;   /* 1010 1011 1012 1013 */
    const uint32_t tbl_border = 0x0017477Cu;   /* 0410 0411 0412 0413 */
    const uint32_t tbl_mid    = 0x00174784u;   /* 1014 1015 */

    uint32_t sp = r->a[7];
    uint32_t ret = rd32(m, sp);                /* the PC the final rts pops */
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint32_t a2;

    /* 0x171878 movem.l d2-d3/a2,-(a7): the predecrement form stores the
     * highest register first, so A2 lands at SP-4, D3 at SP-8, D2 at SP-12. */
    r->a[7] = sp - 12u;
    wr32(m, sp -  4u, r->a[2]);
    wr32(m, sp -  8u, r->d[3]);
    wr32(m, sp - 12u, r->d[2]);

    a2 = 0x0061C000u;                          /* 0x17187C movea.l #$61c000,a2 */
    push_long(m, r, 0x00171888u);              /* 0x171882 jsr $6d96.l */
    (void)Ea_006D96(m, r);                     /* returns to 0x171888 */

    /* 0x171888..0x1718EE: rows 0x0..0xD, 40 columns each; D2 is reset to 0 at
     * 0x17188A for every row and the 0x1718E6 blt / 0x1718EE blt loop. */
    for (d3 = 0x00u; d3 < 0x0Eu; d3++) {
        for (d2 = 0x00u; d2 < 0x28u; d2++) {
            int inside;

            d0 = d3;                           /* 0x17188C move.l d3,d0 */
            d0 -= 2u;                          /* 0x17188E subq.l #2,d0 */
            if ((int32_t)d0 >= 0) {
                inside = 1;                    /* 0x171890 bge $1718c0 */
            } else {
                d0 = d2;                       /* 0x171892 move.l d2,d0 */
                d0 -= 2u;                      /* 0x171894 subq.l #2,d0 */
                if ((int32_t)d0 < 0) {
                    inside = 0;                /* 0x171896 blt $17189e */
                } else {
                    d0 = 0x25u;                /* 0x171898 moveq #$25,d0 */
                    /* 0x17189A cmp.l d0,d2 ; 0x17189C ble $1718c0 */
                    inside = ((int32_t)d2 - (int32_t)d0) <= 0;
                }
            }
            /* Both arms build the same index registers (0x17189E..0x1718B2 /
             * 0x1718C0..0x1718D4); only the table differs. */
            d0 = d3 << 7;                      /* 0x1718A0 / 0x1718C2 lsl.l #7 */
            d1 = d2;
            d1 += d1;                          /* 0x1718A4 add.l d1,d1 */
            d0 += d1;                          /* 0x1718A6 add.l d1,d0 */
            d1 = 1u;                           /* 0x1718A8 / 0x1718CA */
            d1 &= d2;                          /* 0x1718AA and.l d2,d1 */
            d1 += d1;                          /* 0x1718AC add.l d1,d1 */
            a0 = d1;                           /* 0x1718AE movea.l d1,a0 */
            d1 = 1u;                           /* 0x1718B0 / 0x1718D2 */
            d1 &= d3;                          /* 0x1718B2 and.l d3,d1 */
            if (inside) {
                /* 0x1718D6 move.w $174774(a0,d1.l*4),(a2,d0.l) */
                wr16(m, a2 + d0, rd16(m, tbl_inside + a0 + (d1 << 2)));
            } else {
                /* 0x1718B4 move.w $17477c(a0,d1.l*4),(a2,d0.l) */
                wr16(m, a2 + d0, rd16(m, tbl_border + a0 + (d1 << 2)));
            }
        }
        d0 = 0x0Eu;                            /* 0x1718EA moveq #$e,d0 */
    }

    /* 0x1718F0..0x17191A: row 0xE only, from the alternating two-word pair.
     * The counter enters at 0xE and exits with D0 = 0xF; A0 is not written
     * here, so it keeps the 2 left by the last row-0xD cell. */
    for (d3 = 0x0Eu; d3 < 0x0Fu; d3++) {
        for (d2 = 0x00u; d2 < 0x28u; d2++) {
            d0 = d3;                           /* 0x1718F4 move.l d3,d0 */
            d0 <<= 7;                          /* 0x1718F6 lsl.l #7,d0 */
            d1 = d2;                           /* 0x1718F8 move.l d2,d1 */
            d1 += d1;                          /* 0x1718FA add.l d1,d1 */
            d0 += d1;                          /* 0x1718FC add.l d1,d0 */
            d1 = 1u;                           /* 0x1718FE moveq #$1,d1 */
            d1 &= d2;                          /* 0x171900 and.l d2,d1 */
            /* 0x171902 move.w $174784(d1.l*2),(a2,d0.l) */
            wr16(m, a2 + d0, rd16(m, tbl_mid + (d1 << 1)));
        }
        d0 = 0x0Fu;                            /* 0x171916 moveq #$f,d0 */
    }

    /* 0x17191C..0x17198A: rows 0xF..0x1C.  0x171924 ble makes every row
     * <= 0x1A interior; rows 0x1B/0x1C reuse the 0x17192A blt / 0x171930 ble
     * column window.  The cell offset accumulates in A1 and the row parity
     * comes from row+1 (0x171940 add.l d3,d1). */
    for (d3 = 0x0Fu; d3 < 0x1Du; d3++) {
        for (d2 = 0x00u; d2 < 0x28u; d2++) {
            int inside;

            d0 = 0x1Au;                        /* 0x171920 moveq #$1a,d0 */
            /* 0x171922 cmp.l d0,d3 ; 0x171924 ble $171958 */
            if ((int32_t)d3 - (int32_t)d0 <= 0) {
                inside = 1;
            } else {
                d0 = d2;                       /* 0x171926 move.l d2,d0 */
                d0 -= 2u;                      /* 0x171928 subq.l #2,d0 */
                if ((int32_t)d0 < 0) {
                    inside = 0;                /* 0x17192A blt $171932 */
                } else {
                    d0 = 0x25u;                /* 0x17192C moveq #$25,d0 */
                    /* 0x17192E cmp.l d0,d2 ; 0x171930 ble $171958 */
                    inside = ((int32_t)d2 - (int32_t)d0) <= 0;
                }
            }
            /* 0x171932..0x17194A / 0x171958..0x171970: identical address
             * setup, A1 = row*0x80 + col*2, row parity from row+1. */
            d0 = d3;                           /* 0x171932 / 0x171958 */
            d0 <<= 7;                          /* 0x171934 / 0x17195A */
            a1 = d0;                           /* 0x171936 / 0x17195C */
            d0 = d2;                           /* 0x171938 / 0x17195E */
            d0 += d0;                          /* 0x17193A / 0x171960 */
            a1 += d0;                          /* 0x17193C / 0x171962 */
            d1 = 1u;                           /* 0x17193E / 0x171964 */
            d1 += d3;                          /* 0x171940 / 0x171966 */
            d0 = 1u;                           /* 0x171942 / 0x171968 */
            d1 &= d0;                          /* 0x171944 / 0x17196A */
            d0 &= d2;                          /* 0x171946 / 0x17196C */
            d0 += d0;                          /* 0x171948 / 0x17196E */
            a0 = d0;                           /* 0x17194A / 0x171970 */
            if (inside) {
                /* 0x171972 move.w $174774(a0,d1.l*4),(a2,a1.l) */
                wr16(m, a2 + a1, rd16(m, tbl_inside + a0 + (d1 << 2)));
            } else {
                /* 0x17194C move.w $17477c(a0,d1.l*4),(a2,a1.l) */
                wr16(m, a2 + a1, rd16(m, tbl_border + a0 + (d1 << 2)));
            }
        }
        /* 0x171986 moveq #$1d,d0 ; 0x171988 cmp.l d0,d3 ; 0x17198A blt */
        d0 = 0x1Du;
    }

    /* 0x17198C..0x171990 movem.l (a7)+,d2/d3/a2 */
    r->d[2] = rd32(m, sp - 12u);
    r->d[3] = rd32(m, sp -  8u);
    r->a[2] = rd32(m, sp -  4u);
    /* D0/D1/A0/A1 are not restored: they keep the values the loops left. */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] = sp + 4u;                         /* 0x171992 rts */
    r->pc = ret;                               /* ... pops the caller PC */
    return 0;
}
