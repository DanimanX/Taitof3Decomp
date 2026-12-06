/* ROM 0x018FAC: when the player script signals completion, count down and
 * respawn the player. Reaching zero before the tick also resets the score
 * display and selects the next player state.
 * Fixed (stack check): wrote the real call frames - 0x019008 movem.l
 * d0-d7/a0-a6 + word/long/byte args + jsr return, 0x0F4CEC / 0x0F4F30 /
 * 0x0F4FB4 link.w frames and movem saves, and the per-byte 0x0F4F8A calls. */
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

static void push_byte_(const f3mem_t *m, f3regs_t *r, uint8_t v)
{
    r->a[7] -= 2u;                            /* move.b v,-(a7) */
    wr8(m, r->a[7], v);
}

/* ROM 0x0F4FB4: format_console_decimal with its own link/movem frame
 * (link.w a6,#0 ; movem.l d1-d5/d7/a0,-(a7)); args: value SP+8, buffer SP+0xC,
 * pad word SP+0x10, digit count SP+0x12. */
static void h_0F4FB4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7], sv_a6 = r->a[6];
    uint32_t value = rd32(m, sp0 + 4u);       /* 0x8(a6) */
    uint32_t dest = rd32(m, sp0 + 8u);        /* 0xC(a6) */
    uint16_t width = rd16(m, sp0 + 0x0Eu);    /* 0x12(a6) */
    uint32_t sv_d1 = r->d[1], sv_d2 = r->d[2], sv_d3 = r->d[3], sv_d4 = r->d[4];
    uint32_t sv_d5 = r->d[5], sv_d7 = r->d[7], sv_a0 = r->a[0];

    r->a[7] = sp0 - 4u;                       /* 0x0F4FB4 link.w a6,#0 */
    wr32(m, r->a[7], sv_a6);
    r->a[6] = r->a[7];
    push_movem(m, r, 0x01BEu);                /* 0x0F4FB8 movem.l d1-d5/d7/a0 */
    r->d[7] = value;                          /* 0x0F4FBC move.l $8(a6),d7 */
    r->a[0] = dest;                           /* 0x0F4FC0 movea.l $c(a6),a0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, sp0 + 0x0Cu); /* 0x0F4FC4 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | width;                /* 0x0F4FC8 */
    format_console_decimal(m, dest, value, width);
    r->d[1] = sv_d1; r->d[2] = sv_d2; r->d[3] = sv_d3; r->d[4] = sv_d4;
    r->d[5] = sv_d5; r->d[7] = sv_d7; r->a[0] = sv_a0; /* 0x0F4F82 movem.l (a7)+,d1-d5/d7/a0 */
    r->a[6] = rd32(m, sp0 - 4u);              /* 0x0F4F86 unlk a6 */
    r->a[7] = sp0 + 4u;                       /* 0x0F4F88 rts */
}

/* ROM 0x0F4F30: write packed decimal digits to the console ring; args: value
 * SP+8, width word SP+0xC. Frames: link, movem.l d2, the 0x0F4FB4 argument
 * block, then one (a0 save, byte, 0x0F4F8A call) group per output byte. */
static void h_0F4F30(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7], sv_a6 = r->a[6], sv_d2 = r->d[2];
    uint32_t value = rd32(m, sp0 + 4u);       /* 0x8(a6) */
    uint16_t bytes = rd16(m, sp0 + 8u);       /* 0xC(a6) */
    uint32_t buffer = r->a[5] - 0x7226u;
    uint16_t d2;

    r->a[7] = sp0 - 4u;                       /* 0x0F4F30 link.w a6,#0 */
    wr32(m, r->a[7], sv_a6);
    r->a[6] = r->a[7];
    push_movem(m, r, 0x0004u);                /* 0x0F4F34 movem.l d2,-(a7) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | bytes;      /* 0x0F4F38 move.w $c(a6),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              (uint16_t)((r->d[0] & 0xFFFFu) << 1); /* 0x0F4F3C asl.w #1,d0 */
    push_word(m, r, (uint16_t)r->d[0]);       /* 0x0F4F3E */
    push_word(m, r, 0x0030u);                 /* 0x0F4F40 */
    push_long(m, r, buffer);                  /* 0x0F4F44 pea.l -$7226(a5) */
    push_long(m, r, value);                   /* 0x0F4F48 move.l $8(a6),-(a7) */
    push_long(m, r, 0x000F4F50u);             /* 0x0F4F4C bsr.w $f4fb4 */
    h_0F4FB4(m, r);
    r->a[7] += 12u;                           /* 0x0F4F50 lea.l $c(a7),a7 */
    r->a[0] = buffer;                         /* 0x0F4F54 lea.l -$7226(a5),a0 */
    d2 = (uint16_t)(bytes - 1u);              /* 0x0F4F58-0x0F4F5C */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    for (;;) {
        uint8_t hi, lo;

        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[0]); /* 0x0F4F5E move.b (a0)+,d0 */
        r->a[0] += 1u;
        hi = (uint8_t)((uint8_t)r->d[0] - 0x30u);            /* 0x0F4F60 subi.b #$30,d0 */
        hi = (uint8_t)(hi << 4);                             /* 0x0F4F64 asl.b #$4,d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | hi;
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, r->a[0]); /* 0x0F4F66 move.b (a0)+,d1 */
        r->a[0] += 1u;
        lo = (uint8_t)((uint8_t)r->d[1] - 0x30u);            /* 0x0F4F68 subi.b #$30,d1 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | lo;
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(hi | lo); /* 0x0F4F6C or.b d1,d0 */
        push_long(m, r, r->a[0]);             /* 0x0F4F6E movem.l a0,-(a7) */
        push_byte_(m, r, (uint8_t)r->d[0]);   /* 0x0F4F72 move.b d0,-(a7) */
        push_long(m, r, 0x000F4F78u);         /* 0x0F4F74 bsr.w $f4f8a */
        Bb_0F4F8A(m, r);
        r->a[7] += 2u;                        /* 0x0F4F78 addq.l #$2,a7 */
        r->a[0] = rd32(m, r->a[7]);           /* 0x0F4F7A movem.l (a7)+,a0 */
        r->a[7] += 4u;
        d2 = (uint16_t)(d2 - 1u);             /* 0x0F4F7E dbra d2 */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
        if (d2 == 0xFFFFu)
            break;
    }
    r->a[7] += 4u;                            /* 0x0F4F82 movem.l (a7)+,d2 */
    r->d[2] = sv_d2;
    r->a[6] = rd32(m, sp0 - 4u);              /* 0x0F4F86 unlk a6 */
    r->a[7] = sp0 + 4u;                       /* 0x0F4F88 rts */
}

