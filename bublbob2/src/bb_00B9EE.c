/* ROM 0x00B9EE: select starting round/stage numbers at A5+0xF6 / A5+0xF8 from
 * the 8-entry table at 0x00BA1E indexed by (A5-0x3274) & 7 (unless ROM 0xBA40
 * is non-zero). */
#include "bb_auto.h"

int Bb_00B9EE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd16(m, 0x0000BA40u) != 0u) {          /* 0x00B9EE tst.w $ba40.l ; beq.b $ba04 */
        /* 0x00B9F6 (no capture reaches it yet, not counted) */
        wr16(m, a5 + 0x00F6u, 0x0010u);
        wr16(m, a5 + 0x00F8u, 0x0001u);
    } else {
        uint16_t d0 = (uint16_t)(rd16(m, a5 - 0x3274u) & 7u); /* 0x00BA04..0x00BA08 */

        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        wr16(m, a5 + 0x01DEu, d0);             /* 0x00BA0C move.w d0, $1de(a5) */
        wr16(m, a5 + 0x00F6u, rd16(m, 0x0000BA1Eu + (uint32_t)d0 * 4u)); /* 0x00BA10 */
        wr16(m, a5 + 0x00F8u, rd16(m, 0x0000BA20u + (uint32_t)d0 * 4u)); /* 0x00BA16 */
    }
    r->a[7] += 4u;                             /* 0x00BA02 / 0x00BA1C rts */
    return 0;
}
