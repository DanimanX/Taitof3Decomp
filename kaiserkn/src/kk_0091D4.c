/* ROM 0x0091D4: test menu: as 0x0091A2, and switch lamp D3 of the output port (A2). */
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

int Kk_0091D4(const f3mem_t *m, f3regs_t *r)
{
    if ((r->sr & 4u) == 0u) goto L_0091F0;                           /* 0x0091D4 bne.b $91f0 */
    print_text(m, r, 0x0091DAu);                              /* DATA 0x0091DA-0x0091DB: inline text ":" read by 0x0022B2 */ /* 0x0091D6 jsr $22b2.w */
    r->d[6] = set_word(r->d[6], 0x8700u);                            /* 0x0091DC move.w #$8700, d6 */
    print_text(m, r, 0x0091E4u);                              /* DATA 0x0091E4-0x0091E7: inline text "ON " read by 0x0022B2 */ /* 0x0091E0 jsr $22b2.w */
    wr8(m, r->a[2], (uint8_t)(rd8(m, r->a[2]) | (1u << (r->d[3] & 7u)))); /* 0x0091E8 bset.b d3, (a2) */
    r->d[6] = set_word(r->d[6], 0x8300u);                            /* 0x0091EA move.w #$8300, d6 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x0091EE rts */
    r->a[7] += 4u;
    return 0;
L_0091F0:
    print_text(m, r, 0x0091F4u);                              /* DATA 0x0091F4-0x0091F5: inline text ":" read by 0x0022B2 */ /* 0x0091F0 jsr $22b2.w */
    r->d[6] = set_word(r->d[6], 0x8500u);                            /* 0x0091F6 move.w #$8500, d6 */
    print_text(m, r, 0x0091FEu);                              /* DATA 0x0091FE-0x009201: inline text "OFF" read by 0x0022B2 */ /* 0x0091FA jsr $22b2.w */
    wr8(m, r->a[2], (uint8_t)(rd8(m, r->a[2]) & ~(1u << (r->d[3] & 7u)))); /* 0x009202 bclr.b d3, (a2) */
    r->d[6] = set_word(r->d[6], 0x8300u);                            /* 0x009204 move.w #$8300, d6 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x009208 rts */
    r->a[7] += 4u;
    return 0;
}
