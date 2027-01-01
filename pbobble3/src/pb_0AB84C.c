/* ROM 0x0AB84C: draw VS-mode win-gem indicators for P1/P2 (via 0x0AE036/0x0AE0BE and Pb_002A70) and "VS" label via Pb_0A9BF8. */
#include "pb_auto.h"

/* ROM 0x0AE0BE: look up static sprite entry in table 0x0C80DC[D2.w] without advancing animation. */
static int sub_0AE0BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, 0x000C80DCu + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[2] * 4u); /* 0x0AE0BE..0x0AE0C4 */
    uint16_t d2w = rd16(m, a1);                     /* 0x0AE0C8 move.w (a1), d2 */

    if (d2w == 0xFFFFu) {                           /* 0x0AE0CA..0x0AE0CE (no capture reaches it yet, not counted) */
        d2w = (uint16_t)((uint16_t)rd8(m, r->a[0] + 2u) - 1u + 0x0108u); /* 0x0AE0D0..0x0AE0DA (no capture reaches it yet, not counted) */
        r->d[2] = (uint32_t)d2w;
    } else {
        r->d[2] = set_word(r->d[2], d2w);
    }

    r->a[1] = rd32(m, a1 + 4u);                     /* 0x0AE0DE..0x0AE0E4 */
    r->a[7] += 4u;                                  /* 0x0AE0E6 rts */
    return 0;
}

static int draw_win_gem(const f3mem_t *m, f3regs_t *r, uint16_t x, uint8_t wins,
                        uint8_t min_active, uint32_t ret_2a70)
{
    uint32_t a0 = r->a[0];
    int active = 0;
    int rc;

    r->d[0] = set_word(r->d[0], x);                 /* 0x0AB870, 0x0AB8C6, 0x0AB91A, 0x0AB978, 0x0AB9E2, 0x0ABA42 */
    r->d[1] = set_word(r->d[1], 0u);                /* 0x0AB874, 0x0AB8CA, 0x0AB91E, 0x0AB97C, 0x0AB9E6, 0x0ABA46 */
    r->d[2] = set_word(r->d[2], 0x0011u);           /* 0x0AB878, 0x0AB8CE, 0x0AB922, 0x0AB980, 0x0AB9EA, 0x0ABA4A */

    if (wins == 3u) {                               /* 0x0AB87C, 0x0AB884, 0x0AB8D2, 0x0AB8DA, 0x0AB926, 0x0AB92E, 0x0AB984, 0x0AB98C, 0x0AB9EE, 0x0AB9F6, 0x0ABA4E, 0x0ABA56 */
        active = 1;
    } else if (min_active <= 2u && wins == 2u) {    /* 0x0AB8DC, 0x0AB8E4, 0x0AB930, 0x0AB938, 0x0AB98E, 0x0AB996, 0x0AB9F8, 0x0ABA00 */
        active = 1;
    } else if (min_active <= 1u && wins == 1u) {    /* 0x0AB93A, 0x0AB942, 0x0AB998, 0x0AB9A0 */
        active = 1;
    }

    if (active) {
        r->d[2] = set_word(r->d[2], 0x0010u);       /* 0x0AB88E, 0x0AB8EE, 0x0AB94C, 0x0AB9AA, 0x0ABA0A, 0x0ABA60 */
        r->d[3] = (r->d[3] & 0xFFFFFF00u) | rd8(m, a0 + 0x86u); /* 0x0AB892, 0x0AB8F2, 0x0AB950, 0x0AB9AE, 0x0ABA0E, 0x0ABA64 */
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a0 + 0x87u); /* 0x0AB896, 0x0AB8F6, 0x0AB954, 0x0AB9B2, 0x0ABA12, 0x0ABA68 */
        push_long(m, r, ret_2a70 - 0x16u);          /* 0x0AB89A, 0x0AB8FA, 0x0AB958, 0x0AB9B6, 0x0ABA16, 0x0ABA6C */
        if ((rc = Pb_0AE036(m, r)) < 0) return rc;
    } else {
        push_long(m, r, ret_2a70 - 0x2Au);          /* 0x0AB886, 0x0AB8E6, 0x0AB944, 0x0AB9A2, 0x0ABA02, 0x0ABA58 */
        if ((rc = sub_0AE0BE(m, r)) < 0) return rc; /* 0x0AB88C, 0x0AB8EC, 0x0AB94A, 0x0AB9A8, 0x0ABA08, 0x0ABA5E */
    }

    push_word(m, r, 0u);                            /* 0x0AB8A0, 0x0AB900, 0x0AB95E, 0x0AB9BC, 0x0ABA1C, 0x0ABA72 */
    push_word(m, r, (uint16_t)r->d[2]);             /* 0x0AB8A4, 0x0AB904, 0x0AB962, 0x0AB9C0, 0x0ABA20, 0x0ABA76 */
    push_word(m, r, (uint16_t)r->d[1]);             /* 0x0AB8A6, 0x0AB906, 0x0AB964, 0x0AB9C2, 0x0ABA22, 0x0ABA78 */
    push_word(m, r, (uint16_t)r->d[0]);             /* 0x0AB8A8, 0x0AB908, 0x0AB966, 0x0AB9C4, 0x0ABA24, 0x0ABA7A */
    push_word(m, r, 0u);                            /* 0x0AB8AA, 0x0AB90A, 0x0AB968, 0x0AB9C6, 0x0ABA26, 0x0ABA7C */
    push_long(m, r, r->a[1]);                       /* 0x0AB8AE, 0x0AB90E, 0x0AB96C, 0x0AB9CA, 0x0ABA2A, 0x0ABA80 */
    push_long(m, r, ret_2a70);                      /* 0x0AB8B0, 0x0AB910, 0x0AB96E, 0x0AB9CC, 0x0ABA2C, 0x0ABA82 */
    if ((rc = Pb_002A70(m, r)) < 0) return rc;
    r->a[7] += 14u;                                 /* 0x0AB8B6, 0x0AB916, 0x0AB974, 0x0AB9D2, 0x0ABA32, 0x0ABA88 */
    return 0;
}

