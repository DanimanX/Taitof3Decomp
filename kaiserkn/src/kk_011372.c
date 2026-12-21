/* ROM 0x011372: start fighter action 0x56 and advance its animation to the first frame wait. */
#include "kk_auto.h"

/* The local 0x03C558 in Kk_0066DE uses a 16-bit D0. Recover the high
 * word retained by move.w, or set by swap for each reflected hitbox. */
static void hitbox_high_words(const f3mem_t *m, f3regs_t *r, uint32_t d0)
{
    uint32_t a2 = r->a[2];
    uint32_t boxes = rd32(m, r->a[4] + 8u);             /* 0x03C568 */
    if ((rd8(m, a2) & 4u) || !boxes) return;            /* 0x0068DE..0x0068E4, 0x03C56C */

    if (!(rd8(m, a2 + 0x0Cu) & 1u)) {                  /* 0x03C58E..0x03C594 */
        uint32_t count = (uint32_t)rd16(m, boxes) + 1u; /* 0x03C58A, 0x03C5BC */
        uint32_t out = rd32(m, r->a[5] + 0x40F8u) - 8u * count; /* 0x03C5C0 */
        uint16_t x = rd16(m, a2 + 4u);                  /* 0x03C572 */
        for (uint32_t i = 0; i < count; ++i) {
            uint32_t box = boxes + 2u + i * 8u;
            uint16_t left = (uint16_t)(x - rd16(m, box) - rd16(m, box + 2u)); /* 0x03C5A8..0x03C5AE */
            d0 = (uint32_t)left << 16;                  /* 0x03C5B0 swap d0 */
            wr16(m, out + i * 8u, left);                /* 0x03C5B2..0x03C5B4 */
        }
    }
    r->d[0] = set_word(d0, (uint16_t)r->d[0]);          /* 0x03C5DE..0x03C5F2 */
}

int Kk_011372(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t vx, sp, d0;

    wr16(m, a2 + 0x5Au, 0x56u);                        /* 0x011372 move.w #$56,$5a(a2) */
    r->d[0] = 0xFFFA0000u;                             /* 0x011378 move.l #$fffa0000,d0 */
    /* 0x01137E bra.b $1138c */

    push_long(m, r, 0x011390u);                        /* 0x01138C jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;

    push_long(m, r, r->d[0]);                          /* 0x011390 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x37u);               /* 0x011394 move.w #$37,d0 */
    push_long(m, r, 0x01139Eu);                        /* 0x011398 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                        /* 0x01139E movem.l (a7)+,d0 */
    r->a[7] += 4u;
    push_long(m, r, r->d[0]);                          /* 0x0113A2 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x94u);               /* 0x0113A6 move.w #$94,d0 */
    push_long(m, r, 0x0113B0u);                        /* 0x0113AA jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                        /* 0x0113B0 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    wr8(m, a2 + 3u, rd8(m, a2 + 3u) & 0xFBu);         /* 0x0113B4 bclr #2,3(a2) */
    vx = rd32(m, a2 + 0x34u);                          /* 0x0113BA..0x0113C0 tst.l / beq / bmi */
    if (vx != 0u) {
        uint8_t facing = rd8(m, a2 + 0x0Cu) & 1u;      /* 0x0113C2..0x0113C8, 0x0113D2..0x0113D8 */
        if (facing != (vx >> 31)) {
            wr16(m, a2 + 0x0Cu, rd16(m, a2 + 0x0Cu) ^ 0x0100u); /* 0x0113CA..0x0113D0, 0x0113DA */
        }
    }
    wr32(m, a2 + 0x3Cu, 0u);                           /* 0x0113E0 clr.l $3c(a2) */
    wr16(m, a2 + 0xA8u, 0x30u);                        /* 0x0113E4 move.w #$30,$a8(a2) */
    r->d[7] = 1u;                                      /* 0x0113EA moveq #1,d7 */
    wr32(m, a2 + 0x34u, r->d[0]);                      /* 0x0113EC move.l d0,$34(a2) */
    wr32(m, a2 + 0x38u, 0u);                           /* 0x0113F0 clr.l $38(a2) */
    wr32(m, a2 + 0x40u, 0u);                           /* 0x0113F4 clr.l $40(a2) */
    wr16(m, a2 + 0x10u, 0x0Bu);                        /* 0x0113F8 move.w #$b,$10(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));          /* 0x0113FE move.w $20(a2),$1e(a2) */
    wr16(m, a2 + 0x62u, 0u);                           /* 0x011404 clr.w $62(a2) */
    wr16(m, a2 + 0x54u, 0u);                           /* 0x011408 clr.w $54(a2) */
    if (!(rd8(m, a2 + 0x0Cu) & 1u))                    /* 0x01140C..0x011412 btst / bne */
        wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u)); /* 0x011414 neg.l $34(a2) */

    /* 0x011418..0x01141A, 0x01142C..0x011430 D7 is 1 on the first iteration. */
    if (rd8(m, r->a[4] + 6u) == 2u) {                  /* 0x011448..0x01144E cmpi.b / bne */
        wr32(m, a2 + 0x38u, 0x2000u);                  /* 0x011450 */
        wr32(m, a2 + 0x40u, 0xFFFFA000u);              /* 0x011458 */
        r->d[7] = 2u;                                  /* 0x011460 */
        if (!(rd8(m, a2 + 0x0Cu) & 1u))                /* 0x011462..0x011468 */
            wr32(m, a2 + 0x38u, 0u - rd32(m, a2 + 0x38u)); /* 0x01146A */
    }

    push_long(m, r, 0x011472u);                        /* 0x01146E jsr $66de.w */
    sp = r->a[7];
    d0 = r->d[0];
    /* Kk_0066DE stops at the frame wait with its return address still on top.
     * Nested failures leave another call on the stack. */
    if (Kk_0066DE(m, r) >= 0 || r->a[7] != sp)
        return -1;                                     /* 0x011472 (no capture reaches it yet) */
    hitbox_high_words(m, r, d0);                       /* 0x0068E8 jsr $3c558.l */
    push_word(m, r, 1u);                               /* 0x006902 move.w #1,-(a7) */
    push_long(m, r, 0x00690Au);                        /* 0x006906 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}
