/* ROM 0x00E67E: set sprite slot A4's tile (+4) to 0x03EC and update its
 * x (+6), y (+0xA), and layer (+0xE) from object A6. */
#include "bb_auto.h"

#define SX(x) ((uint32_t)(int32_t)(int16_t)(uint16_t)(x))

int Bb_00E67E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a4 = r->a[4];
    uint16_t d0, d1;

    wr16(m, a4 + 4u, 0x03ECu);                 /* 0x00E67E */
    r->d[0] = (rd8(m, a6) & 0x10u) ? 0xFFFFFFFFu : 0u; /* 0x00E684 bfexts (a6){3:1},d0 */
    d1 = (uint16_t)(rd16(m, 0x0000E6C4u + SX(r->d[0]) * 2u) + rd16(m, a6 + 0x2Eu)); /* 0x00E688-0x00E68C */
    wr16(m, a4 + 6u, d1);                      /* 0x00E690 */
    d1 = (uint16_t)(0xFFE9u + rd16(m, a6 + 0x32u)); /* 0x00E694-0x00E698 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    wr16(m, a4 + 0x0Au, d1);                   /* 0x00E69C */
    d0 = rd16(m, a6 + 0x2Au);                  /* 0x00E6A0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    wr8(m, a4 + 0x0Eu, rd8(m, 0x0000E6E8u + SX(d0))); /* 0x00E6A4 */
    r->a[7] += 4u;                             /* 0x00E6AA rts */
    return 0;
}
