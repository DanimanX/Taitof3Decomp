/* ROM 0x0023DE: Decode tile rows right to left, starting at the bottom and stepping up. */
#include "gl_auto.h"

int Gl_0023DE(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 16u;                                          /* 0x0023DE MOVEM.L */
    wr32(m, r->a[7], r->d[5]);
    wr32(m, r->a[7] + 4u, r->d[6]);
    wr32(m, r->a[7] + 8u, r->d[7]);
    wr32(m, r->a[7] + 12u, r->a[2]);

    r->d[0] = (r->d[0] & 0x01FFFFFFu) | 0xC4000000u;         /* 0x0023E2..0x0023E8 */
    unsigned columns = 1u + rd8(m, r->a[1]++);               /* 0x0023EE..0x0023F2 */
    unsigned rows = 1u + rd8(m, r->a[1]++);                  /* 0x0023F0..0x0023F4 */
    r->d[1] = set_word(r->d[1], (uint16_t)(rows - 1u));       /* 0x0023F6 */
    r->d[1] <<= 8;                                          /* 0x0023F8 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)r->d[1];          /* 0x0023FA */
    r->d[1] = set_word(r->d[1], (uint16_t)columns);           /* 0x0023FC..0x0023FE */
    r->a[0] += 4u * columns;                                 /* 0x002400 */

    unsigned run_left = 0u;
    int run_increments = 0;
    for (unsigned row = 0; row < rows; ++row) {
        uint32_t cursor = r->a[0];                           /* 0x002404..0x002406 */
        for (unsigned column = 0; column < columns; ++column) {
            if (run_left == 0u) {
                uint16_t token = rd16(m, r->a[1]);           /* 0x002408 */
                r->a[1] += 2u;
                r->d[0] = set_word(r->d[0], token);
                if (token & 0x8000u) {                      /* 0x00240A */
                    run_increments = token >= 0xF000u;      /* 0x002436..0x00243A */
                    run_left = 1u + (token & 0x0FFFu);      /* 0x00243C..0x00243E / 0x00247E..0x002480 */
                    r->d[1] = set_word(r->d[1], (uint16_t)(run_left - 1u));
                    r->d[0] = set_word(r->d[0], rd16(m, r->a[1])); /* 0x002442 / 0x002484 */
                    r->a[1] += 2u;
                }
            }

            cursor -= 4u;                                    /* 0x00240E / 0x002422 / 0x002446 / 0x002462 / 0x002486 */
            if ((run_left && run_increments) || (uint16_t)r->d[0] != 0u)
                wr32(m, cursor, r->d[0]);                    /* 0x00240C / 0x002444 select writes or skips */

            if (run_left) {
                if (run_increments)
                    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 1u)); /* 0x002488 */
                --run_left;                                 /* 0x002448..0x00244A / 0x002464..0x002466 / 0x00248A..0x00248C */
                r->d[1] = set_word(r->d[1], (uint16_t)(run_left - 1u));
            }
            /* DBRA advances the column, retaining any unfinished run. */
            /* 0x002410 / 0x002424 / 0x00244C / 0x002468 / 0x00248E */
        }
        r->a[0] -= 0x100u;                                   /* 0x002414 / 0x002428 / 0x002450 / 0x00246C / 0x002492 */
        /* 0x002418 / 0x00242C / 0x002454..0x002458 / 0x002470..0x002474 / 0x002496..0x00249A */
    }

    /* 0x00241C / 0x002430 / 0x00245C / 0x002478 / 0x00249E MOVEM.L */
    r->d[5] = rd32(m, r->a[7]);
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[2] = rd32(m, r->a[7] + 12u);
    r->a[7] += 20u;      /* 0x002420 / 0x002434 / 0x002460 / 0x00247C / 0x0024A2 RTS */
    return 0;
}
