/* ROM 0x09F772: draw sprite at (A4+8, A4+0xC) using descriptor at A4+0x1C and palette at A4+0x22 via Pb_08A5E2 (plus $9F7C0 state-init thunk). */
#include "pb_auto.h"

int Pb_09F772(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t a0;
    uint16_t d0w, d1w, d2w;
    int rc;

    switch (r->pc) {
    case 0x0009F7C0u:
        goto L_09F7C0;
    default:
        break;
    }

    d0w = rd16(m, a4 + 8u);                         /* 0x09F772 move.w $8(a4), d0 */
    d1w = rd16(m, a4 + 0x0Cu);                      /* 0x09F776 move.w $c(a4), d1 */
    a0 = rd32(m, a4 + 0x1Cu);                       /* 0x09F77A movea.l $1c(a4), a0 */

    d2w = (uint16_t)rd8(m, a0);                     /* 0x09F77E..0x09F780 moveq #$0, d2 ; move.b (a0), d2 */
    d2w = (uint16_t)(d2w + 1u);                     /* 0x09F782 addq.w #$1, d2 */
    d2w <<= 4;                                      /* 0x09F784 lsl.w #$4, d2 */
    d1w = (uint16_t)(d1w - d2w);                    /* 0x09F786 sub.w d2, d1 */

    d2w = (uint16_t)rd8(m, a0 + 1u);                /* 0x09F788..0x09F78A moveq #$0, d2 ; move.b $1(a0), d2 */
    d2w = (uint16_t)(d2w + 1u);                     /* 0x09F78E addq.w #$1, d2 */
    d2w <<= 3;                                      /* 0x09F790 lsl.w #$3, d2 */
    d0w = (uint16_t)(d0w - d2w);                    /* 0x09F792 sub.w d2, d0 */

    d2w = rd16(m, a5 + 0x30FAu);                    /* 0x09F794 move.w $30fa(a5), d2 */
    d2w &= 1u;                                      /* 0x09F798 andi.w #$1, d2 */
    d2w ^= 1u;                                      /* 0x09F79C eori.w #$1, d2 */

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = (uint32_t)d2w;
    r->a[0] = a0;

    push_word(m, r, 0x0008u);                       /* 0x09F7A0 move.w #$8, -(a7) */
    push_word(m, r, rd16(m, a4 + 0x22u));           /* 0x09F7A4 move.w $22(a4), -(a7) */
    push_word(m, r, d2w);                           /* 0x09F7A8 move.w d2, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x09F7AA move.w #$0, -(a7) */
    push_word(m, r, d1w);                           /* 0x09F7AE move.w d1, -(a7) */
    push_word(m, r, d0w);                           /* 0x09F7B0 move.w d0, -(a7) */
    push_long(m, r, a0);                            /* 0x09F7B2 move.l a0, -(a7) */
    push_long(m, r, 0x0009F7BAu);                   /* 0x09F7B4 jsr $8a5e2.l */
    if ((rc = Pb_08A5E2(m, r)) < 0) {
        return rc;
    }

    r->a[7] += 16u;                                 /* 0x09F7BA lea.l $10(a7), a7 */
    r->a[7] += 4u;                                  /* 0x09F7BE rts */
    return 0;

L_09F7C0:
    wr32(m, r->a[6], 0x0009F7C8u);                  /* 0x09F7C0 move.l #$9f7c8, (a6) */
    r->pc = rd32(m, r->a[7]);                       /* 0x09F7C6 rts */
    r->a[7] += 4u;
    return 0;
}
