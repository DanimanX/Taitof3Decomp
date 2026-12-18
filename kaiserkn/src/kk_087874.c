/* ROM 0x087874: tick script at A6-6 via Kk_0874BA and draw two layered sprites via Kk_087558. */
#include "kk_auto.h"

int Kk_087874(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    int rc;

    r->a[2] = a6 - 6u;                                             /* 0x087874 lea.l -$6(a6),a2 */
    push_long(m, r, 0x0008787Cu);                                  /* 0x087878 jsr $874ba(pc) */
    rc = Kk_0874BA(m, r);
    if (rc < 0) {
        return rc;
    }

    r->d[1] = set_word(r->d[1], 0x0030u);                          /* 0x08787C move.w #$30,d1 */
    r->d[2] = set_word(r->d[2], rd16(m, a6 - 0x20u));              /* 0x087880 move.w -$20(a6),d2 */
    r->d[3] = set_word(r->d[3], rd16(m, a6 - 0x1Cu));              /* 0x087884 move.w -$1c(a6),d3 */
    r->d[4] = 3u;                                                  /* 0x087888 moveq #$3,d4 */
    r->d[5] = set_word(r->d[5], 0x0210u);                          /* 0x08788A move.w #$210,d5 */
    push_long(m, r, 0x00087892u);                                  /* 0x08788E jsr $87558(pc) */
    rc = Kk_087558(m, r);
    if (rc < 0) {
        return rc;
    }

    r->d[1] = set_word(r->d[1], 0x0030u);                          /* 0x087892 move.w #$30,d1 */
    r->d[2] = set_word(r->d[2], rd16(m, a6 - 0x20u));              /* 0x087896 move.w -$20(a6),d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[1]);                /* 0x08789A move.w d1,d3 */
    r->d[4] = 0u;                                                  /* 0x08789C moveq #$0,d4 */
    r->d[5] = set_word(r->d[5], 0x030Au);                          /* 0x08789E move.w #$30a,d5 */
    r->d[0] = set_word(r->d[0], 0x12AEu);                          /* 0x0878A2 move.w #$12ae,d0 */
    return Kk_087558(m, r);                                        /* 0x0878A6 bra.w $87558 */
}
