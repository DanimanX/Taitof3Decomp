/* ROM 0x02D784: AI fighter decision routine (yields via 0x02AAB8 -> 0x02AA22 -> 0x02A8A2 -> 0x000A86, or exits to 0x02D4D8). */
#include "kk_auto.h"

/* 0x02AAB8 -> 0x02AA22 -> 0x02A8A2 -> 0x000A86: push args, store action word to A2+0x58, set D1=7, yield 1 frame. */
static void sKk_02AAB8_yield(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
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

int Kk_02D784(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2], a3 = r->a[3];

    switch (r->pc) {
    case 0x02D784u:
        goto L_02D784;
    default:
        return -1;
    }

L_02D784:
    if (rd16(m, a3 + 0x1Au) == 0u) {                               /* 0x02D784..0x02D788 tst.w $1a(a3) ; bne.b $2d7d4 */
        wr8(m, a2 + 0x67u, 0xFBu);                                 /* 0x02D78A move.b #$fb,$67(a2) */
        r->d[0] = 0x00050023u;                                     /* 0x02D790..0x02D792 moveq #$23,d0 ; ori.l #$50000,d0 */
        r->d[1] = 0x00900048u;                                     /* 0x02D798 move.l #$900048,d1 */
        r->d[4] = 0x007C004Eu;                                     /* 0x02D79E move.l #$7c004e,d4 */
        sKk_02AAB8_yield(m, r, 0x0002D7AAu);                       /* 0x02D7A4 jsr $2aab8.l */
        return 0;
    }

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (rd8(m, a2 + 1u) & 3u);    /* 0x02D7D4..0x02D7D8 move.b $1(a2),d0 ; andi.b #$3,d0 */
    if ((r->d[0] & 0xFFu) != 0u) {                                 /* 0x02D7DC bne.w $2d4d8 */
        r->pc = 0x02D4D8u;
        return 0;
    }
    r->d[0] = 0x00060023u;                                         /* 0x02D7E0..0x02D7E2 moveq #$23,d0 ; ori.l #$60000,d0 */
    r->d[1] = 0x00900030u;                                         /* 0x02D7E8 move.l #$900030,d1 */
    r->d[4] = 0x007C004Eu;                                         /* 0x02D7EE move.l #$7c004e,d4 */
    sKk_02AAB8_yield(m, r, 0x0002D7FAu);                           /* 0x02D7F4 jsr $2aab8.l */
    return 0;
}
