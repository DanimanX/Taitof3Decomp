/* ROM 0x09B1D8: draw border/overlay sprites via Pb_09B37C and Pb_08A5E2 when A5+0x30FE is 0; decrement timer $28(A4) and on expiry reset to 0x1D and advance (A6) to $9B21E. */
#include "pb_auto.h"

int Pb_09B1D8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t cnt;
    int rc;

    if (rd8(m, a5 + 0x30FEu) == 0u) {              /* 0x09B1D8 tst.b $30fe(a5) ; 0x09B1DC bne.b $9b20a */
        push_long(m, r, 0x0009B1E2u);               /* 0x09B1DE bsr.w $9b37c */
        if ((rc = Pb_09B37C(m, r)) < 0) {
            return rc;
        }

        push_word(m, r, 0x0004u);                   /* 0x09B1E2 move.w #$4, -(a7) */
        push_word(m, r, 0x01A4u);                   /* 0x09B1E6 move.w #$1a4, -(a7) */
        push_word(m, r, 0x0000u);                   /* 0x09B1EA move.w #$0, -(a7) */
        push_word(m, r, 0x0000u);                   /* 0x09B1EE move.w #$0, -(a7) */
        push_word(m, r, 0x0030u);                   /* 0x09B1F2 move.w #$30, -(a7) */
        push_word(m, r, 0x0010u);                   /* 0x09B1F6 move.w #$10, -(a7) */
        push_long(m, r, 0x0001FE78u);               /* 0x09B1FA move.l #$1fe78, -(a7) */
        push_long(m, r, 0x0009B206u);               /* 0x09B200 jsr $8a5e2.l */
        if ((rc = Pb_08A5E2(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 16u;                             /* 0x09B206 lea.l $10(a7), a7 */
    }

    cnt = (uint16_t)(rd16(m, a4 + 0x28u) - 1u);     /* 0x09B20A subq.w #$1, $28(a4) */
    wr16(m, a4 + 0x28u, cnt);
    if ((int16_t)cnt >= 0) {                        /* 0x09B20E bpl.b $9b1d0 */
        /* Tail at $9b1d0: keep (A6) at $9B1D8 and return. */
        wr32(m, r->a[6], 0x0009B1D8u);
        r->a[7] += 4u;
        return 0;
    }

    wr16(m, a4 + 0x28u, 0x001Du);                   /* 0x09B210 move.w #$1d, $28(a4) */
    wr32(m, r->a[6], 0x0009B21Eu);                  /* 0x09B216 move.l #$9b21e, (a6) */
    r->a[7] += 4u;                                  /* 0x09B21C rts */
    return 0;
}
