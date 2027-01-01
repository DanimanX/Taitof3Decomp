/* ROM 0x099816: branch to clear (A6) if Z=0, else draw expanding sprite 0x23FAA via Pb_002A70, add 8 to $18(A4), and loop to 0x0009980A while < 0x100. */
#include "pb_auto.h"

int Pb_099816(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a6 = r->a[6];
    uint16_t d0w, d1w, d2w, val;
    int rc;

    if ((r->sr & 0x0004u) == 0u) {                  /* 0x099816 bne.w $9985a */
        /* tail at 0x0009985A..0x0009985C already in Pb_0997C8 (not counted) */
        wr32(m, a6, 0u);
        r->a[7] += 4u;
        return 0;
    }

    d0w = rd16(m, a4 + 0x18u);                      /* 0x09981A move.w $18(a4), d0 */
    d2w = d0w;                                      /* 0x09981E move.w d0, d2 */
    d2w = (uint16_t)(d2w << 8);                     /* 0x099820 lsl.w #$8, d2 */
    d2w = (uint16_t)((d2w & 0xFF00u) | (d0w & 0x00FFu)); /* 0x099822 move.b d0, d2 */
    d0w = (uint16_t)(d0w >> 3);                     /* 0x099824 lsr.w #$3, d0 */
    d1w = d0w;                                      /* 0x099826 move.w d0, d1 */
    d0w = (uint16_t)(d0w + 0x0080u);                /* 0x099828 addi.w #$80, d0 */
    d1w = (uint16_t)(d1w + 0x0054u);                /* 0x09982C addi.w #$54, d1 */

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);

    push_word(m, r, 0x0000u);                       /* 0x099830 move.w #$0, -(a7) */
    push_word(m, r, 0x01A0u);                       /* 0x099834 move.w #$1a0, -(a7) */
    push_word(m, r, d1w);                           /* 0x099838 move.w d1, -(a7) */
    push_word(m, r, d0w);                           /* 0x09983A move.w d0, -(a7) */
    push_word(m, r, d2w);                           /* 0x09983C move.w d2, -(a7) */
    push_long(m, r, 0x00023FAAu);                   /* 0x09983E move.l #$23faa, -(a7) */
    push_long(m, r, 0x0009984Au);                   /* 0x099844 jsr $2a70.l */
    if ((rc = Pb_002A70(m, r)) < 0) return rc;
    r->a[7] += 14u;                                 /* 0x09984A lea.l $e(a7), a7 */

    val = (uint16_t)(rd16(m, a4 + 0x18u) + 8u);     /* 0x09984E addq.w #$8, $18(a4) */
    wr16(m, a4 + 0x18u, val);
    if ((int16_t)val < 0x0100) {                    /* 0x099852..0x099858 cmpi.w #$100, $18(a4) ; blt.b $9980a */
        /* tail at 0x0009980A..0x00099810 already in Pb_0997C8 (not counted) */
        wr32(m, a6, 0x00099812u);
        r->a[7] += 4u;
        return 0;
    }

    /* tail at 0x0009985A..0x0009985C already in Pb_0997C8 (not counted) */
    wr32(m, a6, 0u);
    r->a[7] += 4u;
    return 0;
}
