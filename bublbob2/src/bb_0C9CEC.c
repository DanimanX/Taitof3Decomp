/* ROM 0x0C9CEC: initialise the second "bubble burst" object variant (Ghidra
 * lists the entry 0x2C bytes early, on the data table at 0x0C9CC0 that precedes
 * this code: word/count pairs ending 0x0000/0xFFFF). Resolve palette id 2 via
 * 0x01BC70; a zero result clears the object, else stamp the sprite/anim fields,
 * seed +0x60 = 4*(+0x7A) and +0x74 = (+0x7A)>>1, advance 0x0C95AA and hand the
 * slot to 0x01BE54. */
#include "bb_auto.h"

/* ROM 0x01BC70: resolve a cached enemy palette or report exhausted slots. */
static int palette(const f3mem_t *m, f3regs_t *r)
{
    uint32_t arg = r->a[7] + 4u;                                     /* 0x01BC70-0x01BC74 */
    uint32_t pool = r->a[5] + 0x32Au;
    uint8_t cached = rd8(m, pool + 1u + (int16_t)rd16(m, arg));       /* 0x01BC78 */

    if (cached != 0u) {                                              /* 0x01BC7E */
        wr16(m, arg, (uint16_t)((r->d[2] & 0xFF00u) | cached));       /* 0x01BCCA-0x01BCCE */
    } else if (((uint8_t)(rd8(m, pool) - 8u) & 0x80u) == 0u) {        /* 0x01BC80-0x01BC8A */
        wr16(m, arg, 0u);                                            /* 0x01BCD0 */
    } else {
        return -1;                                                   /* 0x01BC8C-0x01BCC8 Line-A palette load */
    }
    r->a[7] += 4u;                                                   /* 0x01BCD6-0x01BCDA */
    return 0;
}

/* ROM 0x0C95AA: advance the two enemy parameter sequences. */
static void enemy_parameters(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];                             /* 0x0C95AA-0x0C95B0 */
    uint8_t first = rd8(m, a5 + 0x6EC8u);
    uint8_t second = rd8(m, a5 + 0x6EC9u);
    uint16_t a, b;

    if ((int8_t)first > 0x14) first = 0u;                            /* 0x0C95B2-0x0C95BA */
    if ((int8_t)second > 0x14) second = 0u;                          /* 0x0C95BE-0x0C95C6 */
    a = rd16(m, 0x0C94F4u + 2u * first);                             /* 0x0C95CA-0x0C95CE */
    b = rd16(m, 0x0C951Eu + 2u * second);                            /* 0x0C95E4-0x0C95E8 */
    if (a & 0x0080u) {                                               /* 0x0C95D4-0x0C95DC */
        a = rd16(m, 0x0C94F4u);
        first = 0u;
    }
    wr16(m, a6 + 0x7Au, a);                                          /* 0x0C95E0 */
    if (b & 0x0080u) {                                               /* 0x0C95EE-0x0C95F6 */
        b = rd16(m, 0x0C951Eu);
        second = 0u;
    }
    wr16(m, a6 + 0x78u, b);                                          /* 0x0C95FA */
    wr8(m, a5 + 0x6EC8u, (uint8_t)(first + 1u));                     /* 0x0C95FE */
    wr8(m, a5 + 0x6EC9u, (uint8_t)(second + 1u));                    /* 0x0C9602 */
    r->a[7] += 4u;                                                   /* 0x0C9606-0x0C960A */
}

