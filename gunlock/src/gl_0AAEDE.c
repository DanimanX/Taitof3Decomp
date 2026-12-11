/* ROM 0x0AAEDE: queue palette command 0x6784 (4 entries) from ROM 0xAADE4 and
 * re-arm the A4 handler to 0x0AAEF8. */
#include "gl_auto.h"

int Gl_0AAEDE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x0AAEDE move.w #$6784,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x6784u;
    /* 0x0AAEE2 moveq #$4,d1 */
    r->d[1] = 4u;
    /* 0x0AAEE4 lea.l $aade4(pc),a0 */
    r->a[0] = 0x000AADE4u;

    /* 0x0AAEE8 jsr $2c50.l */
    push_long(m, r, 0x000AAEEEu);
    if (Gl_002C50(m, r) < 0)
        return -1;

    /* 0x0AAEEE move.l #$aaef8,$4(a4) */
    wr32(m, a4 + 0x04u, 0x000AAEF8u);

    /* 0x0AAEF6 rts */
    r->a[7] += 4u;
    return 0;
}
