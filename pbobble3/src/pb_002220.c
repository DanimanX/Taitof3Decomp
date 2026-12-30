/* ROM 0x002220: send 1-byte command (arg | 0xC0) followed by 0xFF terminator via Pb_002488. */
#include "pb_auto.h"

int Pb_002220(const f3mem_t *m, f3regs_t *r)
{
    uint32_t old_a6 = r->a[6];
    uint32_t a6;
    uint8_t d0b;
    int rc;

    push_long(m, r, old_a6);                        /* 0x002220 link.w a6, #$0 */
    a6 = r->a[7];
    r->a[6] = a6;

    d0b = (uint8_t)(rd8(m, a6 + 8u) | 0xC0u);       /* 0x002224-0x002228 move.b $8(a6), d0 ; ori.b #$c0, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    r->a[7] -= 2u;                                  /* 0x00222C move.b d0, -(a7) */
    wr8(m, r->a[7], d0b);
    push_long(m, r, 0x00002232u);                   /* 0x00222E bsr.w $2488 */
    if ((rc = Pb_002488(m, r)) < 0) return rc;
    r->a[7] += 2u;                                  /* 0x002232 addq.l #$2, a7 */

    r->a[7] -= 2u;                                  /* 0x002234 move.b #$ff, -(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x0000223Cu);                   /* 0x002238 bsr.w $2488 */
    if ((rc = Pb_002488(m, r)) < 0) return rc;
    r->a[7] += 2u;                                  /* 0x00223C addq.l #$2, a7 */

    r->a[7] = a6;                                   /* 0x00223E unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 8u;                                  /* 0x002240 unlk +4, rts +4 */
    return 0;
}
