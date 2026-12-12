/* ROM 0x0A6400: emit the four "quad" sprite entries through 0x02D644 (screen 0x128,
 * rows 0x124/0x128/0x12A/0x12C) and then age their scroll offsets by the per-frame
 * deltas at A2-0x58 / A2-0x5C (or reset them to 0x3000/0x800 when the counter hits 0).
 * D0 is live across the whole tail (every block reloads it), so it is tracked here. */
#include "gl_auto.h"

/* 0x0A640A..0x0A641E: build D0..D4 and call 0x02D644 (return address = ret). */
static void quad_emit(const f3mem_t *m, f3regs_t *r, uint32_t a2,
                      uint32_t ox, uint32_t oy, uint32_t oc,
                      uint32_t d3c, uint32_t ret)
{
    r->d[0] = rd32(m, a2 - ox);                     /* move.l -ox(a2),d0 */
    r->d[1] = rd32(m, a2 - oy);                     /* move.l -oy(a2),d1 */
    r->d[2] = 0x00000128u;                          /* move.w #$128,d2   */
    r->d[3] = d3c;                                  /* move.w #imm,d3    */
    r->d[4] = (uint32_t)rd16(m, a2 - oc);           /* move.w -oc(a2),d4 */
    push_long(m, r, ret);
    Gl_02D644(m, r);
}

/* 0x0A6496..: age one quad's offsets, or reset them when its counter is zero.
 * The ROM reloads D0 here (move.w -oc(a2),d0 / move.l -$58(a2),d0 /
 * move.l -$5c(a2),d0), so D0 must follow it exactly. */
static void quad_age(const f3mem_t *m, f3regs_t *r, uint32_t a2,
                     uint32_t oc, uint32_t ox, uint32_t oy)
{
    uint16_t c = rd16(m, a2 - oc);

    r->d[0] = (uint32_t)c;                          /* move.w -oc(a2),d0 (zero-extended) */
    if (c != 0u) {
        wr16(m, a2 - oc, (uint16_t)(c - 10u));      /* addi.w #$FFF6,-oc(a2) */
        r->d[0] = rd32(m, a2 - 0x58u);              /* move.l -$58(a2),d0 */
        wr32(m, a2 - ox, rd32(m, a2 - ox) - r->d[0]);   /* sub.l d0,-ox(a2) */
        r->d[0] = rd32(m, a2 - 0x5Cu);              /* move.l -$5c(a2),d0 */
        wr32(m, a2 - oy, rd32(m, a2 - oy) - r->d[0]);   /* sub.l d0,-oy(a2) */
    } else {
        wr32(m, a2 - ox, 0x00003000u);              /* move.l #$3000,-ox(a2) */
        wr32(m, a2 - oy, 0x00000800u);              /* move.l #$800, -oy(a2) */
    }
}

int Gl_0A6400(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t idx;

    /* 0x0A6400 lea.l $a7514,a1 */
    r->a[1] = 0x000A7514u;
    /* 0x0A6406 movea.l (a1,d6.w*4),a0 : pointer table entry (A0 is dead afterwards) */
    idx = (uint32_t)((int32_t)(int16_t)r->d[6] * 4);
    r->a[0] = rd32(m, r->a[1] + idx);

    /* 0x0A640A..0x0A641E : quad 0, row $124 (always emitted) */
    quad_emit(m, r, a2, 0x32u, 0x36u, 0x2Au, 0x00000124u, 0x000A6424u);

    /* 0x0A6424 move.w -$38(a2),d0 ; beq $a644a ; cmpi.w #$dc,d0 ; bhi $a6496 */
    if (rd16(m, a2 - 0x38u) != 0u && rd16(m, a2 - 0x38u) <= 0x00DCu)
        quad_emit(m, r, a2, 0x3Cu, 0x40u, 0x38u, 0x00000128u, 0x000A644Au);

    /* 0x0A644A move.w -$42(a2),d0 ; beq $a6496 ; cmpi.w #$dc,d0 ; bhi $a6496 */
    if (rd16(m, a2 - 0x42u) != 0u && rd16(m, a2 - 0x42u) <= 0x00DCu)
        quad_emit(m, r, a2, 0x46u, 0x4Au, 0x42u, 0x0000012Au, 0x000A6470u);

    /* 0x0A6470 move.w -$4C(a2),d0 ; beq $a6496 ; cmpi.w #$dc,d0 ; bhi $a6496 */
    if (rd16(m, a2 - 0x4Cu) != 0u && rd16(m, a2 - 0x4Cu) <= 0x00DCu)
        quad_emit(m, r, a2, 0x50u, 0x54u, 0x4Cu, 0x0000012Cu, 0x000A6496u);

    /* 0x0A6496..0x0A654E : age / reset the four quads (D0 tracks the tail) */
    quad_age(m, r, a2, 0x2Au, 0x32u, 0x36u);        /* 0x0A6496 */
    quad_age(m, r, a2, 0x38u, 0x3Cu, 0x40u);        /* 0x0A64C4 */
    quad_age(m, r, a2, 0x42u, 0x46u, 0x4Au);        /* 0x0A64F2 */
    quad_age(m, r, a2, 0x4Cu, 0x50u, 0x54u);        /* 0x0A6520 */

    /* 0x0A654E rts */
    r->a[7] = r->a[7] + 4u;
    return 0;
}
