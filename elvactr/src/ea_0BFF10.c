/* ROM 0x0BFF10: state handler — called as `jsr ([a3])` from the 0x0BFB50
 * dispatcher with A4 = the object. A boolean predicate: it asks 0x0C2904 for
 * the plus-flag of the word at A4+0x30, returns 0 when that word is NEGATIVE,
 * then gates on A4+0xB2 == 1 and A4+0x108 < 11 (signed) and finally tail-jumps
 * into 0x0C2A16, which returns the plus-flag of A4+0x38 in D0:
 *
 *   0BFF10  jsr $c2904.l            ; tst.w $30(a4) ; spl.b d0 ; ext.w d0 ; rts
 *   0BFF16  beq.w 0BFF9A            ; Z from that ext.w -> D0 word == 0
 *   0BFF1A  cmpi.w #1,A4+$B2 ; bne.b 0BFF9A
 *   0BFF22  cmpi.w #$B,A4+$108 ; bge.b 0BFF9A      (bge: signed)
 *   0BFF2A  jmp $c2a16.l            ; tst.w $38(a4) ; spl.b d0 ; ext.w d0 ; rts
 *   0BFF9A  moveq #0,D0 ; rts      (epilogue shared with the neighbours)
 *
 * Only D0 and SP (rts pops the return address) differ from entry. */
#include "ea_auto.h"

int Ea_0BFF10(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t d0;
    uint16_t w;

    /* 0x0BFF10 jsr $c2904.l — pushes 0x0BFF16 as the return address. */
    push_long(m, r, 0x0BFF16u);
    Ea_0C2904(m, r);                              /* D0.w = A4+0x30 plus-flag */
    d0 = r->d[0];

    /* 0x0BFF16 beq.w 0x0BFF9A. 0x0C2904 ends in ext.w D0, so Z == 1 exactly
     * when its result word is zero (the probe word at A4+0x30 was negative). */
    if ((d0 & 0xFFFFu) == 0u) {
        r->d[0] = 0u;                             /* 0x0BFF9A moveq #0,D0 */
        r->sr = (uint16_t)((r->sr & ~0x000Fu) | 0x0004u);
        r->a[7] = sp + 4u;                        /* rts */
        return 0;
    }

    /* 0x0BFF1A cmpi.w #1,A4+$B2 ; 0x0BFF20 bne.b 0x0BFF9A */
    if (rd16(m, a4 + 0x00B2u) != 1u) {
        r->d[0] = 0u;                             /* 0x0BFF9A */
        r->sr = (uint16_t)((r->sr & ~0x000Fu) | 0x0004u);
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x0BFF22 cmpi.w #$B,A4+$108 ; 0x0BFF28 bge.b 0x0BFF9A (signed) */
    if ((int16_t)rd16(m, a4 + 0x0108u) >= 0xB) {
        r->d[0] = 0u;                             /* 0x0BFF9A */
        r->sr = (uint16_t)((r->sr & ~0x000Fu) | 0x0004u);
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x0BFF2A jmp $c2a16.l — 0x0C2A16: tst.w $38(a4) ; spl.b d0 ; ext.w d0 ; rts.
     * spl sets the low byte on PL (N == 0) and clears it on MI; ext.w then
     * sign-extends that byte into the low word and leaves the high word. */
    w = rd16(m, a4 + 0x0038u);                    /* 0x0C2A16 tst.w $38(a4) */
    d0 = (d0 & 0xFFFFFF00u) | ((w & 0x8000u) ? 0x00u : 0xFFu); /* spl.b d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(int16_t)(int8_t)(d0 & 0xFFu); /* ext.w */
    r->d[0] = d0;
    r->sr = (uint16_t)((r->sr & ~0x000Fu) | ((w & 0x8000u) ? 0x0004u : 0x0008u));
    r->a[7] = sp + 4u;                            /* 0x0C2A16 rts */
    return 0;
}
