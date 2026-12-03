/* ROM 0x0A7962: initialize enemy type 0A7962 with palette 0x12, variant byte, and common setup 0x0A7C8A. */
#include "bb_auto.h"

/* ROM 0x01BC70: resolve a cached enemy palette or report exhausted slots. */
static int palette(const f3mem_t *m, f3regs_t *r)
{
    uint32_t arg = r->a[7] + 4u;                                     /* 0x01BC70-0x01BC74 */
    uint32_t pool = r->a[5] + 0x32Au;
    uint8_t cached = rd8(m, pool + 1u + (int16_t)rd16(m, arg));      /* 0x01BC78 */

    if (cached != 0u) {                                              /* 0x01BC7E */
        wr16(m, arg, (uint16_t)((r->d[2] & 0xFF00u) | cached));      /* 0x01BCCA-0x01BCCE */
    } else if (((uint8_t)(rd8(m, pool) - 8u) & 0x80u) == 0u) {       /* 0x01BC80-0x01BC8A (no capture reaches it yet, not counted) */
        wr16(m, arg, 0u);                                            /* 0x01BCD0 */
    } else {
        return -1;                                                   /* 0x01BC8C-0x01BCC8 Line-A palette load */
    }
    r->a[7] += 4u;                                                   /* 0x01BCD6-0x01BCDA */
    return 0;
}

/* ROM 0x0A78B6: cycle the enemy variant counter A5+0x6A45 (0..3) and store 9..12 into A6+0x61. */
static void enemy_variant(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint8_t v = (uint8_t)((rd8(m, a5 + 0x6A45u) + 1u) & 3u);         /* 0x0A78B6-0x0A78BA */

    wr8(m, a5 + 0x6A45u, v);                                         /* 0x0A78BA */
    wr8(m, a6 + 0x61u, (uint8_t)(v + 9u));                           /* 0x0A78C0-0x0A78C6 */
    r->a[7] += 4u;                                                   /* 0x0A78CC */
}

/* ROM 0x0A7CD2: advance and wrap A5+0x6A2C (0..0x1F) into D0.W. */
static void next_y_jitter(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = (uint16_t)((rd16(m, a5 + 0x6A2Cu) + 1u) & 0x1Fu);  /* 0x0A7CD2-0x0A7CD6 */

    wr16(m, a5 + 0x6A2Cu, d0);
    r->d[0] = set_word(r->d[0], d0);                                 /* 0x0A7CDC */
    r->a[7] += 4u;                                                   /* 0x0A7CE0 */
}

/* ROM 0x0A7CE2: copy alternating byte A5+0x6A44 into A6+0x60 and toggle bit 0. */
static void toggle_side(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint8_t b = rd8(m, a5 + 0x6A44u);

    wr8(m, a6 + 0x60u, b);                                           /* 0x0A7CE2 */
    wr8(m, a5 + 0x6A44u, (uint8_t)(b ^ 1u));                         /* 0x0A7CE8 */
    r->a[7] += 4u;                                                   /* 0x0A7CEE */
}

/* ROM 0x0A7C8A: common enemy mode-1 initialization tail. */
static int enemy_common_init(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    push_long(m, r, a6);                                             /* 0x0A7C8A */
    push_word(m, r, 1u);                                             /* 0x0A7C8C */
    push_long(m, r, 0x000A7C96u);                                    /* 0x0A7C90 jsr 0x1be54 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                   /* 0x0A7C96 */
    wr16(m, a6 + 0x10u, 0u);                                         /* 0x0A7C9A */
    wr16(m, a6 + 0x12u, 0x0Au);                                      /* 0x0A7C9E */
    push_long(m, r, 0x000A7CA8u);                                    /* 0x0A7CA4 bsr.w $a7cd2 */
    next_y_jitter(m, r);
    wr16(m, a6 + 0x12u, (uint16_t)(rd16(m, a6 + 0x12u) + (uint16_t)r->d[0])); /* 0x0A7CA8 */
    wr16(m, a6 + 0x16u, 0u);                                         /* 0x0A7CAC */
    push_long(m, r, 0x000A7CB6u);                                    /* 0x0A7CB2 bsr.w $a7ce2 */
    toggle_side(m, r);
    wr32(m, a6 + 0x64u, 0u);                                         /* 0x0A7CB6-0x0A7CC2 */
    wr32(m, a6 + 0x68u, 0u);
    wr32(m, a6 + 0x6Cu, 0u);
    wr32(m, a6 + 0x70u, 0u);
    r->a[2] = a6 + 0x74u;
    wr8(m, a6 + 0x56u, 0u);                                          /* 0x0A7CC4 */
    wr8(m, a6 + 0x63u, 0u);                                          /* 0x0A7CC8 */
    wr8(m, a6 + 0x57u, 0u);                                          /* 0x0A7CCC */
    r->a[7] += 4u;                                                   /* 0x0A7CD0 rts */
    return 0;
}

int Bb_0A7962(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t color;

    push_long(m, r, 0x000A917Cu);                                    /* 0x0A7962 pea.l $a917c(pc) */
    push_word(m, r, 0x12u);                                          /* 0x0A7966 */
    push_long(m, r, 0x000A7970u);                                    /* 0x0A796A jsr $1bc70 */
    if (palette(m, r) < 0)
        return -1;
    color = rd16(m, r->a[7]);                                        /* 0x0A7970 */
    r->a[7] += 6u;                                                   /* 0x0A7972 */
    r->d[0] = set_word(r->d[0], color);
    if (color == 0u) {                                               /* 0x0A7976-0x0A7978 (no capture reaches it yet, not counted) */
        wr32(m, a6, 0u);                                             /* 0x0A78B2 */
        r->a[7] += 4u;                                               /* 0x0A78B4 rts */
        return 0;
    }
    wr8(m, a6 + 0x0Eu, (uint8_t)color);                              /* 0x0A797C */
    wr8(m, a6 + 0x5Eu, (uint8_t)color);                              /* 0x0A7980 */
    wr16(m, a6 + 0x18u, 0x7F81u);                                    /* 0x0A7984 */
    wr8(m, a6 + 0x74u, 9u);                                          /* 0x0A798A */
    wr8(m, a6 + 0x75u, 0x10u);                                       /* 0x0A7990 */
    wr8(m, a6 + 0x76u, 4u);                                          /* 0x0A7996 */
    wr8(m, a6 + 0x77u, 1u);                                          /* 0x0A799C */
    wr8(m, a6 + 0x62u, 0u);                                          /* 0x0A79A2 */
    push_long(m, r, 0x000A79AAu);                                    /* 0x0A79A6 bsr.w $a78b6 */
    enemy_variant(m, r);
    return enemy_common_init(m, r);                                  /* 0x0A79AA bra.w $a7c8a */
}
