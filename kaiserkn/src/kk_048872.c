/* ROM 0x048872: select an animation frame and draw the three parts of the stage object. */
#include "kk_auto.h"

int Kk_048872(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t frame = (uint16_t)r->d[0] >> 8;                       /* 0x048872 lsr.w #8,d0 */
    r->d[0] = set_word(r->d[0], frame + rd16(m, a4 + 0x0Au));      /* 0x048874 add.w $a(a4),d0 */

    /* 0x048878 bra.w $48766 */
    r->d[6] = set_word(r->d[6], r->d[6] + 0xA0u);                 /* 0x048766 addi.w #$a0,d6 */
    r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 4u);       /* 0x04876A movem.w 4(a4),d2-d3/d5 */
    r->d[3] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 6u);
    r->d[5] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 8u);
    r->d[2] = set_word(r->d[2], r->d[2] - rd16(m, a5 - 0x7EC4u)); /* 0x048770 sub.w -$7ec4(a5),d2 */
    r->d[3] = set_word(r->d[3], r->d[3] - rd16(m, a5 - 0x7ECCu)); /* 0x048774 sub.w -$7ecc(a5),d3 */

    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x0Cu));             /* 0x048778 move.w $c(a4),d1 */
    r->d[4] = rd32(m, a4 + 0x0Eu);                                 /* 0x04877C move.l $e(a4),d4 */
    push_long(m, r, 0x048784u);                                   /* 0x048780 jsr $48798(pc) */
    if (Kk_048798(m, r) < 0) return -1;

    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x12u));             /* 0x048784 move.w $12(a4),d1 */
    r->d[4] = rd32(m, a4 + 0x14u);                                 /* 0x048788 move.l $14(a4),d4 */
    push_long(m, r, 0x048790u);                                   /* 0x04878C jsr $48798(pc) */
    if (Kk_048798(m, r) < 0) return -1;

    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x18u));             /* 0x048790 move.w $18(a4),d1 */
    r->d[4] = rd32(m, a4 + 0x1Au);                                 /* 0x048794 move.l $1a(a4),d4 */
    return Kk_048798(m, r);                                       /* 0x048798 fall through */
}
