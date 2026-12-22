/* ROM 0x008450: test menu: print "SAME AS PLAY". */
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

int Kk_008450(const f3mem_t *m, f3regs_t *r)
{
    r->d[6] = set_word(r->d[6], 0x8500u);                            /* 0x008450 move.w #$8500, d6 */
    print_text(m, r, 0x008458u);                              /* DATA 0x008458-0x008465: inline text "SAME AS PLAY" read by 0x0022B2 */ /* 0x008454 jsr $22b2.w */
    r->pc = rd32(m, r->a[7]);                                        /* 0x008466 rts */
    r->a[7] += 4u;
    return 0;
}
