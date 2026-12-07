/* ROM 0x00AF1E: derive a byte offset from D2/D3, add it to A0, then load two
 * bytes from that address: D0 = -byte0, D1 = byte1 << 4. */
#include "gl_auto.h"

int Gl_00AF1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint32_t d2 = r->d[2];
    uint32_t d3 = r->d[3];
    uint32_t a0 = r->a[0];
    uint32_t sp = r->a[7];
    uint32_t b;

    /* 0x00AF1E addq.w #$8, d2 */
    d2 = (d2 & 0xFFFF0000u) | ((d2 + 8u) & 0xFFFFu);
    /* 0x00AF20 addq.w #$8, d3 */
    d3 = (d3 & 0xFFFF0000u) | ((d3 + 8u) & 0xFFFFu);
    /* 0x00AF22 lsl.w #$3, d3 */
    d3 = (d3 & 0xFFFF0000u) | ((d3 << 3) & 0xFFFFu);
    /* 0x00AF24 andi.w #$ff80, d3 */
    d3 = (d3 & 0xFFFF0000u) | (d3 & 0xFF80u);
    /* 0x00AF28 lsr.w #$3, d2 */
    d2 = (d2 & 0xFFFF0000u) | ((d2 >> 3) & 0xFFFFu);
    /* 0x00AF2A andi.w #$fffe, d2 */
    d2 = (d2 & 0xFFFF0000u) | (d2 & 0xFFFEu);
    /* 0x00AF2E add.w d3, d2 */
    d2 = (d2 & 0xFFFF0000u) | ((d2 + d3) & 0xFFFFu);
    /* 0x00AF30 adda.w d2, a0 (sign-extend low word of D2) */
    a0 += (uint32_t)(int32_t)(int16_t)(d2 & 0xFFFFu);
    /* 0x00AF32 move.b (a0)+, d0 */
    b = rd8(m, a0);
    a0 += 1u;
    d0 = (d0 & 0xFFFFFF00u) | b;
    /* 0x00AF34 neg.b d0 (negate low byte only) */
    d0 = (d0 & 0xFFFFFF00u) | ((0x100u - (d0 & 0xFFu)) & 0xFFu);
    /* 0x00AF36 moveq #$0, d1 */
    r->d[1] = 0u;
    /* 0x00AF38 move.b (a0), d1 */
    b = rd8(m, a0);
    r->d[1] = b;
    /* 0x00AF3A lsl.w #$4, d1 */
    r->d[1] = (r->d[1] << 4) & 0xFFFFu;
    /* 0x00AF3C rts */
    r->d[0] = d0;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;
    r->a[7] = sp + 4u;
    return 0;
}
