/* ROM 0x03B91E: set sprite script 0x3BA8B, select direction-indexed table entry from A4+0x40 + 0x80 into A4+0x64, and tail-call 0x03B7C6. */
#include "gl_auto.h"

int Gl_03B91E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint8_t b0;

    wr32(m, a4 + 0x60u, 0x0003BA8Bu);                  /* 0x03B91E move.l #$3ba8b,$60(a4) */
    b0 = (uint8_t)(rd8(m, a4 + 0x40u) + 0x80u);        /* 0x03B926..0x03B92A move.b $40(a4),d0 ; addi.b #$80,d0 */
    b0 = (uint8_t)(b0 + 0x10u) >> 3;                   /* 0x03B92E bra.b $3b954 ; 0x03B954..0x03B958 addi.b #$10,d0 ; lsr.b #$3,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(b0 & 0x1Cu)); /* 0x03B95A andi.w #$1c,d0 */
    wr32(m, a4 + 0x64u,
         rd32(m, 0x0003B54Cu + (uint32_t)(int16_t)(uint16_t)r->d[0]));
                                                       /* 0x03B95E move.l $3b54c(pc,d0.w),$64(a4) */
    return Gl_03B7C6(m, r);                            /* 0x03B966 bra.w $3b7c6 */
}
