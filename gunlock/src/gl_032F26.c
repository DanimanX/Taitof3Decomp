/* ROM 0x032F26: build a sprite/command buffer at A0 (growing downward)
 * with 8 fixed-command/parameter-word pairs sourced from A4, followed by
 * a trailer of D5|0x800, D1, D4, and a final A4 word. */
#include "gl_auto.h"

int Gl_032F26(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint32_t d1 = r->d[1];
    uint32_t d4 = r->d[4];
    uint32_t d5 = r->d[5];
    uint16_t v;

    /* 0x032F26: subq.l #$8, a0 */
    a0 -= 8u;
    /* 0x032F28: move.w #$7400, (a0) */
    wr16(m, a0, 0x7400u);

    /* 0x032F2C: subq.l #$8, a0 */
    a0 -= 8u;
    /* 0x032F2E: move.w -(a4), (a0) */
    a4 -= 2u;
    v = rd16(m, a4);
    wr16(m, a0, v);

    /* 0x032F30: subq.l #$8, a0 */
    a0 -= 8u;
    /* 0x032F32: move.w #$7c00, (a0) */
    wr16(m, a0, 0x7c00u);

    /* 0x032F36: subq.l #$8, a0 */
    a0 -= 8u;
    /* 0x032F38: move.w -(a4), (a0) */
    a4 -= 2u;
    v = rd16(m, a4);
    wr16(m, a0, v);

    /* 0x032F3A: subq.l #$8, a0 */
    a0 -= 8u;
    /* 0x032F3C: move.w #$cc00, (a0) */
    wr16(m, a0, 0xcc00u);

    /* 0x032F40: subq.l #$8, a0 */
    a0 -= 8u;
    /* 0x032F42: move.w -(a4), (a0) */
    a4 -= 2u;
    v = rd16(m, a4);
    wr16(m, a0, v);

    /* 0x032F44: subq.l #$8, a0 */
    a0 -= 8u;
    /* 0x032F46: move.w #$7c00, (a0) */
    wr16(m, a0, 0x7c00u);

    /* 0x032F4A: subq.l #$8, a0 */
    a0 -= 8u;
    /* 0x032F4C: move.w -(a4), (a0) */
    a4 -= 2u;
    v = rd16(m, a4);
    wr16(m, a0, v);

    /* 0x032F4E: subq.l #$8, a0 */
    a0 -= 8u;
    /* 0x032F50: move.w #$7c00, (a0) */
    wr16(m, a0, 0x7c00u);

    /* 0x032F54: subq.l #$8, a0 */
    a0 -= 8u;
    /* 0x032F56: move.w -(a4), (a0) */
    a4 -= 2u;
    v = rd16(m, a4);
    wr16(m, a0, v);

    /* 0x032F58: subq.l #$8, a0 */
    a0 -= 8u;
    /* 0x032F5A: move.w #$cc00, (a0) */
    wr16(m, a0, 0xcc00u);

    /* 0x032F5E: subq.l #$8, a0 */
    a0 -= 8u;
    /* 0x032F60: move.w -(a4), (a0) */
    a4 -= 2u;
    v = rd16(m, a4);
    wr16(m, a0, v);

    /* 0x032F62: subq.l #$8, a0 */
    a0 -= 8u;
    /* 0x032F64: move.w #$7c00, (a0) */
    wr16(m, a0, 0x7c00u);

    /* 0x032F68: subq.l #$8, a0 */
    a0 -= 8u;
    /* 0x032F6A: move.w -(a4), (a0) */
    a4 -= 2u;
    v = rd16(m, a4);
    wr16(m, a0, v);

    /* 0x032F6C: subq.l #$8, a0 */
    a0 -= 8u;
    /* 0x032F6E: move.w #$7c00, (a0) */
    wr16(m, a0, 0x7c00u);

    /* 0x032F72: subq.l #$8, a0 */
    a0 -= 8u;
    /* 0x032F74: move.w -(a4), (a0) */
    a4 -= 2u;
    v = rd16(m, a4);
    wr16(m, a0, v);

    /* 0x032F76: subq.l #$8, a0 */
    a0 -= 8u;
    /* 0x032F78: ori.w #$800, d5 */
    d5 = (d5 & 0xFFFF0000u) | (uint16_t)(d5 | 0x0800u);
    /* 0x032F7C: move.w d5, (a0) */
    wr16(m, a0, (uint16_t)d5);

    /* 0x032F7E: move.l d1, -(a0) */
    a0 -= 4u;
    wr32(m, a0, d1);

    /* 0x032F80: move.w d4, -(a0) */
    a0 -= 2u;
    wr16(m, a0, (uint16_t)d4);

    /* 0x032F82: move.w -(a4), -(a0) */
    a4 -= 2u;
    a0 -= 2u;
    v = rd16(m, a4);
    wr16(m, a0, v);

    /* 0x032F84: rts — pop return address */
    r->a[0] = a0;
    r->a[4] = a4;
    r->d[5] = d5;
    r->a[7] = r->a[7] + 4u;

    return 0;
}
