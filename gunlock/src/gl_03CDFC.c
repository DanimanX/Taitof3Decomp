/* ROM 0x03CDFC: takes the first free 0x20-byte slot at A4+0x80 (eight slots,
 * a slot is free when its first long is zero) and fills it from the 8-byte
 * record table at 0x3CE30 (state pointer + pointer to the size word), then
 * stores D5/D2/D3/D0/D4/D1 at +8..+0x1C. */
#include "gl_auto.h"

int Gl_03CDFC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a0 = a4 + 0x80u;                     /* 0x03CDFC lea.l $80(a4),a0 */
    uint32_t a1, t;
    uint32_t d6 = r->d[6];
    uint16_t w;

    r->d[7] = 0x00000007u;                        /* 0x03CE00 moveq #$7,d7 */
    for (;;) {
        if (rd32(m, a0) == 0)                     /* 0x03CE02 tst.l (a0) ; beq */
            break;
        a0 += 0x20u;                              /* 0x03CE06 lea.l $20(a0),a0 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)((r->d[7] & 0xFFFFu) - 1u);
        if ((r->d[7] & 0xFFFFu) == 0xFFFFu) {     /* 0x03CE0A dbra */
            r->a[7] = sp + 4u;                    /* 0x03CE0E rts, no free slot */
            return 0;
        }
    }

    /* 0x03CE10 add.w d6,d6 */
    d6 = (d6 & 0xFFFF0000u) | (uint16_t)((d6 & 0xFFFFu) + (d6 & 0xFFFFu));
    r->d[6] = d6;
    /* 0x03CE12 lea.l $3ce30(pc,d6.w*4),a1 — brief ext word 0x641c, disp8 0x1c,
     * base 0x3ce14 -> 0x3ce30, D6.w index scale 4 */
    t = 0x0003CE30u + (uint32_t)((int32_t)(int16_t)(d6 & 0xFFFFu) * 4);
    a1 = t;
    r->a[1] = a1;

    wr32(m, a0, rd32(m, t + 4u));                 /* 0x03CE18 move.l $4(a1),(a0)+ */
    a0 += 4u;
    w = rd16(m, rd32(m, t));                      /* 0x03CE1C move.w ([a1]),(a0)+ */
    wr16(m, a0, w);
    a0 += 2u;
    a0 += 2u;                                     /* 0x03CE20 addq.l #$2,a0 */
    wr32(m, a0, r->d[5]); a0 += 4u;               /* 0x03CE22 move.l d5,(a0)+ */
    wr32(m, a0, r->d[2]); a0 += 4u;               /* 0x03CE24 move.l d2,(a0)+ */
    wr32(m, a0, r->d[3]); a0 += 4u;               /* 0x03CE26 move.l d3,(a0)+ */
    wr32(m, a0, r->d[0]); a0 += 4u;               /* 0x03CE28 move.l d0,(a0)+ */
    wr32(m, a0, r->d[4]); a0 += 4u;               /* 0x03CE2A move.l d4,(a0)+ */
    wr32(m, a0, r->d[1]); a0 += 4u;               /* 0x03CE2C move.l d1,(a0)+ */

    r->a[0] = a0;
    r->a[7] = sp + 4u;                            /* 0x03CE2E rts */
    return 0;
}
