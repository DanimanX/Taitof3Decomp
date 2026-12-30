/* ROM 0x080CE8: wait for directional input matching A5-0x446 (resetting step
 * on non-zero (A1), zero dir, or A5-0x444 match; advancing step on A5-0x446 match). */
#include "pb_auto.h"

int Pb_080CE8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0 = rd32(m, a5 - 0x0460u);        /* 0x080CE8 movea.l -$460(a5),a0 */
    uint32_t a1 = rd32(m, a5 - 0x045Cu);        /* 0x080CEC movea.l -$45c(a5),a1 */
    uint8_t b;
    uint16_t d0w, d1w;

    r->a[0] = a0;
    r->a[1] = a1;
    b = rd8(m, a1);                             /* 0x080CF0 move.b (a1),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    if (b != 0u) {                              /* 0x080CF2 bne.w $80b24 */
        /* 0x080B24 (no capture reaches it yet, not counted) */
        wr16(m, a5 - 0x0448u, 0u);
        r->a[7] = sp + 4u;
        return 0;
    }
    d0w = (uint16_t)(rd8(m, a0) & 0x0Fu);       /* 0x080CF6..0x080CF8 move.b (a0),d0 ; andi.w #$f,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    if (d0w == 0u) {                            /* 0x080CFC beq.w $80b24 */
        /* 0x080B24 (no capture reaches it yet, not counted) */
        wr16(m, a5 - 0x0448u, 0u);
        r->a[7] = sp + 4u;
        return 0;
    }
    d1w = (uint16_t)(rd16(m, a5 - 0x0444u) & d0w); /* 0x080D00..0x080D04 move.w -$444(a5),d1 ; and.w d0,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
    if (d1w != 0u) {                            /* 0x080D06 bne.w $80b24 */
        /* 0x080B24 (no capture reaches it yet, not counted) */
        wr16(m, a5 - 0x0448u, 0u);
        r->a[7] = sp + 4u;
        return 0;
    }
    d1w = (uint16_t)(rd16(m, a5 - 0x0446u) & d0w); /* 0x080D0A..0x080D0E move.w -$446(a5),d1 ; and.w d0,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
    if (d1w != 0u) {                            /* 0x080D10 bne.w $80b2a */
        /* 0x080B2A (no capture reaches it yet, not counted) */
        wr16(m, a5 - 0x0448u, (uint16_t)(rd16(m, a5 - 0x0448u) + 1u));
    }
    r->a[7] = sp + 4u;                          /* 0x080D14 rts */
    return 0;
}
