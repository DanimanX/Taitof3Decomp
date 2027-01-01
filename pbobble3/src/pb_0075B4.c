/* ROM 0x0075B4: draw the test/menu border and "PUSH TEST SWITCH TO MENU" banner into text VRAM 0x61C000. */
#include "pb_auto.h"

int Pb_0075B4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a2 = 0x0061C000u;                      /* 0x0075B8 movea.l #$61c000, a2 */
    uint32_t d0 = 0u, d1 = 0u, d2, d3;
    uint32_t a0 = r->a[0], a1 = r->a[1];

    r->a[7] -= 12u;                                 /* 0x0075B4 movem.l d2-d3/a2, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[2]);
    wr32(m, r->a[7] + 4u, r->d[3]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    r->a[2] = a2;

    push_long(m, r, 0x000075C4u);                   /* 0x0075BE jsr $5830.l */
    if (Pb_005830(m, r) < 0) {
        return -1;
    }

    d3 = 0u;                                        /* 0x0075C4 moveq #$0, d3 */
    do {
        d2 = 0u;                                    /* 0x0075C6 moveq #$0, d2 */
        do {
            uint32_t off;
            if ((int32_t)(d3 - 2u) < 0) {           /* 0x0075C8..0x0075CC */
                if ((int32_t)(d2 - 2u) < 0) {       /* 0x0075CE..0x0075D2 */
                    goto top_border;
                }
                if ((int32_t)d2 > 0x25) {           /* 0x0075D4..0x0075D8 */
                    goto top_border;
                }
            }
            off = (d3 << 7) + (d2 * 2u);            /* 0x0075FC..0x007604 */
            a0 = (d2 & 1u) * 2u;                    /* 0x007606..0x00760C */
            d1 = d3 & 1u;                           /* 0x00760E..0x007610 */
            wr16(m, a2 + off, rd16(m, 0x00031658u + a0 + d1 * 4u)); /* 0x007612 */
            goto next_d2_1;

        top_border:
            off = (d3 << 7) + (d2 * 2u);            /* 0x0075DA..0x0075E2 */
            a0 = (d2 & 1u) * 2u;                    /* 0x0075E4..0x0075EA */
            d1 = d3 & 1u;                           /* 0x0075EC..0x0075EE */
            wr16(m, a2 + off, rd16(m, 0x00031660u + a0 + d1 * 4u)); /* 0x0075F0 */
            goto next_d2_1;                         /* 0x0075FA bra.b $761c */

        next_d2_1:
            d2 += 1u;                               /* 0x00761C addq.l #$1, d2 */
        } while ((int32_t)d2 < 0x28);               /* 0x00761E..0x007622 */
        d3 += 1u;                                   /* 0x007624 addq.l #$1, d3 */
    } while ((int32_t)d3 < 0x0E);                   /* 0x007626..0x00762A */

    d3 = 0x0Eu;                                     /* 0x00762C moveq #$e, d3 */
    do {
        d2 = 0u;                                    /* 0x00762E moveq #$0, d2 */
        do {
            uint32_t off = (d3 << 7) + (d2 * 2u);   /* 0x007630..0x007638 */
            d1 = d2 & 1u;                           /* 0x00763A..0x00763C */
            wr16(m, a2 + off, rd16(m, 0x00031668u + d1 * 2u)); /* 0x00763E */
            d2 += 1u;                               /* 0x007648 addq.l #$1, d2 */
        } while ((int32_t)d2 < 0x28);               /* 0x00764A..0x00764E */
        d3 += 1u;                                   /* 0x007650 addq.l #$1, d3 */
    } while ((int32_t)d3 < 0x0F);                   /* 0x007652..0x007656 */

    d3 = 0x0Fu;                                     /* 0x007658 moveq #$f, d3 */
    do {
        d2 = 0u;                                    /* 0x00765A moveq #$0, d2 */
        do {
            if ((int32_t)d3 > 0x1A) {               /* 0x00765C..0x007660 */
                if ((int32_t)(d2 - 2u) < 0) {       /* 0x007662..0x007666 */
                    goto bot_border;
                }
                if ((int32_t)d2 > 0x25) {           /* 0x007668..0x00766C */
                    goto bot_border;
                }
            }
            a1 = (d3 << 7) + (d2 * 2u);             /* 0x007694..0x00769E */
            d1 = (d3 + 1u) & 1u;                    /* 0x0076A0..0x0076A6 */
            d0 = d2 & 1u;                           /* 0x0076A8 */
            a0 = d0 * 2u;                           /* 0x0076AA..0x0076AC */
            wr16(m, a2 + a1, rd16(m, 0x00031658u + a0 + d1 * 4u)); /* 0x0076AE */
            goto next_d2_3;

        bot_border:
            a1 = (d3 << 7) + (d2 * 2u);             /* 0x00766E..0x007678 */
            d1 = (d3 + 1u) & 1u;                    /* 0x00767A..0x007680 */
            d0 = d2 & 1u;                           /* 0x007682 */
            a0 = d0 * 2u;                           /* 0x007684..0x007686 */
            wr16(m, a2 + a1, rd16(m, 0x00031660u + a0 + d1 * 4u)); /* 0x007688 */
            goto next_d2_3;                         /* 0x007692 bra.b $76b8 */

        next_d2_3:
            d2 += 1u;                               /* 0x0076B8 addq.l #$1, d2 */
        } while ((int32_t)d2 < 0x28);               /* 0x0076BA..0x0076BE */
        d3 += 1u;                                   /* 0x0076C0 addq.l #$1, d3 */
    } while ((int32_t)d3 < 0x1D);                   /* 0x0076C2..0x0076C6 */

    d0 = 0x0000001Du;
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;

    push_word(m, r, 0x0005u);                       /* 0x0076C8 move.w #$5, -(a7) */
    push_long(m, r, a2 + 0x0D10u);                  /* 0x0076CC pea.l $d10(a2) */
    push_long(m, r, 0x000316DCu);                   /* 0x0076D0 pea.l $316dc.l */
    push_long(m, r, 0x000076DCu);                   /* 0x0076D6 jsr $5688.l */
    if (Pb_005688(m, r) < 0) {
        return -1;
    }
    r->a[7] += 10u;                                 /* 0x0076DC lea.l $a(a7), a7 */

    r->d[2] = rd32(m, r->a[7]);                     /* 0x0076E0 move.l (a7)+, d2 */
    r->a[7] += 4u;
    r->d[3] = rd32(m, r->a[7]);                     /* 0x0076E2 move.l (a7)+, d3 */
    r->a[7] += 4u;
    r->a[2] = rd32(m, r->a[7]);                     /* 0x0076E4 movea.l (a7)+, a2 */
    r->a[7] = sp + 4u;                              /* 0x0076E6 rts */
    return 0;
}
