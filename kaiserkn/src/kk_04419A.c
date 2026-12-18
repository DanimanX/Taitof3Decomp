/* ROM 0x04419A: add floor(A6+4 / 10) to D0.w, swap D4 to set prio 0x0400, call 0x003E3C, and restore D4. */
#include "kk_auto.h"

int Kk_04419A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d1 = (uint32_t)rd16(m, r->a[6] + 4u);                 /* 0x04419A..0x04419C moveq #$0,d1 ; move.w $4(a6),d1 */
    uint16_t q = (uint16_t)(d1 / 10u);                             /* 0x0441A0 divu.w #$a,d1 */
    uint16_t rem = (uint16_t)(d1 % 10u);
    int rc;

    r->d[1] = ((uint32_t)rem << 16) | q;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((r->d[0] & 0xFFFFu) + q); /* 0x0441A4 add.w d1,d0 */
    r->d[4] = (r->d[4] << 16) | 0x0400u;                           /* 0x0441A6..0x0441A8 swap d4 ; move.w #$400,d4 */

    push_long(m, r, 0x000441B0u);                                  /* 0x0441AC jsr $3e3c.w */
    rc = Kk_003E3C(m, r);
    if (rc < 0) {
        return rc;
    }

    r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);                   /* 0x0441B0 swap d4 */
    r->a[7] += 4u;                                                 /* 0x0441B2 rts */
    return 0;
}
