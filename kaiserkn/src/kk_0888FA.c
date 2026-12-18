/* ROM 0x0888FA: tick script at A6-6 via Kk_0874BA and draw two scaled sprite layers via Kk_087558. */
#include "kk_auto.h"

int Kk_0888FA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t d1w;

    r->a[2] = a6 - 6u;                                              /* 0x0888FA lea.l -$6(a6),a2 */
    push_long(m, r, 0x00088902u);                                   /* 0x0888FE jsr $874ba(pc) */
    if (Kk_0874BA(m, r) < 0) {
        return -1;
    }

    d1w = rd16(m, a6 - 0x14u);                                      /* 0x088902 move.w -$14(a6),d1 */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], rd16(m, a6 - 0x20u));              /* 0x088906 move.w -$20(a6),d2 */
    r->d[3] = set_word(r->d[3], rd16(m, a6 - 0x1Cu));              /* 0x08890A move.w -$1c(a6),d3 */
    r->d[4] = (uint32_t)rd16(m, a6 - 0x18u);                        /* 0x08890E..0x088910 moveq #$0,d4 ; move.w -$18(a6),d4 */
    r->d[5] = set_word(r->d[5], (rd8(m, a6 - 0x16u) != 0u) ? 0x0236u : 0x0336u); /* 0x088914..0x08891E */
    push_long(m, r, 0x00088926u);                                   /* 0x088922 jsr $87558(pc) */
    if (Kk_087558(m, r) < 0) {
        return -1;
    }

    d1w = rd16(m, a6 - 0x14u);                                      /* 0x088926 move.w -$14(a6),d1 */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], (uint16_t)(rd16(m, a6 - 0x20u) + rd16(m, a6 - 0x12u))); /* 0x08892A..0x088930 */
    r->d[3] = set_word(r->d[3], (uint16_t)(d1w + rd16(m, a6 - 0x10u))); /* 0x08892E..0x088934 */
    r->d[4] = 0u;                                                   /* 0x088938 moveq #$0,d4 */
    r->d[5] = set_word(r->d[5], 0x030Au);                           /* 0x08893A move.w #$30a,d5 */
    r->d[0] = set_word(r->d[0], 0x12AEu);                           /* 0x08893E move.w #$12ae,d0 */
    return Kk_087558(m, r);                                         /* 0x088942 bra.w $87558 */
}
