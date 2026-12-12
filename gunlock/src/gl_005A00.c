/* ROM 0x005A00: Set stereo levels, request three sounds and yield. */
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

/* ROM 0x0B563E: the sound processor is disabled on this path. */
static int sound_request(const f3mem_t *m, f3regs_t *r)
{
    if (!(rd8(m, r->a[5] - 0x7F5Cu) & 0x80u)) /* 0x0B563E, 0x0B5642 */
        return -1;
    r->a[7] += 4u; /* 0x0B563C */
    return 0;
}

int Gl_005A00(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] |= 0xBEu; /* 0x005A00 injected entry within cmpi */
    push_long(m, r, r->d[7]); /* 0x005A04 */
    push_long(m, r, 0x5A0Eu); /* 0x005A08 */
    apply_volume(m, r);
    for (unsigned i = 0; i < 3; ++i) {
        push_word(m, r, i); /* 0x005A0E, 0x005A1A, 0x005A26 */
        push_long(m, r, 0x5A18u + 12u*i); /* 0x005A12, 0x005A1E, 0x005A2A */
        if (sound_request(m, r) < 0) return -1;
        r->a[7] += 2u; /* 0x005A18, 0x005A24, 0x005A30 */
    }
    r->d[7] = rd32(m, r->a[7]); /* 0x005A32 */
    r->a[7] += 4u;
    push_word(m, r, 1u); /* 0x005A36, 0x0059C2 */
    push_long(m, r, 0x59CCu); /* 0x0059C6 */
    return Gl_0014F2(m, r);
}
