/* ROM 0x0AD41C: item state 0x15: while A5+0x6A61[0] is clear, count down
 * A4+0x26 (playing sound A5+0x1F4 at 0x437); when A5+0x6A61[0] is set or
 * A4+0x26 underflows, play sound A5+0x1EC, clear A5+0x1FD and (A4). */
#include "bb_auto.h"

static int play_snd(const f3mem_t *m, f3regs_t *r, uint16_t id, uint32_t ret)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 - 0x7E62u) != 0u || rd8(m, a5 + 0x21Cu) == 0u ||
        rd8(m, a5 - 0x326Bu) == 2u || id == 0x008Bu) {
        wr16(m, a5 - 0x32B4u, id);
        push_word(m, r, id);
        push_long(m, r, ret);
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u;
    }
    return 0;
}

int Bb_0AD41C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];

    if ((rd8(m, a5 + 0x6A61u) & 1u) == 0u) {             /* 0x0AD41C btst #0,$6a61(a5) ; bne */
        uint16_t t;

        if (rd16(m, a4 + 0x26u) == 0x0437u) {            /* 0x0AD424 */
            if (play_snd(m, r, rd16(m, a5 + 0x01F4u), 0x000AD45Eu) < 0) /* 0x0AD42C..0x0AD45E */
                return -1;
        }
        t = rd16(m, a4 + 0x26u);                         /* 0x0AD460 subq.w #1,$26(a4) */
        wr16(m, a4 + 0x26u, (uint16_t)(t - 1u));
        if (t != 0u) {                                   /* 0x0AD464 bcc */
            r->a[7] += 4u;                               /* 0x0AD4A0 rts */
            return 0;
        }
    }
    if (play_snd(m, r, rd16(m, a5 + 0x01ECu), 0x000AD498u) < 0) /* 0x0AD466..0x0AD498 */
        return -1;
    wr8(m, a5 + 0x01FDu, 0u);                            /* 0x0AD49A */
    wr32(m, a4, 0u);                                     /* 0x0AD49E */
    r->a[7] += 4u;                                       /* 0x0AD4A0 rts */
    return 0;
}
