/* ROM 0x032EB6: draw 32-bit RNG via 0x001FF4, index word table 0x032ED2 by (D0 & 7)*2, and call Kk_02A96A (yields at 0x000A86 via 0x02A8A2). */
#include "kk_auto.h"

/* ROM 0x001FF4: call Kk_001FFA into high word, swap, and fall through into Kk_001FFA for low word. */
static int sKk_001FF4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0;

    push_long(m, r, 0x00001FF8u);                                  /* 0x001FF4 jsr $1ffa(pc) */
    if (Kk_001FFA(m, r) < 0) return -1;
    d0 = r->d[0];
    r->d[0] = (d0 << 16) | (d0 >> 16);                             /* 0x001FF8 swap d0 */
    return Kk_001FFA(m, r);                                        /* 0x001FFA fall-through (pops caller ret addr) */
}

int Kk_032EB6(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;

    push_long(m, r, 0x00032EBAu);                                  /* 0x032EB6 jsr $1ff4.w */
    if (sKk_001FF4(m, r) < 0) return -1;

    d0w = (uint16_t)(r->d[0] & 0x0007u);                           /* 0x032EBA andi.w #$7, d0 */
    d0w = (uint16_t)(d0w + d0w);                                   /* 0x032EBE add.w d0, d0 */
    d0w = rd16(m, 0x00032ED2u + (uint32_t)(int32_t)(int16_t)d0w);  /* 0x032EC0 move.w $32ed2(pc, d0.w), d0 */
    r->d[0] = set_word(r->d[0], d0w);

    push_long(m, r, 0x00032ECAu);                                  /* 0x032EC4 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    return Kk_02A96A(m, r);                                        /* yields at 0x000A86 via 0x02A8A2 */
}
