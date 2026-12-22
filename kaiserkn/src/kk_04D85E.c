/* ROM 0x04D85E: stream visible background tilemap strips for columns D0.w..D1.w using Kk_004098. */
#include "kk_auto.h"

int Kk_04D85E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a6 = rd32(m, a5 + 0x4694u);                           /* 0x04D874 movea.l $4694(a5),a6 */
    uint32_t a4 = rd32(m, a5 + 0x5E8Au);                           /* 0x04D878 movea.l $5e8a(a5),a4 */
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d4w = (uint16_t)r->d[4];
    int16_t d2s = (int16_t)((int16_t)rd16(m, a5 + 0x4648u) >> 5);  /* 0x04D862..0x04D868 move.w $4648(a5),d2 ; moveq #$a,d3 ; asr.w #$5,d2 */
    int16_t d3s = (int16_t)(0x000A + d2s);                         /* 0x04D86A add.w d2,d3 */
    uint16_t d5w = d1w;                                            /* 0x04D86C move.w d1,d5 */
    uint16_t d6w = (uint16_t)(d1w - d0w);                          /* 0x04D86E..0x04D870 move.w d1,d6 ; sub.w d0,d6 */
    uint16_t d7w = d1w;                                            /* 0x04D872 move.w d1,d7 */

    r->a[7] = sp - 12u;                                            /* 0x04D85E movem.l a0/a4/a6,-(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[4]);
    wr32(m, r->a[7] + 8u, r->a[6]);

    r->d[2] = set_word(r->d[2], (uint16_t)d2s);
    r->d[3] = (uint16_t)d3s;                                       /* moveq cleared the high word */
    r->a[6] = a6;
    r->a[4] = a4;

    for (;;) {
        if (d7w < d4w) {                                           /* 0x04D87C..0x04D87E cmp.w d4,d7 ; bcc.b $4d8b6 */
            uint32_t state_addr = a5 + 0x5D9Au + (uint32_t)(int32_t)(int16_t)d7w;
            uint8_t state = rd8(m, state_addr);                    /* 0x04D880..0x04D882 moveq #0,d0 ; move.b $5d9a(a5,d7.w),d0 */
            r->d[0] = (uint32_t)state;
            if (state < 2u) {                                      /* 0x04D888..0x04D88C beq.b $4d890 ; subq.b #2,d0 ; bcc.b $4d8b6 */
                uint16_t idx;
                uint32_t a1;
                if (state == 1u) {
                    r->d[0] = (uint32_t)d4w;                       /* 0x04D88A subq.b #2,d0 ; 0x04D88E move.w d4,d0 */
                }
                wr8(m, state_addr, (uint8_t)(state + 1u));         /* 0x04D890 addq.b #$1,$5d9a(a5,d7.w) */
                idx = (uint16_t)((uint16_t)r->d[0] - d7w);         /* 0x04D896 sub.w d7,d0 */
                r->d[0] = set_word(r->d[0], idx);
                a1 = rd32(m, a4 - 4u + (uint32_t)((int32_t)(int16_t)idx * 4)); /* 0x04D898 movea.l -$4(a4,d0.w*4),a1 */
                r->a[1] = a1;
                wr32(m, a5 + 0x4698u + (uint32_t)((int32_t)(int16_t)d7w * 4), a1); /* 0x04D89C move.l a1,$4698(a5,d7.w*4) */
                if ((int16_t)d7w >= d2s && (int16_t)d7w <= d3s) {  /* 0x04D8A2..0x04D8A8 cmp.w d2,d7 ; blt ; cmp.w d3,d7 ; bgt */
                    d5w &= 0x000Fu;                                /* 0x04D8AA andi.w #$f,d5 */
                    r->d[5] = set_word(r->d[5], d5w);
                    r->d[6] = set_word(r->d[6], d6w);
                    r->d[7] = set_word(r->d[7], d7w);
                    r->a[0] = a6 + 8u + (uint32_t)((int32_t)(int16_t)d5w * 8); /* 0x04D8AE lea.l $8(a6,d5.w*8),a0 */
                    push_long(m, r, 0x0004D8B6u);                  /* 0x04D8B2 jsr $4098.w */
                    if (Kk_004098(m, r) < 0) {
                        return -1;
                    }
                }
            } else {
                r->d[0] = (uint32_t)(uint8_t)(state - 2u);
            }
        }
        d5w = (uint16_t)(d5w - 1u);                                /* 0x04D8B6 subq.w #$1,d5 */
        d7w = (uint16_t)(d7w - 1u);                                /* 0x04D8B8 subq.w #$1,d7 */
        d6w = (uint16_t)(d6w - 1u);                                /* 0x04D8BA dbra d6,$4d87c */
        if (d6w == 0xFFFFu) {
            break;
        }
    }

    r->d[5] = set_word(r->d[5], d5w);
    r->d[6] = set_word(r->d[6], d6w);
    r->d[7] = set_word(r->d[7], d7w);
    r->a[0] = rd32(m, r->a[7] + 0u);                               /* 0x04D8BE movem.l (a7)+,a0/a4/a6 */
    r->a[4] = rd32(m, r->a[7] + 4u);
    r->a[6] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                                             /* 0x04D8C2 rts */
    return 0;
}
