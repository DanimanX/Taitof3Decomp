/* ROM 0x000C9E: initialize 0x4079E8/0x407A08 via 0x000DC0 and unpack DIP switches via 0x000CAC. */
#include "pb_auto.h"

/* ROM 0x000E32: clear 0x5E bytes starting at 0x407A08. */
static int sub_000E32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = 0u;
    uint32_t d1 = 0u;                               /* 0x000E32 moveq #$0, d1 */

    do {
        wr8(m, 0x00407A08u + d1, 0u);               /* 0x000E34 clr.b $407a08(d1.l) */
        d1 += 1u;                                   /* 0x000E3C addq.l #$1, d1 */
        d0 = 0x5Eu;                                 /* 0x000E3E moveq #$5e, d0 */
    } while ((int32_t)d1 < (int32_t)d0);            /* 0x000E40..0x000E42 cmp.l d0, d1 ; blt.b $e34 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 4u;                                  /* 0x000E44 rts */
    return 0;
}

/* ROM 0x000DC0: initialize header/config block at 0x4079E8 via 0x000DCE and clear 0x407A08..0x407A65 via 0x000E32. */
static int sub_000DC0(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x00000DC6u);                   /* 0x000DC0 jsr $dce.l */
    if ((rc = Pb_000DCE(m, r)) < 0) return rc;

    push_long(m, r, 0x00000DCCu);                   /* 0x000DC6 jsr $e32.l */
    if ((rc = sub_000E32(m, r)) < 0) return rc;

    r->a[7] += 4u;                                  /* 0x000DCC rts */
    return 0;
}

int Pb_000C9E(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x00000CA4u);                   /* 0x000C9E jsr $dc0.l */
    if ((rc = sub_000DC0(m, r)) < 0) return rc;

    push_long(m, r, 0x00000CAAu);                   /* 0x000CA4 jsr $cac.l */
    if ((rc = Pb_000CAC(m, r)) < 0) return rc;

    r->a[7] += 4u;                                  /* 0x000CAA rts */
    return 0;
}
