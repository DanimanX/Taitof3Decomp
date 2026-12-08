/* ROM 0x03F91C: object tick that reads the state byte at $41(A4); states 1/2
 * chain into 0x03F9B2 (spinning pickup), state 3 into 0x03FA30, otherwise it
 * steps the object along a ballistic path, spawning 0x1A sprite slots per
 * $42(A4) frame and advancing 0x60(A4) each frame. */
#include "gl_auto.h"

/* ROM 0x03A3B8: allocate a 0x180-byte slot from 0x414208/0x418A08 (alternating
 * per call via $6209(A5)) and initialise it from D0-D4; returns the slot in A1
 * (0 if the pool is full). */
static int sGl_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1;
    uint16_t d3w, d7w;
    uint8_t tog;

    push_long(m, r, r->d[7]);                  /* 0x03A3B8 move.l d7,-(a7) */
    tog = (uint8_t)~rd8(m, r->a[5] + 0x6209u); /* 0x03A3BA not.b $6209(a5) */
    wr8(m, r->a[5] + 0x6209u, tog);
    /* 0x03A3BE bmi.b $3a3de */
    d7w = 0x002Fu;
    if ((tog & 0x80u) == 0u) {
        /* 0x03A3C0 lea.l $414208.l,a1 ; move.w #$2f,d7 */
        a1 = 0x00414208u;
        for (;;) {
            /* 0x03A3CA tst.w (a1) ; beq.b $3a3fc */
            if (rd16(m, a1) == 0u) {
                break;
            }
            /* 0x03A3CE lea.l $180(a1),a1 ; dbra d7,$3a3ca */
            a1 += 0x180u;
            d7w = (uint16_t)(d7w - 1u);
            if (d7w == 0xFFFFu) {
                /* 0x03A3D6 move.l (a7)+,d7 ; suba.l a1,a1 ; tst.l a1 ; rts */
                r->d[7] = rd32(m, r->a[7]);
                r->a[1] = 0u;
                r->a[7] += 8u;
                return 0;
            }
        }
    } else {
        /* 0x03A3DE lea.l $418a08.l,a1 ; move.w #$2f,d7 */
        a1 = 0x00418A08u;
        for (;;) {
            /* 0x03A3E8 lea.l -$180(a1),a1 ; tst.w (a1) ; beq.b $3a3fc */
            a1 -= 0x180u;
            if (rd16(m, a1) == 0u) {
                break;
            }
            /* 0x03A3F0 dbra d7,$3a3e8 */
            d7w = (uint16_t)(d7w - 1u);
            if (d7w == 0xFFFFu) {
                /* 0x03A3F4 move.l (a7)+,d7 ; suba.l a1,a1 ; tst.l a1 ; rts */
                r->d[7] = rd32(m, r->a[7]);
                r->a[1] = 0u;
                r->a[7] += 8u;
                return 0;
            }
        }
    }

    /* 0x03A3FC move.w d3,(a1) ; move.l $3904c(pc,d3.w*4),$4(a1) */
    d3w = (uint16_t)r->d[3];
    wr16(m, a1, d3w);
    wr32(m, a1 + 4u, rd32(m, 0x0003904Cu + (uint32_t)(int32_t)(int16_t)d3w * 4u));
    /* 0x03A406 movem.l d0-d2,$8(a1) */
    wr32(m, a1 + 0x08u, r->d[0]);
    wr32(m, a1 + 0x0Cu, r->d[1]);
    wr32(m, a1 + 0x10u, r->d[2]);
    /* 0x03A40C move.l d4,$40(a1) ; clr.l $3c(a1) ; clr.w $34(a1) ; clr.w $3a(a1) */
    wr32(m, a1 + 0x40u, r->d[4]);
    wr32(m, a1 + 0x3Cu, 0u);
    wr16(m, a1 + 0x34u, 0u);
    wr16(m, a1 + 0x3Au, 0u);
    /* 0x03A41C move.w #$7ff,$24(a1) ; move.w #$7ff,$26(a1) */
    wr16(m, a1 + 0x24u, 0x07FFu);
    wr16(m, a1 + 0x26u, 0x07FFu);
    /* 0x03A428 move.l (a7)+,d7 ; tst.l a1 ; rts */
    r->d[7] = rd32(m, r->a[7]);
    r->a[1] = a1;
    r->a[7] += 8u;
    return 0;
}

