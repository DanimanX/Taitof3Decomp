/* ROM 0x037E76: AI attack check; exit to 0x037D20 if A3+0x1A!=0, else set A2+0x67=0xFB, load D0=0x00050022/D1=0x00900030/D4=0x00740048, and call 0x02AAB8 (which saves args, stores 5 to A2+0x58, sets D1=7, and yields at 0x000A86). */
#include "kk_auto.h"

int Kk_037E76(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t d0;

    if (rd16(m, a3 + 0x1Au) != 0u) {                               /* 0x037E76..0x037E7A tst.w $1a(a3) ; bne.w $37d20 */
        r->pc = 0x00037D20u;
        return 0;
    }

    wr8(m, a2 + 0x67u, 0xFBu);                                     /* 0x037E7E move.b #$fb,$67(a2) */
    d0 = 0x00000022u;                                              /* 0x037E84 moveq #$22,d0 */
    d0 |= 0x00050000u;                                             /* 0x037E86 ori.l #$50000,d0 */
    r->d[0] = d0;
    r->d[1] = 0x00900030u;                                         /* 0x037E8C move.l #$900030,d1 */
    r->d[4] = 0x00740048u;                                         /* 0x037E92 move.l #$740048,d4 */
    push_long(m, r, 0x00037E9Eu);                                  /* 0x037E98 jsr $2aab8.l */

    /* ROM 0x02AAB8: push D0.w, D1.l, D4.l, swap D0, and call 0x02AA22. */
    push_word(m, r, (uint16_t)d0);                                 /* 0x02AAB8 move.w d0,-(a7) */
    push_long(m, r, r->d[1]);                                      /* 0x02AABA move.l d1,-(a7) */
    push_long(m, r, r->d[4]);                                      /* 0x02AABC move.l d4,-(a7) */
    d0 = (d0 << 16) | (d0 >> 16);                                  /* 0x02AABE swap d0 */
    r->d[0] = d0;
    push_long(m, r, 0x0002AAC4u);                                  /* 0x02AAC0 jsr $2aa22(pc) */

    /* ROM 0x02AA22: store D0.w to A2+0x58, set D1=7, and yield via 0x02A8A2. */
    wr16(m, a2 + 0x58u, (uint16_t)d0);                             /* 0x02AA22 move.w d0,$58(a2) */
    r->d[1] = 7u;                                                  /* 0x02AA26 moveq #$8,d1 ; 0x02AA28 subq.w #$1,d1 */
    push_long(m, r, 0x0002AA32u);                                  /* 0x02AA2E jsr $2a8a2(pc) */

    /* ROM 0x02A8A2: yield 1 frame via jsr $A86. */
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1,-(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
    /* 0x037E9E..0x037EC4 (no capture reaches it yet, not counted) */
}
