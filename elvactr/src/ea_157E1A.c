/* ROM 0x157E1A: script step for the object at A4 - while its delay word +0x44
 * is still running nothing happens. Otherwise pick the 8-byte record table at
 * 0x157F10 (or 0x157F40 when the +0xBA flag is set), take the record indexed by
 * the +0x56 counter: its delay word arms +0x44, its pointer goes to +0x8 and
 * +0x96 is set to 0x46. */
#include "ea_auto.h"

int Ea_157E1A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t a0, d0, ea;

    if (rd16(m, a4 + 0x0044u) != 0u) {             /* 0x157E1A tst.w $44(a4) */
        r->a[7] = sp + 4u;                         /* 0x157E1E bne.w $157e4c */
        return 0;
    }
    if (rd16(m, a4 + 0x00BAu) != 0u)               /* 0x157E22 tst.w $ba(a4) */
        a0 = 0x00157F40u;                          /* 0x157E28 lea.l $157f40(pc),a0 */
    else
        a0 = 0x00157F10u;                          /* 0x157E30 lea.l $157f10(pc),a0 */
    r->a[0] = a0;

    d0 = set_word(r->d[0], rd16(m, a4 + 0x0056u)); /* 0x157E36 move.w $56(a4),d0 */
    r->d[0] = d0;
    ea = a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 8); /* (a0,d0.w*8) */
    wr16(m, a4 + 0x0044u, rd16(m, ea + 0x0u));     /* 0x157E3A */
    wr32(m, a4 + 0x0008u, rd32(m, ea + 0x4u));     /* 0x157E40 $4(a0,d0.w*8) */
    wr16(m, a4 + 0x0096u, 0x0046u);                /* 0x157E46 move.w #$46,$96(a4) */

    r->a[7] = sp + 4u;                             /* 0x157E4C rts */
    return 0;
}