/* ROM 0x03FA8C: shared tail - burn one of the $43(A4) sub-timer ticks, or jump
 * to the handler stored at $4(A4) when it runs out. */
static int sTail_03FA8C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    /* 0x03FA8C moveq #$0,d0 ; move.b $43(a4),d0 ; 0x03FA92 subq.w #$1,d0 */
    w = (uint16_t)((uint16_t)rd8(m, a4 + 0x43u) - 1u);
    r->d[0] = (uint32_t)w;
    /* 0x03FA94 bpl.b $3fa9c */
    if ((int16_t)w < 0) {
        /* 0x03FA96 movea.l $4(a4),a0 ; 0x03FA9A jmp (a0) */
        r->a[0] = rd32(m, a4 + 4u);
        /* ROM 0x03FA9A (no capture reaches it yet, not counted) */
        return -1;
    }
    /* 0x03FA9C move.w d0,$34(a4) ; rts */
    wr16(m, a4 + 0x34u, w);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x03F9B2: spinning-pickup tick - 0x8A00 fixed-point step toward
 * -$2968(A5), palette byte picked from -$7F0A(A5), one spawn per frame. */
static int sBody_03F9B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint8_t st64, b;

    /* 0x03F9B2 move.l -$7f0a(a5),d5 ; andi.b #$1f,d5 ; subi.b #$10,d5 */
    r->d[5] = rd32(m, a5 - 0x7F0Au);
    r->d[5] = (r->d[5] & 0xFFFFFF00u) |
              (uint32_t)(uint8_t)(((uint8_t)r->d[5] & 0x1Fu) - 0x10u);
    /* 0x03F9BE move.l #$ffff4800,d0 ; cmpi.b #$1,$64(a4) ; beq ; neg.l d0 */
    r->d[0] = 0xFFFF4800u;
    st64 = rd8(m, a4 + 0x64u);
    if (st64 != 1u) {
        r->d[0] = (uint32_t)(-(int32_t)r->d[0]);
    }
    /* 0x03F9CE add.l -$2968(a5),d0 */
    r->d[0] += rd32(m, a5 - 0x2968u);
    /* 0x03F9D2 move.l #$8a00,d1 ; moveq #$0,d2 ; move.w #$1a,d3 */
    r->d[1] = 0x00008A00u;
    r->d[2] = 0u;
    r->d[3] = set_word(r->d[3], 0x001Au);
    /* 0x03F9DE move.l #$f00000,d4 ; cmpi.b #$1,$64(a4) ; beq ; move.l #$900000,d4 */
    r->d[4] = (st64 == 1u) ? 0x00F00000u : 0x00900000u;
    /* 0x03F9F2 swap d4 ; 0x03F9F4 add.b d5,d4 ; 0x03F9F6 swap d4
     * (byte add: no carry out of bit 7) */
    {
        uint32_t t = (r->d[4] << 16) | (r->d[4] >> 16);
        t = (t & 0xFFFFFF00u) | (uint32_t)(uint8_t)(t + (r->d[5] & 0xFFu));
        r->d[4] = (t << 16) | (t >> 16);
    }
    /* 0x03F9F8 btst.b #$7,$41(a4) ; beq.b $3fa04 ; 0x03FA00 addi.w #$100,d4 */
    if (rd8(m, a4 + 0x41u) & 0x80u) {
        r->d[4] = (r->d[4] & 0xFFFF0000u) |
                  (uint32_t)(uint16_t)((uint16_t)r->d[4] + 0x0100u);
    }
    /* 0x03FA04 cmpi.b #$1,$42(a4) ; bne.b $3fa18 */
    if (rd8(m, a4 + 0x42u) == 1u) {
        /* 0x03FA0C move.l $40(a4),d5 ; andi.l #$3000000,d5 ; add.l d5,d4 */
        r->d[5] = rd32(m, a4 + 0x40u) & 0x03000000u;
        r->d[4] += r->d[5];
    }
    /* 0x03FA18 jsr $3a3b8.l */
    push_long(m, r, 0x0003FA1Eu);
    sGl_03A3B8(m, r);
    /* 0x03FA1E subq.b #$1,$42(a4) ; bne.b $3fa8c */
    b = (uint8_t)(rd8(m, a4 + 0x42u) - 1u);
    wr8(m, a4 + 0x42u, b);
    if (b != 0u) {
        return sTail_03FA8C(m, r);             /* falls into the 0x03FA30 tail */
    }
    /* 0x03FA24 clr.w (a4) ; rts */
    wr16(m, a4, 0u);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x03FA30: bob/seek tick - 0x10000 step toward -$2968(A5) with a
 * 7/8 droop from the -$7F0A(A5) phase counter, one spawn per frame. */
