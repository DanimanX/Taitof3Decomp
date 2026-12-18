/* ROM 0x03D4CE: build the 32-entry hitbox/hurtbox edge tile table at A5+0x4508..0x4547 via 0x002F52 from ROM 0xDE250 into sprite RAM 0x603230. */
#include "kk_auto.h"

/* Emit one sprite tile word (with RLE state) into sprite slot a0. */
static void s002F52_emit_tile(const f3mem_t *m, uint32_t a0, uint32_t *a1p,
                              uint32_t a2, uint32_t *d0p, uint32_t *d5p)
{
    uint32_t d0 = *d0p;
    uint32_t d5 = *d5p;

    if ((uint16_t)d5 != 0u) {
        if ((int16_t)(uint16_t)d5 < 0) {
            d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + 1u);
        }
        d5 = (d5 << 16) | (d5 >> 16);
        d5 = (d5 & 0xFFFF0000u) | (uint16_t)((uint16_t)d5 - 1u);
        if ((uint16_t)d5 == 0u) {
            d5 = 0u;
        }
        d5 = (d5 << 16) | (d5 >> 16);
    } else {
        uint16_t w = rd16(m, *a1p);
        *a1p += 2u;
        d0 = (d0 & 0xFFFF0000u) | w;
        if ((int16_t)w < 0) {
            if (w >= 0xF000u) {
                d5 = 0xFFFFFFFFu;
                d5 = (d5 << 16) | (d5 >> 16);
                d5 = (d5 & 0xFFFF0000u) | (w & 0x0FFFu);
                d5 = (d5 << 16) | (d5 >> 16);
                d0 = (d0 & 0xFFFF0000u) | rd16(m, *a1p);
                *a1p += 2u;
            } else if (w >= 0xE000u) {
                d5 = 1u;
                d5 = (d5 << 16) | (d5 >> 16);
                d5 = (d5 & 0xFFFF0000u) | (w & 0x0FFFu);
                d5 = (d5 << 16) | (d5 >> 16);
                d0 = (d0 & 0xFFFF0000u) | rd16(m, *a1p);
                *a1p += 2u;
            }
        }
    }

    if ((uint16_t)d0 != 0u) {
        uint32_t tile = a2 + (d0 & 0x0000FFFFu);
        wr16(m, a0, (uint16_t)tile);
        wr16(m, a0 + 0x0Au, (uint16_t)((tile >> 16) & 3u));
        d0 &= 0x0000FFFFu;
    } else {
        wr16(m, a0, 0u);
    }

    *d0p = d0;
    *d5p = d5;
}

/* ROM 0x002F52: unpack sprite metasprite stream at A1 into sprite RAM at A0 (unflipped multi-tile path reached by 03D4CE). */
static void sKk_002F52(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2;
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4], d5 = r->d[5];
    uint16_t w;

    r->a[7] = sp - 8u;                                             /* 0x002F52 movem.l a2-a3,-(a7) */
    wr32(m, r->a[7] + 0u, r->a[2]);
    wr32(m, r->a[7] + 4u, r->a[3]);

    d2 = (d2 & 0xFFFF0000u) | ((uint16_t)d2 & 0x0FFFu);            /* 0x002F56 */
    d3 = (d3 & 0xFFFF0000u) | ((uint16_t)d3 & 0x0FFFu);            /* 0x002F5A */
    d4 = (d4 & 0xFFFF0000u) | ((uint16_t)d4 & 0x03FFu);            /* 0x002F5E */
    d0 = (d0 & 0xFFFF0000u) | (((uint16_t)d4) >> 8);               /* 0x002F62..0x002F64 */

    wr16(m, a0 + 4u, (uint16_t)d2);                                /* 0x002F78 movem.w d2-d3,$4(a0) */
    wr16(m, a0 + 6u, (uint16_t)d3);
    wr16(m, a0 + 2u, (uint16_t)d5);                                /* 0x002F7E move.w d5,$2(a0) */
    d5 = 0u;
    d2 = rd8(m, a1);                                               /* 0x002F88 move.b (a1)+,d2 */
    a1 += 1u;
    d3 = rd8(m, a1);                                               /* 0x002F8E move.b (a1)+,d3 */
    a1 += 1u;
    a2 = rd32(m, a1);                                              /* 0x002F94 movea.l (a1)+,a2 */
    a1 += 4u;
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)d3;                        /* 0x002F96 move.w d3,d1 */
    d3 = (d3 << 16) | (uint16_t)d1;                                /* 0x002F98..0x002F9A */
    d4 |= 0x0800u;                                                 /* 0x002F9C ori.w #$800,d4 */
    wr16(m, a0 + 8u, (uint16_t)d4);                                /* 0x002FA0 */
    d4 = (d4 & 0xFFFF0000u) | 0x7C00u;                             /* 0x002FA4 */
    s002F52_emit_tile(m, a0, &a1, a2, &d0, &d5);
    a0 += 0x10u;
    goto loop_join;

    for (;;) {
        s002F52_emit_tile(m, a0, &a1, a2, &d0, &d5);
        wr16(m, a0 + 8u, 0xCC00u);                                 /* 0x00305C move.w #$cc00,$8(a0) */
        d1 = (d3 << 16) | (d3 >> 16);                              /* 0x003062..0x003066 */
        d3 = (d3 & 0xFFFF0000u) | (uint16_t)d1;
        a0 += 0x10u;
loop_join:
        for (;;) {
            w = (uint16_t)((uint16_t)d3 - 1u);
            d3 = (d3 & 0xFFFF0000u) | w;
            if (w == 0xFFFFu) {
                break;
            }
            s002F52_emit_tile(m, a0, &a1, a2, &d0, &d5);
            wr16(m, a0 + 8u, (uint16_t)d4);
            a0 += 0x10u;
        }
        w = (uint16_t)((uint16_t)d2 - 1u);
        d2 = (d2 & 0xFFFF0000u) | w;
        if (w == 0xFFFFu) {
            break;
        }
    }
    wr16(m, a0 - 8u, 0x7400u);                                     /* 0x0030DA move.w #$7400,-$8(a0) */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = rd32(m, r->a[7] + 0u);
    r->a[3] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;                                             /* 0x0030E2 rts */
}

