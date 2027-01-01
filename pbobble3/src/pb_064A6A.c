/* ROM 0x064A6A: sum object A4 coordinates/offsets into A5-0x9BE/-0x9BC and A4+0xAC into A5-0x9C0, then call 0x0B96AE (ROM data). */
#include "pb_auto.h"

int Pb_064A6A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t d0w, d1w;

    switch (r->pc) {
    case 0x00064AA2u:
        r->pc = rd32(m, r->a[7]);                   /* 0x064AA2 rts */
        r->a[7] += 4u;
        return 0;
    default:
        break;
    }

    wr16(m, a5 - 0x09BEu, rd16(m, a4 + 0x46u));     /* 0x064A6A move.w $46(a4), -$9be(a5) */
    wr16(m, a5 - 0x09BCu, rd16(m, a4 + 0x4Au));     /* 0x064A70 move.w $4a(a4), -$9bc(a5) */
    d0w = rd16(m, a4 + 0x52u);                      /* 0x064A76 move.w $52(a4), d0 */
    d1w = rd16(m, a4 + 0x54u);                      /* 0x064A7A move.w $54(a4), d1 */
    wr16(m, a5 - 0x09BEu, (uint16_t)(rd16(m, a5 - 0x09BEu) + d0w)); /* 0x064A7E add.w d0, -$9be(a5) */
    wr16(m, a5 - 0x09BCu, (uint16_t)(rd16(m, a5 - 0x09BCu) + d1w)); /* 0x064A82 add.w d1, -$9bc(a5) */
    d0w = rd16(m, a4 + 0xA8u);                      /* 0x064A86 move.w $a8(a4), d0 */
    wr16(m, a5 - 0x09BEu, (uint16_t)(rd16(m, a5 - 0x09BEu) + d0w)); /* 0x064A8A add.w d0, -$9be(a5) */
    d0w = rd16(m, a4 + 0xAAu);                      /* 0x064A8E move.w $aa(a4), d0 */
    wr16(m, a5 - 0x09BCu, (uint16_t)(rd16(m, a5 - 0x09BCu) + d0w)); /* 0x064A92 add.w d0, -$9bc(a5) */
    wr16(m, a5 - 0x09C0u, rd16(m, a4 + 0xACu));     /* 0x064A96 move.w $ac(a4), -$9c0(a5) */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    push_long(m, r, 0x00064AA2u);                   /* 0x064A9C jsr $b96ae.l (ROM data) */
    r->pc = 0x000B96AEu;
    return 0;
}
