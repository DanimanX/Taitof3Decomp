/* ROM 0x093DE6: Pull active player records toward the object. */
#include "gl_auto.h"

static uint32_t set_byte(uint32_t reg, uint8_t value)
{
    return (reg & 0xFFFFFF00u) | value;
}

static uint32_t divs_word(uint32_t dividend, uint16_t divisor)
{
    int32_t n = (int32_t)dividend;
    int32_t d = (int16_t)divisor;
    if (!d || (n == INT32_MIN && d == -1))
        return dividend;
    int32_t q = n / d;
    if (q < INT16_MIN || q > INT16_MAX)
        return dividend;
    return ((uint32_t)(uint16_t)(n % d) << 16) | (uint16_t)q;
}

/* ROM 0x009E4E: D0.l = (int16)0x9EF6[(uint8)D0] (sine table), A0 = 0x9EF6. */
static void angle_sine(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);                        /* 0x009E52 andi.w #$ff, d0 */

    r->a[0] = 0x00009EF6u;                                             /* 0x009E4E lea.l $9ef6(pc), a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, 0x00009EF6u + (uint32_t)idx * 2u); /* 0x009E56 move.w (a0,d0.w*2), d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x009E5A ext.l d0 */
    r->a[7] += 4u;                                                     /* 0x009E5C rts */
}

/* ROM 0x009E5E: D0.l = (int16)0x9F76[(uint8)D0] (cosine table), A0 = 0x9F76. */
static void angle_cosine(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);                        /* 0x009E62 andi.w #$ff, d0 */

    r->a[0] = 0x00009F76u;                                             /* 0x009E5E lea.l $9f76(pc), a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, 0x00009F76u + (uint32_t)idx * 2u); /* 0x009E66 move.w (a0,d0.w*2), d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x009E6A ext.l d0 */
    r->a[7] += 4u;                                                     /* 0x009E6C rts */
}

static int pull_player(const f3mem_t *m, f3regs_t *r, unsigned index)
{
    /* The second copy of the routine is 0x66 bytes after the first. */
    uint32_t return_offset = 0x66u * index;
    uint32_t player = r->a[5] - 0x34ECu + 0x100u * index;
    uint32_t object = r->a[4];
    r->a[3] = player;                                       /* 0x093DF2 / 0x093E58 */
    r->d[0] = rd32(m, player + 8u);                         /* 0x093DF6 / 0x093E5C */
    r->d[1] = rd32(m, player + 0xCu);                       /* 0x093DFA / 0x093E60 */
    r->d[2] = rd32(m, object + 8u);                         /* 0x093DFE / 0x093E64 */
    r->d[3] = rd32(m, object + 0xCu);                       /* 0x093E02 / 0x093E68 */
    push_long(m, r, 0x093E0Cu + return_offset);             /* 0x093E06 / 0x093E6C */
    if (Gl_00A6C2(m, r) < 0)
        return -1;

    uint32_t speed = rd32(m, object + 0x80u);               /* 0x093E0C / 0x093E72 */
    r->d[2] = speed;
    int16_t distance = (int16_t)r->d[1];                    /* 0x093E10–0x093E14 / 0x093E76–0x093E7A */
    if (distance > 0x50) {
        int16_t adjusted = distance - ((distance - 0x50) >> 1); /* 0x093E16–0x093E1E / 0x093E7C–0x093E84 */
        r->d[1] = set_word(r->d[1], adjusted);
        r->d[2] = divs_word(speed * 0x50u, adjusted);       /* 0x093E20–0x093E2C / 0x093E86–0x093E92 */
    }

    r->d[1] = set_byte(r->d[1], r->d[0]);                   /* 0x093E2E / 0x093E94 */
    push_long(m, r, 0x093E36u + return_offset);             /* 0x093E30 / 0x093E96 */
    angle_cosine(m, r);
    r->d[0] = ((int32_t)(int16_t)r->d[0] * (int16_t)r->d[2]) >> 14; /* 0x093E36–0x093E3A / 0x093E9C–0x093EA0 */
    wr32(m, player + 8u, rd32(m, player + 8u) + r->d[0]);   /* 0x093E3C / 0x093EA2 */

    r->d[0] = set_byte(r->d[0], r->d[1]);                   /* 0x093E40 / 0x093EA6 */
    push_long(m, r, 0x093E48u + return_offset);             /* 0x093E42 / 0x093EA8 */
    angle_sine(m, r);
    r->d[0] = ((int32_t)(int16_t)r->d[0] * (int16_t)r->d[2]) >> 14; /* 0x093E48–0x093E4C / 0x093EAE–0x093EB2 */
    wr32(m, player + 0xCu, rd32(m, player + 0xCu) + r->d[0]); /* 0x093E4E / 0x093EB4 */
    return 0;
}

int Gl_093DE6(const f3mem_t *m, f3regs_t *r)
{
    r->d[7] = set_byte(r->d[7], rd8(m, r->a[5] - 0x34EEu)); /* 0x093DE6 */
    if ((r->d[7] & 1u) && pull_player(m, r, 0) < 0)        /* 0x093DEA–0x093DEE */
        return -1;
    if ((r->d[7] & 2u) && pull_player(m, r, 1) < 0)        /* 0x093E52–0x093E56 */
        return -1;
    r->a[7] += 4u;                                         /* 0x093EB8 */
    return 0;
}
