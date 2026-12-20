/* ROM 0x026252: run the attract logo/title animation sequence. */
#include "kk_auto.h"

static int yield_frame(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t resume)
{
    push_word(m, r, frames);
    push_long(m, r, resume);
    r->pc = 0x000A86u;
    return 0;
}

/* ROM 0x096D0A: play sound command unless muted/blocked by game flags. */
static int sKk_096D0A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    /* 0x096D0A tst.b $1398(a5); 0x096D0E bmi.b $96d1a */
    if ((int8_t)rd8(m, a5 + 0x1398u) < 0)
        return Kk_096D1A(m, r);
    /* 0x096D10 btst.b #$6, $3156(a5); 0x096D16 bne.b $96d1a */
    if ((rd8(m, a5 + 0x3156u) & 0x40u) != 0u)
        return Kk_096D1A(m, r);
    /* 0x096D18 rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_026252(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00026420u:
        goto L_026420;
    case 0x0002643Cu:
        goto L_02643C;
    case 0x0002644Cu:
        goto L_02644C;
    case 0x00026496u:
        goto L_026496;
    case 0x000264B4u:
        goto L_0264B4;
    case 0x00026516u:
        goto L_026516;
    case 0x0002652Cu:
        goto L_02652C;
    case 0x0002658Cu:
        goto L_02658C;
    default:
        /* Other resume points (no capture reaches them yet) */
        return -1;
    }

L_0263FC:
    /* 0x0263FC..0x02641C */
    r->d[0] = r->d[6] & 0xFFu;
    r->d[0] = (r->d[0] >> 8) | (r->d[0] << 24);
    r->d[0] += 0x00027660u;
    push_long(m, r, r->d[0]);
    push_word(m, r, 0x003Au);
    push_long(m, r, 0x00026416u);
    if (Kk_000C56(m, r) < 0)
        return -1;
    r->a[7] += 6u;
    return yield_frame(m, r, 0x0078u, 0x00026420u);

L_026420:
    /* 0x026420..0x026438 */
    r->a[7] += 2u;
    if ((uint16_t)r->d[7] == 3u) {
        push_word(m, r, 0x020Bu);
        push_long(m, r, 0x00026432u);
        if (sKk_096D0A(m, r) < 0)
            return -1;
        r->a[7] += 2u;
    }
    return yield_frame(m, r, 0x001Eu, 0x0002643Cu);

L_02643C:
    /* 0x02643C..0x026448 */
    r->a[7] += 2u;
    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] + 1u));
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));
    if ((uint16_t)r->d[7] != 0xFFFFu)
        goto L_0263FC;
    return yield_frame(m, r, 0x005Au, 0x0002644Cu);

L_02644C:
    /* 0x02644C..0x026492 */
    r->a[7] += 2u;
    r->d[0] = 0x1B00001Fu;
    r->a[0] = 0x00029142u;
    push_long(m, r, 0x0002645Cu);
    if (Kk_0027FA(m, r) < 0)
        return -1;
    r->d[0] = 0x0E80001Fu;
    r->a[0] = 0x00028E02u;
    push_long(m, r, 0x0002646Au);
    if (Kk_0027FA(m, r) < 0)
        return -1;
    wr8(m, a5 + 0x40DBu, 0x75u);
    wr16(m, a5 + 0x40E0u, 0x4300u);
    wr16(m, a5 + 0x40E4u, 0x7002u);
    wr16(m, a5 + 0x40E6u, 0x7004u);
    wr16(m, a5 + 0x40E8u, 0x5006u);
    wr16(m, a5 + 0x40EAu, 0x5008u);
    return yield_frame(m, r, 1u, 0x00026496u);

L_026496:
    /* 0x026496..0x0264B0 */
    r->a[7] += 2u;
    r->d[0] = 0x1260001Fu;
    r->a[0] = 0x00029142u;
    push_long(m, r, 0x000264A6u);
    if (Kk_0027FA(m, r) < 0)
        return -1;
    wr8(m, a5 + 0x40ECu, 1u);
    return yield_frame(m, r, 0x0036u, 0x000264B4u);

