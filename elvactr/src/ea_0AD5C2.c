/* ROM 0x0AD5C2: the tail of the 0x0AD5B8 object-init (this PC is two bytes
 * into the jsr $2F3A at 0x0AD5C0, so the entry decodes as an ORI.B):
 *
 *   0AD5C2  ori.b #$3a,d0          ; sets the low byte of D0 (flags only)
 *   0AD5C6  lea.l $2(a7),a7        ; discards the caller's return address word
 *   0AD5CA  bfclr $5e(a4){5:1}     ; clear bit 5 of the byte at A4+0x5E
 *   0AD5D0  move.l $ad648(pc,d0.w),d0   ; D0 = long at 0xad648 + (int16)D0.w
 *   0AD5D8  move.l d0,$1c(a4)
 *   0AD5DC  lea.l $34(a4),a0 ; 0AD5E0 move.l a0,$20(a4)
 *   0AD5E4  clr.w $44(a4)
 *   0AD5E8  jmp $3fea.w            ; task re-arm: the capture exits here
 *
 * Captured with the injection adapter (F3_INJECT / F3_INJECT_ABORT) and
 * F3_EXIT=3FEA, so A7 is left at the jmp target and 0x003FEA is not run. */
#include "ea_auto.h"

int Ea_0AD5C2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint32_t a4 = r->a[4];
    uint32_t v;

    d0 = (d0 & 0xFFFFFF00u) | 0x003Au;             /* 0x0AD5C2 ori.b #$3a,d0 */
    r->d[0] = d0;

    r->a[7] += 2u;                                 /* 0x0AD5C6 lea 2(a7),a7 */

    /* 0x0AD5CA bfclr $5e(a4){5:1}: memory bit fields count from the MSB */
    wr8(m, a4 + 0x005Eu, (uint8_t)(rd8(m, a4 + 0x005Eu) & (uint8_t)~0x04u));

    /* 0x0AD5D0 move.l $ad648(pc,d0.w),d0: brief indexed EA, D0.w, scale 4
     * (extension word 0x0476: bits 10-9 = 10) */
    v = rd32(m, 0x000AD648u + 4u * (uint32_t)(int32_t)(int16_t)(d0 & 0xFFFFu));
    r->d[0] = v;

    wr32(m, a4 + 0x001Cu, v);                      /* 0x0AD5D8 move.l d0,$1c(a4) */
    r->a[0] = a4 + 0x0034u;                        /* 0x0AD5DC lea $34(a4),a0 */
    wr32(m, a4 + 0x0020u, a4 + 0x0034u);           /* 0x0AD5E0 move.l a0,$20(a4) */
    wr16(m, a4 + 0x0044u, 0u);                     /* 0x0AD5E4 clr.w $44(a4) */

    /* 0x0AD5E8 jmp $3fea.w: the capture's exit PC */
    return 0;
}
