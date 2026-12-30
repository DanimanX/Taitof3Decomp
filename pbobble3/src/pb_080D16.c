/* ROM 0x080D16: wait for neutral input ((A0) == 0 advances step, (A0)&0xF0 or
 * non-zero (A1) resets step, low-nibble-only keeps waiting). */
#include "pb_auto.h"

int Pb_080D16(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0 = rd32(m, a5 - 0x0460u);        /* 0x080D16 movea.l -$460(a5),a0 */
    uint32_t a1 = rd32(m, a5 - 0x045Cu);        /* 0x080D1A movea.l -$45c(a5),a1 */
    uint8_t b;
    uint16_t d0w;

    r->a[0] = a0;
    r->a[1] = a1;
    b = rd8(m, a1);                             /* 0x080D1E move.b (a1),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    if (b != 0u) {                              /* 0x080D20 bne.w $80b24 */
        /* 0x080B24 (no capture reaches it yet, not counted) */
        wr16(m, a5 - 0x0448u, 0u);
        r->a[7] = sp + 4u;
        return 0;
    }
    b = rd8(m, a0);                             /* 0x080D24 move.b (a0),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    if (b == 0u) {                              /* 0x080D26 beq.w $80b2a */
        /* 0x080B2A (no capture reaches it yet, not counted) */
        wr16(m, a5 - 0x0448u, (uint16_t)(rd16(m, a5 - 0x0448u) + 1u));
        r->a[7] = sp + 4u;
        return 0;
    }
    d0w = (uint16_t)(b & 0xF0u);                /* 0x080D2A andi.w #$f0,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    if (d0w != 0u) {                            /* 0x080D2E bne.w $80b24 */
        wr16(m, a5 - 0x0448u, 0u);              /* 0x080B24 clr.w -$448(a5) */
    }
    r->a[7] = sp + 4u;                          /* 0x080D32 / 0x080B28 rts */
    return 0;
}
