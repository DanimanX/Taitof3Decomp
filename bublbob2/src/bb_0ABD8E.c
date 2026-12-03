/* ROM 0x0ABD8E: item A4 enters state 0x3A: play sound 0x54 (unless guarded),
 * show item (bit 7 of +1), clear timer +0x26, init 0xB87A6 table, start anim
 * 0x1D via 0x0ABE70. */
#include "bb_auto.h"

/* ROM 0x0B87A6: clear index A5+0x6E18, point A5+0x6E14 at A5-0x1C44, and fill
 * 51 entries (0x0A apart) with 0x00065860. */
static int h_0B87A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x1C44u;                /* 0x0B87AA..0x0B87AE */
    int i;

    wr16(m, a5 + 0x6E18u, 0u);                 /* 0x0B87A6 */
    wr32(m, a5 + 0x6E14u, a0);                 /* 0x0B87B2 */
    for (i = 0x32; i >= 0; i--) {              /* 0x0B87B6..0x0B87C4 */
        wr32(m, a0, 0x00065860u);
        a0 += 0x0Au;
    }
    r->a[0] = a0;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu;
    r->a[7] += 4u;                             /* 0x0B87C8 rts */
    return 0;
}

/* ROM 0x0ABE70: init anim script from 0x0AA418[d2.w] and step via Bb_0431AE. */
static int h_0ABE70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d2 = (uint16_t)r->d[2];

    wr32(m, a4 + 0x38u, rd32(m, 0x000AA418u + (uint32_t)(int32_t)(int16_t)d2 * 4u)); /* 0x0ABE70 */
    wr16(m, a4 + 0x3Eu, 0xFFFFu);              /* 0x0ABE78 */
    wr16(m, a4 + 0x3Cu, 0u);                   /* 0x0ABE7E */
    wr8(m, a4 + 0x25u, (uint8_t)(rd8(m, a4 + 0x25u) | 0x08u)); /* 0x0ABE82 */
    push_long(m, r, a4);                       /* 0x0ABE88 */
    push_long(m, r, 0x000ABE90u);              /* 0x0ABE8A jsr 0x431ae */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x0ABE90 */
    r->a[7] += 4u;                             /* 0x0ABE94 rts */
    return 0;
}

int Bb_0ABD8E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];

    /* 0x0ABD8E..0x0ABDC0 */
    if (rd8(m, a5 - 0x7E62u) != 0u || rd8(m, a5 + 0x021Cu) == 0u ||
        rd8(m, a5 - 0x326Bu) == 2u) {
        wr16(m, a5 - 0x32B4u, 0x0054u);        /* 0x0ABDB0 */
        push_word(m, r, 0x0054u);              /* 0x0ABDB6 */
        push_long(m, r, 0x000ABDC0u);          /* 0x0ABDBA jsr 0xf42e6 */
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u;                         /* 0x0ABDC0 */
    }
    wr8(m, a4 + 1u, (uint8_t)(rd8(m, a4 + 1u) | 0x80u)); /* 0x0ABDC2 */
    wr16(m, a4 + 0x26u, 0u);                   /* 0x0ABDC8 */
    push_long(m, r, 0x000ABDD2u);              /* 0x0ABDCC jsr 0xb87a6 */
    if (h_0B87A6(m, r) < 0)
        return -1;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x001Du; /* 0x0ABDD2 */
    push_long(m, r, 0x000ABDDAu);              /* 0x0ABDD6 bsr.w 0xabe70 */
    if (h_0ABE70(m, r) < 0)
        return -1;
    wr8(m, a4 + 0x24u, 0x3Au);                 /* 0x0ABDDA */
    r->a[7] += 4u;                             /* 0x0ABDE0 rts */
    return 0;
}
