/* ROM 0x0A7DA6: attract-sequence scrolling logo bands task; initializes 0x40F052..0x40F05A, queues bands via 0x0A7EC0, and yields per frame via 0x0014F2. */
#include "gl_auto.h"

int Gl_0A7DA6(const f3mem_t *m, f3regs_t *r)
{
    r->d[5] = 0u;                                           /* 0x0A7DA6 moveq #$0, d5 */
    wr16(m, 0x0040F052u, 0x0090u);                          /* 0x0A7DA8 move.w #$90, $40f052.l */
    wr16(m, 0x0040F056u, 0x2000u);                          /* 0x0A7DB0 move.w #$2000, $40f056.l */
    wr16(m, 0x0040F05Au, 0xFFB2u);                          /* 0x0A7DB8 move.w #$ffb2, $40f05a.l */

    wr16(m, 0x0040F056u, (uint16_t)(rd16(m, 0x0040F056u) + 0xFF60u)); /* 0x0A7DC0 addi.w #$ff60, $40f056.l */
    push_long(m, r, 0x000A7DCEu);                           /* 0x0A7DC8 jsr $a7ec0.l */
    if (Gl_0A7EC0(m, r) < 0)
        return -1;

    push_word(m, r, 1u);                                    /* 0x0A7DCE move.w #$1, -(a7) */
    push_long(m, r, 0x000A7DD8u);                           /* 0x0A7DD2 jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x000A7DD8u)                               /* yielded to scheduler */
        return 0;

    /* 0x0A7DD8..0x0A7EBE (no capture reaches it yet, not counted) */
    return -1;
}
