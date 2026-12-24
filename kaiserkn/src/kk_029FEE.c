/* ROM 0x029FEE: fade-subtract RGB555 palette colors from A0 using D2 brightness into buffer A1, then queue a palette DMA task to 0x440000+D0 via 0x002CC2. */
#include "kk_auto.h"

int Kk_029FEE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t d3, d4;
    uint16_t d7w = (uint16_t)d1;                                   /* 0x029FF2 move.w d1,d7 */
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];

    r->a[7] -= 36u;                                                /* 0x029FEE movem.l d0-d5/d7/a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);
    wr32(m, r->a[7] + 8u, d2);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->d[5]);
    wr32(m, r->a[7] + 24u, r->d[7]);
    wr32(m, r->a[7] + 28u, a0);
    wr32(m, r->a[7] + 32u, a1);

    d2 &= 0x000000FFu;                                             /* 0x029FF4 andi.l #$ff,d2 */
    d3 = d2;                                                       /* 0x029FFA move.l d2,d3 */
    d4 = d2;                                                       /* 0x029FFC move.l d2,d4 */
    d2 = (d2 << 16) | (d2 >> 16);                                  /* 0x029FFE swap d2 */
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)(d3 << 8);                 /* 0x02A000 lsl.w #$8,d3 */

    r->a[7] -= 12u;                                                /* 0x02A002 movem.l d0-d1/a1,-(a7) */
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);
    wr32(m, r->a[7] + 8u, a1);

    for (;;) {
        uint16_t d5w = rd16(m, a0);                                /* 0x02A006 move.w (a0)+,d5 */
        uint16_t idx;
        int32_t acc, c;
        a0 += 2u;

        idx = (uint16_t)((uint16_t)(d5w & 0x7C00u) >> 10);         /* 0x02A008..0x02A00E rol.w #6,(d5&0x7c00) */
        acc = (int32_t)(rd32(m, 0x00029E6Eu + (uint32_t)idx * 4u) - d2); /* 0x02A010..0x02A016 */
        if (acc < 0) {                                             /* 0x02A018 bpl.b $2a01c */
            acc = 0;                                               /* 0x02A01A moveq #$0,d1 */
        }

        idx = (uint16_t)((uint16_t)(d5w & 0x03E0u) >> 5);          /* 0x02A01C..0x02A022 */
        c = (int32_t)(rd32(m, 0x00029EEEu + (uint32_t)idx * 4u) - d3); /* 0x02A024..0x02A02A */
        if (c >= 0) {                                              /* 0x02A02C bmi.b $2a030 */
            acc = (int32_t)((uint32_t)acc + (uint32_t)c);          /* 0x02A02E add.l d0,d1 */
        }

        idx = (uint16_t)(d5w & 0x001Fu);                           /* 0x02A030 andi.w #$1f,d5 */
        c = (int32_t)(rd32(m, 0x00029F6Eu + (uint32_t)idx * 4u) - d4); /* 0x02A034..0x02A03A */
        if (c >= 0) {                                              /* 0x02A03C bmi.b $2a040 */
            acc = (int32_t)((uint32_t)acc + (uint32_t)c);          /* 0x02A03E add.l d0,d1 */
        }

        wr32(m, a1, (uint32_t)acc);                                /* 0x02A040 move.l d1,(a1)+ */
        a1 += 4u;
        d7w = (uint16_t)(d7w - 1u);                                /* 0x02A042 dbra d7,$2a006 */
        if (d7w == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x02A046 movem.l (a7)+,d0-d1/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;

    r->a[1] = 0x00440000u + (uint32_t)(int32_t)(int16_t)r->d[0];   /* 0x02A04A..0x02A050 lea.l $440000.l,a1 ; adda.w d0,a1 */
    r->d[0] = (uint16_t)r->d[1];                                   /* 0x02A052..0x02A054 moveq #$0,d0 ; move.w d1,d0 */
    push_long(m, r, 0x0002A05Au);                                  /* 0x02A056 jsr $2cc2.w */
    if (Kk_002CC2(m, r) < 0) return -1;

    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x02A05A movem.l (a7)+,d0-d5/d7/a0-a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->d[7] = rd32(m, r->a[7] + 24u);
    r->a[0] = rd32(m, r->a[7] + 28u);
    r->a[1] = rd32(m, r->a[7] + 32u);
    r->a[7] += 36u;
    r->a[7] += 4u;                                                 /* 0x02A05E rts */
    return 0;
}
