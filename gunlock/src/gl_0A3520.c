/* ROM 0x0A3520: enemy spawner debug task; initializes frame locals and yields via 0x0014F2. */
#include "gl_auto.h"

int Gl_0A3520(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6;
    uint32_t a0;

    push_long(m, r, r->a[6]);                              /* 0x0A3520 link.w a6, #$ff80 */
    a6 = r->a[7];
    r->a[6] = a6;
    r->a[7] -= 0x80u;

    wr8(m, a5 - 0x5D1Cu, 0xFFu);                           /* 0x0A3524 move.b #$ff, -$5d1c(a5) */
    wr16(m, a6 - 0x68u, 0u);                               /* 0x0A352A clr.w -$68(a6) */

    a0 = 0x000A3510u;                                      /* 0x0A352E lea.l $a3510(pc), a0 */
    wr16(m, a6 - 0x80u, rd16(m, a0)); a0 += 2u;            /* 0x0A3532 */
    wr16(m, a6 - 0x7Eu, rd16(m, a0)); a0 += 2u;            /* 0x0A3536 */
    wr16(m, a6 - 0x7Cu, rd16(m, a0)); a0 += 2u;            /* 0x0A353A */
    wr16(m, a5 - 0x5CF0u, rd16(m, a0)); a0 += 2u;          /* 0x0A353E */
    wr16(m, a6 - 0x70u, rd16(m, a0)); a0 += 2u;            /* 0x0A3542 */
    wr16(m, a6 - 0x6Eu, rd16(m, a0)); a0 += 2u;            /* 0x0A3546 */
    wr32(m, a6 - 0x6Cu, rd32(m, a0)); a0 += 4u;            /* 0x0A354A */
    r->a[0] = a0;

    r->d[0] = 0u;                                          /* 0x0A354E moveq #$0, d0 */
    wr16(m, a6 - 0x7Au, 0u);                               /* 0x0A3550 */
    wr8(m, a6 - 0x50u, 0u);                                /* 0x0A3554 */
    wr16(m, a5 - 0x5CEEu, 0x0013u);                        /* 0x0A3558 */

    push_word(m, r, 1u);                                   /* 0x0A355E move.w #$1, -(a7) */
    push_long(m, r, 0x000A3568u);                          /* 0x0A3562 jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x000A3568u)                              /* yielded to scheduler */
        return 0;

    /* 0x0A3568..0x0A39B0 (no capture resumes past the first yield yet, not counted) */
    return -1;
}
