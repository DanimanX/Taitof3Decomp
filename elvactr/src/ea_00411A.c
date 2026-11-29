/* ROM 0x00411A: install the two words the script pointer A3 points at into
 * A4+0x76 and A4+0x78, save the advanced script pointer at A4+0x1C, then (if
 * flag bit 13 of the byte pair at A4+0x5E is set and A4+0x44 is positive) add
 * A4+0x44 to the word at A4+0xB6:
 *
 *   00411A  move.w (A3)+,A4+0x76
 *   00411E  move.w (A3)+,A4+0x78
 *   004122  bra.w 0x41FE            (shared tail)
 *   0041FE  move.l A3,A4+0x1C
 *   004202  bftst A4+0x5E{13:1}     ; bit 13 from the MSB = bit 5 of byte at A4+0x5F
 *   004208  beq.w 0x4214
 *   00420A  D0 = word A4+0x44
 *   00420E  ble.w 0x4214
 *   004210  add.w D0,A4+0xB6
 *   004214  rts
 *
 * A3 advances by 4, D0's low word is only touched on the taken path, every
 * other register is unchanged. */
#include "ea_auto.h"

int Ea_00411A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint16_t w;

    w = rd16(m, a3);                                /* 0x00411A move.w (A3)+ */
    a3 += 2u;
    wr16(m, a4 + 0x0076u, w);

    w = rd16(m, a3);                                /* 0x00411E move.w (A3)+ */
    a3 += 2u;
    wr16(m, a4 + 0x0078u, w);

    /* 0x0041FE: shared tail of the 0x41xx script-step handlers. */
    wr32(m, a4 + 0x001Cu, a3);                      /* 0x0041FE move.l A3,A4+0x1C */

    if ((rd8(m, a4 + 0x005Fu) & 0x04u) != 0u) {     /* 0x004202 bftst A4+0x5E{13:1} */
        w = rd16(m, a4 + 0x0044u);                  /* 0x00420A move.w A4+0x44,D0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)w;
        if ((int16_t)w > 0) {                       /* 0x00420E ble.w 0x4214 */
            uint16_t cur = rd16(m, a4 + 0x00B6u);
            wr16(m, a4 + 0x00B6u, (uint16_t)(cur + w)); /* 0x004210 add.w D0,A4+0xB6 */
        }
    }

    r->a[3] = a3;
    r->a[7] = sp + 4u;                              /* 0x004214 rts pops the return PC */
    return 0;
}
