/* ROM 0x0049A6: seed the object's animation wait counter at A4+0x44. The long
 * at A5-0x610E (0x401EF2) is shifted left 3, swapped and masked to a word, then
 * multiplied by the 0x49E2 PC table entry picked by the byte at A5-0x7F30
 * ({0x3000,0x4800,0x7000,0xA000}); the low word of the swapped product is
 * subtracted from 0x46 + (0x1338() & 7), and a non-positive result becomes 1.
 *
 *   0049A6  d1.l = *(A5-0x610E) ; lsl.l #3 ; swap ; d1 &= 0xFFFF
 *   0049B4  d0.b = *(A5-0x7F30) ; d0 = *(0x49E2 + d0.w*4)
 *   0049C2  mulu.w d0,d1 ; swap d1
 *   0049C6  jsr 0x001338 ; d0.w = (d0.w & 7) + 0x46 - d1.w ; if <= 0 -> 1
 *   0049DC  A4+0x44 = d0.w ; rts
 */
#include "ea_auto.h"

int Ea_0049A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d1 = rd32(m, a5 - 0x610Eu);            /* 0x0049A6 */
    uint16_t d0w;

    d1 = d1 << 3;                                   /* 0x0049AA lsl.l #3,d1 */
    d1 = (d1 << 16) | (d1 >> 16);                   /* 0x0049AC swap d1 */
    d1 &= 0x0000FFFFu;                              /* 0x0049AE andi.l #$ffff,d1 */

    r->d[0] = 0u;                                   /* 0x0049B4 moveq #0,d0 */
    r->d[0] = set_word(r->d[0], rd8(m, a5 - 0x7F30u)); /* 0x0049B6 move.b */
    r->d[0] = rd32(m, 0x000049E2u                 /* 0x0049BA move.l $49e2(pc,d0.w),d0 */
                   + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0] * 4u);

    d1 = (uint32_t)(uint16_t)d1 * (uint32_t)(uint16_t)r->d[0]; /* 0x0049C2 mulu.w */
    d1 = (d1 << 16) | (d1 >> 16);                   /* 0x0049C4 swap d1 */
    r->d[1] = d1;

    push_long(m, r, 0x000049CCu);
    if (Ea_001338(m, r) < 0)                        /* 0x0049C6 jsr 0x001338 */
        return -1;

    d0w = (uint16_t)(r->d[0] & 0x0007u);            /* 0x0049CC andi.w #7,d0 */
    d0w = (uint16_t)(d0w + 0x0046u);                /* 0x0049D0 addi.w #$46,d0 */
    d0w = (uint16_t)(d0w - (uint16_t)d1);           /* 0x0049D4 sub.w d1,d0 */
    if ((int16_t)d0w <= 0)                          /* 0x0049D6 bgt 0x49DC */
        d0w = 1u;                                   /* 0x0049D8 move.w #$1,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a4 + 0x0044u, d0w);                     /* 0x0049DC */
    r->a[7] += 4u;                                  /* 0x0049E0 rts */
    return 0;
}
