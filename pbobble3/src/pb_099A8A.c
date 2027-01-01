/* ROM 0x099A8A: draw symmetric sprite pair (0x0002319C) around A4 position (A4+8, A4+0xC) using Pb_002A70. */
#include "pb_auto.h"

static int draw_pair_sprite(const f3mem_t *m, f3regs_t *r, uint16_t x, uint16_t y, uint16_t pal, uint32_t ret_pc)
{
    int rc;

    push_word(m, r, 0u);
    push_word(m, r, pal);
    push_word(m, r, y);
    push_word(m, r, x);
    push_word(m, r, 0u);
    push_long(m, r, 0x0002319Cu);
    push_long(m, r, ret_pc);
    if ((rc = Pb_002A70(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 14u;
    return 0;
}

int Pb_099A8A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t flags;
    int rc;

    r->d[7] = set_word(r->d[7], rd16(m, a4 + 0x22u)); /* 0x099A8A move.w $22(a4), d7 */
    push_long(m, r, r->d[0]);                       /* 0x099A8E movem.l d0, -(a7) */
    flags = rd32(m, a5 - 0x3EEu);                   /* 0x099A92 move.l -$3ee(a5), d0 */
    r->d[0] = rd32(m, r->a[7]);                     /* 0x099A9A movem.l (a7)+, d0 */
    r->a[7] += 4u;
    if ((flags & 0x08u) != 0u) {                    /* 0x099A96..0x099A9E btst #$3, d0 ; beq.b $99aa4 */
        r->d[7] = set_word(r->d[7], 0x014Fu);       /* 0x099AA0 move.w #$14f, d7 */
    }

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x08u)); /* 0x099AA4 move.w $8(a4), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x0Cu)); /* 0x099AA8 move.w $c(a4), d1 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[0]); /* 0x099AAC move.w d0, d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[1]); /* 0x099AAE move.w d1, d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - 0x0010u)); /* 0x099AB0 subi.w #$10, d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - 0x0010u)); /* 0x099AB4 subi.w #$10, d3 */

    if ((rc = draw_pair_sprite(m, r, (uint16_t)r->d[2], (uint16_t)r->d[3], (uint16_t)r->d[7], 0x00099AD2u)) < 0) { /* 0x099AB8..0x099AD2 */
        return rc;
    }

    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0])); /* 0x099AD6 neg.w d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(0u - (uint16_t)r->d[1])); /* 0x099AD8 neg.w d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x0140u)); /* 0x099ADA addi.w #$140, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + 0x00E8u)); /* 0x099ADE addi.w #$e8, d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x0010u)); /* 0x099AE2 subi.w #$10, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 0x0010u)); /* 0x099AE6 subi.w #$10, d1 */

    if ((rc = draw_pair_sprite(m, r, (uint16_t)r->d[0], (uint16_t)r->d[1], (uint16_t)r->d[7], 0x00099B04u)) < 0) { /* 0x099AEA..0x099B04 */
        return rc;
    }

    r->a[7] += 4u;                                  /* 0x099B08 rts */
    return 0;
}
