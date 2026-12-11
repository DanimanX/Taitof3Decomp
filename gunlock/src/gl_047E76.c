/* ROM 0x047E76: Scale sprite-script index D6 by 16 and extract upper nibble of (D5+8)&0xFF, then tail-jump via 0x047EAE. */
#include "gl_auto.h"

/* 0x047EAE: multiply D6 by 6, fold high D3 flags into tint/size word, advance A0 by D6, and jump to (A3+0x0C). */
static int tail_47EAE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t target;

    r->d[3] = set_word(r->d[3], (uint16_t)r->d[6]);                      /* 0x047EAE move.w d6,d3 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] << 2));     /* 0x047EB0 lsl.w #2,d6 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] * 2u));     /* 0x047EB2 add.w d3,d3 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + (uint16_t)r->d[3])); /* 0x047EB4 add.w d3,d6 */

    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);                         /* 0x047EB6 swap d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] & 0x00C0u));          /* 0x047EB8 andi.w #$c0,d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x0012u)); /* 0x047EBC addi.w #$12,d3 */

    r->a[0] = rd32(m, a3 + 0x08u);                                       /* 0x047EC0 movea.l $8(a3),a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)(r->d[6] & 0xFFFFu);          /* 0x047EC4 adda.w d6,a0 */
    target = rd32(m, a3 + 0x0Cu);                                        /* 0x047EC6 movea.l $c(a3),a3 */
    r->a[3] = target;
    if (target == 0x00029BD8u)                                           /* 0x047ECA jmp (a3) */
        return Gl_029BD8(m, r);
    return -1;
}

int Gl_047E76(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d5 = (uint16_t)r->d[5];
    uint16_t d6 = (uint16_t)r->d[6];

    r->d[6] = set_word(r->d[6], (uint16_t)(d6 << 4));                    /* 0x047E76 lsl.w #$4,d6 */
    d5 = (uint16_t)(((uint16_t)(d5 + 8u) & 0x00FFu) >> 4);               /* 0x047E78..0x047E7E addq #8 ; andi #$ff ; lsr #4 */
    r->d[5] = set_word(r->d[5], d5);
    return tail_47EAE(m, r);                                             /* 0x047E80 bra.b $47eae */
}
