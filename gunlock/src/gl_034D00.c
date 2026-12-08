/* ROM 0x034D00: build a 192-byte command block backwards from A0, interleaving fixed opcodes with words read from A4 */
#include "gl_auto.h"

int Gl_034D00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint32_t d1 = r->d[1];
    uint32_t d4 = r->d[4];
    uint32_t d5 = r->d[5];

    /* 034D00 */
    a0 -= 8u;
    /* 034D02 */
    wr16(m, a0, 0x7700);
    /* 034D06 */
    a0 -= 8u;
    /* 034D08 */
    wr16(m, a0, rd16(m, a4));
    a4 += 2u;
    /* 034D0A */
    a0 -= 8u;
    /* 034D0C */
    wr16(m, a0, 0x7f00);
    /* 034D10 */
    a0 -= 8u;
    /* 034D12 */
    wr16(m, a0, rd16(m, a4));
    a4 += 2u;
    /* 034D14 */
    a0 -= 8u;
    /* 034D16 */
    wr16(m, a0, 0x7f00);
    /* 034D1A */
    a0 -= 8u;
    /* 034D1C */
    wr16(m, a0, rd16(m, a4));
    a4 += 2u;
    /* 034D1E */
    a0 -= 8u;
    /* 034D20 */
    wr16(m, a0, 0xcf00);
    /* 034D24 */
    a0 -= 8u;
    /* 034D26 */
    wr16(m, a0, rd16(m, a4));
    a4 += 2u;
    /* 034D28 */
    a0 -= 8u;
    /* 034D2A */
    wr16(m, a0, 0x7f00);
    /* 034D2E */
    a0 -= 8u;
    /* 034D30 */
    wr16(m, a0, rd16(m, a4));
    a4 += 2u;
    /* 034D32 */
    a0 -= 8u;
    /* 034D34 */
    wr16(m, a0, 0x7f00);
    /* 034D38 */
    a0 -= 8u;
    /* 034D3A */
    wr16(m, a0, rd16(m, a4));
    a4 += 2u;
    /* 034D3C */
    a0 -= 8u;
    /* 034D3E */
    wr16(m, a0, 0x7f00);
    /* 034D42 */
    a0 -= 8u;
    /* 034D44 */
    wr16(m, a0, rd16(m, a4));
    a4 += 2u;
    /* 034D46 */
    a0 -= 8u;
    /* 034D48 */
    wr16(m, a0, 0xcf00);
    /* 034D4C */
    a0 -= 8u;
    /* 034D4E */
    wr16(m, a0, rd16(m, a4));
    a4 += 2u;
    /* 034D50 */
    a0 -= 8u;
    /* 034D52 */
    wr16(m, a0, 0x7f00);
    /* 034D56 */
    a0 -= 8u;
    /* 034D58 */
    wr16(m, a0, rd16(m, a4));
    a4 += 2u;
    /* 034D5A */
    a0 -= 8u;
    /* 034D5C */
    wr16(m, a0, 0x7f00);
    /* 034D60 */
    a0 -= 8u;
    /* 034D62 */
    wr16(m, a0, rd16(m, a4));
    a4 += 2u;
    /* 034D64 */
    a0 -= 8u;
    /* 034D66 */
    wr16(m, a0, 0x7f00);
    /* 034D6A */
    a0 -= 8u;
    /* 034D6C */
    wr16(m, a0, rd16(m, a4));
    a4 += 2u;
    /* 034D6E */
    a0 -= 8u;
    /* 034D70 */
    d5 |= 0x0B00u;
    /* 034D74 */
    wr16(m, a0, (uint16_t)d5);
    /* 034D76 */
    a0 -= 4u;
    wr32(m, a0, d1);
    /* 034D78 */
    a0 -= 2u;
    wr16(m, a0, (uint16_t)d4);
    /* 034D7A */
    a0 -= 2u;
    wr16(m, a0, rd16(m, a4));

    r->a[0] = a0;
    r->a[4] = a4;
    r->d[1] = d1;
    r->d[4] = d4;
    r->d[5] = d5;
    r->a[7] = r->a[7] + 4u; /* rts */
    return 0;
}
