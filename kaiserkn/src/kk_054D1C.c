/* ROM 0x054D1C: copy 9x14 long block backwards (stride -0x80) from 0x611E50 to 0x611750 via 0x054CF4. */
#include "kk_auto.h"

/* ROM 0x054CF4: copy (D0.w+1) longs backwards per row for (D1.w+1) rows (stride -0x80) from A0 to A1. */
static void helper_054CF4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d3w = d0w;                                            /* 0x054CF6 move.w d0,d3 */
    uint32_t a2 = a0;                                              /* 0x054CF8 movea.l a0,a2 */
    uint32_t a3 = a1;                                              /* 0x054CFA movea.l a1,a3 */

    for (;;) {
        for (;;) {
            wr32(m, a3, rd32(m, a2));                              /* 0x054CFC move.l (a2),(a3) */
            a2 -= 4u;                                              /* 0x054CFE subq.w #$4,a2 */
            a3 -= 4u;                                              /* 0x054D00 subq.w #$4,a3 */
            d0w = (uint16_t)(d0w - 1u);                            /* 0x054D02 dbra d0,$54cfc */
            if (d0w == 0xFFFFu) {
                break;
            }
        }
        a0 -= 0x80u;                                               /* 0x054D06 suba.w #$80,a0 */
        a1 -= 0x80u;                                               /* 0x054D0A suba.w #$80,a1 */
        a2 = a0;                                                   /* 0x054D0E movea.l a0,a2 */
        a3 = a1;                                                   /* 0x054D10 movea.l a1,a3 */
        d0w = d3w;                                                 /* 0x054D14 move.w d3,d0 */
        d1w = (uint16_t)(d1w - 1u);                                /* 0x054D16 dbra d1,$54cfc */
        if (d1w == 0xFFFFu) {
            break;
        }
    }

    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = 0u;                                                  /* 0x054CF4/0x054D12 moveq #$0,d2 */
    r->d[3] = set_word(r->d[3], d3w);
    r->a[7] += 4u;                                                 /* 0x054D1A rts */
}

int Kk_054D1C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->a[7] = sp - 16u;                                            /* 0x054D1C movem.l a0-a3,-(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);

    r->a[0] = 0x00611E50u;                                         /* 0x054D20 movea.l #$611e50,a0 */
    r->a[1] = 0x00611750u;                                         /* 0x054D26 movea.l #$611750,a1 */
    r->d[0] = set_word(r->d[0], 0x0008u);                          /* 0x054D2C move.w #$8,d0 */
    r->d[1] = set_word(r->d[1], 0x000Du);                          /* 0x054D30 move.w #$d,d1 */
    push_long(m, r, 0x00054D3Au);                                  /* 0x054D34 jsr $54cf4.l */
    helper_054CF4(m, r);

    r->a[0] = rd32(m, r->a[7] + 0u);                               /* 0x054D3A movem.l (a7)+,a0-a3 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[7] = sp + 4u;                                             /* 0x054D3E rts */
    return 0;
}
