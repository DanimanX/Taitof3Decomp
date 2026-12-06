/* ROM 0x0063FE: draw tile blocks from script list at SP+4 (map ptr, attr,
 * Stack fix: movem.l save at entry.
 * tile dest ptr, attr dest ptr; terminated by map ptr == 0). */
#include "bb_auto.h"

int Bb_0063FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t sv_d[8], sv_a[6];
    uint32_t a0, a1, a2, a3, a4, d0;
    uint16_t d3, d4, d6, d7;
    int i;

    for (i = 0; i < 8; i++)
        sv_d[i] = r->d[i];
    for (i = 0; i < 5; i++)
        sv_a[i] = r->a[i];
    sv_a[5] = r->a[6];                          push_movem(m, r, 0x5FFFu);   /* 0x0063FE movem.l d0-d7/a0-a4/a6,-(a7) */
    sv_a[5] = r->a[6];                          /* 0x0063FE movem.l d0-d7/a0-a4/a6,-(a7) */

    a0 = rd32(m, sp + 4u);                      /* 0x006402 movea.l $3c(a7),a0 */
    for (;;) {
        a1 = rd32(m, a0);                       /* 0x00640C movea.l (a0)+,a1 */
        a0 += 4u;
        if (a1 == 0u)                           /* 0x00640E-0x006414 cmpa.l #0,a1 ; beq */
            break;
        d7 = rd16(m, a0); a0 += 2u;             /* 0x006416 move.w (a0)+,d7 */
        wr32(m, a5 - 0x0B02u, rd32(m, a0));     /* 0x006418 move.l (a0)+,-$b02(a5) */
        a0 += 4u;
        wr32(m, a5 - 0x0AFEu, rd32(m, a0));     /* 0x00641C move.l (a0)+,-$afe(a5) */
        a0 += 4u;
        d6 = (uint16_t)(rd8(m, a1++) - 1u);     /* 0x006420-0x006424 width - 1 */
        d3 = (uint16_t)(rd8(m, a1++) - 1u);     /* 0x006426-0x00642A height - 1 */
        for (;;) {
            d4 = d6;                            /* 0x00642C move.w d6,d4 */
            a2 = rd32(m, a5 - 0x0B02u);         /* 0x00642E movea.l -$b02(a5),a2 */
            a3 = rd32(m, a5 - 0x0AFEu);         /* 0x006432 movea.l -$afe(a5),a3 */
            for (;;) {
                d0 = (uint32_t)rd16(m, a1) << 5; /* 0x006436-0x00643E */
                a1 += 2u;
                a4 = 0x00021254u + d0;          /* 0x006440-0x006446 */
                for (i = 0; i < 8; i++) {       /* 0x006448-0x006456 */
                    wr32(m, a2, rd32(m, a4));
                    a4 += 4u;
                    a2 += 4u;
                }
                a2 += 0x3E0u;                   /* 0x006458 adda.w #$3e0,a2 */
                wr16(m, a3, d7);                /* 0x00645C move.w d7,(a3)+ */
                a3 += 2u;
                if (d4-- == 0u)                 /* 0x00645E dbra d4,$6436 */
                    break;
            }
            wr32(m, a5 - 0x0B02u, rd32(m, a5 - 0x0B02u) + 0x20u); /* 0x006462 */
            wr32(m, a5 - 0x0AFEu, rd32(m, a5 - 0x0AFEu) + 0x80u); /* 0x00646A */
            if (d3-- == 0u)                     /* 0x006472 dbra d3,$642c */
                break;
        }
    }

    for (i = 0; i < 8; i++)                     /* 0x00647A movem.l (a7)+,d0-d7/a0-a4/a6 */
        r->d[i] = sv_d[i];
    for (i = 0; i < 5; i++)
        r->a[i] = sv_a[i];
    r->a[6] = sv_a[5];
    r->a[7] = sp + 4u;                          /* 0x00647E rts */
    return 0;
}
