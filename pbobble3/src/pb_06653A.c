/* ROM 0x06653A: populate config block at 0x4001F0 from ROM 0x175318 (and 0x175CEC) and compute 32-byte checksum via Pb_066248. */
#include "pb_auto.h"

int Pb_06653A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x004001F0u;                      /* 0x06653A movea.l #$4001f0, a0 */
    uint32_t a1 = 0x00175318u;                      /* 0x066540 movea.l #$175318, a1 */
    uint16_t w_a, w_c;
    int rc;

    r->a[0] = a0;
    r->a[1] = a1;

    wr16(m, a0 + 6u, rd16(m, a1 + 6u));             /* 0x066546 move.w $6(a1), $6(a0) */
    wr16(m, a0 + 8u, rd16(m, a1 + 8u));             /* 0x06654C move.w $8(a1), $8(a0) */

    w_a = rd16(m, a1 + 0x0Au);                      /* 0x066552..0x0665B2 pack bits 0..15 of $a(a1) into $a(a0) */
    wr16(m, a0 + 0x0Au, w_a);

    w_c = rd16(m, a1 + 0x0Cu);                      /* 0x0665B8..0x0665E2 copy nibbles 0..3 of $c(a1) into $c(a0) */
    wr16(m, a0 + 0x0Cu, w_c);

    if (rd16(m, 0x00175CECu) == 3u) {               /* 0x0665E8..0x0665F0 (no capture reaches it yet, not counted) */
        w_c = (uint16_t)((w_c & 0xFFF0u) | 0x0002u); /* 0x0665F2..0x0665F8 */
        wr16(m, a0 + 0x0Cu, w_c);
    }

    wr8(m, a0 + 0x0Eu, rd8(m, a1 + 0x0Eu));         /* 0x0665FE move.b $e(a1), $e(a0) */
    wr8(m, a0 + 0x0Fu, rd8(m, a1 + 0x0Fu));         /* 0x066604 move.b $f(a1), $f(a0) */
    wr8(m, a0 + 0x10u, rd8(m, a1 + 0x10u));         /* 0x06660A move.b $10(a1), $10(a0) */
    wr8(m, a0 + 0x11u, rd8(m, a1 + 0x11u));         /* 0x066610 move.b $11(a1), $11(a0) */

    push_long(m, r, 0x00000020u);                   /* 0x066616 pea.l $20.w */
    push_long(m, r, a0);                            /* 0x06661A move.l a0, -(a7) */
    push_long(m, r, 0x00066620u);                   /* 0x06661C jsr $66248(pc) */
    rc = Pb_066248(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 8u;                                  /* 0x066620 addq.l #$8, a7 */
    r->a[7] += 4u;                                  /* 0x066622 rts */
    return 0;
}
