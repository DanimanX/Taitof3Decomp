/* ROM 0x0C08E0: initialise one "bubble burst" object (Ghidra lists the entry
 * 0x60 bytes early, on the data table at 0x0C0880 that precedes this code:
 * word/count pairs ending 0x0000/0xFFFF). Resolve the palette for id 7 via
 * 0x01BC70; a zero result clears the object, else stamp the sprite/anim fields,
 * advance the two parameter sequences (0x0C95AA) and hand the slot to 0x01BE54. */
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

int Bb_0C08E0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], sp = r->a[7];
    uint32_t saved_d0 = r->d[0];
    uint16_t color, seed;

    r->a[7] -= 4u;                                   /* 0x0C08E0 movem.l d0,-(a7) */
    push_long(m, r, 0x000C09C2u);                    /* 0x0C08E4 pea $c09c2(pc) */
    push_word(m, r, 7u);                             /* 0x0C08E8 move.w #$7, -(a7) */
    push_long(m, r, 0x000C08F2u);                    /* 0x0C08EC jsr 0x01BC70 */
    if (palette(m, r) < 0)
        return -1;
    color = rd16(m, r->a[7]);                        /* 0x0C08F2 move.w (a7), d0 */
    r->a[7] += 6u;                                   /* 0x0C08F4 adda.w #6, a7 */
    r->d[0] = set_word(r->d[0], color);
    if (color == 0u) {                               /* 0x0C08F8 tst.w d0 ; bne.w */
        wr32(m, a6, 0u);                             /* 0x0C08FE clr.l (a6) */
        goto done;                                   /* 0x0C0900 bra.w $c09bc */
    }
    wr8(m, a6 + 0x0Eu, (uint8_t)color);              /* 0x0C0904 move.b d0, $e(a6) */
    wr8(m, a6 + 0x5Eu, (uint8_t)color);              /* 0x0C0908 move.b d0, $5e(a6) */
    wr16(m, a6 + 4u, 0x14u);                         /* 0x0C090C move.w #$14, $4(a6) */
    wr16(m, a6 + 0x10u, 0u);                         /* 0x0C0912 move.w #$0, $10(a6) */
    wr16(m, a6 + 0x12u, 0x100u);                     /* 0x0C0918 move.w #$100, $12(a6) */
    wr8(m, a6 + 0x0Eu, 0u);                          /* 0x0C091E move.b #$0, $e(a6) */
    wr16(m, a6 + 0x18u, 0x7F81u);                    /* 0x0C0924 move.w #$7f81, $18(a6) */
    seed = rd16(m, a5 + 0x6E7Au);                    /* 0x0C092A move.w $6e7a(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(seed & 0x3Fu)); /* 0x0C092E andi.w #$3f, d0 */
    wr16(m, a6 + 0x12u, (uint16_t)(rd16(m, a6 + 0x12u) + (uint16_t)r->d[0])); /* 0x0C0932 */
    wr16(m, a5 + 0x6E7Au, (uint16_t)(seed + 2u));    /* 0x0C0936 addq.w #2, $6e7a(a5) */
    push_long(m, r, 0x000C0940u);                    /* 0x0C093A jsr 0x0C95AA */
    enemy_parameters(m, r);
    wr16(m, a6 + 0x76u, 0u);                         /* 0x0C0940 clr.w $76(a6) */
    wr8(m, a6 + 0x60u, 0u);                          /* 0x0C0944 clr.b $60(a6) */
    wr8(m, a6 + 0x61u, 0u);                          /* 0x0C0948 clr.b $61(a6) */
    wr16(m, a6 + 0x62u, 0u);                         /* 0x0C094C clr.w $62(a6) */
    wr8(m, a6 + 0x64u, 0u);                          /* 0x0C0950 clr.b $64(a6) */
    wr8(m, a6 + 0x65u, 0u);                          /* 0x0C0954 clr.b $65(a6) */
    wr16(m, a6 + 0x66u, 0u);                         /* 0x0C0958 clr.w $66(a6) */
    wr8(m, a6 + 0x68u, 0u);                          /* 0x0C095C clr.b $68(a6) */
    wr8(m, a6 + 0x69u, 0u);                          /* 0x0C0960 clr.b $69(a6) */
    wr8(m, a6 + 0x6Au, 0u);                          /* 0x0C0964 clr.b $6a(a6) */
    wr8(m, a6 + 0x6Bu, 0u);                          /* 0x0C0968 clr.b $6b(a6) */
    wr8(m, a6 + 0x6Cu, 0u);                          /* 0x0C096C clr.b $6c(a6) */
    push_long(m, r, a6);                             /* 0x0C0970 pea.l (a6) */
    push_word(m, r, 1u);                             /* 0x0C0972 move.w #$1, -(a7) */
    push_long(m, r, 0x000C097Cu);                    /* 0x0C0976 jsr 0x01BE54 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                   /* 0x0C097C adda.w #6, a7 */
    wr8(m, a6 + 0x60u, 0u);                          /* 0x0C0980 clr.b $60(a6) */
    if ((rd8(m, a6) & 0x02u) != 0u)                  /* 0x0C0984 btst.b #1, (a6) ; beq */
        wr8(m, a6 + 0x60u, 1u);                      /* 0x0C098A move.b #$1, $60(a6) */
    wr8(m, a6 + 0x64u, 0u);                          /* 0x0C0990 clr.b $64(a6) */
    wr8(m, a6 + 0x65u, 0u);                          /* 0x0C0994 clr.b $65(a6) */
    wr8(m, a6 + 0x61u, 0u);                          /* 0x0C0998 move.b #$0, $61(a6) */
    wr8(m, a6 + 0x68u, (uint8_t)(rd8(m, a6 + 0x68u) | 0x02u)); /* 0x0C099E bset.b #1, $68(a6) */
    wr8(m, a6 + 0x6Bu, 0u);                          /* 0x0C09A4 clr.b $6b(a6) */
    wr8(m, a6 + 0x6Au, 0u);                          /* 0x0C09A8 clr.b $6a(a6) */
    wr8(m, a6 + 0x6Cu, 0u);                          /* 0x0C09AC clr.b $6c(a6) */
    wr16(m, a6 + 0x6Eu, rd16(m, a6 + 0x78u));        /* 0x0C09B0 move.w $78(a6), $6e(a6) */
    wr16(m, a6 + 0x70u, rd16(m, a6 + 0x7Au));        /* 0x0C09B6 move.w $7a(a6), $70(a6) */

done:
    r->d[0] = saved_d0;                              /* 0x0C09BC movem.l (a7)+, d0 */
    r->a[7] = sp + 4u;                               /* 0x0C09C0 rts */
    return 0;
}
