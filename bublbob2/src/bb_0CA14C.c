/* ROM 0x0CA14C: if +0x64(A6) is nonzero, record Y (+0x0A) in +0x62 and switch
 * handler A4 to 0x0CA19E; otherwise run jump check (0x0CA2AA), attack trigger
 * (0x0CA1E0), and shot tick (0x0CA256) via 0x0C9EB6. */
#include "bb_auto.h"

int Bb_0CA14C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 0x64u) != 0u) {                    /* 0x0CA14C-0x0CA150 */
        wr16(m, a6 + 0x62u, rd16(m, a6 + 0x0Au));      /* 0x0CA152 */
        wr32(m, r->a[4], 0x000CA19Eu);                 /* 0x0CA196 */
        r->a[7] += 4u;                                 /* 0x0CA19C rts */
        return 0;
    }
    /* 0x0CA192 bra.w 0x0C9EB6 */
    push_long(m, r, 0x000C9EBAu);                      /* 0x0C9EB6 bsr.w 0x0CA2AA */
    if (Bb_0CA2AA(m, r) < 0)
        return -1;
    push_long(m, r, 0x000C9EBEu);                      /* 0x0C9EBA bsr.w 0x0CA1E0 */
    if (Bb_0CA1E0(m, r) < 0)
        return -1;
    push_long(m, r, 0x000C9EC2u);                      /* 0x0C9EBE bsr.w 0x0CA256 */
    if (Bb_0CA256(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                     /* 0x0C9EC2 rts */
    return 0;
}
