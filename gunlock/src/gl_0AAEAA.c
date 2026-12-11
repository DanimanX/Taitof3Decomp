/* ROM 0x0AAEAA: queue palette command 0x6684 (4 entries) from ROM 0xAADD0 and
 * re-arm the A4 handler to 0x0AAEC4. */
#include "gl_auto.h"

int Gl_0AAEAA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x0AAEAA move.w #$6684,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x6684u;
    /* 0x0AAEAE moveq #$4,d1 */
    r->d[1] = 4u;
    /* 0x0AAEB0 lea.l $aadd0(pc),a0 */
    r->a[0] = 0x000AADD0u;

    /* 0x0AAEB4 jsr $2c50.l */
    push_long(m, r, 0x000AAEBAu);
    if (Gl_002C50(m, r) < 0)
        return -1;

    /* 0x0AAEBA move.l #$aaec4,$4(a4) */
    wr32(m, a4 + 0x04u, 0x000AAEC4u);

    /* 0x0AAEC2 rts */
    r->a[7] += 4u;
    return 0;
}
