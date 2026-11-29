/* ROM 0x1555AA: build a screen-space X/Y pair from the A4 object's word
 * fields +0xDA/+0xDC, add the shake deltas selected by the bits of
 * A5+0x376A, bias them by A5+0x1BC6 and hand them (with the long buffer
 * pointer A5+0x4A68) to the helper at 0x1503C6; then clear the pending
 * word at A5+0x4DBC.
 *
 *   1555AA  move.w $46(a4),d3   (loaded, then thrown away by moveq)
 *   1555AE  move.w $4a(a4),d4
 *   1555B2  move.w $da(a4),d0 ; move.w $dc(a4),d2
 *   1555BA  moveq #0,d3
 *   1555BC  d1 = word A5+0x376A ; bits 1/2/3 pick A5+0x376C/0x376E/0x3770
 *   1555E4  add.w d3,d0 ; add.w d3,d2 ; sub.w A5+0x1bc6 from both
 *   1555F0  subq.w #2,d0 ; addq.w #4,d2
 *   1555F4  a0 = A5+0x4a68 ; a1 = long A4+0xd6 ; d1 = word a1+2
 *   155600  push d1.w, d2.w, d0.w, a0.l ; jsr 0x1503C6 ; sp += 10
 *   155612  word A5+0x4dbc = 0 ; rts
 *
 * Nothing is saved (no movem), so every register the caller sees is the one
 * the callee leaves behind. */
#include "ea_auto.h"

int Ea_1555AA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t a0, a1;
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t d3 = r->d[3], d4 = r->d[4];

    d3 = set_word(d3, rd16(m, a4 + 0x46u));        /* 0x1555AA (dead store) */
    d4 = set_word(d4, rd16(m, a4 + 0x4Au));        /* 0x1555AE */
    d0 = set_word(d0, rd16(m, a4 + 0xDAu));        /* 0x1555B2 */
    d2 = set_word(d2, rd16(m, a4 + 0xDCu));        /* 0x1555B6 */
    d3 = 0u;                                       /* 0x1555BA moveq #0,d3 */

    d1 = set_word(d1, rd16(m, a5 + 0x376Au));      /* 0x1555BC */
    if (d1 & 0x02u)                                /* 0x1555C0 btst #1,d1 */
        d3 = set_word(d3, rd16(m, a5 + 0x376Cu));  /* 0x1555C8 */
    if (d1 & 0x04u)                                /* 0x1555CC btst #2,d1 */
        d3 = set_word(d3, (uint16_t)(d3 + rd16(m, a5 + 0x376Eu))); /* 0x1555D4 */
    if (d1 & 0x08u)                                /* 0x1555D8 btst #3,d1 */
        d3 = set_word(d3, (uint16_t)(d3 + rd16(m, a5 + 0x3770u))); /* 0x1555E0 */

    d0 = set_word(d0, (uint16_t)(d0 + d3));        /* 0x1555E4 add.w d3,d0 */
    d2 = set_word(d2, (uint16_t)(d2 + d3));        /* 0x1555E6 add.w d3,d2 */
    d0 = set_word(d0, (uint16_t)(d0 - rd16(m, a5 + 0x1BC6u))); /* 0x1555E8 */
    d2 = set_word(d2, (uint16_t)(d2 - rd16(m, a5 + 0x1BC6u))); /* 0x1555EC */
    d0 = set_word(d0, (uint16_t)(d0 - 2u));        /* 0x1555F0 subq.w #2,d0 */
    d2 = set_word(d2, (uint16_t)(d2 + 4u));        /* 0x1555F2 addq.w #4,d2 */

    a0 = a5 + 0x4A68u;                             /* 0x1555F4 lea $4a68(a5),a0 */
    a1 = rd32(m, a4 + 0xD6u);                      /* 0x1555F8 movea.l $d6(a4),a1 */
    d1 = set_word(d1, rd16(m, a1 + 2u));           /* 0x1555FC move.w $2(a1),d1 */

    r->d[0] = d0;                                  /* live at the call */
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->a[0] = a0;
    r->a[1] = a1;

    push_word(m, r, (uint16_t)d1);                 /* 0x155600 */
    push_word(m, r, (uint16_t)d2);                 /* 0x155602 */
    push_word(m, r, (uint16_t)d0);                 /* 0x155604 */
    push_long(m, r, a0);                           /* 0x155606 */
    push_long(m, r, 0x15560Eu);                    /* 0x155608 jsr $1503c6 */
    Ea_1503C6(m, r);

    r->a[7] += 0x0Au;                              /* 0x15560E lea $a(a7),a7 */
    wr16(m, a5 + 0x4DBCu, 0u);                     /* 0x155612 */

    r->a[7] = sp + 4u;                             /* 0x155618 rts pops the caller PC */
    return 0;
}
