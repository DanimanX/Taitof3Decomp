/* ROM 0x099768: draw scaled sprite 0x23FAA via Pb_002A70, step A4+0x18 down by 0x20 until negative, then set bit 6 of A5-0x03EE and advance (A6) to 0x0997C8. */
#include "pb_auto.h"

int Pb_099768(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t a6 = r->a[6];
    uint16_t d0w, d1w, d2w;
    int rc;

    d0w = rd16(m, a4 + 0x18u);                      /* 0x099768 move.w $18(a4), d0 */
    d2w = d0w;                                      /* 0x09976C move.w d0, d2 */
    d2w = (uint16_t)(d2w << 8);                     /* 0x09976E lsl.w #$8, d2 */
    d2w = (uint16_t)((d2w & 0xFF00u) | (d0w & 0x00FFu)); /* 0x099770 move.b d0, d2 */
    d0w = (uint16_t)(d0w >> 3);                     /* 0x099772 lsr.w #$3, d0 */
    d1w = d0w;                                      /* 0x099774 move.w d0, d1 */
    d0w = (uint16_t)(d0w + 0x0080u);                /* 0x099776 addi.w #$80, d0 */
    d1w = (uint16_t)(d1w + 0x0054u);                /* 0x09977A addi.w #$54, d1 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);

    push_word(m, r, 0x0000u);                       /* 0x09977E move.w #$0, -(a7) */
    push_word(m, r, 0x01A0u);                       /* 0x099782 move.w #$1a0, -(a7) */
    push_word(m, r, d1w);                           /* 0x099786 move.w d1, -(a7) */
    push_word(m, r, d0w);                           /* 0x099788 move.w d0, -(a7) */
    push_word(m, r, d2w);                           /* 0x09978A move.w d2, -(a7) */
    push_long(m, r, 0x00023FAAu);                   /* 0x09978C move.l #$23faa, -(a7) */
    push_long(m, r, 0x00099798u);                   /* 0x099792 jsr $2a70.l */
    if ((rc = Pb_002A70(m, r)) < 0) return rc;
    r->a[7] += 14u;                                 /* 0x099798 lea.l $e(a7), a7 */

    if (rd8(m, a5 + 0x30E2u) != 0u) {               /* 0x09979C..0x0997A0 tst.b $30e2(a5) ; bne.w $997c0 */
        wr32(m, a6, 0x000997C8u);                   /* 0x0997C0 move.l #$997c8, (a6) */
        r->a[7] += 4u;                              /* 0x0997C6 rts */
        return 0;
    }

    {
        int16_t rem = (int16_t)(rd16(m, a4 + 0x18u) - 0x0020u);
        wr16(m, a4 + 0x18u, (uint16_t)rem);         /* 0x0997A4 subi.w #$20, $18(a4) */
        if (rem >= 0) {                             /* 0x0997AA bpl.b $99760 */
            wr32(m, a6, 0x00099768u);               /* 0x099760 move.l #$99768, (a6) */
            r->a[7] += 4u;                          /* 0x099766 rts */
            return 0;
        }
    }

    push_long(m, r, r->d[0]);                       /* 0x0997AC movem.l d0, -(a7) */
    wr32(m, a5 - 0x03EEu, rd32(m, a5 - 0x03EEu) | 0x40u); /* 0x0997B0..0x0997B8 */
    r->d[0] = rd32(m, r->a[7]);                     /* 0x0997BC movem.l (a7)+, d0 */
    r->a[7] += 4u;

    wr32(m, a6, 0x000997C8u);                       /* 0x0997C0 move.l #$997c8, (a6) */
    r->a[7] += 4u;                                  /* 0x0997C6 rts */
    return 0;
}
