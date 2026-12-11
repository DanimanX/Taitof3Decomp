/* ROM 0x09071C: spawn sprite slot type 0x68 via Gl_03A4A4 at A4+(X, Y+0x1E00, Z) and store parent A4 at +0x60. */
#include "gl_auto.h"

int Gl_09071C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x09071C  movem.l $8(a4), d0-d2 */
    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[1] += 0x00001E00u;                     /* 0x090722 addi.l #$1e00, d1 */
    r->d[3] = set_word(r->d[3], 0x0068u);       /* 0x090728 move.w #$68, d3 */
    r->d[4] = 0u;                               /* 0x09072C moveq #$0, d4 */

    /* 0x09072E  jsr $3a4a4.l */
    push_long(m, r, 0x090734u);
    if (Gl_03A4A4(m, r) < 0)
        return -1;

    /* 0x090734  beq.b $9073a ; move.l a4, $60(a1) */
    if (r->a[1] != 0u) {
        wr32(m, r->a[1] + 0x60u, a4);
    }

    r->a[7] += 4u;                              /* 0x09073A rts */
    return 0;
}
