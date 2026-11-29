/* ROM 0x169ADE: retrigger the object at A4 -- set the "armed" bit at A4+0x5E,
 * clear its timers (+0x56 = -1, +0xCE = 0x60), pull a freshly rolled RNG word
 * from A5-0x785E into the range -0x200..0x1FF, bias it by 0x1100 and store it
 * in the +0x90 position field, then seed the +0xE4 and +0x64 fields. */
#include "ea_auto.h"

int Ea_169ADE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0;

    /* 0x169ADE bfset $5e(a4){0:1}: field offset 0 from the MSB, width 1 */
    wr8(m, a4 + 0x5Eu, (uint8_t)(rd8(m, a4 + 0x5Eu) | 0x80u));

    wr16(m, a4 + 0x56u, 0xFFFFu);                  /* 0x169AE4 move.w #$ffff */
    wr16(m, a4 + 0xCEu, 0x0060u);                  /* 0x169AEA move.w #$60 */

    push_long(m, r, 0x169AF4u);                    /* 0x169AF0 jsr $1338.w */
    Ea_001338(m, r);                               /* rolls A5-0x785E, swaps D0 */

    d0 = (uint32_t)rd16(m, a5 - 0x785Eu);          /* 0x169AF4 move.w -$785e(a5),d0 */
    d0 &= 0x03FFu;                                 /* 0x169AF8 andi.w #$3ff */
    d0 = (d0 - 0x0200u) & 0xFFFFu;                 /* 0x169AFC subi.w #$200 */
    d0 = (uint32_t)(int32_t)(int16_t)d0;           /* 0x169B00 ext.l */
    d0 += 0x1100u;                                 /* 0x169B02 addi.l #$1100 */
    wr32(m, a4 + 0x90u, d0);                       /* 0x169B08 move.l d0,$90(a4) */

    wr32(m, a4 + 0xE4u, 0x00003000u);              /* 0x169B0C move.l #$3000 */
    wr32(m, a4 + 0x64u, 0xFFFA0000u);              /* 0x169B14 move.l #$fffa0000 */

    r->d[0] = d0;
    r->a[7] = sp + 4u;                             /* 0x169B1C rts */
    return 0;
}
