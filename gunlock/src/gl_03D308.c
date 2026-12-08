/* ROM 0x03D308: spawn one rotating turret/burst object per display-list entry count,
   writing position deltas and angle bytes from the sine tables at 0x9EF6. */
#include "gl_auto.h"

/* ROM 0x03A606: allocate effect/shot object slot in 0x41C608/0x41DE08 pool.
   Returns A1 = slot (0 when the pool is full); D7 preserved. */
static int sGl_03A606(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1;
    uint16_t d3w, d7w;
    uint8_t tog;

    push_long(m, r, r->d[7]);                                   /* 0x03A606 move.l d7,-(a7) */
    tog = (uint8_t)(~rd8(m, r->a[5] + 0x620Du));                /* 0x03A608 not.b $620d(a5) */
    wr8(m, r->a[5] + 0x620Du, tog);
    d7w = 0x2Fu;
    if ((tog & 0x80u) == 0u) {                                  /* 0x03A60C bmi.b $3a62c */
        a1 = 0x0041C608u;
        for (;;) {
            if (rd16(m, a1) == 0u) {                            /* 0x03A618 tst.w (a1) */
                break;
            }
            a1 += 0x80u;
            d7w = (uint16_t)(d7w - 1u);
            if (d7w == 0xFFFFu) {
                r->d[7] = rd32(m, r->a[7]);                     /* 0x03A624 move.l (a7)+,d7 */
                r->a[1] = 0u;
                r->a[7] += 8u;
                return 0;
            }
        }
    } else {
        a1 = 0x0041DE08u;
        for (;;) {
            a1 -= 0x80u;                                        /* 0x03A636 lea.l -$80(a1),a1 */
            if (rd16(m, a1) == 0u) {
                break;
            }
            d7w = (uint16_t)(d7w - 1u);
            if (d7w == 0xFFFFu) {
                r->d[7] = rd32(m, r->a[7]);
                r->a[1] = 0u;
                r->a[7] += 8u;
                return 0;
            }
        }
    }

    d3w = (uint16_t)r->d[3];
    wr16(m, a1, d3w);                                           /* 0x03A64A move.w d3,(a1) */
    wr32(m, a1 + 4u, rd32(m, 0x000394B4u + (uint32_t)(int32_t)(int16_t)d3w * 4u));
    wr32(m, a1 + 0x08u, r->d[0]);                               /* 0x03A654 movem.l d0-d2,$8(a1) */
    wr32(m, a1 + 0x0Cu, r->d[1]);
    wr32(m, a1 + 0x10u, r->d[2]);
    wr32(m, a1 + 0x40u, r->d[4]);                               /* 0x03A65A move.l d4,$40(a1) */
    wr32(m, a1 + 0x3Cu, 0u);                                    /* 0x03A65E clr.l $3c(a1) */
    wr16(m, a1 + 0x34u, 0u);                                    /* 0x03A662 clr.w $34(a1) */
    wr16(m, a1 + 0x3Au, 0u);                                    /* 0x03A666 clr.w $3a(a1) */
    wr16(m, a1 + 0x24u, 0x7FFu);                                /* 0x03A66A move.w #$7ff,$24(a1) */
    wr16(m, a1 + 0x26u, 0x7FFu);                                /* 0x03A670 move.w #$7ff,$26(a1) */
    r->d[7] = rd32(m, r->a[7]);                                 /* 0x03A676 move.l (a7)+,d7 */
    r->a[1] = a1;
    r->a[7] += 8u;                                              /* 0x03A678 tst.l a1 ; rts */
    return 0;
}

