/* ROM 0x0CF7B8: set object flags before processing its current phase. */
#include "bb_auto.h"

/* ROM 0x0D165E: initialize the angle and advance the object phase. */
static int initialize_angle(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6];

    r->d[0] = rd8(m, object + 0x71u);                              /* 0x0D165E-0x0D1660 */
    wr8(m, object + 0x72u, rd8(m, 0x0D1670u + r->d[0]));           /* 0x0D1664 */
    wr8(m, object + 0x6Bu, rd8(m, object + 0x6Bu) + 1u);           /* 0x0D166A */
    r->a[7] += 4u;                                                 /* 0x0D166E rts */
    return 0;
}

/* ROM 0x0D167A: turn the angle, move the object and advance at angle 0xC0. */
static int turn_and_move(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6];
    uint32_t remaining = r->a[5] + 0x6EFFu;
    uint8_t angle = rd8(m, object + 0x72u);                        /* 0x0D167A-0x0D167C */
    int16_t x, y;

    if ((uint8_t)(angle - 0x40u) & 0x80u)                         /* 0x0D1680-0x0D1684 */
        angle -= 2u;                                              /* 0x0D1686-0x0D168A */
    else
        angle += 2u;                                              /* 0x0D168C */
    wr8(m, object + 0x72u, angle);
    r->d[0] = angle;                                               /* 0x0D1690-0x0D1692 */
    push_word(m, r, angle);                                       /* 0x0D1696 */
    push_word(m, r, 0x60u);                                       /* 0x0D1698 */
    push_long(m, r, 0u);                                          /* 0x0D169C */
    push_long(m, r, 0u);                                          /* 0x0D16A2 */
    push_long(m, r, 0x0D16AEu);                                   /* 0x0D16A8 */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7] + 4u);                              /* 0x0D16AE */
    r->d[1] = rd32(m, r->a[7]);                                   /* 0x0D16B2 */
    r->a[7] += 12u;                                                /* 0x0D16B4 */
    wr32(m, object + 6u, rd32(m, object + 6u) + r->d[0]);           /* 0x0D16B8 */
    wr32(m, object + 0x0Au, rd32(m, object + 0x0Au) + r->d[1]);     /* 0x0D16BC */
    x = (int16_t)rd16(m, object + 6u);
    y = (int16_t)rd16(m, object + 0x0Au);
    if (x < -32 || x > 0x160 || y < -32 || y >= 0x100) {            /* 0x0D16C0-0x0D16DE */
        wr32(m, object, 0u);                                       /* 0x0D16E0 */
        wr8(m, remaining, rd8(m, remaining) + 1u);                  /* 0x0D16E2 */
    }
    if (rd8(m, object + 0x72u) == 0xC0u)                           /* 0x0D16E6-0x0D16EC */
        wr8(m, object + 0x6Bu, rd8(m, object + 0x6Bu) + 1u);       /* 0x0D16EE */
    r->a[7] += 4u;                                                 /* 0x0D16F2 rts */
    return 0;
}

/* ROM 0x0D16F4: move at angle 0xC0 and clear the object outside the bounds. */
static int move_straight(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6];
    uint32_t remaining = r->a[5] + 0x6EFFu;
    int16_t x, y;

    push_word(m, r, 0xC0u);                                       /* 0x0D16F4 */
    push_word(m, r, 0x60u);                                       /* 0x0D16F8 */
    push_long(m, r, 0u);                                          /* 0x0D16FC */
    push_long(m, r, 0u);                                          /* 0x0D1702 */
    push_long(m, r, 0x0D170Eu);                                   /* 0x0D1708 */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7] + 4u);                              /* 0x0D170E */
    r->d[1] = rd32(m, r->a[7]);                                   /* 0x0D1712 */
    r->a[7] += 12u;                                                /* 0x0D1714 */
    wr32(m, object + 6u, rd32(m, object + 6u) + r->d[0]);           /* 0x0D1718 */
    wr32(m, object + 0x0Au, rd32(m, object + 0x0Au) + r->d[1]);     /* 0x0D171C */
    y = (int16_t)rd16(m, object + 0x0Au);
    x = (int16_t)rd16(m, object + 6u);
    if (y < -16 || y > 0xF0 || x < -16 || x >= 0x150) {            /* 0x0D1720-0x0D173E */
        wr8(m, remaining, rd8(m, remaining) + 1u);                  /* 0x0D1740 */
        wr32(m, object, 0u);                                       /* 0x0D1744 */
    }
    r->a[7] += 4u;                                                 /* 0x0D1746 rts */
    return 0;
}

/* ROM 0x0D1642: dispatch by the phase byte at A6+0x6B. */
static int run_phase(const f3mem_t *m, f3regs_t *r)
{
    int rc;
    static int (*const phases[])(const f3mem_t *, f3regs_t *) = {
        initialize_angle, turn_and_move, move_straight
    };

    r->d[0] = rd8(m, r->a[6] + 0x6Bu);                            /* 0x0D1642-0x0D1644 */
    if (r->d[0] >= sizeof(phases) / sizeof(phases[0]))
        return -1;
    push_long(m, r, 0x0D164Eu);                                   /* 0x0D1648 jsr */
    rc = phases[r->d[0]](m, r);
    if (rc < 0)
        return -1;
    r->a[7] += 4u;                                                 /* 0x0D164E nop, 0x0D1650 rts */
    return 0;
}

int Bb_0CF7B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6];

    wr8(m, object, rd8(m, object) | 0x04u);                        /* 0x0CF7B8 bset */
    wr8(m, object + 1u, rd8(m, object + 1u) | 0x80u);              /* 0x0CF7BC bset */
    push_long(m, r, 0x0CF7C6u);                                   /* 0x0CF7C2 bsr */
    if (run_phase(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                                 /* 0x0CF7C6 rts */
    return 0;
}
