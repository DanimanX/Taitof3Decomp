/* ROM 0x044958: decrement object despawn timer A4+0x62 and clear object active word (A4) when it expires. */
#include "gl_auto.h"

int Gl_044958(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    w = (uint16_t)(rd16(m, a4 + 0x62u) - 1u);      /* 0x044958 subq.w #$1,$62(a4) */
    wr16(m, a4 + 0x62u, w);
    if ((int16_t)w < 0) {                          /* 0x04495C bpl.b $44960 */
        wr16(m, a4, 0u);                           /* 0x04495E clr.w (a4) */
    }

    r->a[7] += 4u;                                 /* 0x044960 rts */
    return 0;
}
