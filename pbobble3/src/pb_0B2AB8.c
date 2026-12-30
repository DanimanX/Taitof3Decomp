/* ROM 0x0B2AB8: step effect slot at A0 via Pb_0B4E1C and clamp X/Y bounds when active. */
#include "pb_auto.h"

int Pb_0B2AB8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    int rc;

    if (rd8(m, a0 + 4u) == 0x8Au) {                 /* 0x0B2AB8..0x0B2AC0 cmpi.b #$8a,$4(a0) ; bne $b2ac2 ; bra $b2ae8 */
        r->a[7] += 4u;                              /* 0x0B2AE8 rts */
        return 0;
    }

    push_long(m, r, 0x000B2AC6u);                   /* 0x0B2AC2 bsr.w $b4e1c */
    if ((rc = Pb_0B4E1C(m, r)) < 0) {
        return rc;
    }

    if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {      /* 0x0B2AC6..0x0B2ACE btst.b #$7,$41f83e.l ; bne $b2aea */
        if (rd16(m, a0 + 0x0Cu) >= 0x0088u) {       /* 0x0B2AD0..0x0B2AD6 cmpi.w #$88,$c(a0) ; bcs $b2b00 */
            wr16(m, a0 + 0x0Cu, 0x0080u);           /* 0x0B2AD8 move.w #$80,$c(a0) */
            wr8(m, a0 + 4u, 0x8Au);                 /* 0x0B2ADE move.b #$8a,$4(a0) */
            wr8(m, a0, (uint8_t)(rd8(m, a0) & ~0x04u)); /* 0x0B2AE4 bclr.b #$2,(a0) */
            r->a[7] += 4u;                          /* 0x0B2AE8 rts */
            return 0;
        }
    } else {
        uint16_t x = rd16(m, a0 + 0x0Cu);           /* 0x0B2AEA..0x0B2AEE tst.w $c(a0) ; bpl $b2ae8 */
        if ((int16_t)x >= 0) {
            r->a[7] += 4u;                          /* 0x0B2AE8 rts */
            return 0;
        }
        if (x < 0xFFF8u) {                          /* 0x0B2AF0..0x0B2AF6 cmpi.w #$fff8,$c(a0) ; bcc $b2b00 */
            wr16(m, a0 + 0x0Cu, 0xFFF0u);           /* 0x0B2AF8 move.w #$fff0,$c(a0) */
            wr8(m, a0 + 4u, 0x8Au);                 /* 0x0B2AFE->0x0B2ADE move.b #$8a,$4(a0) */
            wr8(m, a0, (uint8_t)(rd8(m, a0) & ~0x04u)); /* 0x0B2AE4 bclr.b #$2,(a0) */
            r->a[7] += 4u;                          /* 0x0B2AE8 rts */
            return 0;
        }
    }

    if (rd16(m, a0 + 0x0Eu) >= 0x00B8u) {           /* 0x0B2B00..0x0B2B06 cmpi.w #$b8,$e(a0) ; bcs $b2ae8 */
        wr16(m, a0 + 0x0Eu, 0x00B8u);               /* 0x0B2B08 move.w #$b8,$e(a0) */
        wr8(m, a0 + 4u, 0x8Au);                     /* 0x0B2B0E->0x0B2ADE move.b #$8a,$4(a0) */
        wr8(m, a0, (uint8_t)(rd8(m, a0) & ~0x04u)); /* 0x0B2AE4 bclr.b #$2,(a0) */
    }

    r->a[7] += 4u;                                  /* 0x0B2AE8 rts */
    return 0;
}
