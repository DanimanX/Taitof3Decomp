/* ROM 0x15696A: clear the 0x3D-entry (0x3D0 byte) block at A5+0x4968 to
 * 0xBBBBBBBB (4 longs per pass), then zero the five 16-bit flags at
 * A5+0x4DB8, +0x4DBA, +0x3792 and +0x4DBC. */
#include "ea_auto.h"

int Ea_15696A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];
    uint32_t a0 = a5 + 0x4968u;                        /* 0x15696A lea $4968(a5),a0 */

    d0 = (d0 & 0xFFFF0000u) | 0x003Cu;                 /* 0x15696E move.w #$3c,d0 */
    do {
        wr32(m, a0 + 0u, 0xBBBBBBBBu);                 /* 0x156972 move.l #$bbbbbbbb,(a0)+ */
        wr32(m, a0 + 4u, 0xBBBBBBBBu);                 /* 0x156978 */
        wr32(m, a0 + 8u, 0xBBBBBBBBu);                 /* 0x15697E */
        wr32(m, a0 + 12u, 0xBBBBBBBBu);                /* 0x156984 */
        a0 += 16u;
        d0 = (d0 & 0xFFFF0000u) | ((d0 - 1u) & 0xFFFFu); /* 0x15698A dbra d0 */
    } while ((d0 & 0xFFFFu) != 0xFFFFu);

    wr16(m, a5 + 0x4DB8u, 0u);                         /* 0x15698E move.w #0,$4db8(a5) */
    wr16(m, a5 + 0x4DBAu, 0u);                         /* 0x156994 */
    wr16(m, a5 + 0x3792u, 0u);                         /* 0x15699A */
    wr16(m, a5 + 0x4DBCu, 0u);                         /* 0x1569A0 */

    r->d[0] = d0;
    r->a[0] = a0;
    r->a[7] = r->a[7] + 4u;                            /* 0x1569A6 rts */
    return 0;
}