int Pb_0AB84C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint8_t best_of;
    uint8_t w1, w2;
    int rc;

    r->d[3] = (r->d[3] & 0xFFFFFF00u) | rd8(m, a0 + 0x86u); /* 0x0AB84C */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a0 + 0x87u); /* 0x0AB850 */
    r->d[2] = set_word(r->d[2], 0x0010u);           /* 0x0AB854 */
    push_long(m, r, 0x000AB85Eu);                   /* 0x0AB858 jsr $ae036.l */
    if ((rc = Pb_0AE036(m, r)) < 0) return rc;
    wr8(m, a0 + 0x86u, (uint8_t)r->d[3]);           /* 0x0AB85E */
    wr8(m, a0 + 0x87u, (uint8_t)r->d[4]);           /* 0x0AB862 */

    best_of = rd8(m, 0x0041F854u);
    w1 = rd8(m, 0x0041F850u);
    w2 = rd8(m, 0x0041F851u);

    if (best_of == 3u) {                            /* 0x0AB866, 0x0AB86E */
        if ((rc = draw_win_gem(m, r, 0x0068u, w1, 3u, 0x000AB8B6u)) < 0) return rc;
    }
    if (best_of != 1u) {                            /* 0x0AB8BA, 0x0AB8C2 */
        if ((rc = draw_win_gem(m, r, 0x0078u, w1, 2u, 0x000AB916u)) < 0) return rc;
    }
    if ((rc = draw_win_gem(m, r, 0x0088u, w1, 1u, 0x000AB974u)) < 0) return rc;
    if ((rc = draw_win_gem(m, r, 0x00A8u, w2, 1u, 0x000AB9D2u)) < 0) return rc;
    if (best_of != 1u) {                            /* 0x0AB9D6, 0x0AB9DE */
        if ((rc = draw_win_gem(m, r, 0x00B8u, w2, 2u, 0x000ABA32u)) < 0) return rc;
        if (best_of == 3u) {                        /* 0x0ABA36, 0x0ABA3E */
            if ((rc = draw_win_gem(m, r, 0x00C8u, w2, 3u, 0x000ABA88u)) < 0) return rc;
        }
    }

    r->d[1] = set_word(r->d[1], 0x0098u);           /* 0x0ABA8C */
    r->d[2] = set_word(r->d[2], 0x0000u);           /* 0x0ABA90 */
    r->a[1] = 0x000ABAA0u;                          /* 0x0ABA94 */
    push_long(m, r, 0x000ABA9Eu);                   /* 0x0ABA9A bsr.w $a9bf8 */
    if ((rc = Pb_0A9BF8(m, r)) < 0) return rc;

    r->a[7] += 4u;                                  /* 0x0ABA9E rts */
    return 0;
}
