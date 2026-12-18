/* ROM 0x0419AC: build perspective floor scroll/zoom/palette tables in 0x41A004..0x41A54B from A5+0x4568 height and A6-0x2C Z offset. */
#include "kk_auto.h"

static uint32_t divs_w(uint32_t prev, int32_t num, int16_t den)
{
    int32_t q, rem;
    if (den == 0) {
        return prev;
    }
    q = num / (int32_t)den;
    if (q < -32768 || q > 32767) {
        return prev;
    }
    rem = num % (int32_t)den;
    return (((uint32_t)(uint16_t)rem) << 16) | (uint16_t)q;
}

int Kk_0419AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t d3 = r->d[3];
    uint32_t d4, d5, d6, d7;
    uint32_t a0, a1, a2, a3, a4;
    uint16_t d0w, d2w, d3w, d5w, d7w;
    int step_sign;
    int phase;

    d0w = (uint16_t)(rd16(m, a5 + 0x4568u) + 0x0100u);            /* 0x0419AC..0x0419B0 move.w $4568(a5),d0 ; addi.w #$100,d0 */
    d0 = set_word(d0, d0w);
    wr16(m, a6 - 0x28u, d0w);                                      /* 0x0419B4 move.w d0,-$28(a6) */
    d3 = divs_w(d3, 0x00080000, (int16_t)d0w);                     /* 0x0419B8..0x0419BE move.l #$80000,d3 ; divs.w -$28(a6),d3 */
    d2w = (uint16_t)((uint16_t)d3 * 2u);                           /* 0x0419C2..0x0419C4 move.w d3,d2 ; add.w d2,d2 */
    d2 = set_word(d2, d2w);

    a1 = a6 - 0xB0u;                                               /* 0x0419C6 lea.l -$b0(a6),a1 */
    d7 = 0x6Fu;                                                    /* 0x0419CA moveq #$6f,d7 */
    d6 = 0u;                                                       /* 0x0419CC moveq #$0,d6 */
    d5 = 0x00024924u;                                              /* 0x0419CE move.l #$24924,d5 */

    d7w = (uint16_t)d7;
    for (;;) {
        int32_t prod;
        r->d[0] = ((d6 & 0xFFFFu) << 16) | (d6 >> 16);             /* 0x0419D4..0x0419D6 move.l d6,d0 ; swap d0 */
        push_long(m, r, 0x000419DEu);                              /* 0x0419D8 jsr $2a182.l */
        if (Kk_02A182(m, r) < 0) {
            return -1;
        }
        prod = (int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)d2w;  /* 0x0419DE muls.w d2,d0 */
        d0 = (((uint32_t)prod & 0xFFFFu) << 16) | ((uint32_t)prod >> 16); /* 0x0419E0 swap d0 */
        d0w = (uint16_t)((uint16_t)d0 + (uint16_t)d3);             /* 0x0419E2 add.w d3,d0 */
        d0 = set_word(d0, d0w);
        d1 = divs_w(d1, 0x00010000, (int16_t)d0w);                 /* 0x0419E4..0x0419EA move.l #$10000,d1 ; divs.w d0,d1 */
        d1 = set_word(d1, (uint16_t)((uint16_t)(-(int16_t)(uint16_t)d1) + 0x0100u)); /* 0x0419EC..0x0419EE neg.w d1 ; addi.w #$100,d1 */
        wr8(m, a1, (uint8_t)d1);                                   /* 0x0419F2 move.b d1,(a1)+ */
        a1 += 1u;
        d6 += d5;                                                  /* 0x0419F4 add.l d5,d6 */
        d7w = (uint16_t)(d7w - 1u);                                /* 0x0419F6 dbra d7,$419d4 */
        if (d7w == 0xFFFFu) {
            break;
        }
    }
    d7 = set_word(d7, d7w);

    d2w = rd16(m, a6 - 0x28u);                                     /* 0x0419FA move.w -$28(a6),d2 */
    d2 = set_word(d2, d2w);
    d0 = (uint32_t)((int32_t)rd32(m, a6 - 0x2Cu) >> 8);          /* 0x041A04..041A08 move.l -$2c(a6),d0 ; asr.l #$8,d0 */
    d6 = 0xFFFC8000u - d0;                                         /* 0x0419FE..0x041A0A move.l #$fffc8000,d6 ; sub.l d0,d6 */
    d5 = 0u;                                                       /* 0x041A0C moveq #$0,d5 */
    d5w = 0u;
    a4 = 0x000439F8u;                                              /* 0x041A0E lea.l $439f8.l,a4 */
    d3 = 0u;                                                       /* 0x041A14 moveq #$0,d3 */
    d3w = 0u;
    a0 = 0x0041A004u;                                              /* 0x041A16 lea.l $41a004.l,a0 */
    a1 = a0 + 0x01C0u;                                             /* 0x041A1C lea.l $1c0(a0),a1 */
    d4 = 0u;                                                       /* 0x041A20 moveq #$0,d4 */

    /* 0x041AE8 when -$7efa(a5) == 0 (no capture reaches it yet, not counted) */
    step_sign = (rd8(m, a5 - 0x7EFAu) != 0u) ? 1 : -1;             /* 0x041A22..0x041A26 tst.b -$7efa(a5) ; beq.w $41ae8 */

    for (phase = 0; phase < 3; phase++) {
        int32_t dir = (phase == 1) ? -1 : 1;
        a2 = (phase == 1) ? (a6 - 0x41u) : (a6 - 0xB0u);
        if (phase < 2) {
            a3 = (phase == 1) ? (a6 - 0xB0u) : (a6 - 0x41u);
        }
        for (;;) {
            int16_t d1w;
            d1 = divs_w(d1, (int32_t)d6, (int16_t)d2w);            /* 0x041A32/74/B2/F0/.. divs.w d2,d1 */
            d1w = (int16_t)((uint16_t)d1 + 0x0070u);               /* addi.w #$70,d1 */
            d1 = set_word(d1, (uint16_t)d1w);
            if (d1w > (int16_t)d3w) {                              /* cmp.w d3,d1 ; ble */
                d0w = (step_sign > 0) ? (uint16_t)(d3w - d5w) : (uint16_t)(d5w - d3w);
                d0 = set_word(d0, d0w);
                for (;;) {
                    uint8_t b = rd8(m, a2);                        /* move.b (a2),d4 */
                    d4 = (d4 & 0xFFFFFF00u) | b;
                    wr8(m, a0 + 0x0388u, b);                       /* move.b d4,$388(a0) */
                    wr16(m, a0 + 0x01C4u, rd16(m, a4 + (uint32_t)b * 2u)); /* move.w (a4,d4.w*2),$1c4(a0) */
                    wr16(m, a0, d0w);                              /* move.w d0,(a0)+ */
                    a0 += 2u;
                    if (a0 >= a1) {                                /* cmpa.l a1,a0 ; bcs */
                        r->d[0] = d0;
                        r->d[1] = d1;
                        r->d[2] = d2;
                        r->d[3] = set_word(d3, d3w);
                        r->d[4] = d4;
                        r->d[5] = set_word(d5, d5w);
                        r->d[6] = d6;
                        r->d[7] = d7;
                        r->a[0] = a0;
                        r->a[1] = a1;
                        r->a[2] = a2;
                        r->a[3] = a3;
                        r->a[4] = a4;
                        r->a[7] += 4u;                             /* rts */
                        return 0;
                    }
                    d0w = (uint16_t)(d0w + step_sign);             /* addq.w #1,d0 / subq.w #1,d0 */
                    d0 = set_word(d0, d0w);
                    d3w = (uint16_t)(d3w + 1u);                    /* addq.w #1,d3 */
                    if ((int16_t)d3w >= d1w) {                     /* cmp.w d1,d3 ; blt */
                        break;
                    }
                }
            }
            d6 += 0x00000800u;                                     /* addi.l #$800,d6 */
            d5w = (uint16_t)(d5w + 1u);                            /* addq.w #1,d5 */
            if (phase == 2) {
                continue;                                          /* phase 2 repeats forever at a2 = a6 - 0xB0 until a0 >= a1 */
            }
            a2 = (uint32_t)((int32_t)a2 + dir);
            if ((dir > 0 && a2 > a3) || (dir < 0 && a2 < a3)) {
                break;
            }
        }
    }

    return -1;
}
