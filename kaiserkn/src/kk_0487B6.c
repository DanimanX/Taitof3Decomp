/* ROM 0x0487B6: load object descriptor A4 = *(A2 - 8), transform world coords (A4+4/+6) relative to scroll (A5-0x7EC4/-0x7ECC), and draw two parallax sprite layers via Kk_048798. */
#include "kk_auto.h"

int Kk_0487B6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a4 = rd32(m, a2 - 8u);                                /* 0x0487B6 movea.l -$8(a2),a4 */
    uint16_t d2w, d3w;

    r->a[4] = a4;
    r->d[6] = set_word(r->d[6], 0x00A0u);                          /* 0x0487BA move.w #$a0,d6 */
    r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 4u);        /* 0x0487BE movem.w $4(a4),d2-d3/d5 */
    r->d[3] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 6u);
    r->d[5] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 8u);
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0Au));              /* 0x0487C4 move.w $a(a4),d0 */

    d2w = (uint16_t)((uint16_t)r->d[2] - rd16(m, a5 - 0x7EC4u));   /* 0x0487C8 sub.w -$7ec4(a5),d2 */
    r->d[2] = set_word(r->d[2], d2w);
    d3w = (uint16_t)((uint16_t)r->d[3] - rd16(m, a5 - 0x7ECCu));   /* 0x0487CC sub.w -$7ecc(a5),d3 */
    r->d[3] = set_word(r->d[3], d3w);

    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x12u));              /* 0x0487D0 move.w $12(a4),d1 */
    r->d[4] = rd32(m, a4 + 0x14u);                                 /* 0x0487D4 move.l $14(a4),d4 */
    push_long(m, r, 0x000487DCu);                                  /* 0x0487D8 jsr $48798(pc) */
    if (Kk_048798(m, r) < 0) {
        return -1;
    }

    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x18u));              /* 0x0487DC move.w $18(a4),d1 */
    r->d[4] = rd32(m, a4 + 0x1Au);                                 /* 0x0487E0 move.l $1a(a4),d4 */
    return Kk_048798(m, r);                                        /* 0x0487E4 bra.b $48798 */
}
