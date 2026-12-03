/* ROM 0x0D04BC: set the object flags and advance its flight state. */
#include "bb_auto.h"

/* ROM 0x0D165E: initialize the flight angle and advance the state. */
static int init_flight(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    r->d[0] = rd8(m, a6 + 0x71u);              /* 0x0D165E-0x0D1660 */
    wr8(m, a6 + 0x72u, rd8(m, 0x0D1670u + r->d[0])); /* 0x0D1664 */
    wr8(m, a6 + 0x6Bu, rd8(m, a6 + 0x6Bu) + 1u); /* 0x0D166A */
    r->a[7] += 4u;                             /* 0x0D166E rts */
    return 0;
}

/* ROM 0x0D167A: turn in flight and switch to straight flight at angle 0xC0. */
/* ROM 0x0D16F4: fly straight at angle 0xC0. */
static int move_in_flight(const f3mem_t *m, f3regs_t *r, int turning)
{
    uint32_t a6 = r->a[6];
    uint32_t counter = r->a[5] + 0x6EFFu;
    uint16_t angle = 0xC0u;
    int16_t x, y;

    if (turning) {
        uint8_t old_angle = rd8(m, a6 + 0x72u); /* 0x0D167A-0x0D167C */
        angle = (uint8_t)(old_angle + (((uint8_t)(old_angle - 0x40u) & 0x80u) ? -2 : 2)); /* 0x0D1680-0x0D168C */
        wr8(m, a6 + 0x72u, (uint8_t)angle);     /* 0x0D1686 / 0x0D168C */
        r->d[0] = angle;                       /* 0x0D1690-0x0D1692 */
    }

    push_word(m, r, angle);                    /* 0x0D1696 / 0x0D16F4 */
    push_word(m, r, 0x60u);                    /* 0x0D1698 / 0x0D16F8 */
    push_long(m, r, 0u);                       /* 0x0D169C / 0x0D16FC */
    push_long(m, r, 0u);                       /* 0x0D16A2 / 0x0D1702 */
    push_long(m, r, turning ? 0x0D16AEu : 0x0D170Eu); /* 0x0D16A8 / 0x0D1708 */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;

    r->d[0] = rd32(m, r->a[7] + 4u);           /* 0x0D16AE / 0x0D170E */
    r->d[1] = rd32(m, r->a[7]);                /* 0x0D16B2 / 0x0D1712 */
    r->a[7] += 0x0Cu;                          /* 0x0D16B4 / 0x0D1714 */
    wr32(m, a6 + 6u, rd32(m, a6 + 6u) + r->d[0]); /* 0x0D16B8 / 0x0D1718 */
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + r->d[1]); /* 0x0D16BC / 0x0D171C */

    x = (int16_t)rd16(m, a6 + 6u);
    y = (int16_t)rd16(m, a6 + 0x0Au);
    if (turning) {
        if (x < -32 || x > 0x160 || y < -32 || y >= 0x100) { /* 0x0D16C0-0x0D16DE */
            wr32(m, a6, 0u);                   /* 0x0D16E0 */
            wr8(m, counter, rd8(m, counter) + 1u); /* 0x0D16E2 */
        }
        if (rd8(m, a6 + 0x72u) == 0xC0u)       /* 0x0D16E6-0x0D16EC */
            wr8(m, a6 + 0x6Bu, rd8(m, a6 + 0x6Bu) + 1u); /* 0x0D16EE */
    } else if (y < -16 || y > 0xF0 || x < -16 || x >= 0x150) { /* 0x0D1720-0x0D173E */
        wr8(m, counter, rd8(m, counter) + 1u);  /* 0x0D1740 */
        wr32(m, a6, 0u);                       /* 0x0D1744 */
    }

    r->a[7] += 4u;                             /* 0x0D16F2 / 0x0D1746 rts */
    return 0;
}

/* ROM 0x0D1642: dispatch the flight state in the byte at A6+0x6B. */
static int flight_step(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd8(m, r->a[6] + 0x6Bu);         /* 0x0D1642-0x0D1644 */
    uint32_t target = rd32(m, 0x0D1652u + r->d[0] * 4u);

    push_long(m, r, 0x0D164Eu);                /* 0x0D1648 */
    switch (target) {
    case 0x0D165Eu:
        init_flight(m, r);
        break;
    case 0x0D167Au:
    case 0x0D16F4u:
        if (move_in_flight(m, r, target == 0x0D167Au) < 0)
            return -1;
        break;
    default:
        return -1;
    }
    r->a[7] += 4u;                             /* 0x0D164E nop / 0x0D1650 rts */
    return 0;
}

int Bb_0D04BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    wr8(m, a6 + 1u, rd8(m, a6 + 1u) | 0x80u); /* 0x0D04BC */
    wr8(m, a6, rd8(m, a6) | 0x04u); /* 0x0D04C2 */
    push_long(m, r, 0x0D04CAu);                /* 0x0D04C6 */
    if (flight_step(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x0D04CA rts */
    return 0;
}
