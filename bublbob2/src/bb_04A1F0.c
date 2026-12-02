/* ROM 0x04A1F0: Finish the second buffer's setup and build the two
 * wave tables, writing the first backward and the second forward. */
#include "bb_auto.h"

static void advance_phase(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t phase = (uint16_t)(rd16(m, a4) + rd16(m, a4 + 2u));
    r->d[0] = (r->d[0] & 0xFFFF0000u) | phase;
    wr16(m, a4, phase);
}

static void write_wave(const f3mem_t *m, f3regs_t *r, unsigned count, int backward)
{
    uint32_t a4 = r->a[4];
    uint32_t dst = rd32(m, a4 + 0x12u); /* 0x04A214, 0x04A25C */
    uint32_t amplitude = rd32(m, a4 + 6u); /* 0x04A218, 0x04A260 */
    uint16_t phase = (uint16_t)r->d[0];

    /* 0x04A210, 0x04A258: DBRA starts at count minus one. */
    for (unsigned i = 0; i < count; ++i) {
        uint32_t index = phase >> 8; /* 0x04A21C-0x04A21E, 0x04A264-0x04A266 */
        int16_t wave = (int16_t)rd16(m, 0x5D16u + index * 2u); /* 0x04A220, 0x04A268 */
        r->d[5] = amplitude >> 16; /* 0x04A228, 0x04A270 */
        uint32_t product = (uint32_t)(wave * (int16_t)r->d[5]); /* 0x04A22C, 0x04A274 */
        uint16_t sample = (uint16_t)((product >> 16) << 6);
        r->d[1] = (product << 16) | sample; /* 0x04A22E-0x04A230, 0x04A276-0x04A278 */
        if (backward)
            dst -= 2u;
        wr16(m, dst, sample); /* 0x04A232, 0x04A27A */
        if (!backward)
            dst += 2u;
        phase = (uint16_t)(phase + rd16(m, a4 + 4u)); /* 0x04A234, 0x04A27C */
        amplitude += rd32(m, a4 + 0xAu); /* 0x04A238, 0x04A280 */
    }
    r->a[0] = dst;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | phase;
    r->d[6] = amplitude;
    r->d[7] |= 0xFFFFu; /* 0x04A23C, 0x04A284 */
}

int Bb_04A1F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[7] += 4u; /* 0x04A1F0 discard the preceding operation's arguments */
    r->d[0] += 0x100u; /* 0x04A1F4 */
    wr32(m, r->a[4] + 0x12u, r->d[0]); /* 0x04A1FA */
    wr16(m, a5 + 0x1A8u, 1u); /* 0x04A1FE */

    r->a[4] = a5 + 0x2288u; /* 0x04A204 */
    advance_phase(m, r); /* 0x04A208-0x04A20E */
    write_wave(m, r, 0x80u, 1); /* 0x04A210-0x04A23C */

    r->a[4] = a5 + 0x229Eu; /* 0x04A240 */
    advance_phase(m, r); /* 0x04A244-0x04A24A */
    r->a[4] = a5 + 0x229Eu; /* 0x04A24C */
    advance_phase(m, r); /* 0x04A250-0x04A256 */
    write_wave(m, r, 0x60u, 0); /* 0x04A258-0x04A284 */

    r->pc = rd32(m, r->a[7]) & 0xFFFFFFu; /* 0x04A288 rts */
    r->a[7] += 4u;
    return 0;
}
