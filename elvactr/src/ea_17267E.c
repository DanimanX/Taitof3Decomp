/* ROM 0x17267E: copy 288 bytes from ROM table at 0x174558 to Work RAM at 0x61E200 */
#include "ea_auto.h"

int Ea_17267E(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = 0;                            /* 0x17267E moveq #$0, d1 */
    do {
        uint32_t offset = 4u * r->d[1];
        wr32(m, 0x61E200u + offset, rd32(m, 0x174558u + offset)); /* 0x172680 */
        r->d[1]++;                          /* 0x17268E addq.l #$1, d1 */
        r->d[0] = 0x48u;                    /* 0x172690 moveq #$48, d0 */
    } while (r->d[1] < r->d[0]);           /* 0x172692..0x172694 cmp.l d0, d1 ; blt.b */

    r->a[7] += 4u;                          /* 0x172696 rts */
    return 0;
}
