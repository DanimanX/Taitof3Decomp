/* ROM 0x09B16E: queue sprite 0x01FB20 at (A4+8, A4+0xC) via Pb_08A5E2 unless A5+0x30FE is set, advance Y by 4, and keep state 0x09B16E in (A6) while Y < 0xE8 else clear (A6). */
#include "pb_auto.h"

int Pb_09B16E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t y;
    int rc;

    if (rd8(m, a5 + 0x30FEu) == 0u) {              /* 0x09B16E tst.b $30fe(a5) ; 0x09B172 bne.b $9b19c */
        push_word(m, r, 1u);                        /* 0x09B174 move.w #$1, -(a7) */
        push_word(m, r, 0x01A2u);                   /* 0x09B178 move.w #$1a2, -(a7) */
        push_word(m, r, 0u);                        /* 0x09B17C move.w #$0, -(a7) */
        push_word(m, r, 0u);                        /* 0x09B180 move.w #$0, -(a7) */
        push_word(m, r, rd16(m, a4 + 0x0Cu));       /* 0x09B184 move.w $c(a4), -(a7) */
        push_word(m, r, rd16(m, a4 + 8u));          /* 0x09B188 move.w $8(a4), -(a7) */
        push_long(m, r, 0x0001FB20u);               /* 0x09B18C move.l #$1fb20, -(a7) */
        push_long(m, r, 0x0009B198u);               /* 0x09B192 jsr $8a5e2.l */
        if ((rc = Pb_08A5E2(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 16u;                             /* 0x09B198 lea.l $10(a7), a7 */
    }

    y = (uint16_t)(rd16(m, a4 + 0x0Cu) + 4u);       /* 0x09B19C addq.w #$4, $c(a4) */
    wr16(m, a4 + 0x0Cu, y);

    if ((int16_t)y < 0x00E8) {                      /* 0x09B1A0 cmpi.w #$e8, $c(a4) ; 0x09B1A6 blt.b $9b166 */
        /* Tail of 0x09B130 at 0x09B166..0x09B16C (not counted here) */
        wr32(m, r->a[6], 0x0009B16Eu);
        r->a[7] += 4u;
        return 0;
    }

    wr32(m, r->a[6], 0u);                           /* 0x09B1A8 clr.l (a6) */
    r->a[7] += 4u;                                  /* 0x09B1AA rts */
    return 0;
}
