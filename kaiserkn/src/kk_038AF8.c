/* ROM 0x038AF8: AI fighter decision routine (yields via 0x02AAB8/0x02A96A/0x02A8A2 -> 0x000A86, or exits to 0x038E6C / 0x037B98). */
#include "kk_auto.h"

/* 0x02AAB8 -> 0x02AA22 -> 0x02A8A2 -> 0x000A86: push args, store action word to A2+0x58, set D1=7, yield 1 frame. */
static void sKk_02AAB8_yield_38(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t d0 = r->d[0];

    push_long(m, r, ret_pc);                                       /* jsr $2aab8.l */
    push_word(m, r, (uint16_t)d0);                                 /* 0x02AAB8 move.w d0,-(a7) */
    push_long(m, r, r->d[1]);                                      /* 0x02AABA move.l d1,-(a7) */
    push_long(m, r, r->d[4]);                                      /* 0x02AABC move.l d4,-(a7) */
    d0 = (d0 >> 16) | (d0 << 16);                                  /* 0x02AABE swap d0 */
    r->d[0] = d0;
    push_long(m, r, 0x0002AAC4u);                                  /* 0x02AAC0 jsr $2aa22(pc) */
    wr16(m, r->a[2] + 0x58u, (uint16_t)d0);                        /* 0x02AA22 move.w d0,$58(a2) */
    r->d[1] = 7u;                                                  /* 0x02AA26..0x02AA28 moveq #$8,d1 ; subq.w #$1,d1 */
    push_long(m, r, 0x0002AA32u);                                  /* 0x02AA2E jsr $2a8a2(pc) */
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1,-(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x000A86u;
}

int Kk_038AF8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2], a3 = r->a[3];
    uint16_t d0w;

    switch (r->pc) {
    case 0x038AF8u:
        goto L_038AF8;
    default:
        return -1;
    }

L_038AF8:
    push_long(m, r, 0x00038AFEu);                                  /* 0x038AF8 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) {
        return -1;
    }
    if ((r->d[0] & 0xFFFFu) == 0u) {                               /* 0x038AFE beq.w $38e6c */
        r->pc = 0x038E6Cu;
        return 0;
    }

    if ((uint16_t)(r->d[2] & 0xFFFFu) > 0x0090u &&                 /* 0x038B02..0x038B06 cmpi.w #$90,d2 ; bls.w $38b6e */
        (rd8(m, rd32(m, a3 + 0x2Cu) + 1u) & 0x80u) == 0u &&        /* 0x038B0A..0x038B12 tst.b ([$2c,a3],$1) ; bmi.w $38b6e */
        (rd8(m, rd32(m, a3 + 0x30u) + 1u) & 0x80u) == 0u) {        /* 0x038B16..0x038B1E tst.b ([$30,a3],$1) ; bmi.w $38b6e */
        push_long(m, r, 0x00038B26u);                              /* 0x038B22 jsr $1ffa.w */
        if (Kk_001FFA(m, r) < 0) {
            return -1;
        }
        d0w = (uint16_t)(r->d[0] & 3u);                            /* 0x038B26 andi.w #$3,d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
        if (d0w != 0u) {                                           /* 0x038B2A beq.b $38b6e */
            wr8(m, a2 + 0x67u, 0xFDu);                             /* 0x038B2C move.b #$fd,$67(a2) */
            push_long(m, r, 0x00038B36u);                          /* 0x038B32 jsr $1ffa.w */
            if (Kk_001FFA(m, r) < 0) {
                return -1;
            }
            r->d[0] = (r->d[0] & 1u) + 0x00050022u;                /* 0x038B36..0x038B40 andi.l #$1,d0 ; addi.w #$22,d0 ; ori.l #$50000,d0 */
            r->d[1] = 0x00900030u;                                 /* 0x038B46 move.l #$900030,d1 */
            r->d[4] = 0x00900050u;                                 /* 0x038B4C move.l #$900050,d4 */
            sKk_02AAB8_yield_38(m, r, 0x00038B58u);                /* 0x038B52 jsr $2aab8.l */
            return 0;
        }
    }

    if ((int16_t)rd16(m, a3 + 0x62u) <= 6) {                       /* 0x038B6E..0x038B74 cmpi.w #$6,$62(a3) ; bgt.b $38b98 */
        push_long(m, r, 0x00038B7Au);                              /* 0x038B76 jsr $1ffa.w */
        if (Kk_001FFA(m, r) < 0) {
            return -1;
        }
        d0w = (uint16_t)(r->d[0] & 3u);                            /* 0x038B7A andi.w #$3,d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
        if (d0w != 0u) {                                           /* 0x038B7E bne.w $37b98 */
            r->pc = 0x037B98u;
            return 0;
        }
        push_long(m, r, 0x00038B86u);                              /* 0x038B82 jsr $37f1c(pc) */
        r->a[4] = rd32(m, r->a[7]);                                /* 0x037F1C movem.l (a7)+,a4 */
        r->a[7] += 4u;
        do {
            push_long(m, r, 0x00037F24u);                          /* 0x037F20 jsr $1ffa.w */
            if (Kk_001FFA(m, r) < 0) {
                return -1;
            }
            d0w = (uint16_t)(r->d[0] & 3u);                        /* 0x037F24 andi.w #$3,d0 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
        } while (d0w == 3u);                                       /* 0x037F28..0x037F2C cmpi.w #$3,d0 ; beq.b $37f20 */
        d0w = (uint16_t)(d0w + 0x0033u);                           /* 0x037F2E addi.w #$33,d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
        push_long(m, r, 0x00037F38u);                              /* 0x037F32 jsr $2a96a.l */
        r->pc = 0x02A96Au;
        return Kk_02A96A(m, r);
    }

    wr16(m, a2 + 0x58u, 0u);                                       /* 0x038B98 clr.w $58(a2) */
    push_long(m, r, 0x00038BA2u);                                  /* 0x038B9C jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x00038BA8u);                                  /* 0x038BA2 jsr $2a8a2.l */
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1,-(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}