int Gl_03D308(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1, a2, d4, d5, idx;

    /* 0x03D308 move.w (a0)+,d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | rd16(m, a0);
    a0 += 2u;
    /* 0x03D30A move.l a4,d6 ; 0x03D30C addq.l #$8,d6 */
    r->d[6] = r->a[4] + 8u;
    /* 0x03D30E lea.l $9ef6.l,a2 */
    a2 = 0x00009EF6u;
    r->a[2] = a2;

    for (;;) {
        /* 0x03D314 andi.w #$ff,d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0xFFu);
        idx = (uint32_t)(uint16_t)r->d[0];
        /* 0x03D318 moveq #$30,d3 */
        r->d[3] = 0x30u;
        /* 0x03D31A jsr $3a606.l */
        push_long(m, r, 0x0003D320u);
        sGl_03A606(m, r);
        /* 0x03D320 beq.b $3d36e */
        if (r->a[1] == 0u) {
            break;
        }
        a1 = r->a[1];
        /* 0x03D322 move.l d6,$30(a1) */
        wr32(m, a1 + 0x30u, r->d[6]);
        /* 0x03D326 move.b (a0)+,$40(a1) */
        wr8(m, a1 + 0x40u, rd8(m, a0));
        a0 += 1u;
        /* 0x03D32A move.b $47(a4),$41(a1) */
        wr8(m, a1 + 0x41u, rd8(m, r->a[4] + 0x47u));
        /* 0x03D330 move.b d1,$42(a1) */
        wr8(m, a1 + 0x42u, (uint8_t)r->d[1]);
        /* 0x03D334 move.b d0,d2 ; 0x03D336 add.b (a0)+,d2 */
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)r->d[0];
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[2] + rd8(m, a0));
        a0 += 1u;
        /* 0x03D338 move.b d2,$43(a1) */
        wr8(m, a1 + 0x43u, (uint8_t)r->d[2]);
        /* 0x03D33C move.w (a2,d0.w*2),d2 */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, a2 + idx * 2u);
        /* 0x03D340 move.w $80(a2,d0.w*2),d3 */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a2 + 0x80u + idx * 2u);
        /* 0x03D348 move.w (a0),d4 ; 0x03D34A muls.w d3,d4 */
        d4 = (uint32_t)((int32_t)(int16_t)rd16(m, a0) * (int32_t)(int16_t)r->d[3]);
        /* 0x03D34C move.w $2(a0),d5 ; 0x03D350 muls.w d2,d5 */
        d5 = (uint32_t)((int32_t)(int16_t)rd16(m, a0 + 2u) * (int32_t)(int16_t)r->d[2]);
        /* 0x03D352 sub.l d5,d4 ; 0x03D354 asr.l #$6,d4 */
        d4 = (uint32_t)(((int32_t)d4 - (int32_t)d5) >> 6);
        /* 0x03D356 move.l d4,$8(a1) */
        wr32(m, a1 + 8u, d4);
        r->d[4] = d4;
        /* 0x03D35A move.w (a0)+,d4 ; 0x03D35C muls.w d2,d4 */
        d4 = (uint32_t)((int32_t)(int16_t)rd16(m, a0) * (int32_t)(int16_t)r->d[2]);
        a0 += 2u;
        r->d[4] = d4;
        /* 0x03D35E move.w (a0)+,d5 ; 0x03D360 muls.w d3,d5 */
        d5 = (uint32_t)((int32_t)(int16_t)rd16(m, a0) * (int32_t)(int16_t)r->d[3]);
        a0 += 2u;
        r->d[5] = d5;
        /* 0x03D362 add.l d5,d4 ; 0x03D364 asr.l #$6,d4 ; 0x03D366 move.l d4,$c(a1) */
        d4 = (uint32_t)(((int32_t)d4 + (int32_t)d5) >> 6);
        wr32(m, a1 + 0x0Cu, d4);
        r->d[4] = d4;
        /* 0x03D36A dbra d7,$3d318 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[7] - 1u);
        if ((uint16_t)r->d[7] == 0xFFFFu) {
            break;
        }
    }

    r->a[0] = a0;
    r->a[7] += 4u;                                              /* 0x03D36E rts */
    return 0;
}
