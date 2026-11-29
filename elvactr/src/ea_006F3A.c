/* ROM 0x006F3A: fast word fill — store D0.w into 232 consecutive words at
 * (A1)+ (0x1D0 bytes), then skip 0x30 more bytes with the write pointer.
 *
 *   006F3A  move.w  #$E7,D1        ; loop count 231 -> 232 stores
 *   006F3E  move.w  D0,(A1)+
 *   006F40  dbra    D1,$6F3E        ; exits with D1.w = 0xFFFF
 *   006F44  lea.l   $30(A1),A1      ; A1 = entry A1 + 0x200
 *   006F48  rts
 *
 * Only D1.w and A1 change; D0 and every other register are left alone
 * (the high half of D1 survives move.w/dbra). */
#include "ea_auto.h"

int Ea_006F3A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t sp = r->a[7];
    uint16_t v = (uint16_t)r->d[0];
    uint32_t n;

    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x00E7u;   /* 0x006F3A move.w #$E7,D1 */

    for (n = 0u; n <= 0x00E7u; n++) {              /* 0x006F3E..0x006F40 */
        wr16(m, a1, v);                            /* 0x006F3E move.w D0,(A1)+ */
        a1 += 2u;
    }
    /* dbra falls through with the counter word at -1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0xFFFFu;

    a1 += 0x30u;                                   /* 0x006F44 lea.l $30(A1),A1 */
    r->a[1] = a1;
    r->a[7] = sp + 4u;                             /* rts pops the return address */
    return 0;
}
