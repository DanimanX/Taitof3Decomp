/* ROM 0x00E666: update sprite slot A4's tile (+4), x (+6), y (+0xA), and
 * layer (+0xE) for object A6's credit/continue prompt arm (via 0x0ED5CC and
 * 0x00E784). */
#include "bb_auto.h"

#define SX(x) ((uint32_t)(int32_t)(int16_t)(uint16_t)(x))

/* ROM 0x00E784: pick sprite tile +4 from 0x00E7C0 / 0x00E7C8 tables. */
static void h_00E784(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];
    uint16_t d0, d1;

    if (rd16(m, 0x000FFFFEu) == 2u) {          /* 0x00E784-0x00E78C */
        /* 0x00E7A0 (no capture reaches it yet, not counted) */
        d0 = rd16(m, a5 - 0x7DA6u);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        d1 = rd16(m, a5 - 0x7DD4u);
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        if (d1 == 0u) {
            wr16(m, a4 + 4u, rd16(m, 0x0000E7C0u + SX(d0) * 2u));
        } else {
            d0 = (uint16_t)(d0 - d1);
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
            wr16(m, a4 + 4u, rd16(m, 0x0000E7C8u + SX(d0) * 2u));
        }
        r->a[7] += 4u;
        return;
    }
    d0 = (rd16(m, a5 - 0x7DA4u) == 1u) ? 0xFFFFu : 0u; /* 0x00E78E-0x00E796 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    wr16(m, a4 + 4u, rd16(m, 0x0000E7C0u + SX(d0) * 2u)); /* 0x00E798 */
    r->a[7] += 4u;                             /* 0x00E79E rts */
}

int Bb_00E666(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a4 = r->a[4];
    uint16_t d0, d1;

    push_long(m, r, 0x0000E66Cu);              /* 0x00E666 jsr 0x0ED5CC */
    if (Bb_0ED5CC(m, r) < 0)
        return -1;
    if ((uint8_t)r->d[0] == 0u) {              /* 0x00E66C tst.b d0 ; bne */
        /* 0x00E670 (no capture reaches it yet, not counted) */
        wr16(m, a4 + 4u, rd16(m, 0x0000E6ECu + SX(r->d[7]) * 2u));
    } else {
        push_long(m, r, 0x0000E67Cu);          /* 0x00E678 bsr.w 0x00E784 */
        h_00E784(m, r);
    }

    /* 0x00E684: shared position and layer tail */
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
