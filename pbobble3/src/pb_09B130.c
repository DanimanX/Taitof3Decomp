/* ROM 0x09B130: queue sprite 0x01FB20 at (A4+8, A4+0xC) via Pb_08A5E2 unless A5+0x30FE is set, then keep (A6)=0x0009B130 while A5-0x3F6 < 3 else advance (A6)=0x0009B16E. */
#include "pb_auto.h"

int Pb_09B130(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    int rc;

    if (rd8(m, a5 + 0x30FEu) == 0u) {              /* 0x09B130 tst.b $30fe(a5) ; 0x09B134 bne.b $9b15e */
        push_word(m, r, 1u);                        /* 0x09B136 move.w #$1, -(a7) */
        push_word(m, r, 0x01A2u);                   /* 0x09B13A move.w #$1a2, -(a7) */
        push_word(m, r, 0u);                        /* 0x09B13E move.w #$0, -(a7) */
        push_word(m, r, 0u);                        /* 0x09B142 move.w #$0, -(a7) */
        push_word(m, r, rd16(m, a4 + 0x0Cu));       /* 0x09B146 move.w $c(a4), -(a7) */
        push_word(m, r, rd16(m, a4 + 8u));          /* 0x09B14A move.w $8(a4), -(a7) */
        push_long(m, r, 0x0001FB20u);               /* 0x09B14E move.l #$1fb20, -(a7) */
        push_long(m, r, 0x0009B15Au);               /* 0x09B154 jsr $8a5e2.l */
        if ((rc = Pb_08A5E2(m, r)) < 0) return rc;
        r->a[7] += 16u;                             /* 0x09B15A lea.l $10(a7), a7 */
    }

    if ((int16_t)rd16(m, a5 - 0x03F6u) < 3) {       /* 0x09B15E cmpi.w #$3, -$3f6(a5) ; 0x09B164 blt.b $9b128 */
        /* Tail at 0x09B128..0x09B12E (not counted here): keep (A6) at 0x0009B130 and return. */
        wr32(m, r->a[6], 0x0009B130u);
        r->a[7] += 4u;
        return 0;
    }

    wr32(m, r->a[6], 0x0009B16Eu);                  /* 0x09B166 move.l #$9b16e, (a6) */
    r->a[7] += 4u;                                  /* 0x09B16C rts */
    return 0;
}
