/* ROM 0x0972CE: precompute six fixed-step slope words A4+0xA8..0xB2 over 63
 * (0x3F) frames using signed 32/16 divisions. */
#include "gl_auto.h"

static uint32_t divs_const63(int32_t num)
{
    int16_t q = (int16_t)(num / 0x3F);
    int16_t rem = (int16_t)(num % 0x3F);
    return ((uint32_t)(uint16_t)rem << 16) | (uint16_t)q;
}

int Gl_0972CE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;

    d0 = divs_const63(0x00006515 - 0x0000CB90); /* 0x0972CE..0x0972DA */
    wr16(m, a4 + 0xA8u, (uint16_t)d0);          /* 0x0972DE move.w d0, $a8(a4) */

    d0 = divs_const63(0x00004D25 - 0x0000EA65); /* 0x0972E2..0x0972EE */
    wr16(m, a4 + 0xAAu, (uint16_t)d0);          /* 0x0972F2 move.w d0, $aa(a4) */

    d0 = divs_const63(0x00002E0F - 0x00000F07); /* 0x0972F6..0x097302 */
    wr16(m, a4 + 0xACu, (uint16_t)d0);          /* 0x097306 move.w d0, $ac(a4) */

    d0 = divs_const63(0x00002A33 - 0x000010C2); /* 0x09730A..0x097316 */
    wr16(m, a4 + 0xAEu, (uint16_t)d0);          /* 0x09731A move.w d0, $ae(a4) */

    d0 = divs_const63(0x00002266 - 0x00000CA3); /* 0x09731E..0x09732A */
    wr16(m, a4 + 0xB0u, (uint16_t)d0);          /* 0x09732E move.w d0, $b0(a4) */

    d0 = divs_const63(0x00001B33 - 0x0000083D); /* 0x097332..0x09733E */
    wr16(m, a4 + 0xB2u, (uint16_t)d0);          /* 0x097342 move.w d0, $b2(a4) */

    r->d[0] = d0;
    r->a[7] += 4u;                              /* 0x097346 rts */
    return 0;
}
