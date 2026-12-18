/* ROM 0x040152: step each nibble of 16-bit color/value D1.w toward 0xF via 0x040194 (values < 8 jump to 8, others +1, 0xF stays 0xF). */
#include "kk_auto.h"

/* ROM 0x040194: step nibble D0.w (0xF unchanged, else D0.w + 1 clamped up to 8 via moveq #8,d0). */
static void helper_040194(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)(r->d[0] & 0xFFFFu);
    (void)m;

    if (d0w != 0x000Fu) {                                          /* 0x040194..0x040198 cmpi.w #$f,d0 ; beq.b $401a4 */
        d0w = (uint16_t)(d0w + 1u);                                /* 0x04019A addq.w #$1, d0 */
        if (d0w < 0x0008u) {                                       /* 0x04019C..0x0401A0 cmpi.w #$8,d0 ; bcc.b $401a4 */
            r->d[0] = 0x00000008u;                                 /* 0x0401A2 moveq #$8, d0 */
        } else {
            r->d[0] = set_word(r->d[0], d0w);
        }
    }
    r->a[7] += 4u;                                                 /* 0x0401A4 rts */
}

int Kk_040152(const f3mem_t *m, f3regs_t *r)
{
    static const struct {
        uint16_t mask;
        uint8_t shift;
        uint32_t ret_pc;
    } steps[4] = {
        { 0xF000u, 12u, 0x00040160u },                             /* 0x040154..0x040162 */
        { 0x0F00u,  8u, 0x00040170u },                             /* 0x040164..0x040172 */
        { 0x00F0u,  4u, 0x00040180u },                             /* 0x040174..0x040182 */
        { 0x000Fu,  0u, 0x0004018Eu },                             /* 0x040184..0x04018E */
    };
    uint16_t d1w = (uint16_t)(r->d[1] & 0xFFFFu);
    uint16_t d2w = 0u;                                             /* 0x040152 moveq #$0, d2 */
    int i;

    for (i = 0; i < 4; i++) {
        uint16_t d0w = (uint16_t)(d1w & steps[i].mask);
        uint8_t s = steps[i].shift;
        if (s != 0u) {
            d0w = (uint16_t)((d0w >> s) | (d0w << (16u - s)));
        }
        r->d[0] = set_word(r->d[0], d0w);
        push_long(m, r, steps[i].ret_pc);                          /* jsr $40194(pc) */
        helper_040194(m, r);
        d0w = (uint16_t)(r->d[0] & 0xFFFFu);
        if (s != 0u) {
            d0w = (uint16_t)((d0w << s) | (d0w >> (16u - s)));
            r->d[0] = set_word(r->d[0], d0w);
        }
        d2w |= d0w;                                                /* or.w d0, d2 */
    }

    r->d[2] = (uint32_t)d2w;
    r->d[1] = set_word(r->d[1], d2w);                              /* 0x040190 move.w d2, d1 */
    r->a[7] += 4u;                                                 /* 0x040192 rts */
    return 0;
}
