/* ROM 0x0D4CD8: select the turn for a right wall or floor collision. */
#include "bb_auto.h"

/* ROM 0x0D4E0A: return immediately. */
static void return_from_hook(f3regs_t *r)
{
    r->a[7] += 4u;                                      /* 0x0D4E0A */
}

/* ROM 0x0D4D94: replace the current, saved and target angles using the saved angle's quadrant. */
static void turn_at_corner(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t object = r->a[6];

    push_long(m, r, 0x0D4D98u);                         /* 0x0D4D94 */
    return_from_hook(r);
    const uint8_t quadrant = rd8(m, object + 0x63u) >> 6; /* 0x0D4D98-0x0D4D9E */
    const uint8_t angle = rd8(m, 0x0D4DB2u + quadrant); /* 0x0D4DA0 */
    r->d[2] = angle;
    wr8(m, object + 0x60u, angle);                       /* 0x0D4DA4 */
    wr8(m, object + 0x63u, angle);                       /* 0x0D4DA8 */
    wr8(m, object + 0x62u, angle);                       /* 0x0D4DAC */
    r->a[7] += 4u;                                      /* 0x0D4DB0 */
}

/* ROM 0x0D4DB6: set the target angle and turn direction after a side collision. */
static void turn_at_wall(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t object = r->a[6];

    push_long(m, r, 0x0D4DBAu);                         /* 0x0D4DB6 */
    return_from_hook(r);
    r->d[2] = rd8(m, object + 0x63u) >> 6;               /* 0x0D4DBA-0x0D4DC0 */
    wr8(m, object + 0x62u, rd8(m, 0x0D4DD8u + r->d[2] * 2u)); /* 0x0D4DC2-0x0D4DCA */
    wr8(m, object + 0x61u, rd8(m, 0x0D4DD9u + r->d[2] * 2u)); /* 0x0D4DCC-0x0D4DD4 */
    r->a[7] += 4u;                                      /* 0x0D4DD6 */
}

/* ROM 0x0D4DE0: set the target angle and turn direction after a vertical collision. */
static void turn_at_vertical_limit(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t object = r->a[6];

    push_long(m, r, 0x0D4DE4u);                         /* 0x0D4DE0 */
    return_from_hook(r);
    r->d[2] = rd8(m, object + 0x63u) >> 6;               /* 0x0D4DE4-0x0D4DEA */
    wr8(m, object + 0x62u, rd8(m, 0x0D4E02u + r->d[2] * 2u)); /* 0x0D4DEC-0x0D4DF4 */
    wr8(m, object + 0x61u, rd8(m, 0x0D4E03u + r->d[2] * 2u)); /* 0x0D4DF6-0x0D4DFE */
    r->a[7] += 4u;                                      /* 0x0D4E00 */
}

int Bb_0D4CD8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t object = r->a[6];
    const int at_wall = (rd8(m, object + 1u) & 4u) != 0u; /* 0x0D4CD8-0x0D4CDE */
    const int at_vertical_limit = (rd8(m, object + 2u) & 2u) != 0u; /* 0x0D4CE0-0x0D4CE6 / 0x0D4CEE-0x0D4CF4 */

    if (at_wall && at_vertical_limit) {
        push_long(m, r, 0x0D4CECu);                /* 0x0D4CE8 */
        turn_at_corner(m, r);
    } else if (at_wall) {
        push_long(m, r, 0x0D4D00u);                /* 0x0D4CFC */
        turn_at_wall(m, r);
    } else if (at_vertical_limit) {
        push_long(m, r, 0x0D4CFAu);                /* 0x0D4CF6 */
        turn_at_vertical_limit(m, r);
    }

    r->a[7] += 4u;                                      /* 0x0D4CEC / 0x0D4CFA / 0x0D4D00 / 0x0D4D02 */
    return 0;
}
