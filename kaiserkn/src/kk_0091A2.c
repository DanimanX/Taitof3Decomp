/* ROM 0x0091A2: test menu: print ":ON " or ":OFF" (Z = on). */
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

int Kk_0091A2(const f3mem_t *m, f3regs_t *r)
{
    if ((r->sr & 4u) == 0u) goto L_0091BC;                           /* 0x0091A2 bne.b $91bc */
    print_text(m, r, 0x0091A8u);                              /* DATA 0x0091A8-0x0091A9: inline text ":" read by 0x0022B2 */ /* 0x0091A4 jsr $22b2.w */
    r->d[6] = set_word(r->d[6], 0x8700u);                            /* 0x0091AA move.w #$8700, d6 */
    print_text(m, r, 0x0091B2u);                              /* DATA 0x0091B2-0x0091B5: inline text "ON " read by 0x0022B2 */ /* 0x0091AE jsr $22b2.w */
    r->d[6] = set_word(r->d[6], 0x8300u);                            /* 0x0091B6 move.w #$8300, d6 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x0091BA rts */
    r->a[7] += 4u;
    return 0;
L_0091BC:
    print_text(m, r, 0x0091C0u);                              /* DATA 0x0091C0-0x0091C1: inline text ":" read by 0x0022B2 */ /* 0x0091BC jsr $22b2.w */
    r->d[6] = set_word(r->d[6], 0x8500u);                            /* 0x0091C2 move.w #$8500, d6 */
    print_text(m, r, 0x0091CAu);                              /* DATA 0x0091CA-0x0091CD: inline text "OFF" read by 0x0022B2 */ /* 0x0091C6 jsr $22b2.w */
    r->d[6] = set_word(r->d[6], 0x8300u);                            /* 0x0091CE move.w #$8300, d6 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x0091D2 rts */
    r->a[7] += 4u;
    return 0;
}
