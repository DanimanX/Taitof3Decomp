/* ROM 0x02A060: unpack and subtract RGB444-ish palette colors from A0 using D2 intensity into buffer A1, then queue a palette DMA task to 0x440000+D0 via 0x002CC2. */
#include "kk_auto.h"

int Kk_02A060(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t d3, d4;
    uint16_t d7w = (uint16_t)d1;                                   /* 0x02A064 move.w d1,d7 */
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];

    r->a[7] -= 36u;                                                /* 0x02A060 movem.l d0-d5/d7/a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);
    wr32(m, r->a[7] + 8u, d2);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->d[5]);
    wr32(m, r->a[7] + 24u, r->d[7]);
    wr32(m, r->a[7] + 28u, a0);
    wr32(m, r->a[7] + 32u, a1);

    d2 &= 0x000000FFu;                                             /* 0x02A066 andi.l #$ff,d2 */
    d3 = d2;                                                       /* 0x02A06C move.l d2,d3 */
    d4 = d2;                                                       /* 0x02A06E move.l d2,d4 */
    d2 = (d2 << 16) | (d2 >> 16);                                  /* 0x02A070 swap d2 */
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)(d3 << 8);                 /* 0x02A072 lsl.w #$8,d3 */

    r->a[7] -= 12u;                                                /* 0x02A074 movem.l d0-d1/a1,-(a7) */
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);
    wr32(m, r->a[7] + 8u, a1);

    for (;;) {
        uint16_t d5w = rd16(m, a0);                                /* 0x02A078 move.w (a0),d5 */
        uint16_t idx;
        uint32_t acc, c;

        idx = (uint16_t)(((d5w & 0xF000u) >> 11) | ((d5w & 0x0008u) >> 3)); /* 0x02A07A..0x02A088 */
        acc = rd32(m, 0x00029E6Eu + (uint32_t)idx * 4u) - d2;      /* 0x02A08A..0x02A090 */
        if ((int32_t)acc < 0) {                                    /* 0x02A092 bpl.b $2a096 */
            acc = 0u;                                              /* 0x02A094 moveq #$0,d1 */
        }

        d5w = rd16(m, a0);                                         /* 0x02A096 move.w (a0),d5 */
        idx = (uint16_t)(((d5w & 0x0F00u) >> 7) | ((d5w & 0x0004u) >> 2)); /* 0x02A098..0x02A0A6 */
        c = rd32(m, 0x00029EEEu + (uint32_t)idx * 4u) - d3;        /* 0x02A0A8..0x02A0AE */
        if ((int32_t)c >= 0) {                                     /* 0x02A0B0 bmi.b $2a0b4 */
            acc += c;                                              /* 0x02A0B2 add.l d0,d1 */
        }

        d5w = rd16(m, a0);                                         /* 0x02A0B4 move.w (a0)+,d5 */
        a0 += 2u;
        idx = (uint16_t)(((d5w & 0x00F0u) >> 3) | ((d5w & 0x0002u) >> 1)); /* 0x02A0B6..0x02A0C4 */
        c = rd32(m, 0x00029F6Eu + (uint32_t)idx * 4u) - d4;        /* 0x02A0C6..0x02A0CC */
        if ((int32_t)c >= 0) {                                     /* 0x02A0CE bmi.b $2a0d2 */
            acc += c;                                              /* 0x02A0D0 add.l d0,d1 */
        }

        wr32(m, a1, acc);                                          /* 0x02A0D2 move.l d1,(a1)+ */
        a1 += 4u;
        d7w = (uint16_t)(d7w - 1u);                                /* 0x02A0D4 dbra d7,$2a078 */
        if (d7w == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x02A0D8 movem.l (a7)+,d0-d1/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;

    r->a[1] = 0x00440000u + (uint32_t)(int32_t)(int16_t)r->d[0];   /* 0x02A0DC..0x02A0E2 lea.l $440000.l,a1 ; adda.w d0,a1 */
    r->d[0] = (uint16_t)r->d[1];                                   /* 0x02A0E4..0x02A0E6 moveq #$0,d0 ; move.w d1,d0 */
    push_long(m, r, 0x0002A0ECu);                                  /* 0x02A0E8 jsr $2cc2.w */
    if (Kk_002CC2(m, r) < 0) return -1;

    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x02A0EC movem.l (a7)+,d0-d5/d7/a0-a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->d[7] = rd32(m, r->a[7] + 24u);
    r->a[0] = rd32(m, r->a[7] + 28u);
    r->a[1] = rd32(m, r->a[7] + 32u);
    r->a[7] += 36u;
    r->a[7] += 4u;                                                 /* 0x02A0F0 rts */
    return 0;
}
