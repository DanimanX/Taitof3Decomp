/* ROM 0x0C3904: reset one object's four "no id" words and its 0x30-entry,
 * 0x20-byte table at A4+0x214:
 *
 *   0C3904  movem.l d0/a0,-(a7)
 *   0C3908  w(A4+0x14C) = w(A4+0x14E) = w(A4+0x108) = w(A4+0x10A) = -1
 *   0C391A  a0 = A4+0x214 ; d0 = 0x2F
 *   0C3922  clr.w (a0) ; a0 += 0x20 ; dbra d0  (0x30 words)
 *   0C392C  movem.l (a7)+,d0/a0 ; rts
 *
 * D0 and A0 are restored, so only those four words and the table change. */
#include "ea_auto.h"

int Ea_0C3904(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = a4 + 0x0214u;                  /* 0x0C391A lea.l $214(a4),a0 */
    uint16_t d0 = 0x002Fu;                       /* 0x0C391E move.w #$2f,d0 */

    wr16(m, a4 + 0x014Cu, 0xFFFFu);              /* 0x0C390A (d0 = -1) */
    wr16(m, a4 + 0x014Eu, 0xFFFFu);              /* 0x0C390E */
    wr16(m, a4 + 0x0108u, 0xFFFFu);              /* 0x0C3912 */
    wr16(m, a4 + 0x010Au, 0xFFFFu);              /* 0x0C3916 */

    for (;;) {
        wr16(m, a0, 0u);                         /* 0x0C3922 clr.w (a0) */
        a0 += 0x20u;                             /* 0x0C3924 lea.l $20(a0),a0 */
        d0 = (uint16_t)(d0 - 1u);                /* 0x0C3928 dbra d0 */
        if (d0 == 0xFFFFu)
            break;
    }
    r->a[7] += 4u;                               /* 0x0C3930 rts */
    return 0;
}
