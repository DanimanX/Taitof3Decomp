/* ROM 0x094130: tick animation and draw sprites for object A4, integrate 32-bit velocity into X/Y (+0x08/+0x0C), clamp X at 0x80 (if +0x28 != 0) or 0xC0 (if +0x28 == 0), and transition to 094780 / state 9418E once reached. */
#include "pb_auto.h"

int Pb_094130(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1;
    uint16_t x;
    int rc;

    push_long(m, r, a4);                            /* 0x094130 move.l a4, -(a7) */
    push_long(m, r, 0x00094138u);                   /* 0x094132 jsr $8a436.l */
    if ((rc = Pb_08A436(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 4u;                                  /* 0x094138 addq.w #$4, a7 */

    push_long(m, r, 0x0009413Eu);                   /* 0x09413A bsr.w $93db0 */
    if ((rc = Pb_093DB0(m, r)) < 0) {
        return rc;
    }

    d0 = rd32(m, a4 + 0x10u);                       /* 0x09413E move.l $10(a4), d0 */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d0);  /* 0x094142 add.l d0, $8(a4) */
    d0 = rd32(m, a4 + 0x14u);                       /* 0x094146 move.l $14(a4), d0 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0);  /* 0x09414A add.l d0, $c(a4) */

    x = rd16(m, a4 + 0x08u);
    d1 = r->d[1];
    if (rd8(m, a4 + 0x28u) != 0u) {                 /* 0x09414E..0x094152 tst.b $28(a4) ; beq.b $94162 */
        d1 = set_word(d1, 0x0080u);                 /* 0x094154 move.w #$80, d1 */
        /* 0x094158..0x094160 cmpi.w #$80, $8(a4) ; sge.b d0 ; bra.b $9416e */
        d0 = (d0 & 0xFFFFFF00u) | (((int16_t)x >= 0x0080) ? 0xFFu : 0x00u);
    } else {
        d1 = set_word(d1, 0x00C0u);                 /* 0x094162 move.w #$c0, d1 */
        /* 0x094166..0x09416C cmpi.w #$c0, $8(a4) ; sle.b d0 */
        d0 = (d0 & 0xFFFFFF00u) | (((int16_t)x <= 0x00C0) ? 0xFFu : 0x00u);
    }
    r->d[0] = d0;
    r->d[1] = d1;

    if ((uint8_t)d0 == 0u) {                        /* 0x09416E..0x094170 tst.b d0 ; beq.b $94128 */
        /* tail at 0x094128..0x09412E belongs to 094122 (not counted) */
        wr32(m, r->a[6], 0x00094130u);
        r->a[7] += 4u;
        return 0;
    }

    wr16(m, a4 + 0x08u, (uint16_t)d1);              /* 0x094172 move.w d1, $8(a4) */
    push_long(m, r, a4);                            /* 0x094176 move.l a4, -(a7) */
    push_long(m, r, 0x00094780u);                   /* 0x094178 move.l #$94780, -(a7) */
    push_long(m, r, 0x00094184u);                   /* 0x09417E jsr $8a414.l */
    if ((rc = Pb_08A414(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 8u;                                  /* 0x094184 addq.w #$8, a7 */
    wr32(m, r->a[6], 0x0009418Eu);                  /* 0x094186 move.l #$9418e, (a6) */
    r->a[7] += 4u;                                  /* 0x09418C rts */
    return 0;
}
