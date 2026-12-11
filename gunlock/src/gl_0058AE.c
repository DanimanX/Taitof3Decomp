/* ROM 0x0058AE: set palette brightness override to 0xFFFF, flag A5-0x7F14, and yield for D1 frames via Gl_0014F2. */
#include "gl_auto.h"

int Gl_0058AE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    push_long(m, r, r->d[7]);                           /* 0x0058AE movem.l d1/d4-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[1]);
    r->d[7] = 0x80000000u;                              /* 0x0058B2 move.l #$80000000, d7 */
                                                        /* 0x0058B8 bra.b $58c0 */
    wr16(m, a5 - 0x7F16u, 0xFFFFu);                     /* 0x0058C0 move.w #$ffff, -$7f16(a5) */
    wr8(m, a5 - 0x7F14u, 0xFFu);                        /* 0x0058C6 st.b -$7f14(a5) */
    push_word(m, r, (uint16_t)r->d[1]);                 /* 0x0058CA move.w d1, -(a7) */
    push_long(m, r, 0x000058D2u);                       /* 0x0058CC jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x000058D2u)                           /* yielded to scheduler */
        return 0;

    /* 0x0058D2..0x005936 (no capture reaches it yet, not counted) */
    return -1;
}
