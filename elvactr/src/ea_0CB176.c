/* ROM 0x0CB176: walk the 8-byte spawn table at 0xCB1F0 (again only while
 * A5+0x1BAC > 0x7B8) and, for each entry, queue an 18-byte descriptor with id
 * 0xBE when its (x,y) falls inside x in (-0x40,0x140), y below A5+0x1BC6 and
 * the D7 phase (started from the cycling byte A5+0x1C4A, dropped by 0xC per
 * entry) is < 0x10; the descriptor long comes from *(A3 + (D7>>3)*4). */
#include "ea_auto.h"

int Ea_0CB176(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4], a3 = r->a[3], a0 = r->a[0];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d7 = r->d[7];
    uint16_t d0w = (uint16_t)d0, d1w = (uint16_t)d1, d7w = (uint16_t)d7, v;

    if ((int16_t)rd16(m, a5 + 0x1BACu) <= (int16_t)0x07B8)   /* 0CB176 cmpi/ble */
        goto done;

    a4 = 0x000CB1F0u;                              /* 0CB17E lea.l $cb1f0(pc),a4 */
    v = (uint16_t)(rd16(m, a5 + 0x1C4Au) - 1u);    /* 0CB182 subq.w #1 */
    if ((int16_t)v < 0)                            /* 0CB186 bpl */
        v = 0x0017u;                               /* 0CB188 move.w #$17 */
    wr16(m, a5 + 0x1C4Au, v);
    d7w = rd16(m, a5 + 0x1C4Au);                   /* 0CB18E move.w 1c4a(a5),d7 */
    d7 = (d7 & 0xFFFF0000u) | d7w;

    for (;;) {
        /* 0CB1EA tst.l (a4) ; bne -> body */
        if (rd32(m, a4) == 0)
            break;

        d0w = rd16(m, a4); a4 += 2u;               /* 0CB194 move.w (a4)+,d0 */
        d1w = rd16(m, a4); a4 += 2u;               /* 0CB196 move.w (a4)+,d1 */
        a3 = rd32(m, a4); a4 += 4u;                /* 0CB198 movea.l (a4)+,a3 */
        d0w = (uint16_t)(d0w - rd16(m, a5 + 0x1BC4u)); /* 0CB19A sub.w */
        if ((int16_t)d0w >= (int16_t)0x140)        /* 0CB19E cmpi #$140 / bge */
            goto next;
        if ((int16_t)d0w <= (int16_t)0xFFC0)       /* 0CB1A4 cmpi #$ffc0 / ble */
            goto next;
        d1w = (uint16_t)(d1w - rd16(m, a5 + 0x1BC6u)); /* 0CB1AA sub.w */
        if ((int16_t)d7w >= (int16_t)0x10)         /* 0CB1AE cmpi #$10 / bge */
            goto next;

        d2 = (d2 & 0xFFFF0000u) | d7w;             /* 0CB1B4 move.w d7,d2 */
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 >> 3); /* 0CB1B6 lsr.w #3 */
        /* 0CB1B8 move.l (a3,d2.w*4),d2 */
        d2 = rd32(m, a3 + (uint32_t)((int32_t)(int16_t)(uint16_t)d2 * 4));

        if (rd16(m, a5 + 0x1CFEu) == 0)            /* 0CB1BC tst.w / beq */
            goto next;

        a0 = rd32(m, a5 + 0x1D1Cu);                /* 0CB1C2 movea.l */
        a0 -= 2u; wr16(m, a0, 0u);                 /* 0CB1C6 clr.w -(a0) */
        a0 -= 2u; wr16(m, a0, 0u);                 /* 0CB1C8 clr.w -(a0) */
        a0 -= 2u; wr16(m, a0, 0x00BEu);            /* 0CB1CA move.w #$be */
        a0 -= 2u; wr16(m, a0, d1w);                /* 0CB1CE move.w d1 */
        a0 -= 2u; wr16(m, a0, d0w);                /* 0CB1D0 move.w d0 */
        a0 -= 2u; wr16(m, a0, 0u);                 /* 0CB1D2 clr.w -(a0) */
        a0 -= 2u; wr16(m, a0, 0u);                 /* 0CB1D4 clr.w -(a0) */
        a0 -= 4u; wr32(m, a0, d2);                 /* 0CB1D6 move.l d2 */
        wr16(m, a5 + 0x1CFEu,                      /* 0CB1D8 subq.w #1 */
             (uint16_t)(rd16(m, a5 + 0x1CFEu) - 1u));
        wr32(m, a5 + 0x1D1Cu, a0);                 /* 0CB1DC move.l a0 */

next:
        d7w = (uint16_t)(d7w - 0x0Cu);             /* 0CB1E0 subi.w #$c,d7 */
        if ((int16_t)d7w < 0)                      /* 0CB1E4 bpl */
            d7w = (uint16_t)(d7w + 0x18u);         /* 0CB1E6 addi.w #$18,d7 */
        d7 = (d7 & 0xFFFF0000u) | d7w;
        /* 0CB1EA tst.l (a4) at the top of the loop */
    }

    r->d[0] = (d0 & 0xFFFF0000u) | d0w;
    r->d[1] = (d1 & 0xFFFF0000u) | d1w;
    r->d[2] = d2;
    r->d[7] = d7;

done:
    r->a[0] = a0;
    r->a[3] = a3;
    r->a[4] = a4;
    r->a[7] = sp + 4u;                             /* 0CB1EE rts */
    return 0;
}
