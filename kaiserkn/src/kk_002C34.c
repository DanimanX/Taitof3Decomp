/* ROM 0x002C34: process the 16 queued copy/palette tasks at A5-0x28C (0x12 bytes per slot). */
#include "kk_auto.h"

int Kk_002C34(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2w;

    r->a[2] = r->a[5] - 0x028Cu;                                   /* 0x002C34 lea.l -$28c(a5),a2 */
    r->d[2] = 0x0000000Fu;                                         /* 0x002C38 moveq #$f,d2 */
    d2w = 0x000Fu;

    for (;;) {
        r->d[0] = rd32(m, r->a[2]);                                /* 0x002C3A move.l (a2),d0 */
        if (r->d[0] != 0u) {                                       /* 0x002C3C beq.b $2c5e */
            /* 0x002C3E (no capture reaches it yet, not counted) */
            uint16_t delay = rd16(m, r->a[2] + 6u);
            if (delay != 0u) {
                wr16(m, r->a[2] + 6u, (uint16_t)(delay - 1u));
            } else {
                r->a[3] = rd32(m, r->a[2] + 0x0Au);
                r->a[4] = rd32(m, r->a[2] + 0x0Eu);
                r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, r->a[2] + 8u);
                push_long(m, r, 0x00002C58u);
                return -1;                                         /* 0x002C54 (no capture reaches it yet, not counted) */
            }
        }
        r->a[2] += 0x12u;                                          /* 0x002C5E lea.l $12(a2),a2 */
        d2w = (uint16_t)(d2w - 1u);                                /* 0x002C62 dbra d2,$2c3a */
        if (d2w == 0xFFFFu) {
            break;
        }
    }

    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0xFFFFu;
    r->a[7] += 4u;                                                 /* 0x002C66 rts */
    return 0;
}