int Bb_0C9CEC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], sp = r->a[7];
    uint32_t saved_d0 = r->d[0];
    uint16_t color, seed, d0;

    r->a[7] -= 4u;                                   /* 0x0C9CEC movem.l d0,-(a7) */
    push_long(m, r, 0x000C9DFCu);                    /* 0x0C9CF0 pea $c9dfc(pc) */
    push_word(m, r, 2u);                             /* 0x0C9CF4 move.w #$2, -(a7) */
    push_long(m, r, 0x000C9CFEu);                    /* 0x0C9CF8 jsr 0x01BC70 */
    if (palette(m, r) < 0)
        return -1;
    color = rd16(m, r->a[7]);                        /* 0x0C9CFE move.w (a7), d0 */
    r->a[7] += 6u;                                   /* 0x0C9D00 adda.w #6, a7 */
    r->d[0] = set_word(r->d[0], color);
    if (color == 0u) {                               /* 0x0C9D04 tst.w d0 ; bne.w */
        wr32(m, a6, 0u);                             /* 0x0C9D0A clr.l (a6) */
        goto done;                                   /* 0x0C9D0C bra.w $c9df6 */
    }
    wr8(m, a6 + 0x0Eu, (uint8_t)color);              /* 0x0C9D10 move.b d0, $e(a6) */
    wr8(m, a6 + 0x5Eu, (uint8_t)color);              /* 0x0C9D14 move.b d0, $5e(a6) */
    wr16(m, a6 + 4u, 0x14u);                         /* 0x0C9D18 move.w #$14, $4(a6) */
    wr16(m, a6 + 0x10u, 0u);                         /* 0x0C9D1E move.w #$0, $10(a6) */
    wr16(m, a6 + 0x12u, 0x100u);                     /* 0x0C9D24 move.w #$100, $12(a6) */
    wr8(m, a6 + 0x0Eu, 0u);                          /* 0x0C9D2A move.b #$0, $e(a6) */
    wr16(m, a6 + 0x18u, 0x7F81u);                    /* 0x0C9D30 move.w #$7f81, $18(a6) */
    seed = rd16(m, a5 + 0x6E7Au);                    /* 0x0C9D36 move.w $6e7a(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(seed & 0x3Fu)); /* 0x0C9D3A andi.w #$3f, d0 */
    wr16(m, a6 + 0x12u, (uint16_t)(rd16(m, a6 + 0x12u) + (uint16_t)r->d[0])); /* 0x0C9D3E */
    wr16(m, a5 + 0x6E7Au, (uint16_t)(seed + 2u));    /* 0x0C9D42 addq.w #2, $6e7a(a5) */
    push_long(m, r, 0x000C9D4Cu);                    /* 0x0C9D46 jsr 0x0C95AA */
    enemy_parameters(m, r);
    wr16(m, a6 + 0x76u, 0u);                         /* 0x0C9D4C clr.w $76(a6) */
    wr16(m, a6 + 0x60u, 0u);                         /* 0x0C9D50 clr.w $60(a6) */
    wr16(m, a6 + 0x62u, 0u);                         /* 0x0C9D54 clr.w $62(a6) */
    wr8(m, a6 + 0x64u, 0u);                          /* 0x0C9D58 clr.b $64(a6) */
    wr8(m, a6 + 0x65u, 0u);                          /* 0x0C9D5C clr.b $65(a6) */
    wr8(m, a6 + 0x66u, 0u);                          /* 0x0C9D60 clr.b $66(a6) */
    wr8(m, a6 + 0x67u, 0u);                          /* 0x0C9D64 clr.b $67(a6) */
    wr8(m, a6 + 0x68u, 0u);                          /* 0x0C9D68 clr.b $68(a6) */
    wr8(m, a6 + 0x69u, 0u);                          /* 0x0C9D6C clr.b $69(a6) */
    wr8(m, a6 + 0x6Au, 0u);                          /* 0x0C9D70 clr.b $6a(a6) */
    wr8(m, a6 + 0x6Bu, 0u);                          /* 0x0C9D74 clr.b $6b(a6) */
    wr8(m, a6 + 0x6Cu, 0u);                          /* 0x0C9D78 clr.b $6c(a6) */
    wr16(m, a6 + 0x6Eu, 0u);                         /* 0x0C9D7C clr.w $6e(a6) */
    wr8(m, a6 + 0x71u, 0u);                          /* 0x0C9D80 clr.b $71(a6) */
    wr8(m, a6 + 0x72u, 0u);                          /* 0x0C9D84 clr.b $72(a6) */
    wr8(m, a6 + 0x73u, 0u);                          /* 0x0C9D88 clr.b $73(a6) */
    wr8(m, a6 + 0x67u, 0u);                          /* 0x0C9D8C move.b #$0, $67(a6) */
    wr16(m, a6 + 0x62u, 0u);                         /* 0x0C9D92 clr.w $62(a6) */
    wr8(m, a6 + 0x64u, 1u);                          /* 0x0C9D96 move.b #$1, $64(a6) */
    wr8(m, a6 + 0x64u, 0u);                          /* 0x0C9D9C clr.b $64(a6) */
    wr8(m, a6 + 0x66u, 0u);                          /* 0x0C9DA0 clr.b $66(a6) */
    if ((rd8(m, a6) & 0x02u) != 0u)                  /* 0x0C9DA4 btst.b #1, (a6) ; beq */
        wr8(m, a6 + 0x66u, 1u);                      /* 0x0C9DAA move.b #$1, $66(a6) */
    wr8(m, a6 + 0x65u, 0x40u);                       /* 0x0C9DB0 move.b #$40, $65(a6) */
    wr8(m, a6 + 0x68u, 0x10u);                       /* 0x0C9DB6 move.b #$10, $68(a6) */
    wr8(m, a6 + 0x69u, 0u);                          /* 0x0C9DBC clr.b $69(a6) */
    wr8(m, a6 + 0x6Au, 0u);                          /* 0x0C9DC0 clr.b $6a(a6) */
    wr8(m, a6 + 0x71u, 0u);                          /* 0x0C9DC4 clr.b $71(a6) */
    wr8(m, a6 + 0x72u, 0u);                          /* 0x0C9DC8 clr.b $72(a6) */
    wr16(m, a6 + 0x6Eu, rd16(m, a6 + 0x78u));        /* 0x0C9DCC move.w $78(a6), $6e(a6) */
    d0 = (uint16_t)(rd16(m, a6 + 0x7Au) << 2);       /* 0x0C9DD2-0x0C9DD6 lsl.w #2, d0 */
    r->d[0] = set_word(r->d[0], d0);
    wr16(m, a6 + 0x60u, d0);                         /* 0x0C9DD8 move.w d0, $60(a6) */
    d0 = (uint16_t)(rd16(m, a6 + 0x7Au) >> 1);       /* 0x0C9DDC-0x0C9DE0 lsr.w #1, d0 */
    r->d[0] = set_word(r->d[0], d0);
    wr16(m, a6 + 0x74u, d0);                         /* 0x0C9DE2 move.w d0, $74(a6) */
    push_long(m, r, a6);                             /* 0x0C9DE6 pea.l (a6) */
    push_word(m, r, 1u);                             /* 0x0C9DE8 move.w #$1, -(a7) */
    push_long(m, r, 0x000C9DF2u);                    /* 0x0C9DEC jsr 0x01BE54 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                   /* 0x0C9DF2 adda.w #6, a7 */

done:
    r->d[0] = saved_d0;                              /* 0x0C9DF6 movem.l (a7)+, d0 */
    r->a[7] = sp + 4u;                               /* 0x0C9DFA rts */
    return 0;
}
