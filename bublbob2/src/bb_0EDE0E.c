/* ROM 0x0EDE0E: blend two packed RGB colors into the frame's local result. */
#include "bb_auto.h"

/* ROM 0x0EDE40: scale the three RGB components by D2.w / 256. */
static void scale_rgb(f3regs_t *r)
{
    uint32_t weight = (uint16_t)r->d[2];
    uint32_t rgb = r->d[3];
    uint32_t blue = (rgb & 0xFFu) * weight;    /* 0x0EDE40-0x0EDE46 */
    uint32_t green = ((rgb >> 8) & 0xFFu) * weight; /* 0x0EDE48-0x0EDE52 */
    uint32_t red = ((rgb >> 16) & 0xFFu) * weight;  /* 0x0EDE54-0x0EDE58 */

    r->d[0] = (red & 0xFF00u) << 8;            /* 0x0EDE5A-0x0EDE5C */
    r->d[1] = r->d[0] | (green & 0xFF00u) | (blue >> 8); /* 0x0EDE5E */
    r->a[7] += 4u;                              /* 0x0EDE60 */
}

int Bb_0EDE0E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t frame = r->a[6];
    uint32_t saved_sp = r->a[7] - 12u;
    uint16_t weight;

    for (unsigned i = 1; i <= 3; ++i)
        wr32(m, saved_sp + 4u * (i - 1u), r->d[i]); /* 0x0EDE0E */
    r->a[7] = saved_sp;
    weight = rd16(m, frame + 0x14u);           /* 0x0EDE12 */
    if (weight > 256u)                         /* 0x0EDE16-0x0EDE1C */
        weight = 256u;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | weight;
    r->d[3] = rd32(m, frame + 0x10u);          /* 0x0EDE20 */
    push_long(m, r, 0x0EDE26u);                /* 0x0EDE24 */
    scale_rgb(r);
    wr32(m, frame - 8u, r->d[1]);              /* 0x0EDE26 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (256u - weight); /* 0x0EDE2A-0x0EDE2C */
    r->d[3] = rd32(m, frame + 0xCu);           /* 0x0EDE30 */
    push_long(m, r, 0x0EDE36u);                /* 0x0EDE34 */
    scale_rgb(r);
    wr32(m, frame - 8u, rd32(m, frame - 8u) + r->d[1]); /* 0x0EDE36 */
    for (unsigned i = 1; i <= 3; ++i)
        r->d[i] = rd32(m, saved_sp + 4u * (i - 1u)); /* 0x0EDE3A */
    r->a[7] = saved_sp + 16u;                  /* 0x0EDE3E */
    return 0;
}
