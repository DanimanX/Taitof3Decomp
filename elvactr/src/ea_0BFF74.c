/* ROM 0x0BFF74: predicate over the object at A4 — returns -1 (D0 = 0xFFFFFFFF)
 * only when A4+0x30 is non-negative, A4+0x108 is below 0x0B (signed) and
 * A4+0x38 is zero; every other path returns D0 = 0.
 *
 *   0BFF74  jsr   $0C2904        ; D0.w = 0xFFFF if word (A4+0x30) >= 0 else 0
 *   0BFF7A  beq.b $0BFF9A        ; >= 0 -> return 0
 *   0BFF7C  bra.b $0BFF86
 *   0BFF86  cmpi.w #$0B,(A4+0x108) ; signed
 *   0BFF8C  bge.b $0BFF9A        ; >= 0x0B -> return 0
 *   0BFF8E  jsr   $0C2A0C        ; D0.w = 0xFFFF if word (A4+0x38) == 0 else 0
 *   0BFF94  beq.b $0BFF9A        ; A4+0x38 != 0 -> return 0
 *   0BFF96  moveq #-1,D0 ; 0BFF98 rts
 *   0BFF9A  moveq #0,D0  ; 0BFF9C rts
 *
 * The bytes at 0x0BFF7E..0x0BFF84 (cmpi.w #2,(A4+0xB2) ; bne ret0) are the head
 * of a different entry and are skipped by the 0BFF7C bra here.
 *
 * Only D0 changes; A7 ends at entry SP + 4. */
#include "ea_auto.h"

/* ROM 0x0C2904: tst.w 0x30(A4) ; spl.b D0 ; ext.w D0 ; rts
 * SPL sets 0xFF when N is clear (word >= 0); ext.w then sign-extends the low
 * byte into the low word, so D0.w becomes 0xFFFF (>= 0) or 0x0000. The high
 * word of D0 is untouched. Pops its return address like rts. */
static void sub_0C2904(const f3mem_t *m, f3regs_t *r)
{
    int16_t v = (int16_t)rd16(m, r->a[4] + 0x30u);
    uint32_t b = (v >= 0) ? 0xFFu : 0x00u;      /* 0x0C2908 spl.b D0 */
    uint32_t d0 = (r->d[0] & 0xFFFFFF00u) | b;  /* low byte only */

    d0 = (d0 & 0xFFFF0000u) | (b ? 0xFFFFu : 0x0000u); /* 0x0C290A ext.w D0 */
    r->d[0] = d0;
    r->a[7] += 4u;                              /* 0x0C290C rts */
}

/* ROM 0x0C2A0C: tst.w 0x38(A4) ; seq.b D0 ; ext.w D0 ; rts
 * SEQ sets 0xFF when Z is set (word == 0), so D0.w is 0xFFFF when A4+0x38 is
 * zero and 0x0000 otherwise; the high word of D0 is untouched. */
static void sub_0C2A0C(const f3mem_t *m, f3regs_t *r)
{
    int16_t v = (int16_t)rd16(m, r->a[4] + 0x38u);
    uint32_t b = (v == 0) ? 0xFFu : 0x00u;      /* 0x0C2A10 seq.b D0 */
    uint32_t d0 = (r->d[0] & 0xFFFFFF00u) | b;  /* low byte only */

    d0 = (d0 & 0xFFFF0000u) | (b ? 0xFFFFu : 0x0000u); /* 0x0C2A12 ext.w D0 */
    r->d[0] = d0;
    r->a[7] += 4u;                              /* 0x0C2A14 rts */
}

int Ea_0BFF74(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];

    /* 0x0BFF74 jsr $0C2904 ; 0x0BFF7A beq.b $0BFF9A */
    push_long(m, r, 0x0BFF7Au);
    sub_0C2904(m, r);
    if ((uint16_t)r->d[0] == 0u) {
        r->d[0] = 0u;                           /* 0x0BFF9A moveq #0,D0 */
        r->sr = (uint16_t)((r->sr & ~0x000Fu) | 0x0004u);
        r->a[7] = sp + 4u;                      /* 0x0BFF9C rts */
        return 0;
    }

    /* 0x0BFF7C bra.b $0BFF86 */
    /* 0x0BFF86 cmpi.w #$0B,0x108(A4) ; 0x0BFF8C bge.b $0BFF9A */
    if ((int16_t)rd16(m, a4 + 0x108u) >= 0x0B) {
        r->d[0] = 0u;                           /* 0x0BFF9A moveq #0,D0 */
        r->sr = (uint16_t)((r->sr & ~0x000Fu) | 0x0004u);
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x0BFF8E jsr $0C2A0C ; 0x0BFF94 beq.b $0BFF9A */
    push_long(m, r, 0x0BFF94u);
    sub_0C2A0C(m, r);
    if ((uint16_t)r->d[0] == 0u) {
        r->d[0] = 0u;                           /* 0x0BFF9A moveq #0,D0 */
        r->sr = (uint16_t)((r->sr & ~0x000Fu) | 0x0004u);
        r->a[7] = sp + 4u;
        return 0;
    }

    r->d[0] = 0xFFFFFFFFu;                      /* 0x0BFF96 moveq #-1,D0 */
    r->sr = (uint16_t)((r->sr & ~0x000Fu) | 0x0008u);
    r->a[7] = sp + 4u;                          /* 0x0BFF98 rts */
    return 0;
}
