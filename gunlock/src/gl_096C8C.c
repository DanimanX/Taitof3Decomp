/* ROM 0x096C8C: burst bullet fan emitter in state 3: initializes rate/count
 * tables from ROM (0x096D5C / 0x096D4C) on A5-0x5CF0, ticks down the initial
 * delay, and emits bullets via 0x03C830 at pseudo-random angles from A5-0x7F0A. */
#include "gl_auto.h"

/* ROM 0x009E5E: cosine table lookup (int16)0x9F76[(uint8)D0]. */
static void sGl_009E5E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu); /* 0x009E62 */
    r->a[0] = 0x00009F76u;                      /* 0x009E5E */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x00009F76u + (uint32_t)idx * 2u); /* 0x009E66..0x009E6A */
    r->a[7] += 4u;                              /* 0x009E6C rts */
}

/* ROM 0x009E4E: sine table lookup (int16)0x9EF6[(uint8)D0]. */
static void sGl_009E4E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu); /* 0x009E52 */
    r->a[0] = 0x00009EF6u;                      /* 0x009E4E */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x00009EF6u + (uint32_t)idx * 2u); /* 0x009E56..0x009E5A */
    r->a[7] += 4u;                              /* 0x009E5C rts */
}

/* ROM 0x03C830: allocate a bullet slot via 0x03C61C and set directional velocity. */
static int sGl_03C830(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t speed;
    uint8_t ang;
    int32_t v;

    push_long(m, r, 0x0003C834u);               /* 0x03C830 jsr $3c61c(pc) */
    if (Gl_03C61C(m, r) < 0) return -1;
    if (r->a[1] == 0u) {
        /* 0x03C642..0x03C648 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }

    r->d[4] = set_word(r->d[4], (uint16_t)(((r->d[4] & 0x0003u) << 4) + rd16(m, a5 - 0x5CF0u))); /* 0x03C834..0x03C83A */
    speed = rd16(m, 0x0003C59Cu + (uint32_t)(int16_t)(uint16_t)r->d[4] * 2u); /* 0x03C83E */
    r->d[4] = set_word(r->d[4], speed);

    if (rd8(m, a5 - 0x34EFu) == 0u) {           /* 0x03C844..0x03C848 */
        /* 0x03C87A..0x03C884 (no capture reaches it yet, not counted) */
        wr32(m, r->a[1], 0xFFFFFFFFu);
        r->a[1] = 0u;
        r->a[7] += 4u;
        return 0;
    }

    ang = (uint8_t)r->d[5];
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | ang;    /* 0x03C84C */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | ang;    /* 0x03C84E */
    push_long(m, r, 0x0003C856u);               /* 0x03C850 jsr $9e5e.l */
    sGl_009E5E(m, r);
    v = (int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)speed; /* 0x03C856 */
    v = (int32_t)((uint32_t)v << 6);            /* 0x03C858 asl.l #6, d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)((uint32_t)v >> 16); /* 0x03C85A..0x03C85C */
    wr32(m, r->a[1] + 0x14u, r->d[0]);          /* 0x03C85E */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[1]; /* 0x03C862 */
    push_long(m, r, 0x0003C86Au);               /* 0x03C864 jsr $9e4e.l */
    sGl_009E4E(m, r);
    v = (int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)speed; /* 0x03C86A */
    v = (int32_t)((uint32_t)v << 6);            /* 0x03C86C */
    r->d[0] = (uint32_t)(int32_t)(int16_t)((uint32_t)v >> 16); /* 0x03C86E..0x03C870 */
    wr32(m, r->a[1] + 0x18u, r->d[0]);          /* 0x03C872 */
    r->a[7] += 4u;                              /* 0x03C878 rts */
    return 0;
}

int Gl_096C8C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t diff, prev;
    uint32_t rng;
    uint8_t b5, b6;

    if (rd16(m, a4 + 0xC8u) != 3u) {            /* 0x096C8C..0x096C92 */
        r->a[7] += 4u;                          /* 0x096D4A rts */
        return 0;
    }
    if ((rd8(m, a4 + 0x75u) & 0x02u) == 0u) {   /* 0x096C96..0x096C9C */
        wr8(m, a4 + 0x75u, (uint8_t)(rd8(m, a4 + 0x75u) | 0x02u)); /* 0x096C9E */
        wr8(m, a4 + 0x82u, 0xC0u);              /* 0x096CA4 */
        wr16(m, a4 + 0x100u, 0x8000u);          /* 0x096CAA */
        diff = rd16(m, a5 - 0x5CF0u);           /* 0x096CB0 */
        r->d[0] = set_word(r->d[0], diff);
        r->a[0] = 0x00096D5Cu + (uint32_t)(int16_t)diff * 2u; /* 0x096CB4 */
        wr16(m, a4 + 0xFEu, rd16(m, r->a[0])); /* 0x096CBA */
        r->a[0] = 0x00096D4Cu;                  /* 0x096CBE */
        wr8(m, a4 + 0x80u, rd8(m, 0x00096D4Cu + (uint32_t)(int16_t)diff)); /* 0x096CC2 */
        wr8(m, a4 + 0x81u, 0x0Fu);              /* 0x096CC8 */
        wr16(m, a4 + 0xFCu, 0u);                /* 0x096CCE */
    }
    if (rd8(m, a4 + 0x81u) != 0u) {             /* 0x096CD2..0x096CD6 */
        wr8(m, a4 + 0x81u, (uint8_t)(rd8(m, a4 + 0x81u) - 1u)); /* 0x096CD8 */
        r->a[7] += 4u;                          /* 0x096CDC..0x096D4A */
        return 0;
    }

    prev = rd8(m, a4 + 0xFCu);                  /* 0x096CDE */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)prev;
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0xFEu)); /* 0x096CE2 */
    wr16(m, a4 + 0xFCu, (uint16_t)(rd16(m, a4 + 0xFCu) + (uint16_t)r->d[1])); /* 0x096CE6 */
    if (rd8(m, a4 + 0xFCu) == (uint8_t)prev) {   /* 0x096CEA..0x096CEE */
        r->a[7] += 4u;
        return 0;
    }

    r->d[0] = rd32(m, a4 + 0x08u);              /* 0x096CF0 */
    r->d[1] = rd32(m, a4 + 0x0Cu) - 0x1800u;    /* 0x096CF4..0x096CF8 */
    r->d[4] = 2u;                               /* 0x096CFE */
    rng = rd32(m, a5 - 0x7F0Au);                /* 0x096D00 */
    for (;;) {
        rng = (rng >> 3) | (rng << 29);         /* 0x096D04 ror.l #3, d7 */
        b5 = (uint8_t)(rng & 0x3Fu);            /* 0x096D06..0x096D08 */
        b6 = (uint8_t)(b5 - rd8(m, a4 + 0x100u)); /* 0x096D0C..0x096D0E */
        if ((int8_t)b6 < 0) b6 = (uint8_t)(-(int8_t)b6); /* 0x096D12..0x096D14 */
        if ((int8_t)b6 >= 8) break;             /* 0x096D16..0x096D1A */
        wr8(m, a4 + 0x101u, (uint8_t)(rd8(m, a4 + 0x101u) + 1u)); /* 0x096D1C */
        if ((int8_t)rd8(m, a4 + 0x101u) >= 4) break; /* 0x096D20..0x096D26 */
    }
    r->d[7] = rng;
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | b6;
    wr8(m, a4 + 0x100u, b5);                    /* 0x096D28 */
    b5 = (uint8_t)((uint8_t)(b5 - 0x1Fu) + rd8(m, a4 + 0x82u)); /* 0x096D2C..0x096D30 */
    r->d[5] = (rng & 0xFFFFFF00u) | b5;
    r->a[0] = a4 + 0x08u;                       /* 0x096D34 */
    push_long(m, r, 0x00096D3Eu);               /* 0x096D38 jsr $3c830.l */
    if (sGl_03C830(m, r) < 0) return -1;
    wr8(m, a4 + 0x80u, (uint8_t)(rd8(m, a4 + 0x80u) - 1u)); /* 0x096D3E */
    if (rd8(m, a4 + 0x80u) == 0u) {             /* 0x096D42 */
        wr8(m, a4 + 0x75u, (uint8_t)(rd8(m, a4 + 0x75u) & ~0x02u)); /* 0x096D44 */
    }
    r->a[7] += 4u;                              /* 0x096D4A rts */
    return 0;
}
