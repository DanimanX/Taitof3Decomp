/* ROM 0x00DCC6: Generate clipped per-line scroll records from two fixed-point endpoints. */
#include "gl_auto.h"

int Gl_00DCC6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t table = r->a[1];
    wr16(m, table + 2u, (uint16_t)r->d[5]);               /* 0x00DCC6 */
    int reverse = (uint8_t)r->d[4] != 0u;                  /* 0x00DCCA..0x00DCCC */
    wr16(m, table, reverse);                              /* 0x00DCCE..0x00DCD2 */
    r->a[2] = table + 8u;                                 /* 0x00DCD6 */
    r->d[4] = set_word(r->d[4], 0x0100u);                 /* 0x00DCDA */
    r->d[5] = set_word(r->d[5], 0xFF00u);                 /* 0x00DCDE */
    r->d[7] = (uint32_t)(int32_t)(int16_t)(r->d[7] + 1u); /* 0x00DCE2..0x00DCE4 */
    int32_t divisor = (int32_t)r->d[7];
    r->d[2] -= r->d[0];                                   /* 0x00DCE6 */
    if (divisor == 0)                                    /* 0x00DCE8 division exception */
        return -1;
    int64_t x_step = (int64_t)(int32_t)r->d[2] / divisor; /* 0x00DCE8 */
    if (x_step <= INT32_MAX)
        r->d[2] = (uint32_t)x_step;
    r->a[3] = r->d[2];                                    /* 0x00DCEC */
    r->d[3] -= r->d[1];                                   /* 0x00DCEE */
    int64_t y_step = (int64_t)(int32_t)r->d[3] / divisor; /* 0x00DCF0 */
    if (y_step <= INT32_MAX)
        r->d[3] = (uint32_t)y_step;
    r->a[4] = r->d[3];                                    /* 0x00DCF4 */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);            /* 0x00DCF6 */

    unsigned shift = r->d[6] & 63u;
    /* 0x00DCF8..0x00DCFA: select how to skip lines outside the window. */
    do {
        /* 0x00DCFC..0x00DD00 / 0x00DD4C..0x00DD50 */
        uint16_t y = (r->d[1] >> 16) - (uint16_t)r->d[5];
        r->d[2] = (r->d[1] << 16) | y;
        if ((int16_t)y >= 0) {                            /* 0x00DD02, 0x00DD52 */
            y = shift < 16u ? (unsigned)y >> shift : 0u;  /* 0x00DD04, 0x00DD54 */
            r->d[2] = set_word(r->d[2], y);
            if (y != 0u)                                  /* 0x00DD06, 0x00DD56 */
                goto emit;
        }
        if (reverse) {
            wr16(m, table + 2u, rd16(m, table + 2u) - 1u); /* 0x00DD58 */
        } else {
            r->d[0] += r->a[3];                           /* 0x00DD08 */
            r->d[1] += r->a[4];                           /* 0x00DD0A */
            wr16(m, table + 2u, rd16(m, table + 2u) + 1u); /* 0x00DD0C */
        }
        r->d[7] = set_word(r->d[7], r->d[7] - 1u);        /* 0x00DD10, 0x00DD5C */
    } while ((uint16_t)r->d[7] != 0xFFFFu);
    wr16(m, table, 0xFFFFu);                              /* 0x00DD14, 0x00DD60 */
    r->a[7] += 4u;                                        /* 0x00DD18, 0x00DD64 */
    return 0;

emit:
    do {
        uint16_t y = (r->d[1] >> 16) - (uint16_t)r->d[5];  /* 0x00DD1A..0x00DD1E */
        r->d[2] = (r->d[1] << 16) | y;
        if ((int16_t)y < 0)                               /* 0x00DD20 */
            break;
        r->d[3] = (uint32_t)((int32_t)r->d[0] >> 8);       /* 0x00DD22..0x00DD24 */
        wr32(m, r->a[2], r->d[3]);                        /* 0x00DD26 */
        r->a[2] += 4u;
        wr16(m, r->a[2], y);                              /* 0x00DD28 */
        r->a[2] += 2u;
        y = shift < 16u ? (unsigned)y >> shift : 0u;      /* 0x00DD2A */
        r->d[2] = set_word(r->d[2], y);
        if (y == 0u)                                      /* 0x00DD2C */
            break;
        y = (uint16_t)r->d[4] - y;                        /* 0x00DD2E..0x00DD30 */
        r->d[2] = set_word(r->d[2], y);
        wr16(m, r->a[2], y);                              /* 0x00DD32 */
        r->a[2] += 2u;
        r->d[0] += r->a[3];                               /* 0x00DD34 */
        r->d[1] += r->a[4];                               /* 0x00DD36 */
        r->d[7] = set_word(r->d[7], r->d[7] - 1u);        /* 0x00DD38 */
    } while ((uint16_t)r->d[7] != 0xFFFFu);

    r->d[0] = (r->a[2] - table - 8u) >> 3;               /* 0x00DD3C..0x00DD42 */
    r->d[0] = set_word(r->d[0], r->d[0] - 1u);            /* 0x00DD44 */
    wr16(m, table + 4u, (uint16_t)r->d[0]);               /* 0x00DD46 */
    r->a[7] += 4u;                                        /* 0x00DD4A */
    return 0;
}