L_0264B4:
    /* 0x0264B4..0x026512 */
    r->a[7] += 2u;
    r->d[0] = 0x0E20001Fu;
    r->d[1] = 0x40010040u;
    r->a[0] = 0x00028B82u;
    push_long(m, r, 0x000264CAu);
    if (Kk_0028AA(m, r) < 0)
        return -1;
    r->d[0] = 0x0E40001Fu;
    r->d[1] = 0x40010040u;
    r->a[0] = 0x00028C02u;
    push_long(m, r, 0x000264DEu);
    if (Kk_0028AA(m, r) < 0)
        return -1;
    push_long(m, r, 0x000264E2u);
    if (Kk_0260EA(m, r) < 0)
        return -1;
    r->d[0] = 0xC4EC0001u;
    r->a[0] = 0x00612080u;
    r->d[1] = set_word(r->d[1], 0x01BFu);
    do {
        wr32(m, r->a[0], r->d[0]);
        r->a[0] += 4u;
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));
    } while ((uint16_t)r->d[1] != 0xFFFFu);
    push_long(m, r, 0x000291C2u);
    push_word(m, r, 0x003Au);
    push_long(m, r, 0x00026506u);
    if (Kk_000C56(m, r) < 0)
        return -1;
    r->a[7] += 6u;
    wr8(m, a5 + 0x40ECu, 2u);
    return yield_frame(m, r, 0x00A2u, 0x00026516u);

L_026516:
    /* 0x026516..0x026528 */
    r->a[7] += 2u;
    push_word(m, r, 0x00ECu);
    push_long(m, r, 0x00026522u);
    if (sKk_096D0A(m, r) < 0)
        return -1;
    r->a[7] += 2u;
    return yield_frame(m, r, 0x006Eu, 0x0002652Cu);

L_02652C:
    /* 0x02652C..0x026559 */
    r->a[7] += 2u;
    wr8(m, a5 + 0x40ECu, 3u);
    push_long(m, r, 0x00027994u);
    push_word(m, r, 0x003Au);
    push_long(m, r, 0x00026542u);
    if (Kk_000CDC(m, r) < 0)
        return -1;
    r->a[7] += 6u;
    r->d[0] = 0x9B00001Fu;
    r->d[1] = 0x08180010u;
    push_long(m, r, 0x00026554u);
    if (Kk_0028AA(m, r) < 0)
        return -1;
    r->d[7] = 0x0000E0E0u;

L_02655A:
    /* 0x02655A..0x026588 */
    r->d[0] = set_word(r->d[0], 0x14BEu);
    r->d[2] = set_word(r->d[2], 0x00A0u);
    r->d[3] = set_word(r->d[3], 0x0020u);
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[7]);
    r->d[4] = (r->d[4] >> 16) | (r->d[4] << 16);
    r->d[4] = set_word(r->d[4], 0x7D00u);
    r->d[5] = set_word(r->d[5], 0x03B0u);
    push_long(m, r, r->d[7]);
    push_long(m, r, 0x0002657Au);
    if (Kk_003E3C(m, r) < 0)
        return -1;
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[7] -= 0x00002020u;
    if ((int32_t)r->d[7] >= 0)
        return yield_frame(m, r, 1u, 0x0002658Cu);
    /* 0x026590..0x0265C0 */
    r->d[0] = 0x0EA0001Fu;
    push_long(m, r, 0x0002659Au);
    if (Kk_002812(m, r) < 0)
        return -1;
    r->d[0] = 0xC6EA0001u;
    r->a[0] = 0x00613800u;
    r->d[1] = set_word(r->d[1], 0x01BFu);
    do {
        wr32(m, r->a[0], r->d[0]);
        r->a[0] += 4u;
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));
    } while ((uint16_t)r->d[1] != 0xFFFFu);
    push_long(m, r, 0x000265B4u);
    if (Kk_026106(m, r) < 0)
        return -1;
    wr32(m, a5 - 0x7EBCu, 0x00F00000u);
    return yield_frame(m, r, 1u, 0x000265C4u);

L_02658C:
    /* 0x02658C addq.l #$2, a7; bra.b $2655a */
    r->a[7] += 2u;
    goto L_02655A;
}
