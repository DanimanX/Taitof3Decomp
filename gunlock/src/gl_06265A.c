/* ROM 0x06265A: round A4+0x15C up to at least 0x50 and down to a multiple of 0x50, store to A4+0x15C and A4+0x262, clear A4+0x272 and A4+0x158. */
#include "gl_auto.h"

int Gl_06265A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w = rd16(m, a4 + 0x15Cu);          /* 0x06265A move.w $15c(a4), d0 */
    uint32_t d0;
    uint32_t q, rem;

    if (((uint16_t)(w - 0x0050u) & 0x8000u) != 0u) { /* 0x06265E..0x062662 cmpi.w #$50, d0; bpl.b */
        w = 0x0050u;                            /* 0x062664 (no capture reaches it yet, not counted) */
    }
    d0 = (r->d[0] & 0xFFFF0000u) | w;
    q = d0 / 0x0050u;                           /* 0x062668 divu.w #$50, d0 */
    rem = d0 % 0x0050u;
    if (q <= 0xFFFFu) {
        d0 = (rem << 16) | q;
    }
    /* 0x06266C andi.w #$ffff, d0 */
    d0 = (uint32_t)(uint16_t)d0 * 0x0050u;      /* 0x062670 mulu.w #$50, d0 */

    wr16(m, a4 + 0x15Cu, (uint16_t)d0);         /* 0x062674 move.w d0, $15c(a4) */
    wr16(m, a4 + 0x262u, (uint16_t)d0);         /* 0x062678 move.w d0, $262(a4) */
    wr16(m, a4 + 0x272u, 0u);                   /* 0x06267C clr.w $272(a4) */
    wr16(m, a4 + 0x158u, 0u);                   /* 0x062680 clr.w $158(a4) */

    r->d[0] = d0;
    r->a[7] += 4u;                              /* 0x062684 rts */
    return 0;
}
