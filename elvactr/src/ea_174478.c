/* ROM 0x174478: build a stack frame and forward two argument triples to the
 * 0x006FB4 and 0x0069F4 helpers (frame-relative arguments at a6-$40/$8/$C/$E/$12)
 * before dropping the arguments and unwinding.
 *
 *   174478  link.w  a6,#-$40
 *   17447C  pea.l   $12(a6) ; move.l $E(a6),-(SP) ; pea.l -$40(a6) ; jsr $6FB4
 *   17448E  move.w  $C(a6),-(SP) ; move.l $8(a6),-(SP) ; pea.l -$40(a6) ; jsr $69F4
 *   1744A0  lea.l   $16(a7),a7 ; unlk a6 ; rts
 *
 * A6 is restored from the frame; SP ends at entry SP + 4 (the rts pop).
 * D0 is left as 0x0069F4 leaves it. */
#include "ea_auto.h"

int Ea_174478(const f3mem_t *m, f3regs_t *r)
{
    uint32_t fp;

    /* 0x174478 link.w a6,#-$40 */
    push_long(m, r, r->a[6]);
    r->a[6] = r->a[7];
    fp = r->a[6];
    r->a[7] -= 0x40u;

    /* 0x17447C..0x174488: 0x6FB4(a6-$40, $E(a6), $12(a6)) */
    push_long(m, r, r->a[6] + 0x12u);
    push_long(m, r, rd32(m, r->a[6] + 0x0Eu));
    push_long(m, r, r->a[6] - 0x40u);
    push_long(m, r, 0x17448Eu);
    Ea_006FB4(m, r);

    /* 0x17448E..0x17449A: 0x69F4(a6-$40, $8(a6), (word)$C(a6)) */
    push_word(m, r, rd16(m, r->a[6] + 0x0Cu));
    push_long(m, r, rd32(m, r->a[6] + 0x08u));
    push_long(m, r, r->a[6] - 0x40u);
    push_long(m, r, 0x1744A0u);
    Ea_0069F4(m, r);

    /* 0x1744A0 lea.l $16(a7),a7 ; 0x1744A4 unlk a6: A7 = A6 (the frame
     * pointer both callees preserve), then A6 comes back off the frame. */
    r->a[6] = rd32(m, fp);
    r->a[7] = fp + 4u;

    r->a[7] += 4u;                               /* 0x1744A6 rts */
    return 0;
}
