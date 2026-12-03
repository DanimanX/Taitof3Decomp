/* ROM 0x0B08D0: update player selection and the eligible-player bits. */
#include "bb_auto.h"

static uint8_t player_state(const f3mem_t *m, uint32_t base, uint8_t player)
{
    return rd8(m, base - 0x3280u + player);
}

/* ROM 0x0B090E: request reselection when the previous player is inactive. */
static void check_player(const f3mem_t *m, f3regs_t *r)
{
    uint32_t base = r->a[5];
    uint8_t player = rd8(m, base + 0x6D0Au);           /* 0x0B090E */
    r->d[0] = player;
    if (player_state(m, base, player) != 2u)          /* 0x0B0914-0x0B091C */
        wr8(m, base + 0x6D08u, rd8(m, base + 0x6D08u) | 8u); /* 0x0B091E */
    r->a[7] += 4u;                                   /* 0x0B0924 */
}

/* ROM 0x0B0926: rotate the selected player and save the previous target. */
static void rotate_player(const f3mem_t *m, f3regs_t *r)
{
    uint32_t base = r->a[5];
    uint8_t player = rd8(m, base + 0x6D09u);
    wr8(m, base + 0x6D0Au, player);                   /* 0x0B0926 */
    wr32(m, base + 0x6D00u, rd32(m, base + 0x6CFCu)); /* 0x0B092C */
    wr8(m, base + 0x6D09u, player ^ 1u);              /* 0x0B0932 */
    if (player_state(m, base, player) != 2u) {         /* 0x0B0938-0x0B0946 */
        player ^= 1u;                                /* 0x0B0948 */
        if (player_state(m, base, player) != 2u) {    /* 0x0B094C-0x0B0954 */
            r->d[0] = player;
            wr32(m, base + 0x6CFCu, UINT32_MAX);       /* 0x0B0964 */
            r->a[7] += 4u;                           /* 0x0B096C */
            return;
        }
        wr8(m, base + 0x6D09u, player);               /* 0x0B0956 */
    }
    r->d[0] = player;
    wr32(m, base + 0x6CFCu, rd32(m, 0x0B089Cu + 4u * player)); /* 0x0B095A */
    r->a[7] += 4u;                                   /* 0x0B0962 */
}

/* ROM 0x0B096E: rebuild the two bits for active, eligible players. */
static void update_mask(const f3mem_t *m, f3regs_t *r)
{
    uint32_t base = r->a[5];
    uint32_t flags = base + 0x6D08u;
    wr8(m, flags, rd8(m, flags) & 0xFCu);             /* 0x0B096E */
    for (int player = 1; player >= 0; --player) {      /* 0x0B0974, 0x0B0994 */
        r->a[0] = rd32(m, 0x0B089Cu + 4u * (uint32_t)player); /* 0x0B0978 */
        if (player_state(m, base, (uint8_t)player) == 2u && /* 0x0B097E-0x0B0986 */
            !(rd8(m, r->a[0] + 1u) & 0x80u))        /* 0x0B0988-0x0B098E */
            wr8(m, flags, rd8(m, flags) | (1u << player)); /* 0x0B0990 */
    }
    r->d[0] = set_word(r->d[0], 0xFFFFu);                      /* 0x0B0994 */
    r->a[7] += 4u;                                   /* 0x0B0998 */
}

int Bb_0B08D0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t base = r->a[5];
    uint32_t flags = base + 0x6D08u;
    uint32_t d0 = r->d[0], a0 = r->a[0];

    push_long(m, r, a0);                             /* 0x0B08D0 */
    push_long(m, r, d0);
    push_long(m, r, 0x0B08D8u);                      /* 0x0B08D4 */
    check_player(m, r);
    r->d[0] = (rd8(m, flags) >> 2) & 3u;              /* 0x0B08D8 */
    push_long(m, r, 0x0B08E4u);                      /* 0x0B08DE */
    switch (r->d[0]) {
    case 0:                                          /* ROM 0x0B08EE: idle handler. */
        break;
    case 1: {
        /* ROM 0x0B08F0: rotate when the countdown underflows. */
        uint32_t timer = base + 0x6D04u;
        uint16_t count = rd16(m, timer);
        wr16(m, timer, (uint16_t)(count - 1u));        /* 0x0B08F0 */
        if (count == 0u) {                            /* 0x0B08F4 */
            push_long(m, r, 0x0B08FAu);              /* 0x0B08F6 */
            rotate_player(m, r);
            wr16(m, timer, rd16(m, base + 0x6D06u)); /* 0x0B08FA */
        }
        break;                                       /* 0x0B0900 */
    }
    default:
        /* ROM 0x0B0902: clear the request and rotate immediately. */
        wr8(m, flags, rd8(m, flags) & 0xF7u);         /* 0x0B0902 */
        push_long(m, r, 0x0B090Cu);                  /* 0x0B0908 */
        rotate_player(m, r);
        break;                                       /* 0x0B090C */
    }
    r->a[7] += 4u;                                   /* dispatch handler's rts */
    push_long(m, r, 0x0B08E8u);                      /* 0x0B08E4 */
    update_mask(m, r);
    r->d[0] = d0;                                    /* 0x0B08E8 */
    r->a[0] = a0;
    r->a[7] += 12u;                                  /* 0x0B08E8-0x0B08EC */
    return 0;
}
