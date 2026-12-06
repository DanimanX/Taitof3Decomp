/* ROM 0x001988: unpack a stage block-map record at SP+8 into the 36x26
 * tile-type buffer at SP+4: save the two header bytes to A5-0xAE0/-0xADF,
 * fill row 25 and row 0 from the 9-word border patterns at 0x001A10, then
 * Stack fix: movem.l save at entry.
 * unpack the 24 inner rows (0xD8 words) from record+8 via 0x0019E8. */
#include "bb_auto.h"

/* ROM 0x0019E8: unpack (D2.w + 1) words at (A2)+ into 4 nibbles each at (A1)+. */
static int sBb_0019E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1], a2 = r->a[2];
    uint32_t d2 = r->d[2], d3 = r->d[3];

    for (;;) {
        int k;
        uint16_t w = rd16(m, a2);               /* 0x0019E8 move.w (a2)+,d3 */

        a2 += 2u;
        d3 = (d3 & 0xFFFF0000u) | w;
        for (k = 0; k < 4; k++) {               /* 0x0019EA..0x001A06 */
            uint16_t cur = (uint16_t)d3;
            d3 = (d3 & 0xFFFF0000u) | (uint16_t)((cur << 4) | (cur >> 12));
            wr8(m, a1, (uint8_t)(d3 & 0x0Fu));
            a1 += 1u;
        }
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)(d2 - 1u); /* 0x001A0A dbra d2,0x0019E8 */
        if ((uint16_t)d2 == 0xFFFFu)
            break;
    }
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[7] += 4u;                              /* 0x001A0E rts */
    return 0;
}

int Bb_001988(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_d2 = r->d[2], sv_d3 = r->d[3];
    uint32_t sv_a0 = r->a[0], sv_a1 = r->a[1], sv_a2 = r->a[2];
    uint32_t a0, a1;
    uint16_t d0, d1;
    uint8_t b0, b1;

    r->a[7] = sp;                           /* 0x movem.l d0-d3/a0-a2,-(a7) */
    push_movem(m, r, 0x070Fu);
    a0 = rd32(m, sp + 0x08u);                   /* 0x00198C movea.l $24(a7),a0 */
    a1 = rd32(m, sp + 0x04u);                   /* 0x001990 movea.l $20(a7),a1 */
    b0 = rd8(m, a0++);                          /* 0x001994 move.b (a0)+,-$ae0(a5) */
    wr8(m, a5 - 0x0AE0u, b0);
    b1 = rd8(m, a0++);                          /* 0x001998 move.b (a0)+,-$adf(a5) */
    wr8(m, a5 - 0x0ADFu, b1);

    a1 += 0x0384u;                              /* 0x00199C lea $384(a1),a1 */
    d0 = b1;                                    /* 0x0019A0-0x0019A2 */
    d1 = d0;                                    /* 0x0019A6 */
    d0 = (uint16_t)((d0 << 3) + d1);            /* 0x0019A8-0x0019AA */
    r->a[1] = a1;
    r->a[2] = 0x00001A10u + (uint32_t)(int32_t)(int16_t)d0 * 2u; /* 0x0019AC */
    r->d[2] = 8u;                               /* 0x0019B0 move.w #$8,d2 (high word was 0? keep sv_d2 high word) */
    r->d[2] = (sv_d2 & 0xFFFF0000u) | 8u;
    r->d[0] = (uint32_t)d0;
    r->d[1] = (sv_d1 & 0xFFFF0000u) | d1;
    r->a[0] = a0;
    push_long(m, r, 0x000019B8u);               /* 0x0019B4 bsr.w $19e8 */
    sBb_0019E8(m, r);

    r->a[1] = rd32(m, sp + 0x04u);              /* 0x0019B8 movea.l $20(a7),a1 */
    d0 = rd8(m, a5 - 0x0AE0u);                  /* 0x0019BC-0x0019BE */
    d1 = d0;                                    /* 0x0019C2 */
    d0 = (uint16_t)((d0 << 3) + d1);            /* 0x0019C4-0x0019C6 */
    r->a[2] = 0x00001A10u + (uint32_t)(int32_t)(int16_t)d0 * 2u; /* 0x0019C8 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 8u;     /* 0x0019CC move.w #$8,d2 */
    push_long(m, r, 0x000019D4u);               /* 0x0019D0 bsr.w $19e8 */
    sBb_0019E8(m, r);

    a0 += 6u;                                   /* 0x0019D4 adda.w #$6,a0 */
    r->a[0] = a0;
    r->a[2] = a0;                               /* 0x0019D8 movea.l a0,a2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x00D7u;/* 0x0019DA move.w #$d7,d2 */
    push_long(m, r, 0x000019E2u);               /* 0x0019DE bsr.w $19e8 */
    sBb_0019E8(m, r);

    r->d[0] = sv_d0;                            /* 0x0019E2 movem.l (a7)+,d0-d3/a0-a2 */
    r->d[1] = sv_d1;
    r->d[2] = sv_d2;
    r->d[3] = sv_d3;
    r->a[0] = sv_a0;
    r->a[1] = sv_a1;
    r->a[2] = sv_a2;
    r->a[7] = sp + 4u;                          /* 0x0019E6 rts */
    return 0;
}
