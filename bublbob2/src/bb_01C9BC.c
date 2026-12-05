/* ROM 0x01C9BC: tail of the 0x01C98A screen setup, entered right after its
 * Line-A $A038 call (hence the leading adda.w #4,a7 that drops the two pushed
 * words). A1 = D0 (the second buffer), then 224 times store 0xBBBB at (A0)+
 * and set the low 9 bits of (A1)+; finally clear the byte at A5+0x344. */
#include "bb_auto.h"

int Bb_01C9BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->d[0];
    int i;

    r->a[7] = sp + 4u;                              /* 0x01C9BC adda.w #4,a7 */
    r->a[1] = a1;                                   /* 0x01C9C0 movea.l d0,a1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x00DFu;    /* 0x01C9C2 move.w #$df,d1 */
    for (i = 0xDF; i >= 0; i--) {
        wr16(m, a0, 0xBBBBu); a0 += 2u;             /* 0x01C9C6 move.w #$bbbb,(a0)+ */
        wr16(m, a1, (uint16_t)(rd16(m, a1) | 0x01FFu)); /* 0x01C9CA ori.w #$1ff,(a1)+ */
        a1 += 2u;
    }
    r->a[0] = a0;                                   /* A0 past the last store */
    r->a[1] = a1;                                   /* A1 past the last or */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0xFFFFu;    /* 0x01C9CE dbra ends at $ffff */
    wr8(m, r->a[5] + 0x344u, 0u);                   /* 0x01C9D2 clr.b $344(a5) */
    return 0;                                       /* 0x01C9D6 rts */
}
