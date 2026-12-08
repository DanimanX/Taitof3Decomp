/* ROM 0x01B3AC: table lookup - index a 16-entry word table at 0x1B3C4 with
 * ((D0 + 0xA0) >> 1 + word@0x403D10) & 0x78 >> 3 and return that word in D0.
 *
 *   01B3AC  addi.w   #$a0,d0
 *   01B3B0  asr.w    #$1,d0
 *   01B3B2  add.w    -$42f0(a5),d0        ; word at 0x408000-0x42F0 = 0x403D10
 *   01B3B6  andi.w   #$78,d0
 *   01B3BA  lsr.w    #$3,d0               ; index 0..15
 *   01B3BC  move.w   $1b3c4(pc,d0.w),d0   ; word table, index*2
 *   01B3C0  nop
 *   01B3C2  rts
 *
 * Only the low word of D0 changes; every other register is untouched and the
 * rts pops the caller's return address (A7 = entry SP + 4). */
#include "gl_auto.h"

int Gl_01B3AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0];
    uint32_t w;
    int16_t  s;

    /* 0x01B3AC addi.w #$a0,d0  (word op: low 16 bits only) */
    w = (d0 + 0x00A0u) & 0xFFFFu;

    /* 0x01B3B0 asr.w #$1,d0  (arithmetic shift, sign bit of the word) */
    s = (int16_t)w;
    s = (int16_t)(s >> 1);
    w = (uint32_t)(uint16_t)s;

    /* 0x01B3B2 add.w -$42f0(a5),d0  -> word at 0x408000-0x42F0 = 0x403D10 */
    w = (w + (uint32_t)rd16(m, a5 - 0x42F0u)) & 0xFFFFu;

    /* 0x01B3B6 andi.w #$78,d0 */
    w &= 0x0078u;

    /* 0x01B3BA lsr.w #$3,d0  -> index 0..15 */
    w >>= 3;

    /* 0x01B3BC move.w $1b3c4(pc,d0.w),d0 : PC-relative base resolves to the
     * table at 0x1B3C4 (the d16 field is a signed 16-bit displacement, so the
     * printed value is the resolved base); the index is scaled by 2. */
    d0 = (d0 & 0xFFFF0000u) | (uint32_t)rd16(m, 0x0001B3C4u + 2u * w);
    r->d[0] = d0;

    /* 0x01B3C0 nop - no effect */

    /* 0x01B3C2 rts - pops the caller's return address */
    r->a[7] = sp + 4u;
    return 0;
}
