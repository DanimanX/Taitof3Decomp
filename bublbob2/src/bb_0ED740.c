/* ROM 0x0ED740: latch/watchdog poke at 0x4A0000 (when A5-0x78CB is clear)
 * and update the F3 TC0480SCP/playfield scroll registers at 0x660000..0x66001A
 * via 0x0ED9BA. */
#include "bb_auto.h"

static uint16_t swap16(uint32_t v)
{
    return (uint16_t)(v >> 16);
}

/* ROM 0x0ED9BA: write playfield scroll/column registers at 0x660000..0x66001A. */
static void h_0ED9BA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0;

    if (rd8(m, a5 - 0x7ECEu) != 0u) {          /* 0x0ED9BA-0x0ED9BE */
        /* 0x0ED9C0 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return;
    }
    if (rd16(m, a5 - 0x8000u) == 0u) {         /* 0x0ED9C2-0x0ED9CE */
        wr16(m, 0x00660018u, (uint16_t)(rd16(m, a5 - 0x7D74u) + 0x29u)); /* 0x0ED9D2-0x0ED9DA */
        wr16(m, 0x0066001Au, (uint16_t)(rd16(m, a5 - 0x7D60u) + 0x1Fu)); /* 0x0ED9E0-0x0ED9E8 */

        d0 = (rd32(m, a5 - 0x7D84u) + 0xFFD80000u) << 6; /* 0x0ED9EE-0x0ED9FA */
        wr16(m, 0x00660000u, swap16(d0));      /* 0x0ED9FC */
        d0 = (rd32(m, a5 - 0x7D70u) + 0xFFFF0000u) << 7; /* 0x0EDA02-0x0EDA0E */
        wr16(m, 0x00660008u, swap16(d0));      /* 0x0EDA10 */
        d0 = (rd32(m, a5 - 0x7D80u) + 0xFFDC0000u) << 6; /* 0x0EDA16-0x0EDA22 */
        wr16(m, 0x00660002u, swap16(d0));      /* 0x0EDA24 */
        d0 = (rd32(m, a5 - 0x7D6Cu) + 0xFFFF0000u) << 7; /* 0x0EDA2A-0x0EDA36 */
        wr16(m, 0x0066000Au, swap16(d0));      /* 0x0EDA38 */
        d0 = (rd32(m, a5 - 0x7D7Cu) + 0xFFE00000u) << 6; /* 0x0EDA3E-0x0EDA4A */
        wr16(m, 0x00660004u, swap16(d0));      /* 0x0EDA4C */
        d0 = (rd32(m, a5 - 0x7D68u) + 0xFFFF0000u) << 7; /* 0x0EDA52-0x0EDA5E */
        wr16(m, 0x0066000Cu, swap16(d0));      /* 0x0EDA60 */
        d0 = (rd32(m, a5 - 0x7D78u) + 0xFFE40000u) << 6; /* 0x0EDA66-0x0EDA72 */
        wr16(m, 0x00660006u, swap16(d0));      /* 0x0EDA74 */
        d0 = (rd32(m, a5 - 0x7D64u) + 0xFFFF0000u) << 7; /* 0x0EDA7A-0x0EDA84 */
        d0 = (d0 << 16) | (d0 >> 16);          /* 0x0EDA86 swap d0 */
        if (rd8(m, a5 - 0x326Bu) == 2u)        /* 0x0EDA88-0x0EDA8E */
            d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + rd16(m, a5 + 0x6D5Cu)); /* 0x0EDA90 */
        r->d[0] = d0;
        wr16(m, 0x0066000Eu, (uint16_t)d0);    /* 0x0EDA94 */
    } else {
        /* 0x0EDA9C (no capture reaches it yet, not counted) */
        wr16(m, 0x00660018u, (uint16_t)(rd16(m, a5 - 0x7D74u) + 0x9Eu));
        wr16(m, 0x0066001Au, (uint16_t)(rd16(m, a5 - 0x7D60u) + 0x0101u));

        d0 = (uint32_t)(-(int32_t)(rd32(m, a5 - 0x7D84u) + 0xFD680000u)) << 6;
        wr16(m, 0x00660000u, swap16(d0));
        d0 = (uint32_t)(-(int32_t)(rd32(m, a5 - 0x7D70u) + 0x00E10000u)) << 7;
        wr16(m, 0x00660008u, swap16(d0));
        d0 = (uint32_t)(-(int32_t)(rd32(m, a5 - 0x7D80u) + 0xFD640000u)) << 6;
        wr16(m, 0x00660002u, swap16(d0));
        d0 = (uint32_t)(-(int32_t)(rd32(m, a5 - 0x7D6Cu) + 0x00E10000u)) << 7;
        wr16(m, 0x0066000Au, swap16(d0));
        d0 = (uint32_t)(-(int32_t)(rd32(m, a5 - 0x7D7Cu) + 0xFD600000u)) << 6;
        wr16(m, 0x00660004u, swap16(d0));
        d0 = (uint32_t)(-(int32_t)(rd32(m, a5 - 0x7D68u) + 0x00E10000u)) << 7;
        wr16(m, 0x0066000Cu, swap16(d0));
        d0 = (uint32_t)(-(int32_t)(rd32(m, a5 - 0x7D78u) + 0xFD5C0000u)) << 6;
        wr16(m, 0x00660006u, swap16(d0));
        d0 = (uint32_t)(-(int32_t)(rd32(m, a5 - 0x7D64u) + 0x00E10000u)) << 7;
        d0 = (d0 << 16) | (d0 >> 16);
        if (rd8(m, a5 - 0x326Bu) == 2u)
            d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + rd16(m, a5 + 0x6D5Cu));
        r->d[0] = d0;
        wr16(m, 0x0066000Eu, (uint16_t)d0);
    }
    r->a[7] += 4u;                             /* 0x0EDA9A / 0x0EDB74 rts */
}

int Bb_0ED740(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, r->a[5] - 0x78CBu) == 0u)      /* 0x0ED740-0x0ED744 */
        wr16(m, 0x004A0000u, 0u);              /* 0x0ED746 */
    push_long(m, r, 0x000ED752u);              /* 0x0ED74E bsr.w 0x0ED9BA */
    h_0ED9BA(m, r);
    r->a[7] += 4u;                             /* 0x0ED752 rts */
    return 0;
}
