/* ROM 0x045F5C: arm the 0x045F74 countdown handler on the second shadow
 * sub-block (A4+0xF4 = 0x45F74, A4+0x128 = 0xC), clear lock-on targets on
 * A4+0x124 via 0x030884, then fall into 0x045F74 (which branches to 0x045CF8). */
#include "gl_auto.h"

int Gl_045F5C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t timer;

    wr32(m, a4 + 0x00F4u, 0x00045F74u);                 /* 0x045F5C move.l #$45f74,$f4(a4) */
    wr16(m, a4 + 0x0128u, 0x000Cu);                     /* 0x045F64 move.w #$c,$128(a4) */
    r->a[0] = a4 + 0x0124u;                             /* 0x045F6A lea.l $124(a4),a0 */
    push_long(m, r, 0x045F74u);                         /* 0x045F6E jsr $30884.l */
    if (Gl_030884(m, r) < 0)
        return -1;

    timer = (uint16_t)(rd16(m, a4 + 0x0128u) - 1u);     /* 0x045F74 subq.w #$1,$128(a4) */
    wr16(m, a4 + 0x0128u, timer);
    if ((int16_t)timer >= 0)                            /* 0x045F78 bpl.w $45cf8 */
        return Gl_045CF8(m, r);

    /* 0x045F7C (unreached here since timer = 0xB >= 0). */
    return -1;
}
