/* ROM 0x006978: expand a run-length tile record into a rectangle of bytes.
 * arg1 points at {w count, w width} followed by the data stream; arg2 is the
 * destination; arg3 is a tile byte whose bit 6 toggles after the first row.
 *
 *   006978  link.w A6,#0 ; movem.l D1-D5/D7/A0-A1,-(A7)
 *   006980  A0 = (8,A6) ; A1 = (0xC,A6) ; D3 = (0x10,A6).w
 *   00698C  D2 = (A0)+ (rows) ; D7 = (A0)+ (width)
 *   006990  D5 = D7*2 ; A1 += D5.w ; D5 += 0x80 ; bchg.b #6,D3
 *   00699E  rows-- ; blt done
 *   0069A2  D1 = D7 ; D1-- ; blt next row
 *   0069A8  (A1)- = (A0)+ ; (A1)- = D3.b ; bra (inner loop)
 *   0069AE  A1 += D5.w ; bra (outer loop)
 *   0069B2  movem.l (A7)+,... ; unlk A6 ; rts
 *
 * Every register except A7 is restored, so the routine only writes memory. */
#include "ea_auto.h"

int Ea_006978(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6 = sp - 4u;
    uint32_t save = a6 - 32u;
    uint32_t a6_in = r->a[6];
    uint32_t a0, a1, d1, d2, d3, d5, d7;

    /* 0x006978 link.w A6,#0 */
    wr32(m, a6, a6_in);
    r->a[6] = a6;
    r->a[7] = save;

    /* 0x00697C movem.l D1-D5/D7/A0-A1,-(A7) */
    wr32(m, save + 0u, r->d[1]);
    wr32(m, save + 4u, r->d[2]);
    wr32(m, save + 8u, r->d[3]);
    wr32(m, save + 12u, r->d[4]);
    wr32(m, save + 16u, r->d[5]);
    wr32(m, save + 20u, r->d[7]);
    wr32(m, save + 24u, r->a[0]);
    wr32(m, save + 28u, r->a[1]);

    /* 0x006980 movea.l $8(a6), a0 */
    a0 = rd32(m, a6 + 0x0008u);
    /* 0x006984 movea.l $c(a6), a1 */
    a1 = rd32(m, a6 + 0x000Cu);
    /* 0x006988 move.w $10(a6), d3 */
    d3 = (r->d[3] & 0xFFFF0000u) | (uint16_t)rd16(m, a6 + 0x0010u);

    /* 0x00698C move.w (a0)+, d2 */
    d2 = (r->d[2] & 0xFFFF0000u) | (uint16_t)rd16(m, a0);
    a0 += 2u;
    /* 0x00698E move.w (a0)+, d7 */
    d7 = (r->d[7] & 0xFFFF0000u) | (uint16_t)rd16(m, a0);
    a0 += 2u;

    /* 0x006990 move.w d7, d5 */
    d5 = (r->d[5] & 0xFFFF0000u) | (d7 & 0xFFFFu);
    /* 0x006992 add.w d5, d5 */
    d5 = (d5 & 0xFFFF0000u) | ((d5 & 0xFFFFu) << 1);
    /* 0x006994 adda.w d5, a1 */
    a1 += (uint32_t)(int16_t)(d5 & 0xFFFFu);
    /* 0x006996 addi.w #$80, d5 */
    d5 = (d5 & 0xFFFF0000u) | ((d5 & 0xFFFFu) + 0x80u);
    /* 0x00699A bchg.b #$6, d3 */
    d3 = (d3 & 0xFFFFFF00u) | ((d3 & 0xFFu) ^ 0x40u);

    for (;;) {
        /* 0x00699E subq.w #$1, d2 */
        d2 = (d2 & 0xFFFF0000u) | ((d2 & 0xFFFFu) - 1u);
        if ((int16_t)(d2 & 0xFFFFu) < 0)
            break;

        /* 0x0069A2 move.w d7, d1 */
        d1 = (r->d[1] & 0xFFFF0000u) | (d7 & 0xFFFFu);
        for (;;) {
            /* 0x0069A4 subq.w #$1, d1 */
            d1 = (d1 & 0xFFFF0000u) | ((d1 & 0xFFFFu) - 1u);
            if ((int16_t)(d1 & 0xFFFFu) < 0)
                break;

            /* 0x0069A8 move.b (a0)+, -(a1) */
            a1 -= 1u;
            wr8(m, a1, rd8(m, a0));
            a0 += 1u;
            /* 0x0069AA move.b d3, -(a1) */
            a1 -= 1u;
            wr8(m, a1, (uint8_t)(d3 & 0xFFu));
        }
        /* 0x0069AE adda.w d5, a1 */
        a1 += (uint32_t)(int16_t)(d5 & 0xFFFFu);
    }

    /* 0x0069B2 movem.l (A7)+, D1-D5/D7/A0-A1 */
    r->d[1] = rd32(m, save + 0u);
    r->d[2] = rd32(m, save + 4u);
    r->d[3] = rd32(m, save + 8u);
    r->d[4] = rd32(m, save + 12u);
    r->d[5] = rd32(m, save + 16u);
    r->d[7] = rd32(m, save + 20u);
    r->a[0] = rd32(m, save + 24u);
    r->a[1] = rd32(m, save + 28u);

    /* 0x0069B6 unlk a6 */
    r->a[6] = rd32(m, a6);
    r->a[7] = a6 + 4u;

    /* 0x0069B8 rts */
    r->a[7] += 4u;

    return 0;
}