static int sBody_03FA30(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint8_t b;

    /* 0x03FA30 move.l -$7f0a(a5),d0 ; andi.l #$ffff,d0 */
    r->d[0] = rd32(m, a5 - 0x7F0Au) & 0x0000FFFFu;
    /* 0x03FA3A move.l d0,d1 ; lsr.l #$3,d1 ; sub.l d1,d0 */
    r->d[1] = r->d[0];
    r->d[1] >>= 3;
    r->d[0] -= r->d[1];
    /* 0x03FA40 subi.l #$7000,d0 ; add.l -$2968(a5),d0 */
    r->d[0] -= 0x00007000u;
    r->d[0] += rd32(m, a5 - 0x2968u);
    /* 0x03FA4A move.l #$10000,d1 ; moveq #$0,d2 ; move.w #$1a,d3 */
    r->d[1] = 0x00010000u;
    r->d[2] = 0u;
    r->d[3] = set_word(r->d[3], 0x001Au);
    /* 0x03FA56 move.l #$c00000,d4 ; btst.b #$7,$41(a4) ; beq ; addi.w #$100,d4 */
    r->d[4] = 0x00C00000u;
    if (rd8(m, a4 + 0x41u) & 0x80u) {
        r->d[4] = (r->d[4] & 0xFFFF0000u) |
                  (uint32_t)(uint16_t)((uint16_t)r->d[4] + 0x0100u);
    }
    /* 0x03FA68 cmpi.b #$1,$42(a4) ; bne.b $3fa7c */
    if (rd8(m, a4 + 0x42u) == 1u) {
        /* 0x03FA70 move.l $40(a4),d5 ; andi.l #$3000000,d5 ; add.l d5,d4 */
        r->d[5] = rd32(m, a4 + 0x40u) & 0x03000000u;
        r->d[4] += r->d[5];
    }
    /* 0x03FA7C jsr $3a3b8.l */
    push_long(m, r, 0x0003FA82u);
    sGl_03A3B8(m, r);
    /* 0x03FA82 subq.b #$1,$42(a4) ; bne.b $3fa8c */
    b = (uint8_t)(rd8(m, a4 + 0x42u) - 1u);
    wr8(m, a4 + 0x42u, b);
    if (b != 0u) {
        return sTail_03FA8C(m, r);             /* 0x03FA8C is inside this routine */
    }
    /* 0x03FA88 clr.w (a4) ; rts */
    wr16(m, a4, 0u);
    r->a[7] += 4u;
    return 0;
}

