/* ROM 0x08A144: tick script at A6-6 via Kk_0874BA (applying bit 14 flip to D5 bit 8) and draw two scaled sprite layers via Kk_087558. */
#include "kk_auto.h"

int Kk_08A144(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t d0w, d3w, d5w;

    r->a[2] = a6 - 6u;                                              /* 0x08A144 lea.l -$6(a6),a2 */
    push_long(m, r, 0x0008A14Cu);                                   /* 0x08A148 jsr $874ba(pc) */
    if (Kk_0874BA(m, r) < 0) {
        return -1;
    }

    r->d[2] = set_word(r->d[2], rd16(m, a6 - 0x20u));              /* 0x08A14C move.w -$20(a6),d2 */
    d3w = rd16(m, a6 - 0x1Cu);                                      /* 0x08A150 move.w -$1c(a6),d3 */
    r->d[3] = set_word(r->d[3], d3w);
    r->d[1] = set_word(r->d[1], d3w);                               /* 0x08A154 move.w d3,d1 */
    r->d[4] = (uint32_t)rd16(m, a6 - 0x18u);                        /* 0x08A156..0x08A158 moveq #$0,d4 ; move.w -$18(a6),d4 */
    d5w = rd16(m, a6 - 0x16u);                                      /* 0x08A15C move.w -$16(a6),d5 */
    d0w = (uint16_t)r->d[0];
    if (d0w >= 0x4000u) {                                           /* 0x08A160..0x08A164 cmpi.w #$4000,d0 ; bcs.b $8a16e */
        d0w &= 0x3FFFu;                                             /* 0x08A166 andi.w #$3fff,d0 */
        d5w ^= 0x0100u;                                             /* 0x08A16A bchg #$8,d5 */
        r->d[0] = set_word(r->d[0], d0w);
    }
    r->d[5] = set_word(r->d[5], d5w);
    push_long(m, r, 0x0008A172u);                                   /* 0x08A16E jsr $87558(pc) */
    if (Kk_087558(m, r) < 0) {
        return -1;
    }

    r->d[2] = set_word(r->d[2], rd16(m, a6 - 0x20u));              /* 0x08A172 move.w -$20(a6),d2 */
    d3w = rd16(m, a6 - 0x1Cu);                                      /* 0x08A176 move.w -$1c(a6),d3 */
    r->d[1] = set_word(r->d[1], d3w);                               /* 0x08A17A move.w d3,d1 */
    r->d[3] = set_word(r->d[3], (uint16_t)(d3w - 6u));              /* 0x08A17C subq.w #$6,d3 */
    r->d[4] = 0x60600000u;                                          /* 0x08A17E move.l #$60600000,d4 */
    r->d[5] = set_word(r->d[5], 0x030Au);                           /* 0x08A184 move.w #$30a,d5 */
    r->d[0] = set_word(r->d[0], 0x12AEu);                           /* 0x08A188 move.w #$12ae,d0 */
    return Kk_087558(m, r);                                         /* 0x08A18C bra.w $87558 */
}
