/* ROM 0x0DB8C8: initialise the enemy-spawn object variant (Ghidra lists the
 * entry 0x68 bytes early, on the data table at 0x0DB860 that precedes this
 * code: word/count pairs ending 0x0000/0xFFFF). Resolve palette id 0x0D via
 * 0x01BC70; a zero result clears the object, else stamp the sprite/anim fields,
 * seed +0x12 with a 6-bit counter, hand the slot to 0x01BE54, advance 0x0C95AA,
 * set bit 2 of +2 and seed +0x64 = 0x5A, +0x66 = 0, +0x6A = 0x1E.
 * Fixed: 0x01BC70's 16-byte and 0x0C95AA's 12-byte movem.l saves. */
#include "bb_auto.h"

/* ROM 0x01BC70: resolve a cached enemy palette or report exhausted slots. */
static int palette(const f3mem_t *m, f3regs_t *r)
{
    uint32_t arg = r->a[7] + 4u;                                     /* 0x01BC70-0x01BC74 */
    uint32_t pool = r->a[5] + 0x32Au;
    uint8_t cached;

    push_movem(m, r, 0x0107u);                                       /* 0x01BC70 movem.l {D0,D1,D2,A0},-(a7) */
    cached = rd8(m, pool + 1u + (int16_t)rd16(m, arg));              /* 0x01BC78 */
    if (cached != 0u) {                                              /* 0x01BC7E */
        wr16(m, arg, (uint16_t)((r->d[2] & 0xFF00u) | cached));       /* 0x01BCCA-0x01BCCE */
    } else if (((uint8_t)(rd8(m, pool) - 8u) & 0x80u) == 0u) {        /* 0x01BC80-0x01BC8A */
        wr16(m, arg, 0u);                                            /* 0x01BCD0 */
    } else {
        return -1;                                                   /* 0x01BC8C-0x01BCC8 Line-A palette load */
    }
    r->d[0] = rd32(m, r->a[7]);                                      /* 0x01BCD6 movem.l (a7)+,{D0,D1,D2,A0} */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] += 4u;                                                   /* 0x01BCDA rts */
    return 0;
}

/* ROM 0x0C95AA: advance the two enemy parameter sequences. */
static void enemy_parameters(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];                             /* 0x0C95AA-0x0C95B0 */
    uint8_t first = rd8(m, a5 + 0x6EC8u);
    uint8_t second = rd8(m, a5 + 0x6EC9u);
    uint16_t a, b;

    push_movem(m, r, 0x0007u);                                       /* 0x0C95AA movem.l {D0,D1,D2},-(a7) */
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
    r->d[0] = rd32(m, r->a[7]);                                      /* 0x0C9606 movem.l (a7)+,{D0,D1,D2} */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                                                   /* 0x0C960A rts */
}

int Bb_0DB8C8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], sp = r->a[7];
    uint32_t saved_d0 = r->d[0];
    uint16_t color, seed;

    r->a[7] -= 4u;                                   /* 0x0DB8C8 movem.l d0, -(a7) */
    push_long(m, r, 0x000DB96Cu);                    /* 0x0DB8CC pea $db96c(pc) */
    push_word(m, r, 0x0Du);                          /* 0x0DB8D0 move.w #$d, -(a7) */
    push_long(m, r, 0x000DB8DAu);                    /* 0x0DB8D4 jsr 0x01BC70 */
    if (palette(m, r) < 0)
        return -1;
    color = rd16(m, r->a[7]);                        /* 0x0DB8DA move.w (a7), d0 */
    r->a[7] += 6u;                                   /* 0x0DB8DC adda.w #6, a7 */
    r->d[0] = set_word(r->d[0], color);
    if (color == 0u) {                               /* 0x0DB8E0 tst.w d0 ; bne.w */
        wr32(m, a6, 0u);                             /* 0x0DB8E6 clr.l (a6) */
        goto done;                                   /* 0x0DB8E8 bra.w $db966 */
    }
    wr8(m, a6 + 0x0Eu, (uint8_t)color);              /* 0x0DB8EC move.b d0, $e(a6) */
    wr8(m, a6 + 0x5Eu, (uint8_t)color);              /* 0x0DB8F0 move.b d0, $5e(a6) */
    wr16(m, a6 + 4u, 0x14u);                         /* 0x0DB8F4 move.w #$14, $4(a6) */
    wr16(m, a6 + 0x10u, 0u);                         /* 0x0DB8FA move.w #$0, $10(a6) */
    wr16(m, a6 + 0x12u, 0x100u);                     /* 0x0DB900 move.w #$100, $12(a6) */
    wr8(m, a6 + 0x0Eu, 0u);                          /* 0x0DB906 move.b #$0, $e(a6) */
    wr16(m, a6 + 0x18u, 0x8588u);                    /* 0x0DB90C move.w #$8588, $18(a6) */
    seed = rd16(m, a5 + 0x6E7Au);                    /* 0x0DB912 move.w $6e7a(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(seed & 0x3Fu)); /* 0x0DB916 andi.w #$3f, d0 */
    wr16(m, a6 + 0x12u, (uint16_t)(rd16(m, a6 + 0x12u) + (uint16_t)r->d[0])); /* 0x0DB91A */
    wr16(m, a5 + 0x6E7Au, (uint16_t)(seed + 2u));    /* 0x0DB91E addq.w #2, $6e7a(a5) */
    push_long(m, r, a6);                             /* 0x0DB922 pea.l (a6) */
    push_word(m, r, 4u);                             /* 0x0DB924 move.w #$4, -(a7) */
    push_long(m, r, 0x000DB92Eu);                    /* 0x0DB928 jsr 0x01BE54 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                   /* 0x0DB92E adda.w #6, a7 */
    push_long(m, r, 0x000DB938u);                    /* 0x0DB932 jsr 0x0C95AA */
    enemy_parameters(m, r);
    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x04u)); /* 0x0DB938 bset.b #2, $2(a6) */
    wr16(m, a6 + 0x76u, 0u);                         /* 0x0DB93E clr.w $76(a6) */
    wr8(m, a6 + 0x60u, 0u);                          /* 0x0DB942 clr.b $60(a6) */
    wr8(m, a6 + 0x61u, 0u);                          /* 0x0DB946 clr.b $61(a6) */
    wr8(m, a6 + 0x62u, 0u);                          /* 0x0DB94A clr.b $62(a6) */
    wr8(m, a6 + 0x63u, 0u);                          /* 0x0DB94E clr.b $63(a6) */
    wr16(m, a6 + 0x64u, 0x005Au);                    /* 0x0DB952 move.w #$5a, $64(a6) */
    wr32(m, a6 + 0x66u, 0u);                         /* 0x0DB958 clr.l $66(a6) */
    wr16(m, a6 + 0x6Au, 0x001Eu);                    /* 0x0DB95C move.w #$1e, $6a(a6) */
    wr8(m, a6 + 0x6Cu, 0u);                          /* 0x0DB962 clr.b $6c(a6) */

done:
    r->d[0] = saved_d0;                              /* 0x0DB966 movem.l (a7)+, d0 */
    r->a[7] = sp + 4u;                               /* 0x0DB96A rts */
    return 0;
}
