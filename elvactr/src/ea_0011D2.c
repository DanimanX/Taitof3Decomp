/* ROM 0x0011D2: seed the 10-word elevator door/flap descriptor table at
 * 0x4000D8 with one of two fixed 20-byte patterns, chosen by the elevator
 * "flipped" flag word at A5-0x7EC2 (= 0x40013E): zero -> the F6/F7/F8/F9
 * pattern, nonzero (the caller stores 0xFFFF) -> the A6/A7/A8/A9 pattern.
 *
 *   0011D2  movem.l A0,-(SP)
 *   0011D6  lea.l $4000D8,A0
 *   0011DC  tst.w  -$7EC2(A5)          ; 0x40013E
 *   0011E0  bne.w  $1210
 *   0011E4  .. 10 x move.w #imm,(A0)+  ; $-A00/-$80/-$900/-$C00/-$800/-$C00/-$700/-$80/$29/$18
 *   00120C  bra.w  $1238
 *   001210  .. 10 x move.w #imm,(A0)+  ; $A600/$8B80/$A700/$8000/$A800/$8000/$A900/$8B80/$9E/$100
 *   001238  movem.l (SP)+,A0
 *   00123C  rts
 *
 * Only those 20 Work RAM bytes change; every register ends as at entry
 * (A0 is popped back, SP = entry SP + 4 after the rts). */
#include "ea_auto.h"

int Ea_0011D2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0;

    r->a[7] = sp - 4u;                             /* 0x0011D2 movem.l A0,-(SP) */
    wr32(m, r->a[7], r->a[0]);

    a0 = 0x004000D8u;                              /* 0x0011D6 lea.l */

    if (rd16(m, r->a[5] - 0x7EC2u) == 0u) {        /* 0x0011DC tst.w / 0x0011E0 bne */
        wr16(m, a0, 0xF600u); a0 += 2u;            /* 0x0011E4 move.w #-0xA00 */
        wr16(m, a0, 0xFF80u); a0 += 2u;            /* 0x0011E8 move.w #-0x80 */
        wr16(m, a0, 0xF700u); a0 += 2u;            /* 0x0011EC move.w #-0x900 */
        wr16(m, a0, 0xF400u); a0 += 2u;            /* 0x0011F0 move.w #-0xC00 */
        wr16(m, a0, 0xF800u); a0 += 2u;            /* 0x0011F4 move.w #-0x800 */
        wr16(m, a0, 0xF400u); a0 += 2u;            /* 0x0011F8 move.w #-0xC00 */
        wr16(m, a0, 0xF900u); a0 += 2u;            /* 0x0011FC move.w #-0x700 */
        wr16(m, a0, 0xFF80u); a0 += 2u;            /* 0x001200 move.w #-0x80 */
        wr16(m, a0, 0x0029u); a0 += 2u;            /* 0x001204 move.w #0x29 */
        wr16(m, a0, 0x0018u); a0 += 2u;            /* 0x001208 move.w #0x18 */
    } else {                                       /* 0x00120C bra 0x1238 */
        wr16(m, a0, 0xA600u); a0 += 2u;            /* 0x001210 */
        wr16(m, a0, 0x8B80u); a0 += 2u;            /* 0x001214 move.w #-0x7480 */
        wr16(m, a0, 0xA700u); a0 += 2u;            /* 0x001218 */
        wr16(m, a0, 0x8000u); a0 += 2u;            /* 0x00121C move.w #-0x8000 */
        wr16(m, a0, 0xA800u); a0 += 2u;            /* 0x001220 */
        wr16(m, a0, 0x8000u); a0 += 2u;            /* 0x001224 move.w #-0x8000 */
        wr16(m, a0, 0xA900u); a0 += 2u;            /* 0x001228 */
        wr16(m, a0, 0x8B80u); a0 += 2u;            /* 0x00122C move.w #-0x7480 */
        wr16(m, a0, 0x009Eu); a0 += 2u;            /* 0x001230 move.w #0x9E */
        wr16(m, a0, 0x0100u); a0 += 2u;            /* 0x001234 move.w #0x100 */
    }

    r->a[0] = rd32(m, r->a[7]);                    /* 0x001238 movem.l (SP)+,A0 */
    r->a[7] = sp + 4u;                             /* 0x00123C rts pops the caller's PC */
    return 0;
}
