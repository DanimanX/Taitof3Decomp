/* ROM 0x007170: Load sound test graphics, set levels and yield. */
#include "gl_auto.h"
/* ROM 0x007530: apply the volume and balance to the sound processor. */
static void apply_volume(const f3mem_t *m, f3regs_t *r)
{
    const uint8_t volume = rd8(m, r->a[5] - 0x5D46u);          /* 0x007530 */
    const uint8_t balance = rd8(m, r->a[5] - 0x5D45u);         /* 0x007534 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | volume;
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | balance;
    if (balance == 0u) {                                       /* 0x007538 */
        r->d[7] = (r->d[7] & 0xFFFFFF00u) | volume;             /* 0x00753A..0x00753C */
    } else {
        const int16_t signed_volume = (int8_t)volume;           /* 0x00753E */
        const int16_t signed_balance = (int8_t)balance;         /* 0x007540 */
        const int32_t product = (int32_t)signed_volume * signed_balance; /* 0x007542 */
        const int16_t quotient = (int16_t)(product / 32);        /* 0x007544 */
        const uint16_t remainder = (uint16_t)(product % 32);
        r->d[0] = set_word(r->d[0], (uint16_t)signed_volume);
        r->d[7] = ((uint32_t)remainder << 16) | (uint16_t)quotient;
        if (quotient < 0) {                                    /* 0x007548 */
            r->d[7] = (r->d[7] & 0xFFFFFF00u) | (uint8_t)(volume + quotient); /* 0x007552 */
        } else {
            const uint32_t left = (r->d[7] & 0xFFFFFF00u) | (uint8_t)(volume - quotient); /* 0x00754A..0x00754C */
            r->d[7] = r->d[0];                                 /* 0x00754E..0x007550 */
            r->d[0] = left;
        }
    }
    wr8(m, 0xC007FAu, (uint8_t)r->d[0]);                       /* 0x007554 */
    wr8(m, 0xC007FBu, (uint8_t)r->d[7]);                       /* 0x00755A */
    r->a[7] += 4u;                                             /* 0x007560 */
}

int Gl_007170(const f3mem_t *m, f3regs_t *r)
{
    r->a[2] = 0xDA57Cu; /* 0x007170 */
    r->a[1] = 0x61FE00u; /* 0x007176 */
    r->d[0] = 0x47u; /* 0x00717C */
    push_long(m, r, 0x7184u); /* 0x00717E */
    if (Gl_000820(m, r) < 0) return -1;
    push_long(m, r, 0x7188u); /* 0x007184 */
    apply_volume(m, r);
    /* 0x007188, 0x00718A, 0x00718C, 0x00718E, 0x007190 */
    for (unsigned i = 2; i <= 6; ++i) r->d[i] = 0;
    push_word(m, r, 1u); /* 0x007192 */
    push_long(m, r, 0x719Cu); /* 0x007196 */
    return Gl_0014F2(m, r);
}
