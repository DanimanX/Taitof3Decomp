/* ROM 0x04D51E: spawn 2 bouncing debris particles (A5+0x5798 slots) at A5+0x5E90/5DCA using A0+8 velocity table and RNG 0x001FFA. */
#include "kk_auto.h"

int Kk_04D51E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t d7 = 0x00010000u;                                     /* 0x04D51E move.l #$10000,d7 */
    uint16_t d4w = (uint16_t)r->d[4];
    int32_t quo, rem;
    uint16_t remw, d0w;
    uint32_t d5, d6, a1;
    uint16_t cnt;

    {
        int32_t dividend = (int32_t)(uint32_t)rd16(m, a5 + 0x5E8Eu); /* 0x04D528..0x04D52A moveq #0,d0 ; move.w $5e8e(a5),d0 */
        int16_t divisor = (int16_t)d4w;
        quo = dividend / divisor;                                  /* 0x04D52E divs.w d4,d0 */
        rem = dividend % divisor;
        remw = (uint16_t)rem;
        if ((int16_t)(uint16_t)quo < 0) {                          /* 0x04D530..0x04D532 swap d0 ; bpl.b $4d536 */
            /* 0x04D534 (not run in this copy, not counted here: validated in another file) */
            remw = (uint16_t)(remw + d4w);
        }
    }

    d6 = rd32(m, a5 + 0x5DCAu + (uint32_t)(int32_t)(int16_t)remw * 4u); /* 0x04D536 move.l $5dca(a5,d0.w*4),d6 */
    d5 = (uint32_t)rd16(m, a5 + 0x5E90u) << 16;                    /* 0x04D53C..0x04D542 move.w $5e90(a5),d5 ; swap d5 ; clr.w d5 */
    r->d[5] = d5;
    r->d[6] = d6;
    a1 = rd32(m, a0 + 8u);                                         /* 0x04D544 movea.l $8(a0),a1 */

    push_long(m, r, 0x0004D54Cu);                                  /* 0x04D548 jsr $1ffa.w */
    Kk_001FFA(m, r);
    d0w = (uint16_t)((r->d[0] & 0x0038u) << 1);                    /* 0x04D54C..0x04D550 andi.w #$38,d0 ; add.w d0,d0 */
    a1 += (uint32_t)(int32_t)(int16_t)d0w;                         /* 0x04D552 adda.w d0,a1 */
    r->d[4] = set_word(r->d[4], (uint16_t)d7);                     /* 0x04D554 move.w d7,d4 */
    d7 = (d7 << 16) | (d7 >> 16);                                  /* 0x04D556 swap d7 */
    r->d[7] = d7;

    cnt = (uint16_t)d7;
    for (;;) {                                                     /* 0x04D558 bra.w $4d436 */
        uint32_t d0 = rd32(m, a1 + 0u);                            /* 0x04D436 movem.l (a1)+,d0-d3 */
        uint32_t d1 = rd32(m, a1 + 4u);
        uint32_t d2 = rd32(m, a1 + 8u);
        uint32_t d3 = rd32(m, a1 + 12u);
        a1 += 16u;
        if (rd8(m, a5 + 0x5E94u) != 0u) {                          /* 0x04D43A..0x04D43E tst.b $5e94(a5) ; beq.b $4d448 */
            uint16_t hi2 = (uint16_t)(-(int16_t)(d2 >> 16));
            d0 = (uint32_t)(-(int32_t)d0);                         /* 0x04D440 neg.l d0 */
            d2 = ((uint32_t)hi2 << 16) | (d2 & 0xFFFFu);           /* 0x04D442..0x04D446 swap d2 ; neg.w d2 ; swap d2 */
        }
        d2 += d5;                                                  /* 0x04D448 add.l d5,d2 */
        d3 = ((d3 & 0xFFFFu) << 16) + d6;                          /* 0x04D44A..0x04D44E swap d3 ; clr.w d3 ; add.l d6,d3 */
        d3 = (d3 << 16) | (d3 >> 16);                              /* 0x04D450 swap d3 */
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;
        r->d[3] = d3;
        r->a[1] = a1;
        push_long(m, r, 0x0004D456u);                              /* 0x04D452 jsr $4d1ce(pc) */
        Kk_04D1CE(m, r);
        cnt = (uint16_t)(cnt - 1u);                                /* 0x04D456 dbra d7,$4d436 */
        r->d[7] = set_word(r->d[7], cnt);
        if (cnt == 0xFFFFu) {
            break;
        }
    }

    r->a[7] += 4u;                                                 /* 0x04D45A rts */
    return 0;
}
