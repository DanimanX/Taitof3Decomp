/* ROM 0x08A8E8: render credits/overlay text strings from A4 script into playfield tilemap RAM at 0x61C002. */
#include "kk_auto.h"

int Kk_08A8E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t a0;
    uint32_t a4 = r->a[4];
    uint8_t b;

    for (;;) {
        d0 = (uint32_t)rd8(m, a4);                                 /* 0x08A8E8..0x08A8EA moveq #0,d0 ; move.b (a4)+,d0 */
        a4 += 1u;
        d0 = set_word(d0, (uint16_t)(((uint16_t)d0 + 2u) << 7));   /* 0x08A8EC..0x08A8EE addq.w #2,d0 ; lsl.w #7,d0 */
        a0 = 0x0061C002u + (uint32_t)(int32_t)(int16_t)(uint16_t)d0; /* 0x08A8F0..0x08A8F6 lea.l $61c002.l,a0 ; adda.w d0,a0 */

        b = rd8(m, a4);                                            /* 0x08A8F8 tst.b (a4)+ */
        a4 += 1u;
        if (b != 0u) {                                             /* 0x08A8FA beq.b $8a902 */
            d1 = set_word(d1, 0xA300u);                            /* 0x08A8FC move.w #$a300,d1 */
            goto L_08A906;                                         /* 0x08A900 bra.b $8a906 */
        }

L_08A902:
        d1 = set_word(d1, 0xA500u);                                /* 0x08A902 move.w #$a500,d1 */

L_08A906:
        push_long(m, r, a0);                                       /* 0x08A906 movem.l a0,-(a7) */
        d0 = (uint32_t)rd8(m, a4);                                 /* 0x08A90A..0x08A90C moveq #0,d0 ; move.b (a4)+,d0 */
        a4 += 1u;
        a0 += (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 2u;       /* 0x08A90E lea.l (a0,d0.w*2),a0 */

        for (;;) {
            b = rd8(m, a4);                                        /* 0x08A912 move.b (a4)+,d1 */
            a4 += 1u;
            d1 = (d1 & 0xFFFFFF00u) | b;
            if (b == 0u) {                                         /* 0x08A914 beq.b $8a91a */
                break;
            }
            a0 -= 2u;                                              /* 0x08A916 move.w d1,-(a0) */
            wr16(m, a0, (uint16_t)d1);                             /* 0x08A918 bra.b $8a912 */
        }

        a0 = rd32(m, r->a[7]);                                     /* 0x08A91A movem.l (a7)+,a0 */
        r->a[7] += 4u;
        a0 -= 0x0100u;                                             /* 0x08A91E lea.l -$100(a0),a0 */

        b = rd8(m, a4);                                            /* 0x08A922 move.b (a4),d0 */
        d0 = (d0 & 0xFFFFFF00u) | b;
        if (b == 0u) {                                             /* 0x08A924 beq.b $8a930 */
            break;
        }
        if (b != 0xFFu) {                                          /* 0x08A926..0x08A92A cmpi.b #$ff,d0 ; bne.b $8a902 */
            goto L_08A902;
        }
        a4 += 1u;                                                  /* 0x08A92C addq.l #1,a4 ; 0x08A92E bra.b $8a8e8 */
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[4] = a4;
    r->a[7] += 4u;                                                 /* 0x08A930 rts */
    return 0;
}
