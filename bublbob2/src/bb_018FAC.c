/* ROM 0x018FAC: when the player script signals completion, count down and
 * respawn the player. Reaching zero before the tick also resets the score
 * display and selects the next player state. */
#include "bb_auto.h"

/* ROM 0x0F4FB4: format an unsigned value as decimal digits, padded with
 * zeroes, in the console scratch buffer. */
static void format_console_decimal(const f3mem_t *m, uint32_t buffer,
                                   uint32_t value, unsigned width)
{
    uint32_t high = value / 10000u, low = value % 10000u;
    uint8_t digits[8];
    unsigned first = 0u;

    if (high > 0xFFFFu) {                     /* 0x0F4FCC divu overflow leaves D7 intact */
        high = (uint16_t)value;
        low = value >> 16;
    }
    for (unsigned i = 0, divisor = 1000u; i < 4u; i++, divisor /= 10u) {
        digits[i] = (uint8_t)((high / divisor) | 0x30u); /* 0x0F4FE0, 0x0F501E */
        digits[i + 4u] = (uint8_t)((low / divisor) | 0x30u);
        high %= divisor;                      /* 0x0F500A-0x0F500C swap remainder */
        low %= divisor;
    }
    while (first < 7u && digits[first] == 0x30u)
        first++;                              /* 0x0F4FE2-0x0F500E skip leading zeroes */
    for (unsigned n = 8u - first; n < width; n++)
        wr8(m, buffer++, 0x30u);              /* 0x0F5010-0x0F501C pad */
    for (; first < 8u; first++)
        wr8(m, buffer++, digits[first]);      /* 0x0F5022-0x0F504C copy digits */
    wr8(m, buffer, 0u);                       /* 0x0F504E terminate */
}

static void console_byte(const f3mem_t *m, f3regs_t *r, uint8_t byte, uint32_t ret)
{
    r->a[7] -= 2u;                            /* move.b byte,-(a7) */
    wr8(m, r->a[7], byte);
    push_long(m, r, ret);
    Bb_0F4F8A(m, r);
    r->a[7] += 2u;
}

/* ROM 0x0F4F30: write packed decimal digits to the console ring. */
static void console_number(const f3mem_t *m, f3regs_t *r, uint32_t value, unsigned bytes)
{
    uint32_t buffer = r->a[5] - 0x7226u;       /* 0x0F4F44, 0x0F4F54 lea */

    format_console_decimal(m, buffer, value, bytes * 2u); /* 0x0F4F38-0x0F4F50 */
    for (unsigned i = 0; i < bytes; i++) {    /* 0x0F4F58-0x0F4F7E dbra */
        uint8_t high = (uint8_t)(rd8(m, buffer++) - 0x30u);
        uint8_t low = (uint8_t)(rd8(m, buffer++) - 0x30u);
        console_byte(m, r, (uint8_t)((high << 4) | low), 0x000F4F78u);
    }
}

/* ROM 0x0F4CEC: queue the player display command, its score and its round. */
static void display_player_score(const f3mem_t *m, f3regs_t *r, uint8_t player,
                                 uint32_t score, uint16_t round)
{
    console_byte(m, r, (uint8_t)(player | 0xB8u), 0x000F4CFEu); /* 0x0F4CF0-0x0F4CFE */
    console_number(m, r, score, 5u);          /* 0x0F4D00-0x0F4D0C */
    console_number(m, r, (uint32_t)(int32_t)(int16_t)round, 2u); /* 0x0F4D0E-0x0F4D1E */
    console_byte(m, r, 0xFFu, 0x000F4D28u);  /* 0x0F4D20-0x0F4D28 */
}

int Bb_018FAC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], player = r->a[6];

    if (rd8(m, player + 2u) & 0x80u) {       /* 0x018FAC-0x018FB6 */
        uint16_t id = rd16(m, player + 0x7Au);
        uint32_t index = (uint32_t)(int32_t)(int16_t)id;
        uint32_t timer = a5 + 0x272u + index;
        uint8_t old_timer = rd8(m, timer);

        r->d[0] = set_word(r->d[0], id);     /* 0x018FE2 move.w */
        wr8(m, timer, (uint8_t)(old_timer - 1u)); /* 0x018FE6 subq.b */
        if (old_timer == 0u) {                /* 0x018FEC bcc */
            uint32_t word_index = index * 2u;
            uint32_t long_index;
            f3regs_t saved;

            wr16(m, a5 + 0x6DB0u + word_index, rd16(m, a5 + 0xF6u)); /* 0x018FEE */
            wr16(m, a5 + 0x6DB4u + word_index, rd16(m, a5 + 0xF8u)); /* 0x018FF6 */
            id = rd16(m, player + 0x7Au);     /* 0x018FFE move.w */
            index = (uint32_t)(int32_t)(int16_t)id;
            word_index = index * 2u;
            long_index = index * 4u;
            r->d[0] = set_word(r->d[0], id);
            wr32(m, a5 + 0x164u + long_index, 0u); /* 0x019002 clr.l */
            saved = *r;                      /* 0x019008 movem.l */
            r->a[7] -= 68u;                  /* 0x019008-0x01901A saved regs, args and return */
            display_player_score(m, r, (uint8_t)id, rd32(m, 0x00408230u + long_index),
                                 rd16(m, a5 + 0xF4u)); /* 0x01901A jsr */
            *r = saved;                      /* 0x019020-0x019022 */

            wr8(m, a5 + 0x200u, 3u);         /* 0x019026 */
            wr16(m, player + 4u, 0u);        /* 0x01902C */
            wr8(m, a5 + 0x6A64u, 0u);        /* 0x019032 */
            r->d[1] = (rd8(m, a5 - 0x7E56u) & 0x20u) ? UINT32_MAX : 0u; /* 0x019038 bfexts */
            wr16(m, a5 + 0x184u + word_index,
                 rd16(m, 0x01905Au + r->d[1] * 2u)); /* 0x01903E */
            wr8(m, a5 - 0x3280u + index,
                rd8(m, 0x01905Du + r->d[1])); /* 0x019046 */
        }
        push_long(m, r, 0x00019052u);         /* 0x01904E bsr */
        if (Bb_0177BC(m, r) < 0)
            return -1;
        push_long(m, r, 0x00019056u);         /* 0x019052 bsr */
        if (Bb_017A26(m, r) < 0)
            return -1;
    }
    r->a[7] += 4u;                            /* 0x019056 rts */
    return 0;
}
