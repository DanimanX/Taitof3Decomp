/* ROM 0x03BDF8: scan the 8 slots at A4+0xA0 (stride 0x1C) for the first negative
 * word and, when found, append 7 longs (table entry indexed by the word at
 * A4+0x26, then three "field+delta" pairs and three extra longs) after it. */
#include "gl_auto.h"

int Gl_03BDF8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t a3 = a4 + 0x00A0u;
    int i;

    r->d[7] = 7u;                                   /* 0x03BDF8 moveq #$7,d7   */
                                                     /* 0x03BDFA lea.l $a0(a4),a3 */

    /* 0x03BDFE tst.w (a3) / 0x03BE00 bmi.b $3BE0C / 0x03BE02 lea.l $1c(a3),a3
     * 0x03BE06 dbra d7,$3BDFE  -> d7 = 6-i after step i, -1 ends the scan.   */
    for (i = 0; i < 8; i++) {
        if ((int16_t)rd16(m, a3) < 0) break;        /* 0x03BDFE / 0x03BE00 */
        a3 += 0x1cu;                                /* 0x03BE02 */
        r->d[7] = 6u - (uint32_t)i;                 /* 0x03BE06 dbra */
    }

    if (i < 8) {                                    /* branch taken at 0x03BE00 */
        int32_t idx;

        idx = (int32_t)(int16_t)rd16(m, a4 + 0x26u);            /* 0x03BE0C move.w $26(a4),d3 */
        wr32(m, a3, rd32(m, 0x0003BE46u + (uint32_t)(idx * 4)));/* 0x03BE10 move.l tbl(pc,d3.w*4),(a3)+ */
        a3 += 4u;
        /* 0x03BE14 nop */
        wr16(m, a4 + 0x26u, (uint16_t)(rd16(m, a4 + 0x26u) + 1u)); /* 0x03BE16 addq.w #$1,$26(a4) */

        r->d[3] = rd32(m, a4 + 0x34u) + rd32(m, a4 + 0x28u);     /* 0x03BE1A / 0x03BE1E */
        wr32(m, a3, r->d[3]); a3 += 4u;                          /* 0x03BE22 */
        wr32(m, a3, rd32(m, a4 + 0x48u)); a3 += 4u;              /* 0x03BE24 */

        r->d[3] = rd32(m, a4 + 0x38u) + rd32(m, a4 + 0x2Cu);     /* 0x03BE28 / 0x03BE2C */
        wr32(m, a3, r->d[3]); a3 += 4u;                          /* 0x03BE30 */
        wr32(m, a3, rd32(m, a4 + 0x4Cu)); a3 += 4u;              /* 0x03BE32 */

        r->d[3] = rd32(m, a4 + 0x3Cu) + rd32(m, a4 + 0x30u);     /* 0x03BE36 / 0x03BE3A */
        wr32(m, a3, r->d[3]); a3 += 4u;                          /* 0x03BE3E */
        wr32(m, a3, rd32(m, a4 + 0x50u)); a3 += 4u;              /* 0x03BE40 */
    }

    r->a[3] = a3;
    r->a[7] = sp + 4u;                              /* 0x03BE0A / 0x03BE44 rts */
    return 0;
}
