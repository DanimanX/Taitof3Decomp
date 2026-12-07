/* ROM 0x00AF3E: index a ROM byte table with (D2>>4 & ~1) + ((D3+0x10)*4 & 0xFF80),
 * then return D0 = -byte[ptr] and D1 = byte[ptr+1] << 5 (word ops, high words kept). */
#include "gl_auto.h"

int Gl_00AF3E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint32_t d1;
    uint32_t d2 = r->d[2];
    uint32_t d3 = r->d[3];
    uint32_t a0 = r->a[0];

    /* 00AF3E  moveq #$10,d1  -> d1 = $10 (sign-extended byte) */
    d1 = 0x00000010u;

    /* 00AF40  add.w d1,d2 : low word only */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((d2 + d1) & 0xFFFFu);
    /* 00AF42  add.w d1,d3 : low word only */
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)((d3 + d1) & 0xFFFFu);
    /* 00AF44  add.w d3,d3 : d3 *= 2 (word) */
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)(((d3 & 0xFFFFu) * 2u) & 0xFFFFu);
    /* 00AF46  add.w d3,d3 : d3 *= 4 (word) */
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)(((d3 & 0xFFFFu) * 2u) & 0xFFFFu);
    /* 00AF48  andi.w #$ff80,d3 */
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)(d3 & 0xFF80u);

    /* 00AF4C  lsr.w #4,d2 : logical shift of the low word */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((d2 & 0xFFFFu) >> 4);
    /* 00AF4E  andi.w #$fffe,d2 */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)(d2 & 0xFFFEu);
    /* 00AF52  add.w d3,d2 */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((d2 + d3) & 0xFFFFu);

    /* 00AF54  adda.w d2,a0 : a0 += sign-extended word */
    a0 = a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d2;

    /* 00AF56  move.b (a0)+,d0 : low byte of d0 = byte, a0 += 1 */
    d0 = (d0 & 0xFFFFFF00u) | (uint32_t)rd8(m, a0);
    a0 = a0 + 1u;

    /* 00AF58  neg.b d0 : two's complement of the low byte only */
    d0 = (d0 & 0xFFFFFF00u) | (uint32_t)(uint8_t)(0u - (d0 & 0xFFu));

    /* 00AF5A  moveq #0,d1 */
    d1 = 0u;
    /* 00AF5C  move.b (a0),d1 : low byte of d1 = byte at the new a0 */
    d1 = (d1 & 0xFFFFFF00u) | (uint32_t)rd8(m, a0);
    /* 00AF5E  lsl.w #5,d1 : shift the low word left by 5 */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((d1 << 5) & 0xFFFFu);

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;
    r->a[7] = r->a[7] + 4u;   /* the rts pops the caller's PC */
    return 0;
}
