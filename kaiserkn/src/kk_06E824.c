/* ROM 0x06E824: D0 = long at A0+0xF2 with its low byte cleared; nothing in the region 1 (word 0x1FFFFE, 3 in this set) */
#include "kk_auto.h"

int Kk_06E824(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, 0x001FFFFEu) != 1u) {                              /* 0x06E824..0x06E82C cmpi.w #$1,$1ffffe.l ; beq.b $6e836 */
        r->d[0] = rd32(m, r->a[0] + 0x00F2u);                      /* 0x06E82E move.l $f2(a0),d0 */
        r->d[0] &= 0xFFFFFF00u;                                    /* 0x06E832 move.b #$0,d0 */
    }
    r->a[7] += 4u;                                                 /* 0x06E836 rts */
    return 0;
}
