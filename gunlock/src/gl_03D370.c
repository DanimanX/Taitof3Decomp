/* ROM 0x03D370: spawn a shot/effect object angled at d0 and scaled by d1,
   packing its position/rotation bytes from a4+8 and the sine tables at 0x9EF6. */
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

int Gl_03D370(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0, a1, idx;

    /* 0x03D370 moveq #$30,d3 */
    r->d[3] = 0x30u;
    /* 0x03D372 jsr $3a606.l */
    push_long(m, r, 0x0003D378u);
    sGl_03A606(m, r);
    /* 0x03D378 beq.b $3d3c2 */
    if (r->a[1] == 0u) {
        r->a[7] += 4u;                                          /* 0x03D3C2 rts */
        return 0;
    }
    a1 = r->a[1];

    /* 0x03D37A lea.l $8(a4),a0 ; 0x03D37E move.l a0,$30(a1) */
    a0 = r->a[4] + 8u;
    wr32(m, a1 + 0x30u, a0);
    /* 0x03D382..0x03D3A0: d2 = ((d2 & 0x00FF00FF) << 8 | (d0 & 0xFF)) swapped, byte1 = a4+$47 */
    r->d[2] = (r->d[2] & 0x00FF00FFu) << 8;                      /* 0x03D382 andi.l #$ff00ff,d2 */
                                                                 /* 0x03D388 lsl.l #$8,d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)r->d[0];        /* 0x03D38A move.b d0,d2 */
    r->d[2] = ((r->d[2] << 16) | (r->d[2] >> 16));               /* 0x03D38C swap d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, r->a[4] + 0x47u);/* 0x03D38E move.b $47(a4),d2 */
    r->d[2] = ((r->d[2] << 16) | (r->d[2] >> 16));               /* 0x03D390 swap d2 */
    /* 0x03D394 move.l d2,$40(a1) */
    wr32(m, a1 + 0x40u, r->d[2]);
    /* 0x03D398 addi.b #$80,d0 ; 0x03D39C andi.w #$ff,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] + 0x80u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0xFFu);
    idx = (uint32_t)(uint16_t)r->d[0];
    /* 0x03D3A0 lea.l $9ef6.l,a0 */
    a0 = 0x00009EF6u;
    r->a[0] = a0;
    /* 0x03D3A6 move.w $80(a0,d0.w*2),d2 ; 0x03D3AE muls.w d1,d2 ; 0x03D3B0 asr.l #$6,d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, a0 + 0x80u + idx * 2u);
    r->d[2] = (uint32_t)((int32_t)(int16_t)r->d[2] * (int32_t)(int16_t)r->d[1]);
    r->d[2] = (uint32_t)((int32_t)r->d[2] >> 6);
    /* 0x03D3B2 move.l d2,$8(a1) */
    wr32(m, a1 + 8u, r->d[2]);
    /* 0x03D3B6 move.w (a0,d0.w*2),d2 ; 0x03D3BA muls.w d1,d2 ; 0x03D3BC asr.l #$6,d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, a0 + idx * 2u);
    r->d[2] = (uint32_t)((int32_t)(int16_t)r->d[2] * (int32_t)(int16_t)r->d[1]);
    r->d[2] = (uint32_t)((int32_t)r->d[2] >> 6);
    /* 0x03D3BE move.l d2,$c(a1) */
    wr32(m, a1 + 0x0Cu, r->d[2]);

    r->a[7] += 4u;                                              /* 0x03D3C2 rts */
    return 0;
}
