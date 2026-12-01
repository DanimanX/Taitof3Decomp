/* ROM 0x0C2ECC: resolve the object's frame origins for groups 2 and 3
 * (Ea_0BFA46), keep the pair with the smaller signed X, then add the
 * object's +0xA0/+0xA4 offsets and store the result as the absolute
 * target position in the object's +0x82C/+0x82E words.
 *
 *   0C2ECC  probe (template = long +0x9C, index 2, mirror = word +0x6A)
 *           -> D2 = X, D3 = Y
 *   0C2EE4  probe (template = long +0x9C, index 3, mirror = word +0x6A)
 *           -> D0 = X, D1 = Y
 *   0C2EFC  cmp.w D2,D0 ; bge keep: else swap the pairs (D2<->D0, D3<->D1)
 *   0C2F04  tst.w +0x6A ; beq: if set, swap the pairs back
 *   0C2F0E  D1 -= 4 (word) ; D0 += word +0xA0 ; D1 += word +0xA4 (word)
 *   0C2F18  word +0x82C = D0, word +0x82E = D1 ; rts
 *
 * The callee pops its own 8 argument bytes and leaves the two answer words
 * in the long-argument slot, so after it returns SP points at that slot. */
#include "ea_auto.h"

int Ea_0C2ECC(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t t;

    /* 0x0C2ECC..0x0C2ED8: frame probe for group 2 */
    push_word(m, r, rd16(m, a4 + 0x006Au));          /* 0x0C2ECC move.w $6a(a4),-(a7) */
    push_word(m, r, 2u);                             /* 0x0C2ED0 move.w #$2,-(a7) */
    push_long(m, r, rd32(m, a4 + 0x009Cu));          /* 0x0C2ED4 move.l $9c(a4),-(a7) */
    push_long(m, r, 0x0C2EDEu);                      /* 0x0C2ED8 jsr $bfa46 */
    Ea_0BFA46(m, r);
    r->d[2] = set_word(r->d[2], rd16(m, r->a[7]));       /* 0x0C2EDE move.w (a7)+,d2 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[7] + 2u));  /* 0x0C2EE0 move.w (a7)+,d3 */
    r->a[7] += 8u;                                   /* 0x0C2EE2 addq.w #$4,a7 */

    /* 0x0C2EE4..0x0C2EF0: frame probe for group 3 */
    push_word(m, r, rd16(m, a4 + 0x006Au));          /* 0x0C2EE4 move.w $6a(a4),-(a7) */
    push_word(m, r, 3u);                             /* 0x0C2EE8 move.w #$3,-(a7) */
    push_long(m, r, rd32(m, a4 + 0x009Cu));          /* 0x0C2EEC move.l $9c(a4),-(a7) */
    push_long(m, r, 0x0C2EF6u);                      /* 0x0C2EF0 jsr $bfa46 */
    Ea_0BFA46(m, r);
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));       /* 0x0C2EF6 move.w (a7)+,d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[7] + 2u));  /* 0x0C2EF8 move.w (a7)+,d1 */
    r->a[7] += 8u;                                   /* 0x0C2EFA addq.w #$4,a7 */

    /* 0x0C2EFC: keep the pair with the smaller signed X (ties keep pair 2) */
    if ((int16_t)(uint16_t)r->d[0] < (int16_t)(uint16_t)r->d[2]) { /* cmp.w d2,d0 ; bge */
        t = r->d[2]; r->d[2] = r->d[0]; r->d[0] = t; /* 0x0C2F00 exg.l d2,d0 */
        t = r->d[3]; r->d[3] = r->d[1]; r->d[1] = t; /* 0x0C2F02 exg.l d3,d1 */
    }

    /* 0x0C2F04: the +0x6A flag forces pair 3 */
    if (rd16(m, a4 + 0x006Au) != 0u) {               /* tst.w $6a(a4) ; beq 0x0C2F0E */
        t = r->d[2]; r->d[2] = r->d[0]; r->d[0] = t; /* 0x0C2F0A exg.l d2,d0 */
        t = r->d[3]; r->d[3] = r->d[1]; r->d[1] = t; /* 0x0C2F0C exg.l d3,d1 */
    }

    /* 0x0C2F0E..0x0C2F14: vertical tweak and the object's frame offsets */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 4u));              /* subq.w #$4,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a4 + 0x00A0u))); /* add.w $a0(a4),d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + rd16(m, a4 + 0x00A4u))); /* add.w $a4(a4),d1 */

    wr16(m, a4 + 0x082Cu, (uint16_t)r->d[0]);        /* 0x0C2F18 move.w d0,$82c(a4) */
    wr16(m, a4 + 0x082Eu, (uint16_t)r->d[1]);        /* 0x0C2F1C move.w d1,$82e(a4) */
    {
        uint16_t w = (uint16_t)r->d[1];
        r->sr = (uint16_t)((r->sr & ~0x000Fu) | ((w & 0x8000u) ? 0x0008u : 0u) | (w == 0u ? 0x0004u : 0u));
    }

    r->a[7] += 4u;                                   /* 0x0C2F20 rts */
    return 0;
}
