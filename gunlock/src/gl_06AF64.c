/* ROM 0x06AF64: award boss-destruction score via Gl_001F24, set death flags,
 * release collision hitboxes, switch state to 0x06A096, and notify linked
 * child/parent slots. */
#include "gl_auto.h"

/* ROM 0x005938: mark screen-shake/palette-flash mode active (-1). */
static void sub_005938(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[5] - 0x5CF2u, 0xFFFFu);           /* 0x005938 move.w #$ffff,-$5cf2(a5) */
    r->a[7] += 4u;                                  /* 0x00593E rts */
}

int Gl_06AF64(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint8_t d2b;
    uint16_t d0w;

    /* 0x06AF64..0x06AF82 */
    r->d[0] = 0x00300000u;
    r->d[1] = set_word(r->d[1], 0xC000u);
    d2b = (uint8_t)(rd8(m, a4 + 0xB0u) & 0x7Fu);
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;
    if (d2b == 0x64u)
        r->d[0] += 0x00040000u;
    push_long(m, r, 0x0006AF88u);                   /* 0x06AF82 jsr $1f24.l */
    Gl_001F24(m, r);

    /* 0x06AF88..0x06AF94 */
    wr16(m, a5 - 0x4732u, (uint16_t)(rd16(m, a5 - 0x4732u) + 0x001Eu));
    wr16(m, a5 - 0x5CE4u, 1u);
    push_long(m, r, 0x0006AF9Au);                   /* 0x06AF94 jsr $5938.l */
    sub_005938(m, r);

    /* 0x06AF9A..0x06AFA4 */
    r->a[0] = a4 + 0x3Cu;                           /* 0x06AF9A jsr $30880.l */
    push_long(m, r, 0x0006AFA0u);
    Gl_030884(m, r);

    r->a[0] = a4 + 0x78u;                           /* 0x06AFA0 lea.l $78(a4),a0 */
    push_long(m, r, 0x0006AFAAu);                   /* 0x06AFA4 jsr $30884.l */
    Gl_030884(m, r);

    /* 0x06AFAA..0x06AFB8 */
    wr16(m, a4 + 0xA4u, 1u);
    wr32(m, a4 + 0x04u, 0x0006A096u);

    /* 0x06AFB8..0x06AFE8 */
    d0w = rd16(m, a4 + 0x94u);
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w != 0u) {
        uint32_t ptr = rd32(m, a4 + (uint32_t)(int32_t)(int16_t)d0w);
        if (rd8(m, ptr + 0x43u) == 3u)
            wr8(m, ptr + 0x43u, 7u);
        if ((int32_t)rd32(m, a4 + 0x7Cu) >= 0) {
            wr8(m, rd32(m, a4 + 0x7Cu) + 0x41u, 1u);
            wr32(m, a4 + 0x7Cu, 0xFFFFFFFFu);
        }
    }

    r->a[7] = sp + 4u;                              /* 0x06AFE8 rts */
    return 0;
}
