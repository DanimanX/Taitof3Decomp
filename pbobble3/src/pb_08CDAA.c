/* ROM 0x08CDAA: draw background tilemap layout from table 0x000BA4D2 via Pb_08CDC4. */
#include "pb_auto.h"

int Pb_08CDAA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 8u;

    r->a[7] = save_sp;                              /* 0x08CDAA movem.l d4/a0,-(a7) */
    wr32(m, save_sp + 0u, r->d[4]);
    wr32(m, save_sp + 4u, r->a[0]);

    r->d[3] = set_word(r->d[3], 0x000Cu);           /* 0x08CDAE move.w #$c,d3 */
    r->d[4] = 0u;                                   /* 0x08CDB2 moveq #$0,d4 */
    r->a[0] = 0x000BA4D2u;                          /* 0x08CDB4 lea.l $ba4d2.l,a0 */

    push_long(m, r, 0x08CDBEu);                     /* 0x08CDBA bsr.w $8cdc4 */
    if (Pb_08CDC4(m, r) < 0) {
        return -1;
    }

    r->d[4] = rd32(m, save_sp + 0u);                /* 0x08CDBE movem.l (a7)+,d4/a0 */
    r->a[0] = rd32(m, save_sp + 4u);
    r->a[7] = sp + 4u;                              /* 0x08CDC2 rts */
    return 0;
}
