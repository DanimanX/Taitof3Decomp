/* ROM 0x0B2434: step a kind-0x60 particle slot at A0 (expire at age 0x10, decelerate after 0x0C, advance via Pb_0B4E1C). */
#include "pb_auto.h"

int Pb_0B2434(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint8_t age = (uint8_t)(rd8(m, a0 + 3u) + 1u);   /* 0x0B2434 addi.b #$1, $3(a0) */

    wr8(m, a0 + 3u, age);
    if (age >= 0x10u) {                              /* 0x0B243A..0x0B2440 cmpi.b #$10, $3(a0) ; bcs.b $b2446 */
        wr8(m, a0, 0u);                              /* 0x0B2442 clr.b (a0) */
        r->a[7] += 4u;                               /* 0x0B2444 rts */
        return 0;
    }

    if (age >= 0x0Cu) {                              /* 0x0B2446..0x0B244C cmpi.b #$c, $3(a0) ; bcs.b $b248a */
        uint8_t vx = rd8(m, a0 + 8u);                /* 0x0B244E..0x0B2468 */
        uint8_t sign_x = (uint8_t)(vx & 0x80u);
        uint8_t mag_x = (uint8_t)(vx & 0x3Fu);
        uint8_t sign_y;
        uint8_t mag_y;

        mag_x = (mag_x >= 4u) ? (uint8_t)(mag_x - 4u) : 0u;
        wr8(m, a0 + 8u, (uint8_t)(sign_x | mag_x));

        sign_y = (uint8_t)(rd8(m, a0 + 10u) & 0x80u); /* 0x0B246C..0x0B2486 */
        mag_y = (uint8_t)(rd8(m, a0 + 8u) & 0x3Fu);  /* ROM quirk: reads $8(a0) instead of $a(a0) */
        mag_y = (mag_y >= 4u) ? (uint8_t)(mag_y - 4u) : 0u;
        wr8(m, a0 + 10u, (uint8_t)(sign_y | mag_y));

        r->d[0] = (r->d[0] & 0xFFFFFF00u) | sign_y;
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | mag_y;
    }

    push_long(m, r, 0x000B2490u);                    /* 0x0B248A jsr $b4e1c.l */
    if (Pb_0B4E1C(m, r) < 0) {
        return -1;
    }
    r->a[7] += 4u;                                   /* 0x0B2490 rts */
    return 0;
}
