/* ROM 0x0AB84C: draw VS-mode win-gem indicators for P1/P2 (via 0x0AE036/0x0AE0BE and Pb_002A70) and "VS" label via Pb_0A9BF8. */
#include "pb_auto.h"

/* ROM 0x0AE0BE: look up static sprite entry in table 0x0C80DC[D2.w] without advancing animation. */
static int sub_0AE0BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, 0x000C80DCu + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[2] * 4u); /* 0x0AE0BE..0x0AE0C4 */
    uint16_t d2w = rd16(m, a1);                     /* 0x0AE0C8 move.w (a1), d2 */

    if (d2w == 0xFFFFu) {                           /* 0x0AE0CA..0x0AE0CE (no capture reaches it yet, not counted) */
        d2w = (uint16_t)((uint16_t)rd8(m, r->a[0] + 2u) - 1u + 0x0108u); /* 0x0AE0D0..0x0AE0DA */
        r->d[2] = (uint32_t)d2w;
    } else {
        r->d[2] = set_word(r->d[2], d2w);
    }

    r->a[1] = rd32(m, a1 + 4u);                     /* 0x0AE0DE..0x0AE0E4 */
    r->a[7] += 4u;                                  /* 0x0AE0E6 rts */
    return 0;
}

static int draw_win_gem(const f3mem_t *m, f3regs_t *r, uint16_t x, uint8_t wins,
                        uint8_t min_active, uint32_t ret_anim, uint32_t ret_2a70)
{
    uint32_t a0 = r->a[0];
    int rc;

    r->d[0] = set_word(r->d[0], x);                 /* move.w #x, d0 */
    r->d[1] = set_word(r->d[1], 0u);                /* move.w #$0, d1 */
    r->d[2] = set_word(r->d[2], 0x0011u);           /* move.w #$11, d2 */

    if (wins >= min_active && wins <= 3u) {         /* cmpi.b #3/#2/#1, $41f850/$41f851 */
        r->d[2] = set_word(r->d[2], 0x0010u);
        r->d[3] = (r->d[3] & 0xFFFFFF00u) | rd8(m, a0 + 0x86u);
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a0 + 0x87u);
        push_long(m, r, ret_anim);                  /* jsr $ae036.l */
        if ((rc = Pb_0AE036(m, r)) < 0) return rc;
    } else {
        push_long(m, r, ret_anim);                  /* jsr $ae0be.l */
        if ((rc = sub_0AE0BE(m, r)) < 0) return rc;
    }

    push_word(m, r, 0u);                            /* move.w #$0, -(a7) */
    push_word(m, r, (uint16_t)r->d[2]);             /* move.w d2, -(a7) */
    push_word(m, r, (uint16_t)r->d[1]);             /* move.w d1, -(a7) */
    push_word(m, r, (uint16_t)r->d[0]);             /* move.w d0, -(a7) */
    push_word(m, r, 0u);                            /* move.w #$0, -(a7) */
    push_long(m, r, r->a[1]);                       /* move.l a1, -(a7) */
    push_long(m, r, ret_2a70);                      /* jsr $2a70.l */
    if ((rc = Pb_002A70(m, r)) < 0) return rc;
    r->a[7] += 14u;                                 /* lea.l $e(a7), a7 */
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

    if (best_of == 3u) {                            /* 0x0AB866..0x0AB86E */
        /* 0x0AB870..0x0AB8B6 */
        if ((rc = draw_win_gem(m, r, 0x0068u, w1, 3u, 0x000AB8A0u, 0x000AB8B6u)) < 0) return rc;
    }
    if (best_of != 1u) {                            /* 0x0AB8BA..0x0AB8C2 */
        /* 0x0AB8C6..0x0AB916 */
        if ((rc = draw_win_gem(m, r, 0x0078u, w1, 2u, 0x000AB900u, 0x000AB916u)) < 0) return rc;
    }
    /* 0x0AB91A..0x0AB974 */
    if ((rc = draw_win_gem(m, r, 0x0088u, w1, 1u, 0x000AB95Eu, 0x000AB974u)) < 0) return rc;
    /* 0x0AB978..0x0AB9D2 */
    if ((rc = draw_win_gem(m, r, 0x00A8u, w2, 1u, 0x000AB9BCu, 0x000AB9D2u)) < 0) return rc;
    if (best_of != 1u) {                            /* 0x0AB9D6..0x0AB9DE */
        /* 0x0AB9E2..0x0ABA32 */
        if ((rc = draw_win_gem(m, r, 0x00B8u, w2, 2u, 0x000ABA1Cu, 0x000ABA32u)) < 0) return rc;
        if (best_of == 3u) {                        /* 0x0ABA36..0x0ABA3E */
            /* 0x0ABA42..0x0ABA88 */
            if ((rc = draw_win_gem(m, r, 0x00C8u, w2, 3u, 0x000ABA72u, 0x000ABA88u)) < 0) return rc;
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