/* ROM 0x0F4CEC: queue the player display command, its score and its round;
 * args are read from its own link frame (byte SP+8 -> 0x8(a6), score 0xA(a6),
 * round 0xE(a6)). */
static void display_player_score(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7], sv_a6 = r->a[6];

    r->a[7] = sp0 - 4u;                       /* 0x0F4CEC link.w a6,#0 */
    wr32(m, r->a[7], sv_a6);
    r->a[6] = r->a[7];
    r->d[0] = (r->d[0] & 0xFFFFFF00u) |
              (uint8_t)(rd8(m, r->a[6] + 8u) | 0xB8u); /* 0x0F4CF0-0x0F4CF4 */
    push_byte_(m, r, (uint8_t)r->d[0]);       /* 0x0F4CF8 */
    push_long(m, r, 0x000F4CFEu);             /* 0x0F4CFA bsr.w $f4f8a */
    Bb_0F4F8A(m, r);
    r->a[7] += 2u;                            /* 0x0F4CFE addq.l #$2,a7 */
    push_word(m, r, 5u);                      /* 0x0F4D00 move.w #$5,-(a7) */
    push_long(m, r, rd32(m, r->a[6] + 0x0Au));/* 0x0F4D04 move.l $a(a6),-(a7) */
    push_long(m, r, 0x000F4D0Cu);             /* 0x0F4D08 bsr.w $f4f30 */
    h_0F4F30(m, r);
    r->a[7] += 6u;                            /* 0x0F4D0C addq.l #$6,a7 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[6] + 0x0Eu); /* 0x0F4D0E-0x0F4D12 */
    push_word(m, r, 2u);                      /* 0x0F4D14 move.w #$2,-(a7) */
    push_long(m, r, r->d[0]);                 /* 0x0F4D18 move.l d0,-(a7) */
    push_long(m, r, 0x000F4D1Eu);             /* 0x0F4D1A bsr.w $f4f30 */
    h_0F4F30(m, r);
    r->a[7] += 6u;                            /* 0x0F4D1E addq.l #$6,a7 */
    push_byte_(m, r, 0xFFu);                  /* 0x0F4D20 move.b #$ff,-(a7) */
    push_long(m, r, 0x000F4D28u);             /* 0x0F4D24 bsr.w $f4f8a */
    Bb_0F4F8A(m, r);
    r->a[7] += 2u;                            /* 0x0F4D28 addq.l #$2,a7 */
    r->a[6] = rd32(m, sp0 - 4u);              /* 0x0F4D2A unlk a6 */
    r->a[7] = sp0 + 4u;                       /* 0x0F4D2C rts */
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
            saved = *r;
            push_movem(m, r, 0x7FFFu);       /* 0x019008 movem.l d0-d7/a0-a6 */
            push_word(m, r, rd16(m, a5 + 0xF4u)); /* 0x01900C move.w $f4(a5),-(a7) */
            push_long(m, r, rd32(m, 0x00408230u + long_index)); /* 0x019010 */
            push_byte_(m, r, (uint8_t)id);   /* 0x019018 move.b d0,-(a7) */
            push_long(m, r, 0x00019020u);    /* 0x01901A jsr $f4cec.l */
            display_player_score(m, r);
            r->a[7] += 8u;                   /* 0x019020 addq.l #$8,a7 */
            *r = saved;                      /* 0x019022 movem.l (a7)+,d0-d7/a0-a6 */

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