int Kk_03D4CE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t a0, a2;
    uint16_t cnt;

    r->a[7] = sp - 28u;                                            /* 0x03D4CE movem.l d2-d7/a2,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[2]);
    wr32(m, r->a[7] + 4u, r->d[3]);
    wr32(m, r->a[7] + 8u, r->d[4]);
    wr32(m, r->a[7] + 12u, r->d[5]);
    wr32(m, r->a[7] + 16u, r->d[6]);
    wr32(m, r->a[7] + 20u, r->d[7]);
    wr32(m, r->a[7] + 24u, r->a[2]);

    r->a[0] = 0x00603230u;                                         /* 0x03D4D2 lea.l $603230.l,a0 */
    r->a[1] = 0x000DE250u;                                         /* 0x03D4D8 lea.l $de250.l,a1 */
    r->a[2] = r->a[0];                                             /* 0x03D4DE movea.l a0,a2 */
    r->d[2] = 0xFFFFFF90u;                                         /* 0x03D4E0 moveq #$90,d2 */
    r->d[3] = 0xFFFFFF90u;                                         /* 0x03D4E2 moveq #$90,d3 */
    r->d[4] = 0u;                                                  /* 0x03D4E4 moveq #0,d4 */
    r->d[5] = 0u;                                                  /* 0x03D4E6 moveq #0,d5 */

    push_long(m, r, 0x0003D4ECu);                                  /* 0x03D4E8 jsr $2f52.w */
    sKk_002F52(m, r);

    a2 = r->a[2];
    a0 = a5 + 0x4548u;                                             /* 0x03D4EE lea.l $4548(a5),a0 */
    cnt = 0x001Fu;                                                 /* 0x03D4EC moveq #$1f,d0 */
    do {
        a0 -= 2u;                                                  /* 0x03D4F2 move.w (a2),-(a0) */
        wr16(m, a0, rd16(m, a2));
        a2 += 0x10u;                                               /* 0x03D4F4 lea.l $10(a2),a2 */
    } while (cnt-- != 0u);                                         /* 0x03D4F8 dbra d0,$3d4f2 */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | cnt;
    r->a[0] = a0;
    r->a[2] = a2;

    r->d[2] = rd32(m, r->a[7] + 0u);                               /* 0x03D4FC movem.l (a7)+,d2-d7/a2 */
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->d[4] = rd32(m, r->a[7] + 8u);
    r->d[5] = rd32(m, r->a[7] + 12u);
    r->d[6] = rd32(m, r->a[7] + 16u);
    r->d[7] = rd32(m, r->a[7] + 20u);
    r->a[2] = rd32(m, r->a[7] + 24u);
    r->a[7] = sp + 4u;                                             /* 0x03D500 rts */
    return 0;
}
