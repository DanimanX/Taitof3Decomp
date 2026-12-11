/* ROM 0x03CA2C: Project the current shot, emit its sprites, and process the remaining slots. */
#include "gl_auto.h"

static void write_sprite_word(const f3mem_t *m, f3regs_t *r, uint16_t value)
{
    r->a[0] -= 2u;
    wr16(m, r->a[0], value);
}

static void emit_extra_sprite(const f3mem_t *m, f3regs_t *r, uint16_t timer)
{
    uint32_t shot = r->a[4];
    wr16(m, shot + 6u, (uint16_t)(timer - 1u));          /* 0x03CA56 */
    r->a[0] -= 8u;                                     /* 0x03CA5A */
    wr16(m, r->a[0], 0x000Cu);                         /* 0x03CA5C */
    r->a[2] = rd32(m, shot + 0x20u);                    /* 0x03CA60 */

    r->d[3] = rd32(m, r->a[2]);                         /* 0x03CA64 */
    r->a[2] += 4u;
    r->d[3] -= r->d[6];                                /* 0x03CA66 */
    r->d[3] = (uint32_t)((int32_t)r->d[3] >> 8);        /* 0x03CA68 */
    r->d[3] = set_word(r->d[3], (r->d[3] + rd16(m, shot + 0x1Cu)) & 0xFFFu); /* 0x03CA6A..0x03CA6E */
    write_sprite_word(m, r, (uint16_t)r->d[3]);          /* 0x03CA72 */

    r->d[3] = rd32(m, r->a[2]);                         /* 0x03CA74 */
    r->a[2] += 4u;
    r->d[3] = (uint32_t)((int32_t)r->d[3] >> 8);        /* 0x03CA76 */
    r->d[3] = set_word(r->d[3], (r->d[3] + rd16(m, shot + 0x1Eu)) & 0xFFFu); /* 0x03CA78..0x03CA7C */
    write_sprite_word(m, r, (uint16_t)r->d[3]);          /* 0x03CA80 */
    write_sprite_word(m, r, 0u);                       /* 0x03CA82 */

    r->d[3] = set_word(r->d[3], rd16(m, shot + 8u));     /* 0x03CA84 */
    r->a[2] = rd32(m, 0x03CB00u + (int16_t)r->d[3] * 4); /* 0x03CA88 */
    /* 0x03CA8C: nop. */
    uint32_t pattern = rd32(m, r->a[2] + (int16_t)timer * 4);
    write_sprite_word(m, r, rd16(m, pattern));         /* 0x03CA8E */
}

static void emit_shot_sprite(const f3mem_t *m, f3regs_t *r)
{
    uint32_t shot = r->a[4];
    uint16_t timer = rd16(m, shot + 6u);
    r->d[2] = set_word(r->d[2], timer);                /* 0x03CA50 */
    if ((int16_t)timer >= 0)                           /* 0x03CA54 */
        emit_extra_sprite(m, r, timer);

    r->a[2] = rd32(m, shot);                           /* 0x03CA92 */
    uint16_t index = rd16(m, shot + 0xAu);
    r->a[2] += (int16_t)index;                         /* 0x03CA94 */
    uint8_t frame = rd8(m, r->a[2]);                   /* 0x03CA98 */
    uint16_t attributes = 0x000Cu | ((frame & 0x60u) << 3); /* 0x03CA9A..0x03CAC6 */
    r->a[0] -= 8u;
    wr16(m, r->a[0], attributes);

    r->d[0] = set_word(r->d[0], (r->d[0] - 8u) & 0xFFFu); /* 0x03CACA..0x03CACC */
    write_sprite_word(m, r, (uint16_t)r->d[0]);          /* 0x03CAD0 */
    r->d[1] = set_word(r->d[1], (r->d[1] - 8u) & 0xFFFu); /* 0x03CAD2..0x03CAD4 */
    write_sprite_word(m, r, (uint16_t)r->d[1]);          /* 0x03CAD8 */
    uint16_t tile = rd8(m, r->a[2]++) & 0x1Fu;           /* 0x03CADA..0x03CADC */
    tile = (uint16_t)(tile + rd16(m, shot + 4u));         /* 0x03CAE0 */
    r->d[2] = set_word(r->d[2], tile);
    write_sprite_word(m, r, 0u);                       /* 0x03CAE4 */
    if ((rd8(m, r->a[2]) & 0x80u) != 0u)               /* 0x03CAE6..0x03CAE8 */
        wr16(m, shot + 0xAu, 0u);                      /* 0x03CAEA..0x03CAEE */
    else
        wr16(m, shot + 0xAu, (uint16_t)(index + 1u));    /* 0x03CAF0 */
    write_sprite_word(m, r, tile);                     /* 0x03CAF4 */
}

int Gl_03CA2C(const f3mem_t *m, f3regs_t *r)
{
    goto project;
    do {
        if ((int32_t)rd32(m, r->a[4]) < 0)             /* 0x03C9F0..0x03C9F2 */
            goto next;
        r->d[0] = rd32(m, r->a[4] + 0xCu);            /* 0x03CA0E */
        r->d[1] = rd32(m, r->a[4] + 0x10u);           /* 0x03CA12 */
        r->d[0] += rd32(m, r->a[4] + 0x14u);          /* 0x03CA16 */
        r->d[1] += rd32(m, r->a[4] + 0x18u);          /* 0x03CA1A */
        wr32(m, r->a[4] + 0xCu, r->d[0]);             /* 0x03CA1E */
        wr32(m, r->a[4] + 0x10u, r->d[1]);            /* 0x03CA22 */
        push_long(m, r, 0x03CA2Cu);                    /* 0x03CA26 */
        if (Gl_0258D8(m, r) != 0)
            return -1;
project:
        r->d[0] -= r->d[6];                           /* 0x03CA2C */
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);   /* 0x03CA2E */
        r->d[1] = (uint32_t)((int32_t)r->d[1] >> 8);   /* 0x03CA30 */
        r->d[2] = set_word(r->d[2], (uint16_t)(r->d[0] + 0x78u)); /* 0x03CA32..0x03CA34 */
        if ((uint16_t)r->d[2] > 0xF0u)               /* 0x03CA38..0x03CA3C */
            goto retire;
        r->d[2] = set_word(r->d[2], (uint16_t)(r->d[1] + 0xA8u)); /* 0x03CA3E..0x03CA40 */
        if ((uint16_t)r->d[2] > 0x150u)              /* 0x03CA44..0x03CA48 */
            goto retire;
        if (r->a[0] > r->a[1])                       /* 0x03CA4A..0x03CA4C */
            emit_shot_sprite(m, r);
        goto next;

retire:
        wr32(m, r->a[4], 0xFFFFFFFFu);                /* 0x03C9FE */
next:
        r->a[4] += 0x24u;                            /* 0x03CAF6 / 0x03C9F4 / 0x03CA04 */
        r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u)); /* 0x03CAFA / 0x03C9F8 / 0x03CA08 */
    } while ((uint16_t)r->d[7] != 0xFFFFu);
    r->a[7] += 4u;                                   /* 0x03CAFE / 0x03C9FC / 0x03CA0C */
    return 0;
}