int Gl_03F91C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint8_t st, b;

    /* 0x03F91C move.b $41(a4),d0 ; andi.b #$7f,d0 ; move.b d0,$64(a4) */
    st = rd8(m, a4 + 0x41u) & 0x7Fu;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint32_t)st;
    wr8(m, a4 + 0x64u, st);
    /* 0x03F928 cmpi.b #$1,d0 ; beq.b $3f9aa ; cmpi.b #$2 ; beq.w $3f9aa */
    if (st == 1u || st == 2u) {
        /* 0x03F9AA move.l #$3f9b2,$4(a4) ; falls into 0x03F9B2 */
        wr32(m, a4 + 4u, 0x0003F9B2u);
        return sBody_03F9B2(m, r);
    }
    /* 0x03F936 cmpi.b #$3,d0 ; beq.w $3fa28 */
    if (st == 3u) {
        /* 0x03FA28 move.l #$3fa30,$4(a4) ; falls into 0x03FA30 */
        wr32(m, a4 + 4u, 0x0003FA30u);
        return sBody_03FA30(m, r);
    }

    /* 0x03F93E moveq #$1,d1 ; add.b $42(a4),d1 */
    r->d[1] = (uint32_t)(uint8_t)(1u + rd8(m, a4 + 0x42u));
    /* 0x03F944 move.l #$12000,d0 ; divu.w d1,d0 ; andi.l #$ffff,d0 */
    {
        uint32_t dv = r->d[1] & 0xFFFFu;
        if (dv == 0u) {
            r->d[0] = 0x00012000u;             /* divide by zero: not reached */
        } else {
            uint32_t q = 0x00012000u / dv;
            uint32_t rem = 0x00012000u % dv;
            if (q > 0xFFFFu) {
                r->d[0] = 0x00012000u;         /* overflow: Dn unchanged */
            } else {
                r->d[0] = (rem << 16) | q;
            }
        }
        r->d[0] &= 0x0000FFFFu;
    }
    /* 0x03F952 move.l d0,$60(a4) */
    wr32(m, a4 + 0x60u, r->d[0]);
    /* 0x03F956 addi.l #$ffff7000,d0 ; add.l -$2968(a5),d0 */
    r->d[0] += 0xFFFF7000u;
    r->d[0] += rd32(m, a5 - 0x2968u);
    /* 0x03F960 loop head */
    for (;;) {
        /* 0x03F960 move.l #$10000,d1 ; moveq #$0,d2 ; move.w #$1a,d3 ;
         * move.l #$c00000,d4 */
        r->d[1] = 0x00010000u;
        r->d[2] = 0u;
        r->d[3] = set_word(r->d[3], 0x001Au);
        r->d[4] = 0x00C00000u;
        /* 0x03F972 btst.b #$7,$41(a4) ; beq.b $3f97e ; addi.w #$100,d4 */
        if (rd8(m, a4 + 0x41u) & 0x80u) {
            r->d[4] = (r->d[4] & 0xFFFF0000u) |
                      (uint32_t)(uint16_t)((uint16_t)r->d[4] + 0x0100u);
        }
        /* 0x03F97E cmpi.b #$1,$42(a4) ; bne.b $3f992 */
        if (rd8(m, a4 + 0x42u) == 1u) {
            /* 0x03F986 move.l $40(a4),d5 ; andi.l #$3000000,d5 ; add.l d5,d4 */
            r->d[5] = rd32(m, a4 + 0x40u) & 0x03000000u;
            r->d[4] += r->d[5];
        }
        /* 0x03F992 move.l d0,-(a7) ; 0x03F994 jsr $3a3b8.l */
        push_long(m, r, r->d[0]);
        push_long(m, r, 0x0003F99Au);
        sGl_03A3B8(m, r);
        /* 0x03F99A move.l (a7)+,d0 ; add.l $60(a4),d0 */
        r->d[0] = rd32(m, r->a[7]);
        r->a[7] += 4u;
        r->d[0] += rd32(m, a4 + 0x60u);
        /* 0x03F9A0 subq.b #$1,$42(a4) ; bne.b $3f960 */
        b = (uint8_t)(rd8(m, a4 + 0x42u) - 1u);
        wr8(m, a4 + 0x42u, b);
        if (b != 0u) {
            continue;
        }
        /* 0x03F9A6 clr.w (a4) ; rts */
        wr16(m, a4, 0u);
        r->a[7] += 4u;
        return 0;
    }
}
