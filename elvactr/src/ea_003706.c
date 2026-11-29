/* ROM 0x003706: compute a scaled/offset value from A5 offsets and store low 7 bits to A5-0x7E18 */
#include "ea_auto.h"

int Ea_003706(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0];

    r->a[7] = sp - 4u;                            /* 0x003706 movem.l d0, -(a7) */
    wr32(m, r->a[7], d0);

    int16_t val1 = (int16_t)rd16(m, a5 - 0x7F2Au); /* 0x00370C */
    int16_t val2 = rd16(m, a5 - 0x7E1Cu);         /* 0x003710 */
    int16_t val3 = rd16(m, a5 - 0x7E1Au);         /* 0x00371C/0x372E/0x373C */

    if (val2 != 0) {
        val1 -= 0x20;                              /* 0x003716 */
        if (val1 >= 0) {
            val1 = (int16_t)(uint16_t)val3;        /* 0x00373C */
        } else {
            val1 = (int16_t)((val1 * val3) >> 8);  /* 0x00371C..0x003722 */
            val1 += val3;
        }
    } else {
        val1 -= 0x20;                              /* 0x003728 */
        if (val1 <= 0) {
            val1 = (int16_t)(uint16_t)val3;        /* 0x00373C */
        } else {
            val1 = (int16_t)((val1 * val3) >> 8);  /* 0x00372E..0x003736 */
            val1 += val3;
            val1 = -val1;
        }
    }

    val1 &= 0x7F;                                  /* 0x003740 */
    wr8(m, a5 - 0x7E18u, (uint8_t)val1);           /* 0x003744 */

    r->d[0] = rd32(m, r->a[7]);                    /* 0x003748 movem.l (a7)+, d0 */
    r->a[7] = sp + 4u;                             /* the rts pops the caller's PC */
    return 0;
}
