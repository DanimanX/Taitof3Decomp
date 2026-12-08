/* ROM 0x09C28C: scan 16-byte slots starting at A4+0x80 for the first whose
 * word is non-negative (bit15 clear); D0 = -1 and A0 = that slot, or D0 = 0
 * after all 16 slots were negative. */
#include "gl_auto.h"

int Gl_09C28C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0;
    uint16_t cnt;
    int found = 0;

    a0 = r->a[4] + 0x0080u;                        /* 0x09C28C lea.l $80(a4),a0 */
    cnt = 0x000F;                                  /* 0x09C290 moveq #$f,d0 */

    for (;;) {
        uint16_t v = rd16(m, a0);                  /* 0x09C292 tst.w (a0) */

        if ((v & 0x8000u) == 0u) {                 /* 0x09C294 bpl.b $9c2a2 */
            found = 1;
            break;
        }
        a0 += 0x10u;                               /* 0x09C296 lea.l $10(a0),a0 */
        cnt = (uint16_t)(cnt - 1u);                /* 0x09C29A dbra d0,$9c292 */
        if (cnt == 0xFFFFu) break;                 /* count exhausted -> fall through */
    }

    r->a[0] = a0;

    if (found) {
        r->d[0] = 0xFFFFFFFFu;                     /* 0x09C2A2 moveq #$ff,d0 */
    } else {
        r->d[0] = 0u;                              /* 0x09C29E moveq #$0,d0 */
    }

    r->a[7] = r->a[7] + 4u;                        /* rts pops the caller's PC */
    return 0;
}
