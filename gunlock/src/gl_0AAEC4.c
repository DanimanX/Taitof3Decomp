/* ROM 0x0AAEC4: queue palette command 0x6704 (4 entries) from ROM 0xAADDA and
 * re-arm the A4 handler to 0x0AAEDE. */
#include "gl_auto.h"

int Gl_0AAEC4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x0AAEC4 move.w #$6704,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x6704u;
    /* 0x0AAEC8 moveq #$4,d1 */
    r->d[1] = 4u;
    /* 0x0AAECA lea.l $aadda(pc),a0 */
    r->a[0] = 0x000AADDAu;

    /* 0x0AAECE jsr $2c50.l */
    push_long(m, r, 0x000AAED4u);
    if (Gl_002C50(m, r) < 0)
        return -1;

    /* 0x0AAED4 move.l #$aaede,$4(a4) */
    wr32(m, a4 + 0x04u, 0x000AAEDEu);

    /* 0x0AAEDC rts */
    r->a[7] += 4u;
    return 0;
}
