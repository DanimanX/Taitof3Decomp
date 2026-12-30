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

    for (d3 = 0u; (int32_t)d3 < 0x0E; d3 += 1u) {   /* 0x0075C4..0x00762A */
        for (d2 = 0u; (int32_t)d2 < 0x28; d2 += 1u) { /* 0x0075C6..0x007622 */
            uint32_t off = (d3 << 7) + (d2 * 2u);
            a0 = (d2 & 1u) * 2u;
            d1 = d3 & 1u;
            if ((int32_t)(d3 - 2u) < 0 && ((int32_t)(d2 - 2u) < 0 || (int32_t)d2 > 0x25)) {
                wr16(m, a2 + off, rd16(m, 0x00031660u + a0 + d1 * 4u)); /* 0x0075DA..0x0075F0 */
            } else {
                wr16(m, a2 + off, rd16(m, 0x00031658u + a0 + d1 * 4u)); /* 0x0075FC..0x007612 */
            }
        }
    }

    for (d3 = 0x0Eu; (int32_t)d3 < 0x0F; d3 += 1u) { /* 0x00762C..0x007656 */
        for (d2 = 0u; (int32_t)d2 < 0x28; d2 += 1u) {
            uint32_t off = (d3 << 7) + (d2 * 2u);
            d1 = d2 & 1u;
            wr16(m, a2 + off, rd16(m, 0x00031668u + d1 * 2u)); /* 0x007630..0x00763E */
        }
    }

    for (d3 = 0x0Fu; (int32_t)d3 < 0x1D; d3 += 1u) { /* 0x007658..0x0076C6 */
        for (d2 = 0u; (int32_t)d2 < 0x28; d2 += 1u) {
            a1 = (d3 << 7) + (d2 * 2u);
            d1 = (d3 + 1u) & 1u;
            d0 = d2 & 1u;
            a0 = d0 * 2u;
            if ((int32_t)d3 > 0x1A && ((int32_t)(d2 - 2u) < 0 || (int32_t)d2 > 0x25)) {
                wr16(m, a2 + a1, rd16(m, 0x00031660u + a0 + d1 * 4u)); /* 0x00766E..0x007688 */
            } else {
                wr16(m, a2 + a1, rd16(m, 0x00031658u + a0 + d1 * 4u)); /* 0x007694..0x0076AE */
            }
        }
    }

    d0 = 0x0000001Du;                               /* 0x0076C2 moveq #$1d, d0 */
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
