/* ROM 0x0B0000: seed one 0x44-byte node at A4 -- OR $6712 into the word at
 * (A6)+ , run the 0x0B02E2 sub-init, then store the literal block pointer
 * 0x0B0F46 at A4+0x1C, point A4+0x20 at A4+0x34, and clear word A4+0x44.
 *
 *   0B0000  ori.w   #$6712,(A6)+        (A6 advances by 2, CCR set)
 *   0B0004  bsr.w   0B02E2
 *   0B0008  move.w  #$2,$4E(A4)
 *   0B000E  move.l  #$0B0F46,D0
 *   0B0014  bra.s   0B0022             (skips the 12 inline data bytes below)
 *   0B0016  [data]  table select: move.w -$60CA(A5),D0 ; move.l (0x18,PC,D0.w*4),D0
 *   0B0022  move.l  D0,$1C(A4)
 *   0B0026  lea     $34(A4),A0
 *   0B002A  move.l  A0,$20(A4)
 *   0B002E  clr.w   $44(A4)
 *   0B0032  rts
 *
 * Entered at 0x0B0000 the branch at 0x0B0014 is always taken, so the inline
 * block at 0x0B0016 (a mode-indexed variant that picks D0 from the pointer
 * table at 0x0B0034 = 0B0E6A/0B0E88/0B0EA6/0B0E6A) is never executed here;
 * both paths converge on 0x0B0022 with D0 already loaded.
 *
 * Everything else is untouched: D1-D7 and A1-A3/A5 are never written, A4 is
 * only used as a base, A0 ends at A4+0x34 and A6 at entry A6+2. */
#include "ea_auto.h"

int Ea_0B0000(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a6 = r->a[6];
    uint32_t sp = r->a[7];                         /* entry SP: return address */
    uint32_t d0;

    /* 0x0B0000 ori.w #$6712,(A6)+ : 16-bit OR in memory, then postincrement */
    wr16(m, a6, (uint16_t)(rd16(m, a6) | 0x6712u));
    r->a[6] = a6 + 2u;

    /* 0x0B0004 bsr.w 0x0B02E2 */
    push_long(m, r, 0x0B0008u);
    Ea_0B02E2(m, r);

    /* 0x0B0008 move.w #$2,$4E(A4) */
    wr16(m, a4 + 0x004Eu, 0x0002u);

    /* 0x0B000E move.l #$0B0F46,D0 */
    d0 = 0x000B0F46u;
    r->d[0] = d0;

    /* 0x0B0014 bra.s 0x0B0022 : always taken, inline table block skipped */

    /* 0x0B0022 move.l D0,$1C(A4) */
    wr32(m, a4 + 0x001Cu, d0);

    /* 0x0B0026 lea $34(A4),A0 ; 0x0B002A move.l A0,$20(A4) */
    r->a[0] = a4 + 0x0034u;
    wr32(m, a4 + 0x0020u, r->a[0]);

    /* 0x0B002E clr.w $44(A4) */
    wr16(m, a4 + 0x0044u, 0u);

    r->a[7] = sp + 4u;                             /* 0x0B0032 rts */
    return 0;
}
