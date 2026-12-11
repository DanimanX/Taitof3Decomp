/* ROM 0x002260: Decode tile rows right to left, stepping down between rows. */
#include "gl_auto.h"

int Gl_002260(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 16u;                                          /* 0x002260 MOVEM.L */
    wr32(m, r->a[7], r->d[5]);
    wr32(m, r->a[7] + 4u, r->d[6]);
    wr32(m, r->a[7] + 8u, r->d[7]);
    wr32(m, r->a[7] + 12u, r->a[2]);

    r->d[0] = (r->d[0] & 0x01FFFFFFu) | 0x44000000u;         /* 0x002264..0x00226A */
    unsigned columns = 1u + rd8(m, r->a[1]++);               /* 0x002270..0x002274 */
    unsigned rows = 1u + rd8(m, r->a[1]++);                  /* 0x002272..0x002276 */
    r->d[1] = set_word(r->d[1], (uint16_t)columns);           /* 0x002278..0x00227A */
    r->a[0] += 4u * columns;                                 /* 0x00227C */

    unsigned run_left = 0u;
    int run_increments = 0;
    for (unsigned row = 0; row < rows; ++row) {
        uint32_t cursor = r->a[0];                           /* 0x002280..0x002282 */
        for (unsigned column = 0; column < columns; ++column) {
            if (run_left == 0u) {
                uint16_t token = rd16(m, r->a[1]);           /* 0x002284 */
                r->a[1] += 2u;
                r->d[0] = set_word(r->d[0], token);
                if (token & 0x8000u) {                      /* 0x002286 */
                    run_increments = token >= 0xF000u;      /* 0x0022B2..0x0022B6 */
                    run_left = 1u + (token & 0x0FFFu);      /* 0x0022B8..0x0022BA / 0x0022FA..0x0022FC */
                    r->d[1] = set_word(r->d[1], (uint16_t)(run_left - 1u));
                    r->d[0] = set_word(r->d[0], rd16(m, r->a[1])); /* 0x0022BE / 0x002300 */
                    r->a[1] += 2u;
                }
            }

            cursor -= 4u;                                    /* 0x00228A / 0x00229E / 0x0022C2 / 0x0022DE / 0x002302 */
            if ((run_left && run_increments) || (uint16_t)r->d[0] != 0u)
                wr32(m, cursor, r->d[0]);                    /* 0x002288 / 0x0022C0 select writes or skips */

            if (run_left) {
                if (run_increments)
                    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 1u)); /* 0x002304 */
                --run_left;                                 /* 0x0022C4..0x0022C6 / 0x0022E0..0x0022E2 / 0x002306..0x002308 */
                r->d[1] = set_word(r->d[1], (uint16_t)(run_left - 1u));
            }
            /* DBRA advances the column, retaining any unfinished run. */
            /* 0x00228C / 0x0022A0 / 0x0022C8 / 0x0022E4 / 0x00230A */
        }
        r->a[0] += 0x100u;                                   /* 0x002290 / 0x0022A4 / 0x0022CC / 0x0022E8 / 0x00230E */
        /* 0x002294 / 0x0022A8 / 0x0022D0..0x0022D4 / 0x0022EC..0x0022F0 / 0x002312..0x002316 */
    }

    /* 0x002298 / 0x0022AC / 0x0022D8 / 0x0022F4 / 0x00231A MOVEM.L */
    r->d[5] = rd32(m, r->a[7]);
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[2] = rd32(m, r->a[7] + 12u);
    r->a[7] += 20u;      /* 0x00229C / 0x0022B0 / 0x0022DC / 0x0022F8 / 0x00231E RTS */
    return 0;
}
