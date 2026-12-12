/* ROM 0x000C14: poll coin inputs, service credits and update scroll, palette and frame state. */
#include "gl_auto.h"

/* ROM 0x000F54: retain the previous sample and pack two input nibbles. */
static void sample_inputs(const f3mem_t *m, f3regs_t *r)
{
    uint32_t base = r->a[5] - 0x5D8Cu;
    wr16(m, base + 2u, rd16(m, base));                  /* 0x000F54 */
    uint8_t sample = rd8(m, 0x4A0001u) >> 4;            /* 0x000F5A, 0x000F60 */
    sample |= (rd8(m, 0x4A0002u) & 1u) << 7;           /* 0x000F62..0x000F6E */
    uint8_t coins = (rd8(m, 0x4A0002u) & 14u) << 3;    /* 0x000F70..0x000F7A */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | coins;
    r->d[0] = set_word(r->d[0], sample | coins);       /* 0x000F7C, 0x000F7E */
    wr16(m, base, (uint16_t)r->d[0]);                  /* 0x000F82 */
    r->a[7] += 4u;                                      /* 0x000F86 */
}

/* ROM 0x000F88: distribute the coin control bits across the two output ports. */
static void coin_outputs(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, r->a[5] - 0x5D1Cu)) {                   /* 0x000F88, 0x000F8C */
        uint32_t port = 0x4A0004u;
        uint32_t high = rd8(m, port) & 0xF0u;          /* 0x000F90..0x000F98 */
        uint16_t bits = rd16(m, r->a[5] - 0x5D88u);    /* 0x000F9C, 0x000FA0 */
        wr8(m, port, high | (bits & 3u) |
            ((bits & 0x30u) >> 2));                    /* 0x000FA2..0x000FB0 */
        high = rd8(m, port + 16u) & 0xF0u;             /* 0x000FB6..0x000FBE */
        bits = rd16(m, r->a[5] - 0x5D88u);             /* 0x000FC2, 0x000FC6 */
        uint16_t lo = (bits & 12u) >> 2;               /* 0x000FC8, 0x000FD0 */
        uint16_t hi = (bits & 0xC0u) >> 4;             /* 0x000FCC, 0x000FD2 */
        r->d[1] = set_word(r->d[1], lo);
        r->d[2] = set_word(r->d[2], hi);
        r->d[0] = high | lo | hi;                      /* 0x000FD4, 0x000FD6 */
        wr8(m, port + 16u, (uint8_t)r->d[0]);          /* 0x000FD8 */
    }
    r->a[7] += 4u;                                      /* 0x000F8E, 0x000FDE */
}

/* ROM 0x000CA2: check for a request to enter diagnostics. */
static int test_switch(const f3mem_t *m, f3regs_t *r)
{
    if (!(rd8(m, 0x4A0002u) & 1u) &&                   /* 0x000CA2, 0x000CAA */
        !(rd8(m, r->a[5] - 0x5CE0u) & 0x80u))         /* 0x000CAE, 0x000CB2 */
        return -1;                                     /* 0x000CB4 diagnostics, uncaptured */
    r->a[7] += 4u;                                      /* 0x000CAC */
    return 0;
}

int Gl_000C14(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000C18u);                        /* 0x000C14 */
    sample_inputs(m, r);
    push_long(m, r, 0x000C1Eu);                        /* 0x000C18 */
    if (Gl_003450(m, r) < 0) return -1;
    push_long(m, r, 0x000C22u);                        /* 0x000C1E */
    coin_outputs(m, r);
    push_long(m, r, 0x000C28u);                        /* 0x000C22 */
    if (Gl_0B545E(m, r) < 0) return -1;
    push_long(m, r, 0x000C2Cu);                        /* 0x000C28 */
    if (test_switch(m, r) < 0) return -1;
    push_long(m, r, 0x000C30u);                        /* 0x000C2C */
    if (Gl_000D9E(m, r) < 0) return -1;
    push_long(m, r, 0x000C36u);                        /* 0x000C30 */
    if (Gl_002E0A(m, r) < 0) return -1;
    push_long(m, r, 0x000C3Cu);                        /* 0x000C36 */
    if (Gl_002B32(m, r) < 0) return -1;
    wr8(m, 0x4A0000u, 0);                              /* 0x000C3C */
    r->a[7] += 4u;                                      /* 0x000C42 */
    return 0;
}
