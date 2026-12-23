/* ROM 0x011348: start fighter action 0x53 and advance its animation to the first frame wait. */
#include "kk_auto.h"

int Kk_011348(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t vx, sp;

    wr16(m, a2 + 0x5Au, 0x53u);                        /* 0x011348 move.w #$53,$5a(a2) */
    r->d[0] = 0xFFFC0000u;                             /* 0x01134E move.l #$fffc0000,d0 */
    /* 0x011354 bra.b $1138c */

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
    /* Kk_0066DE stops at the frame wait with its return address still on top.
     * Nested failures leave another call on the stack. */
    if (Kk_0066DE(m, r) >= 0 || r->a[7] != sp)
        return -1;                                     /* 0x011472 (not counted: impossible, the first frame of a script always waits) */
    push_word(m, r, 1u);                               /* 0x006902 move.w #1,-(a7) */
    push_long(m, r, 0x00690Au);                        /* 0x006906 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}
