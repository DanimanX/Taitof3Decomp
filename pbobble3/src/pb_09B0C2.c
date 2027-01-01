/* ROM 0x09B0C2: tick burst/debris object in A4; draw via Pb_08A5E2 unless A5+0x30FE is set, step position/gravity, keep handler or clear slot (A6) when Y >= 0xE8. */
#include "pb_auto.h"

int Pb_09B0C2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0, d1;
    int rc;

    if (rd8(m, a5 + 0x30FEu) == 0u) {              /* 0x09B0C2..0x09B0C6 tst.b $30fe(a5) ; bne.b $9b0ee */
        push_word(m, r, 0x0000u);                   /* 0x09B0C8 move.w #$0, -(a7) */
        push_word(m, r, 0x01D0u);                   /* 0x09B0CC move.w #$1d0, -(a7) */
        push_word(m, r, rd16(m, a4 + 0x20u));       /* 0x09B0D0 move.w $20(a4), -(a7) */
        push_word(m, r, rd16(m, a4 + 0x18u));       /* 0x09B0D4 move.w $18(a4), -(a7) */
        push_word(m, r, rd16(m, a4 + 0x0Cu));       /* 0x09B0D8 move.w $c(a4), -(a7) */
        push_word(m, r, rd16(m, a4 + 0x08u));       /* 0x09B0DC move.w $8(a4), -(a7) */
        push_long(m, r, rd32(m, a4 + 0x1Cu));       /* 0x09B0E0 move.l $1c(a4), -(a7) */
        push_long(m, r, 0x0009B0EAu);               /* 0x09B0E4 jsr $8a5e2.l */
        if ((rc = Pb_08A5E2(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 16u;                             /* 0x09B0EA lea.l $10(a7), a7 */
    }

    d0 = rd32(m, a4 + 0x10u);                       /* 0x09B0EE move.l $10(a4), d0 */
    d1 = rd32(m, a4 + 0x14u);                       /* 0x09B0F2 move.l $14(a4), d1 */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d0);  /* 0x09B0F6 add.l d0, $8(a4) */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d1);  /* 0x09B0FA add.l d1, $c(a4) */
    d1 += 0x00002000u;                              /* 0x09B0FE addi.l #$2000, d1 */
    wr32(m, a4 + 0x14u, d1);                        /* 0x09B104 move.l d1, $14(a4) */

    r->d[0] = d0;
    r->d[1] = d1;

    if ((int16_t)rd16(m, a4 + 0x0Cu) < 0x00E8) {    /* 0x09B108..0x09B10E cmpi.w #$e8, $c(a4) ; blt.b $9b0ba */
        wr32(m, r->a[6], 0x0009B0C2u);              /* tail at 9b0ba: move.l #$9b0c2, (a6) */
        r->a[7] += 4u;                              /* tail rts */
        return 0;
    }

    wr32(m, r->a[6], 0u);                           /* 0x09B110 clr.l (a6) */
    r->a[7] += 4u;                                  /* 0x09B112 rts */
    return 0;
}
