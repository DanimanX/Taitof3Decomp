/* ROM 0x09B21E: draw border/overlay sprites via Pb_09B37C and Pb_08A5E2 when A5+0x30FE is 0; decrement timer $28(A4) and on expiry play sound 0x2D via Pb_003C72, reset timer to 0x1D, and advance (A6) to state 9B272. */
#include "pb_auto.h"

int Pb_09B21E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t cnt;
    int rc;

    if (rd8(m, a5 + 0x30FEu) == 0u) {              /* 0x09B21E..0x09B222 tst.b $30fe(a5) ; bne.b $9b250 */
        push_long(m, r, 0x0009B228u);               /* 0x09B224 bsr.w $9b37c */
        if ((rc = Pb_09B37C(m, r)) < 0) return rc;

        push_word(m, r, 0x0004u);                   /* 0x09B228 move.w #$4, -(a7) */
        push_word(m, r, 0x01A4u);                   /* 0x09B22C move.w #$1a4, -(a7) */
        push_word(m, r, 0x0000u);                   /* 0x09B230 move.w #$0, -(a7) */
        push_word(m, r, 0x0000u);                   /* 0x09B234 move.w #$0, -(a7) */
        push_word(m, r, 0x0030u);                   /* 0x09B238 move.w #$30, -(a7) */
        push_word(m, r, 0x0010u);                   /* 0x09B23C move.w #$10, -(a7) */
        push_long(m, r, 0x000200BAu);               /* 0x09B240 move.l #$200ba, -(a7) */
        push_long(m, r, 0x0009B24Cu);               /* 0x09B246 jsr $8a5e2.l */
        if ((rc = Pb_08A5E2(m, r)) < 0) return rc;
        r->a[7] += 16u;                             /* 0x09B24C lea.l $10(a7), a7 */
    }

    cnt = (uint16_t)(rd16(m, a4 + 0x28u) - 1u);     /* 0x09B250 subq.w #$1, $28(a4) */
    wr16(m, a4 + 0x28u, cnt);
    if ((int16_t)cnt >= 0) {                        /* 0x09B254 bpl.b $9b216 */
        /* Tail of 0x09B1D8 at 0x09B216..0x09B21C (not counted here) */
        wr32(m, r->a[6], 0x0009B21Eu);
        r->a[7] += 4u;
        return 0;
    }

    push_word(m, r, 0x002Du);                       /* 0x09B256 move.w #$2d, -(a7) */
    push_long(m, r, 0x0009B260u);                   /* 0x09B25A jsr $3c72.l */
    if ((rc = Pb_003C72(m, r)) < 0) return rc;
    r->a[7] += 2u;                                  /* 0x09B260 lea.l $2(a7), a7 */

    wr16(m, a4 + 0x28u, 0x001Du);                   /* 0x09B264 move.w #$1d, $28(a4) */
    wr32(m, r->a[6], 0x0009B272u);                  /* 0x09B26A move.l #$9b272, (a6) */
    r->a[7] += 4u;                                  /* 0x09B270 rts */
    return 0;
}
