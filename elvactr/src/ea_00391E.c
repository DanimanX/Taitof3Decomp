/* ROM 0x00391E: build the 64-entry long pointer table at 0x402F90, each entry
 * pointing 0xE8 bytes further into the object pool starting at 0x403090, and
 * store the table base at A5-0x60EE.  D0 ends 0xFFFF from the DBcc.
 *
 *   00391E  lea.l $403090.l,a0
 *   003924  lea.l $402f90.l,a1
 *   00392A  move.l a1,-$60ee(a5)
 *   00392E  moveq #$3f,d0
 *   003930  move.l a0,(a1)+ ; lea.l $e8(a0),a0 ; dbra d0,$3930
 *   00393A  rts
 */
#include "ea_auto.h"

int Ea_00391E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x00403090u;                         /* 0x00391E lea.l $403090.l,a0 */
    uint32_t a1 = 0x00402F90u;                         /* 0x003924 lea.l $402f90.l,a1 */
    uint32_t d0 = 0x0000003Fu;                         /* 0x00392E moveq #$3f,d0 */

    wr32(m, a5 - 0x60EEu, a1);                         /* 0x00392A move.l a1,-$60ee(a5) */

    do {
        wr32(m, a1, a0);                               /* 0x003930 move.l a0,(a1)+ */
        a1 += 4u;
        a0 += 0x00E8u;                                 /* 0x003932 lea.l $e8(a0),a0 */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 1u); /* 0x003936 dbra d0 */
    } while ((uint16_t)d0 != 0xFFFFu);

    r->d[0] = d0;                                      /* 0x0000FFFF */
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                     /* 0x00393A rts */
    return 0;
}
