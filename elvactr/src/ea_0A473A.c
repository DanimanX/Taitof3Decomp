/* ROM 0x0A473A: draw the four "6FC..6FF" tile words of the panel at 0x61C0C6
 * and, unless the mode word at A5-0x6104 (0x401EFC) is negative, tag the panel
 * at 0x61C144 with the string at 0x0A4ED8 (3 words). The tag pass 0x0A4A1C
 * first prints the message at 0x0A4E3A (5 words) for the record 0x61C0A8
 * handed over in D2 and arms the 0x3C-frame counters at 0x401F00/0x401F02.
 *
 *   0A473A  movem.l d0-d3,-(a7) ; D2 = 0x61C0A8 ; 0x0A4A1C
 *   0A4748  tst.w -$6104(a5) ; blt done
 *   0A474E  0x61C0C6..0x61C0CC = 0x6FC, 0x6FD, 0x6FE, 0x6FF
 *   0A476E  0x0069F4(0x0A4ED8, 0x61C144, 3)
 *   0A4788  movem.l (a7)+,d0-d3 ; rts */
#include "ea_auto.h"

/* 0x0A4A1C: print the 5-word string at 0x0A4E3A for the record in D2 and arm
 * the counters at A5-0x6100 / A5-0x60FE. */
static void sub_a4a1c(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t e = r->a[7];
    uint32_t frame = e;

    push_word(m, r, 5u);                                 /* 0x0A4A1C move.w #$5,-(a7) */
    push_long(m, r, r->d[2]);                            /* 0x0A4A20 move.l d2,-(a7) */
    push_long(m, r, 0x0A4E3Au);                          /* 0x0A4A22 pea $a4e3a(pc) */
    push_long(m, r, 0x0A4A2Eu);                          /* 0x0A4A28 jsr $69f4.l */
    Ea_0069F4(m, r);
    r->a[7] = frame;                                     /* 0x0A4A2E lea $a(a7),a7 */
    wr16(m, a5 - 0x6100u, 0x003Cu);                      /* 0x0A4A32 move.w #$3c */
    wr16(m, a5 - 0x60FEu, 0u);                           /* 0x0A4A38 move.w #$0 */
    r->a[7] = e + 4u;                                    /* 0x0A4A3E rts */
}

int Ea_0A473A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t e = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t frame;

    /* 0x0A473A movem.l d0-d3,-(a7) */
    r->a[7] = e - 16u;
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);
    wr32(m, r->a[7] + 8u, d2);
    wr32(m, r->a[7] + 12u, d3);

    d2 = 0x0061C0A8u;                                    /* 0x0A473E move.l #$61c0a8,d2 */
    r->d[2] = d2;
    push_long(m, r, 0x0A4748u);                          /* 0x0A4744 bsr.w $a4a1c */
    sub_a4a1c(m, r);

    if ((int16_t)rd16(m, a5 - 0x6104u) < 0)              /* 0x0A4748/0x0A474C blt */
        goto done;

    wr16(m, 0x0061C0C6u, 0x06FCu);                       /* 0x0A474E */
    wr16(m, 0x0061C0C8u, 0x06FDu);                       /* 0x0A4756 */
    wr16(m, 0x0061C0CAu, 0x06FEu);                       /* 0x0A475E */
    wr16(m, 0x0061C0CCu, 0x06FFu);                       /* 0x0A4766 */

    frame = r->a[7];
    push_word(m, r, 3u);                                 /* 0x0A476E move.w #$3,-(a7) */
    push_long(m, r, 0x0061C144u);                        /* 0x0A4772 pea.l $61c144.l */
    push_long(m, r, 0x000A4ED8u);                        /* 0x0A4778 pea.l $a4ed8(pc) */
    push_long(m, r, 0x0A477Eu);                          /* 0x0A477E jsr $69f4.l */
    Ea_0069F4(m, r);
    r->a[7] = frame;                                     /* 0x0A4784 lea $a(a7),a7 */

done:
    r->d[0] = rd32(m, r->a[7] + 0u);                     /* 0x0A4788 movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[7] = e + 4u;                                    /* 0x0A478C rts */
    return 0;
}
