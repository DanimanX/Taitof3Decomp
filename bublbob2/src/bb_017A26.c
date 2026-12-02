/* ROM 0x017A26: update the continue timer and request music on player respawn. */
#include "bb_auto.h"

int Bb_017A26(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = rd16(m, a5 + 0xF8u);         /* 0x017A26 move.w $f8(a5),d0 */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (d0 != rd16(m, a5 + 0x1E2u) &&          /* 0x017A2A-0x017A2E */
        rd16(m, a5 + 0x1B0u) == 0u &&          /* 0x017A30-0x017A34 */
        rd8(m, a5 + 0x1F9u) == 0u) {           /* 0x017A36-0x017A3A */
        if (rd8(m, a5 + 0x20Cu) != 0u) {       /* 0x017A3C-0x017A40 */
            if (rd8(m, a5 + 0x21Cu) == 0u || rd8(m, a5 - 0x326Bu) == 2u) { /* 0x017A42-0x017A4E */
                wr16(m, a5 + 0x20C8u, rd16(m, a5 + 0x1E6u)); /* 0x017A50 */
                push_long(m, r, 0x00017A5Cu);  /* 0x017A56 jsr 0x045B5C */
                if (Bb_045B5C(m, r) < 0)
                    return -1;
            }
        }
        wr16(m, a5 + 0x2286u, 4u);            /* 0x017A5C */
        wr16(m, a5 + 0x2284u, rd16(m, a5 + 0x1ECu)); /* 0x017A62 */
    }
    wr8(m, a5 + 0x20Cu, 0u);                  /* 0x017A68 clr.b $20c(a5) */
    r->a[7] += 4u;                             /* 0x017A6C rts */
    return 0;
}

