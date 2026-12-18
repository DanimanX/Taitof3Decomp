/* ROM 0x02087C: load sprite tile, coords, priority 0x0D, and attributes from A4 and queue via Kk_003E34. */
#include "kk_auto.h"

int Kk_02087C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d5w;

    r->d[0] = set_word(r->d[0], rd16(m, a4));                     /* 0x02087C move.w (a4),d0 */
    r->d[2] = set_word(r->d[2], rd16(m, a4 + 2u));                /* 0x02087E move.w $2(a4),d2 */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x0Au));             /* 0x020882 move.w $a(a4),d3 */
    r->d[4] = 0x0000000Du;                                         /* 0x020886 moveq #$d,d4 */
    d5w = (uint16_t)(rd16(m, a4 + 0x16u) | rd16(m, a4 + 0x18u));   /* 0x020888..0x02088C move.w $16(a4),d5 ; or.w $18(a4),d5 */
    r->d[5] = set_word(r->d[5], d5w);

    push_long(m, r, 0x00020894u);                                  /* 0x020890 jsr $3e34.w */
    if (Kk_003E34(m, r) < 0) {
        return -1;
    }

    r->a[7] += 4u;                                                 /* 0x020894 rts */
    return 0;
}
