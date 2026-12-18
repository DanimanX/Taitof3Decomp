/* ROM 0x00B590: draw steady fade-in sprite with priority 0x800, attributes from A4+4, and tile from (A3) via Kk_003E3C. */
#include "kk_auto.h"

int Kk_00B590(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;
    int rc;

    r->d[4] = 0x00000800u;                                         /* 0x00B590..0x00B592 moveq #$0, d4 ; move.w #$800, d4 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 4u));            /* 0x00B596 move.w $4(a4), d5 */
    d0w = rd16(m, r->a[3]);                                        /* 0x00B59A move.w (a3), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w == 0u) {                                               /* 0x00B59C beq.b $b554 */
        r->a[7] += 4u;                                             /* 0x00B554 rts */
        return 0;
    }

    push_long(m, r, 0x0000B5A2u);                                  /* 0x00B59E jsr $3e3c.w */
    rc = Kk_003E3C(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 4u;                                                 /* 0x00B5A2 rts */
    return 0;
}
