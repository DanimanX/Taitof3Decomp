/* ROM 0x00B568: animated fade-in sprite step (reads priority/offset table at 0x00B4EA, submits sprite via 0x003E3C, advances state to 0x00B590 when counter < 0). */
#include "kk_auto.h"

int Kk_00B568(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t d6_w = rd16(m, a6 + 4u);                              /* 0x00B568 move.w $4(a6),d6 */
    uint32_t d4 = rd32(m, 0x0000B4EAu + (uint32_t)((int32_t)(int16_t)d6_w * 2)); /* 0x00B56C move.l $b4ea(pc,d6.w*2),d4 */
    uint16_t d5_w = rd16(m, r->a[4] + 4u);                         /* 0x00B576 move.w $4(a4),d5 */
    uint16_t d0_w = rd16(m, r->a[3]);                              /* 0x00B57A move.w (a3),d0 */

    r->d[6] = (r->d[6] & 0xFFFF0000u) | d6_w;
    d4 = (d4 & 0xFFFF0000u) | 0x0800u;                             /* 0x00B572 move.w #$800,d4 */
    r->d[4] = d4;
    r->d[5] = (r->d[5] & 0xFFFF0000u) | d5_w;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0_w;

    if (d0_w != 0u) {                                              /* 0x00B57C beq.b $b582 */
        int rc;
        push_long(m, r, 0x0000B582u);                              /* 0x00B57E jsr $3e3c.w */
        rc = Kk_003E3C(m, r);
        if (rc != 0) {
            return rc;
        }
    }

    d6_w = (uint16_t)(rd16(m, a6 + 4u) - 1u);                      /* 0x00B582 subq.w #$1,$4(a6) */
    wr16(m, a6 + 4u, d6_w);
    if ((int16_t)d6_w < 0) {                                       /* 0x00B586 bpl.b $b554 */
        /* 0x00B588 (not run in this copy, not counted here: validated in another file) */
        wr32(m, a6, 0x0000B590u);
    }
    r->a[7] += 4u;                                                 /* 0x00B554 / 0x00B58E rts */
    return 0;
}
