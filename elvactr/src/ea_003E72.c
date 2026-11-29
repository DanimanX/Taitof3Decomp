/* ROM 0x003E72: build the 16-entry long pointer table at 0x401F50, each entry
 * pointing 0x100 bytes further into the block starting at 0x401F90, and store
 * the table base at A5-0x60D2 (0x407F2E).  D0 ends 0xFFFF from the DBcc.
 *
 *   003E72  lea.l $401f90.l,a0
 *   003E78  lea.l $401f50.l,a1
 *   003E7E  move.l a1,-$60d2(a5)
 *   003E82  moveq #$f,d0
 *   003E84  move.l a0,(a1)+ ; lea.l $100(a0),a0 ; dbra d0,$3e84
 *   003E8E  rts
 */
#include "ea_auto.h"

int Ea_003E72(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x00401F90u;                         /* 0x003E72 lea.l $401f90.l,a0 */
    uint32_t a1 = 0x00401F50u;                         /* 0x003E78 lea.l $401f50.l,a1 */
    uint32_t d0 = 0x0000000Fu;                         /* 0x003E82 moveq #$f,d0 */

    wr32(m, a5 - 0x60D2u, a1);                         /* 0x003E7E move.l a1,-$60d2(a5) */

    do {
        wr32(m, a1, a0);                               /* 0x003E84 move.l a0,(a1)+ */
        a1 += 4u;
        a0 += 0x100u;                                  /* 0x003E86 lea.l $100(a0),a0 */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 1u); /* 0x003E8A dbra d0 */
    } while ((uint16_t)d0 != 0xFFFFu);

    r->d[0] = d0;                                      /* 0x0000FFFF */
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                     /* 0x003E8E rts */
    return 0;
}
