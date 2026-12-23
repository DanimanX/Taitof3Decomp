/* ROM 0x001372: per-frame setup: region pointer, ROM-checksum-derived bytes and player input edge states. */
/*
 * cap.py 001372 F3_PORTS=1   (reads the input ports at 0x4A0001/2)
 */
#include "kk_auto.h"

static int edge(const f3mem_t *m, f3regs_t *r, uint8_t bit, uint32_t dst, uint32_t ret)
{
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | bit;
    r->a[0] = dst;
    push_long(m, r, ret);
    return Kk_001A22(m, r);
}

/* ROM 0x0019AC: read the player inputs and decode the edge state of each button. */
static int read_inputs(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, 0x4A0001u);            /* 0x0019AC */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, 0x4A0002u);            /* 0x0019B2 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xF0u));         /* 0x0019B8 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] & 0x0Fu));         /* 0x0019BC */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] | r->d[1]));       /* 0x0019C0 */
    r->d[1] = set_word(r->d[1], rd16(m, a5 - 0x1E7Cu));               /* 0x0019C2 */
    wr16(m, a5 - 0x1E7Cu, (uint16_t)r->d[0]);                         /* 0x0019C6 */
    if (edge(m, r, 4u, a5 - 0x1E76u, 0x0019D6u)) return -1;           /* 0x0019CA..0x0019D2 */ /* passes on the failure of a callee */
    if (edge(m, r, 5u, a5 - 0x1E74u, 0x0019E2u)) return -1;           /* 0x0019D6..0x0019DE */ /* passes on the failure of a callee */
    if (edge(m, r, 1u, a5 - 0x1E6Eu, 0x0019EEu)) return -1;           /* 0x0019E2..0x0019EA */ /* passes on the failure of a callee */
    uint8_t mode = (uint8_t)(rd8(m, a5 + 0x1399u) - 1u);              /* 0x0019EE, 0x0019F2 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | mode;
    if (mode < 2u) {                                                  /* 0x0019F4, 0x0019F8 */
        if (edge(m, r, 6u, a5 - 0x1E72u, 0x001A08u)) return -1;       /* 0x0019FC..0x001A04 */ /* passes on the failure of a callee */
        if (edge(m, r, 7u, a5 - 0x1E70u, 0x001A14u)) return -1;       /* 0x001A08..0x001A10 */ /* passes on the failure of a callee */
        if (edge(m, r, 2u, a5 - 0x1E6Cu, 0x001A20u)) return -1;       /* 0x001A14..0x001A1C */ /* passes on the failure of a callee */
    }
    r->a[7] += 4u;                                                    /* 0x0019FA / 0x001A20 */
    return 0;
}

/* DATA 0x001462-0x001471: four coin-handler pointers (001472, 0014C2, 00154C, 0015EA), indexed by A5+0x1399 at 0x001380. */
int Kk_001372(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    r->d[0] = rd8(m, a5 + 0x1399u);                                   /* 0x001376, 0x001378 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] * 4u));            /* 0x00137C, 0x00137E */
    wr32(m, a5 - 0x1E46u, rd32(m, 0x001462u + (int16_t)r->d[0]));     /* 0x001372, 0x001380 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x1FFFFEu));                  /* 0x001386 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, 0x096C23u + (int16_t)r->d[0]); /* 0x00138C, 0x001392 */
    wr8(m, a5 - 0x1E4Au, (uint8_t)r->d[0]);                           /* 0x001396 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x1FFFFEu));                  /* 0x0013A0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 7u) << 1));     /* 0x0013A6, 0x0013AA */
    r->d[0] = set_word(r->d[0], rd16(m, 0x1FFF8Eu + (int16_t)r->d[0])); /* 0x00139A, 0x0013AC */
    wr16(m, a5 - 0x1E48u, (uint16_t)r->d[0]);                         /* 0x0013B0 */
    push_long(m, r, 0x0013B8u);                                       /* 0x0013B4 */
    if (read_inputs(m, r)) return -1; /* passes on the failure of a callee */
    r->a[7] += 4u;                                                    /* 0x0013B8 */
    return 0;
}
