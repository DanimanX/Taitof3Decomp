/* ROM 0x0D7738: reflect the heading on left wall or ceiling contact. */
#include "bb_auto.h"

/* ROM 0x0D78CE: return immediately. */
static void collision_hook(f3regs_t *r)
{
    r->a[7] += 4u;                            /* 0x0D78CE */
}

/* ROM 0x0D7858: replace the current, previous and target headings after a corner hit. */
static void reflect_corner(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];

    push_long(m, r, 0x0D785Cu);              /* 0x0D7858 */
    collision_hook(r);
    r->d[2] = rd8(m, enemy + 0x63u) >> 6;    /* 0x0D785C-0x0D7862 */
    r->d[2] = rd8(m, 0x0D7876u + r->d[2]); /* 0x0D7864 */
    wr8(m, enemy + 0x60u, r->d[2]);          /* 0x0D7868 */
    wr8(m, enemy + 0x63u, r->d[2]);          /* 0x0D786C */
    wr8(m, enemy + 0x62u, r->d[2]);          /* 0x0D7870 */
    r->a[7] += 4u;                           /* 0x0D7874 */
}

/* ROM 0x0D787A: select target heading and turn direction after a wall hit. */
static void reflect_wall(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    uint32_t entry;

    push_long(m, r, 0x0D787Eu);              /* 0x0D787A */
    collision_hook(r);
    r->d[2] = rd8(m, enemy + 0x63u) >> 6;    /* 0x0D787E-0x0D7884 */
    entry = 0x0D789Cu + 2u * r->d[2];
    wr8(m, enemy + 0x62u, rd8(m, entry));    /* 0x0D7886-0x0D788E */
    wr8(m, enemy + 0x61u, rd8(m, entry + 1u)); /* 0x0D7890-0x0D7898 */
    r->a[7] += 4u;                           /* 0x0D789A */
}

/* ROM 0x0D78A4: select target heading and turn direction after vertical contact. */
static void reflect_vertical(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    uint32_t entry;

    push_long(m, r, 0x0D78A8u);              /* 0x0D78A4 */
    collision_hook(r);
    r->d[2] = rd8(m, enemy + 0x63u) >> 6;    /* 0x0D78A8-0x0D78AE */
    entry = 0x0D78C6u + 2u * r->d[2];
    wr8(m, enemy + 0x62u, rd8(m, entry));    /* 0x0D78B0-0x0D78B8 */
    wr8(m, enemy + 0x61u, rd8(m, entry + 1u)); /* 0x0D78BA-0x0D78C2 */
    r->a[7] += 4u;                           /* 0x0D78C4 */
}

int Bb_0D7738(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];

    if (rd8(m, enemy + 1u) & 8u) {          /* 0x0D7738-0x0D773E */
        if (rd8(m, enemy + 2u) & 1u) {      /* 0x0D7740-0x0D7746 */
            push_long(m, r, 0x0D774Cu);      /* 0x0D7748 */
            reflect_corner(m, r);
        } else {
            push_long(m, r, 0x0D7760u);      /* 0x0D775C */
            reflect_wall(m, r);
        }
    } else if (rd8(m, enemy + 2u) & 1u) {  /* 0x0D774E-0x0D7754 */
        push_long(m, r, 0x0D775Au);          /* 0x0D7756 */
        reflect_vertical(m, r);
    } else {
        r->d[7] = set_word(r->d[7], 1u);      /* 0x0D7762 */
    }
    r->a[7] += 4u;                            /* 0x0D774C, 0x0D775A, 0x0D7760, 0x0D7766 */
    return 0;
}
