/* ROM 0x06986A: Injected entry in ANDI operand, update linked object and phase timer. */
#include "gl_auto.h"
/* ROM 0x06B314: skip slots with a nonnegative marker. */
static int check_slot(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, r->a[3] + 0x28u) & 0x8000u) return -1; /* 0x06B314, 0x06B318 */
    r->a[7] += 4u; /* 0x06B510 */
    return 0;
}

/* ROM 0x06AFEA: visit the four inactive sub-slots. */
static int visit_slots(const f3mem_t *m, f3regs_t *r)
{
    r->a[3] = r->a[4] + 0x140u; /* 0x06AFEA */
    push_word(m, r, 0); /* 0x06AFEE */
    for (unsigned i = 0; i < 4; ++i) { /* 0x06B308, 0x06B30C */
        if (rd16(m, r->a[3])) return -1; /* 0x06AFF2, 0x06AFF4 */
        r->d[7] = set_word(r->d[7], i); /* 0x06B2FC */
        push_long(m, r, 0x6B302u); /* 0x06B2FE */
        if (check_slot(m, r) < 0) return -1;
        r->a[3] += 0x30u; /* 0x06B302 */
        wr16(m, r->a[7], i+1u); /* 0x06B306 */
    }
    r->d[0] = set_word(r->d[0], 4); /* 0x06B310 */
    r->a[7] += 6u; /* 0x06B312 */
    return 0;
}

/* ROM 0x06A928: update sub-slots and advance phase three. */
static int phase_tick(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    push_long(m, r, 0x6A92Cu); /* 0x06A928 */
    if (visit_slots(m, r) < 0) return -1;
    if (rd16(m, a4 + 0xA4u) != 3) return -1; /* 0x06A92C, 0x06A932 */
    if (rd16(m, a5 - 0x5CE4u) == 2) return -1; /* 0x06AEBA, 0x06AEC0 */
    if (rd16(m, a4 + 0xACu)) return -1; /* 0x06AEC4, 0x06AEC8 */
    r->d[0] = 0; /* 0x06AEDC */
    if (!rd16(m, a4 + 0x6Au)) /* 0x06AEDE, 0x06AEE2 */
        r->d[0] = rd32(m, a4 + 0x1Cu); /* 0x06AEE4 */
    r->d[0] += rd32(m, a5 - 0x294Cu); /* 0x06AEE8 */
    wr32(m, a4 + 12u, rd32(m, a4 + 12u) + r->d[0]); /* 0x06AEEC */
    r->a[7] += 4u; /* 0x06AEF0, 0x06AEF4, 0x06AF32 */
    return 0;
}

int Gl_06986A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    r->d[3] |= 0x16u; /* 0x06986A */
    int16_t offset = (int16_t)rd16(m, a4 + 0x94u); /* 0x06986E */
    uint32_t state = rd32(m, a4 + offset) + 0x43u;
    if (rd8(m, state) == 3u) /* 0x069872, 0x06987A */
        wr8(m, state, 7u); /* 0x06987C */
    uint16_t timer = rd16(m, a4 + 0x8Cu); /* 0x069884 */
    r->d[0] = set_word(r->d[0], timer);
    if (timer) { /* 0x069888 */
        wr16(m, a4 + 0x8Cu, --timer); /* 0x06988A */
        if (!timer) { /* 0x06988E */
            push_long(m, r, 0x69894u); /* 0x069890 */
            if (Gl_06BE72(m, r) < 0) return -1;
        }
    }
    r->a[0] = rd32(m, a4 + 0x60u); /* 0x069894 */
    push_long(m, r, 0x6989Au); /* 0x069898 */
    if (r->a[0] != 0x6A544u || Gl_06A544(m, r) < 0) return -1;
    push_long(m, r, 0x6989Eu); /* 0x06989A */
    if (Gl_06A8B8(m, r) < 0) return -1;
    r->d[0] = rd32(m, a4 + 0x18u); /* 0x06989E */
    wr32(m, a4 + 8u, rd32(m, a4 + 8u) + r->d[0]); /* 0x0698A2 */
    wr16(m, a4 + 0x66u, rd16(m, a4 + 0x66u) + 0xC0u); /* 0x0698A6 */
    return phase_tick(m, r); /* 0x0698AC */
}
