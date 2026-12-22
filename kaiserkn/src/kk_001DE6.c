/* ROM 0x001DE6: print the mode A5+0x4486: which of the attack and hit boxes are shown. */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* 0x0022B2: print the text after the jsr (up to a zero byte) backwards from A0 with the attribute in D6, and return behind it */
static void print_text(const f3mem_t *m, f3regs_t *r, uint32_t text)
{
    uint8_t c;

    while ((c = rd8(m, text++)) != 0u) {
        r->d[6] = set_byte(r->d[6], c);
        r->a[0] -= 2u;
        wr16(m, r->a[0], (uint16_t)r->d[6]);
    }
    r->d[6] = set_byte(r->d[6], 0u);                                 /* 0x0022BC..0x0022C8 */
    r->a[1] = (text + 1u) & ~1u;
    wr32(m, r->a[7] - 4u, r->a[1]);
}

int Kk_001DE6(const f3mem_t *m, f3regs_t *r)
{
    r->d[6] = set_word(r->d[6], 0x8700u);                            /* 0x001DE6 move.w #$8700, d6 */
    r->a[0] = 0x61CC48u;                                             /* 0x001DEA lea.l $61cc48.l, a0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(rd8(m, r->a[5] + 0x4486u))); /* 0x001DF0 move.b $4486(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));           /* 0x001DF4 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_001E2C;                      /* 0x001DF8 beq.b $1e2c */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));           /* 0x001DFA subq.w #$1, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_001E1E;                      /* 0x001DFC beq.b $1e1e */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));           /* 0x001DFE subq.w #$1, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_001E10;                      /* 0x001E00 beq.b $1e10 */
    print_text(m, r, 0x001E06u);                              /* DATA 0x001E06-0x001E0D: inline text "ATK/HIT" read by 0x0022B2 */ /* 0x001E02 jsr $22b2.w */
    r->pc = rd32(m, r->a[7]);                                        /* 0x001E0E rts */
    r->a[7] += 4u;
    return 0;
L_001E10:
    print_text(m, r, 0x001E14u);                              /* DATA 0x001E14-0x001E1B: inline text "ATK/---" read by 0x0022B2 */ /* 0x001E10 jsr $22b2.w */
    r->pc = rd32(m, r->a[7]);                                        /* 0x001E1C rts */
    r->a[7] += 4u;
    return 0;
L_001E1E:
    print_text(m, r, 0x001E22u);                              /* DATA 0x001E22-0x001E29: inline text "---/HIT" read by 0x0022B2 */ /* 0x001E1E jsr $22b2.w */
    r->pc = rd32(m, r->a[7]);                                        /* 0x001E2A rts */
    r->a[7] += 4u;
    return 0;
L_001E2C:
    print_text(m, r, 0x001E30u);                              /* DATA 0x001E30-0x001E37: inline text "---/---" read by 0x0022B2 */ /* 0x001E2C jsr $22b2.w */
    r->pc = rd32(m, r->a[7]);                                        /* 0x001E38 rts */
    r->a[7] += 4u;
    return 0;
}
