/* ROM 0x0EDEA4: convert one RGB color to packed HSV in the frame. */
#include "bb_auto.h"

static uint32_t divs_word(int32_t dividend, int32_t divisor)
{
    return ((uint32_t)(uint16_t)(dividend % divisor) << 16) |
           (uint16_t)(dividend / divisor);
}

/* ROM 0x0EDEE2: convert packed RGB to hue, saturation and value. */
static void rgb_to_hsv(f3regs_t *r)
{
    uint32_t rgb = r->d[0];
    uint16_t maximum = 0u;                    /* 0x0EDEE2 */
    uint16_t minimum = 0xFFu;                 /* 0x0EDEE4 */
    uint16_t red, green, blue;

    for (unsigned i = 0; i < 3u; ++i) {       /* 0x0EDEE8, 0x0EDEF8 */
        uint16_t component = (uint8_t)rgb;

        if (component > maximum)               /* 0x0EDEEA-0x0EDEEE */
            maximum = component;
        if (component < minimum)               /* 0x0EDEF0-0x0EDEF4 */
            minimum = component;
        rgb = (rgb >> 8) | (rgb << 24);        /* 0x0EDEF6 */
    }
    r->d[6] = (r->d[6] & 0xFFFF0000u) | maximum;
    r->d[7] = (r->d[7] & 0xFFFF0000u) | minimum;
    r->d[1] = green = (uint8_t)(rgb >> 16);    /* 0x0EDEFC */
    r->d[2] = blue = (uint8_t)(rgb >> 8);      /* 0x0EDF00 */
    red = (uint8_t)(rgb >> 24);               /* 0x0EDF04 */
    r->d[5] = maximum;                        /* 0x0EDF08 */
    if (maximum == 0u || (red == green && green == blue)) { /* 0x0EDF0A-0x0EDF16 */
        r->d[3] &= 0xFFFF0000u;               /* 0x0EDF18 */
        r->d[4] &= 0xFFFF0000u;               /* 0x0EDF1A-0x0EDF1C */
    } else {
        uint16_t chroma = (uint16_t)(maximum - minimum);
        int32_t difference;
        uint16_t sector;

        r->d[4] = divs_word((int32_t)chroma * 256, maximum); /* 0x0EDF20-0x0EDF28 */
        r->d[6] = (r->d[6] & 0xFFFF0000u) | chroma; /* 0x0EDF2A */
        if (maximum == red) {                 /* 0x0EDF2E-0x0EDF30 */
            difference = (int32_t)green - blue; /* 0x0EDF32-0x0EDF38 */
            sector = 0u;
        } else if (maximum == green) {        /* 0x0EDF3E-0x0EDF40 */
            difference = (int32_t)blue - red;  /* 0x0EDF42-0x0EDF48 */
            sector = 0x200u;                   /* 0x0EDF4C */
        } else {                              /* 0x0EDF52-0x0EDF54 */
            difference = (int32_t)red - green; /* 0x0EDF56-0x0EDF5C */
            sector = 0x400u;                   /* 0x0EDF60 */
        }
        uint32_t divided = divs_word(difference * 256, chroma); /* 0x0EDF3A, 0x0EDF4A, 0x0EDF5E */
        r->d[3] = (divided & 0xFFFF0000u) | (uint16_t)(divided + sector); /* 0x0EDF4C, 0x0EDF60 */
    }
    if (r->d[3] & 0x8000u)                    /* 0x0EDF64-0x0EDF66 */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(r->d[3] + 0x600u); /* 0x0EDF68 */
    if ((int16_t)r->d[4] > 255)               /* 0x0EDF6C-0x0EDF70 */
        r->d[4] = (r->d[4] & 0xFFFF0000u) | 255u; /* 0x0EDF72 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(r->d[4] << 8); /* 0x0EDF7A */
    r->d[0] = ((r->d[3] & 0xFFFFu) << 16) | (r->d[4] & 0xFF00u) |
              maximum;                        /* 0x0EDF76-0x0EDF78, 0x0EDF7C-0x0EDF7E */
    r->a[7] += 4u;                             /* 0x0EDF80 */
}

int Bb_0EDEA4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t frame = r->a[6];
    uint32_t saved_sp = r->a[7] - 28u;

    for (unsigned i = 1; i <= 7; ++i)
        wr32(m, saved_sp + 4u * (i - 1u), r->d[i]); /* 0x0EDEA4 */
    r->a[7] = saved_sp;
    r->d[0] = rd32(m, frame + 0xCu);            /* 0x0EDEA8 */
    push_long(m, r, 0x0EDEB0u);                 /* 0x0EDEAC */
    rgb_to_hsv(r);
    wr32(m, frame - 8u, r->d[0]);               /* 0x0EDEB0 */
    for (unsigned i = 1; i <= 7; ++i)
        r->d[i] = rd32(m, saved_sp + 4u * (i - 1u)); /* 0x0EDEB4 */
    r->a[7] = saved_sp + 32u;                   /* 0x0EDEB8 */
    return 0;
}
