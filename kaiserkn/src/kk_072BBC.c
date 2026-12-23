/* ROM 0x072BBC: convert (D1.w + 1) packed 16-bit palette words at A0 to XRGB bytes at A1 with gain D2 and RGB biases D3/D4/D5. */
#include "kk_auto.h"

/* Unpack one 5-bit color channel (4 MSBs + 1 LSB bit) with gain and bias. */
static uint32_t scale_channel(const f3mem_t *m, f3regs_t *r, uint16_t d6w,
                              uint16_t msb_mask, uint16_t lsb_mask,
                              int msb_shift, int lsb_shift, uint16_t bias)
{
    uint16_t d0w = (uint16_t)(d6w & msb_mask);
    uint16_t d1w = (uint16_t)(d6w & lsb_mask);
    uint32_t prod;

    d0w = (msb_shift < 0)
        ? (uint16_t)((d0w << (-msb_shift)) | (d0w >> (16 + msb_shift)))
        : (uint16_t)(d0w >> msb_shift);
    d1w = (uint16_t)(d1w >> lsb_shift);
    d1w = (uint16_t)(d1w + d0w);
    prod = (uint32_t)(uint16_t)(r->d[2] & 0xFFFFu) * (uint32_t)d1w;
    prod = (prod & 0xFFFF0000u) | (uint16_t)((prod & 0xFFFFu) + bias);
    prod = (prod & 0xFFFF0000u) | (uint16_t)((prod & 0xFFFFu) >> 8);
    wr8(m, r->a[1], (uint8_t)(prod & 0xFFu));
    r->a[1] += 1u;
    r->d[0] = set_word(r->d[0], d0w);
    return prod;
}

/* ROM 0x072BDC: unpack one RGB444+LSB word from (A0)+ and write (0, R, G, B) to (A1)+. */
static int sKk_072BDC(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d6w;

    if (r->a[2] == 0x00072BDCu) {
        wr8(m, r->a[1]++, 0u);                                     /* 0x072BDC clr.b (a1)+ */
    }

    d6w = rd16(m, r->a[0]);                                        /* 0x072BDE move.w (a0)+,d6 */
    r->a[0] += 2u;
    r->d[6] = set_word(r->d[6], d6w);

    /* 0x072BE0..0x072C2C unpack R, G, B channels */
    scale_channel(m, r, d6w, 0xF000u, 0x0008u, -5, 3, (uint16_t)(r->d[3] & 0xFFFFu));
    scale_channel(m, r, d6w, 0x0F00u, 0x0004u,  7, 2, (uint16_t)(r->d[4] & 0xFFFFu));
    r->d[1] = scale_channel(m, r, d6w, 0x00F0u, 0x0002u, 3, 1, (uint16_t)(r->d[5] & 0xFFFFu));

    r->a[7] += 4u;                                                 /* 0x072C2E rts */
    return 0;
}

int Kk_072BBC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d6 = r->d[6], d7 = r->d[7], a2 = r->a[2];
    uint16_t cnt;

    /* The alternate entry writes packed RGB without the leading zero. */
    if (r->pc == 0x072BC6u) {
        push_long(m, r, a2);                                       /* 0x072BC6 */
        push_long(m, r, d7);
        push_long(m, r, d6);
        r->a[2] = 0x00072BDEu;                                     /* 0x072BCA */
    } else {
        push_long(m, r, a2);                                       /* 0x072BBC */
        push_long(m, r, d7);
        push_long(m, r, d6);
        r->a[2] = 0x00072BDCu;                                     /* 0x072BC0, 0x072BC4 */
    }
    cnt = (uint16_t)(r->d[1] & 0xFFFFu);                           /* 0x072BCE move.w d1,d7 */
    r->d[7] = set_word(r->d[7], cnt);

    for (;;) {
        push_long(m, r, 0x00072BD2u);                              /* 0x072BD0 jsr (a2) */
        sKk_072BDC(m, r);
        cnt = (uint16_t)(cnt - 1u);                                /* 0x072BD2 dbra d7,$72bd0 */
        if (cnt == 0xFFFFu) {
            break;
        }
    }

    r->d[6] = rd32(m, r->a[7] + 0u);                               /* 0x072BD6 movem.l (a7)+,d6-d7/a2 */
    r->d[7] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                       /* 0x072BDA rts */
    return 0;
}
