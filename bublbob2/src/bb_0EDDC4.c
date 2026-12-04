/* ROM 0x0EDDC4: blend two arrays of packed RGB colors into the destination. */
#include "bb_auto.h"

/* ROM 0x0EDE40: scale each RGB component by D2.w / 256. */
static void scale_rgb(f3regs_t *r)
{
    uint32_t weight = (uint16_t)r->d[2];
    uint32_t rgb = r->d[3];
    uint32_t blue = (rgb & 0xFFu) * weight;    /* 0x0EDE40-0x0EDE44 */
    uint32_t green = ((rgb >> 8) & 0xFFu) * weight; /* 0x0EDE48-0x0EDE4C */
    uint32_t red = ((rgb >> 16) & 0xFFu) * weight;  /* 0x0EDE54-0x0EDE58 */

    r->d[0] = ((red & 0xFF00u) << 8) | (red >> 16); /* 0x0EDE5A-0x0EDE5C */
    r->d[1] = (blue & 0xFFFF0000u) | ((blue >> 8) & 0xFFu) |
              (green & 0xFF00u) | r->d[0];      /* 0x0EDE46, 0x0EDE4E-0x0EDE52, 0x0EDE5E */
    r->a[7] += 4u;                              /* 0x0EDE60 */
}

int Bb_0EDDC4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t frame = r->a[6];
    uint32_t saved_sp = r->a[7] - 36u;
    uint16_t weight;
    uint16_t remaining;

    for (unsigned i = 1; i <= 7; ++i)
        wr32(m, saved_sp + 4u * (i - 1u), r->d[i]); /* 0x0EDDC4 */
    wr32(m, saved_sp + 28u, r->a[1]);
    wr32(m, saved_sp + 32u, r->a[2]);
    r->a[7] = saved_sp;
    weight = rd16(m, frame + 0xEu);             /* 0x0EDDC8 */
    if ((int16_t)weight >= 256)                /* 0x0EDDCC-0x0EDDD2 */
        weight = 256u;
    r->d[6] = (r->d[6] & 0xFFFF0000u) | weight;
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(256u - weight); /* 0x0EDDD6-0x0EDDDA */
    r->a[1] = rd32(m, frame + 0x18u);          /* 0x0EDDDE */
    r->a[0] = rd32(m, frame + 0x14u);          /* 0x0EDDE2 */
    r->a[2] = rd32(m, frame + 0x10u);          /* 0x0EDDE6 */
    remaining = (uint16_t)(rd16(m, frame + 0xCu) - 1u); /* 0x0EDDEA-0x0EDDEE */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | remaining;
    if ((remaining & 0x8000u) == 0u) {         /* 0x0EDDF0 */
        do {
            r->d[2] = (r->d[2] & 0xFFFF0000u) | weight; /* 0x0EDDF2 */
            r->d[3] = rd32(m, r->a[0]);        /* 0x0EDDF4 */
            r->a[0] += 4u;
            push_long(m, r, 0x0EDDF8u);       /* 0x0EDDF6 */
            scale_rgb(r);
            r->d[5] = r->d[1];                 /* 0x0EDDF8 */
            r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)r->d[4]; /* 0x0EDDFA */
            r->d[3] = rd32(m, r->a[1]);        /* 0x0EDDFC */
            r->a[1] += 4u;
            push_long(m, r, 0x0EDE00u);       /* 0x0EDDFE */
            scale_rgb(r);
            r->d[5] += r->d[1];                /* 0x0EDE00 */
            wr32(m, r->a[2], r->d[5]);          /* 0x0EDE02 */
            r->a[2] += 4u;
            r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(remaining - 1u);
        } while (remaining-- != 0u);          /* 0x0EDE04 */
    }
    for (unsigned i = 1; i <= 7; ++i)
        r->d[i] = rd32(m, saved_sp + 4u * (i - 1u)); /* 0x0EDE08 */
    r->a[1] = rd32(m, saved_sp + 28u);
    r->a[2] = rd32(m, saved_sp + 32u);
    r->a[7] = saved_sp + 40u;                  /* 0x0EDE0C */
    return 0;
}
