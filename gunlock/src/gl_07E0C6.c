/* ROM 0x07E0C6: Periodically spawn trailing smoke/explosion effects and play sound 0x31. */
#include "gl_auto.h"

/* ROM 0x03A606: Allocate a visual effect slot from alternating scan directions. */
static int sub_03A606(const f3mem_t *m, f3regs_t *r)
{
    uint32_t direction_addr = r->a[5] + 0x620Du;
    uint8_t direction;
    uint32_t slot, stride;

    push_long(m, r, r->d[7]);
    direction = (uint8_t)~rd8(m, direction_addr);
    wr8(m, direction_addr, direction);

    slot = (direction & 0x80u) ? 0x41DD88u : 0x41C608u;
    stride = (direction & 0x80u) ? 0xFFFFFF80u : 0x80u;
    for (unsigned i = 0; i < 48u; ++i, slot += stride) {
        if (rd16(m, slot) != 0u) continue;
        wr16(m, slot, (uint16_t)r->d[3]);
        wr32(m, slot + 4u, rd32(m, 0x000394B4u + (uint32_t)((int32_t)(int16_t)r->d[3] * 4)));
        wr32(m, slot + 8u, r->d[0]);
        wr32(m, slot + 12u, r->d[1]);
        wr32(m, slot + 16u, r->d[2]);
        wr32(m, slot + 0x40u, r->d[4]);
        wr32(m, slot + 0x3Cu, 0u);
        wr16(m, slot + 0x34u, 0u);
        wr16(m, slot + 0x3Au, 0u);
        wr16(m, slot + 0x24u, 0x07FFu);
        wr16(m, slot + 0x26u, 0x07FFu);
        r->d[7] = rd32(m, r->a[7]);
        r->a[1] = slot;
        r->a[7] += 8u;
        return 0;
    }

    r->d[7] = rd32(m, r->a[7]);
    r->a[1] = 0u;
    r->a[7] += 8u;
    return 0;
}

/* ROM 0x0B562A: Conditional sound command gate (returns 0 without writing DPRAM if gated). */
static int sub_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((int8_t)rd8(m, a5 - 0x5D1Cu) >= 0 &&
        (rd8(m, a5 - 0x5D50u) == 0u || rd8(m, a5 - 0x5CF7u) == 0u)) {
        r->a[7] += 4u;
        return 0;
    }
    if ((int8_t)rd8(m, a5 - 0x7F5Cu) < 0) {
        r->a[7] += 4u;
        return 0;
    }
    return -1;
}

int Gl_07E0C6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t timer = (uint16_t)(rd16(m, a4 + 0x60u) - 1u);
    int32_t d1s;
    uint16_t d4w;

    wr16(m, a4 + 0x60u, timer);                    /* 0x07E0C6 subq.w #$1, $60(a4) */
    if ((int16_t)timer < 0) {                      /* 0x07E0CA bpl.b $7e14a */
        wr16(m, a4 + 0x62u, (uint16_t)(rd16(m, a4 + 0x62u) + 1u)); /* 0x07E0CC */
        wr16(m, a4 + 0x60u, 3u);                   /* 0x07E0D0 */
        r->d[0] = (uint32_t)((int32_t)(int8_t)rd8(m, a5 - 0x7F0Au) << 7) + rd32(m, a4 + 8u); /* 0x07E0D6..0x07E0DE */
        d1s = (int32_t)(int8_t)rd8(m, a5 - 0x7F09u) << 6; /* 0x07E0E2..0x07E0E8 */
        r->d[2] = (uint32_t)d1s;                   /* 0x07E0EA */
        r->d[1] = (uint32_t)(d1s * 3) + rd32(m, a4 + 0xCu); /* 0x07E0EC..0x07E0F0 */
        r->d[2] = rd32(m, a4 + 0x10u) - 0x300u;    /* 0x07E0F4..0x07E0F8 */
        r->d[3] = 0x4Eu;                           /* 0x07E0FE */
        d4w = (uint16_t)((rd16(m, a5 - 0x7F0Au) + rd16(m, a4 + 0x62u)) & 3u); /* 0x07E100..0x07E108 */
        if (d4w == 0u) {                           /* 0x07E10C bne.b $7e110 */
            r->d[3] = 0x4Du;                       /* 0x07E10E moveq #$4d, d3 */
        }
        r->d[4] = 0x100u;                          /* 0x07E110 move.l #$100, d4 */
        push_long(m, r, 0x0007E11Cu);              /* 0x07E116 jsr $3a606.l */
        sub_03A606(m, r);
        if (r->a[1] != 0u) {                       /* 0x07E11C beq.b $7e14a */
            uint32_t d2v = rd32(m, a4 + 0x20u);    /* 0x07E11E movem.l $18(a4), d0-d2 */
            r->d[0] = rd32(m, a4 + 0x18u);
            r->d[1] = rd32(m, a4 + 0x1Cu);
            if (rd8(m, a4 + 0x68u) != 0u) {        /* 0x07E124 tst.b $68(a4); beq.b $7e130 */
                d2v -= 0x180u;                     /* 0x07E12A subi.l #$180, d2 */
            }
            r->d[2] = d2v;
            wr32(m, r->a[1] + 0x18u, r->d[0]);     /* 0x07E130 movem.l d0-d2, $18(a1) */
            wr32(m, r->a[1] + 0x1Cu, r->d[1]);
            wr32(m, r->a[1] + 0x20u, r->d[2]);
            if ((rd8(m, a4 + 0x63u) & 1u) == 0u) { /* 0x07E136 btst.b #$0, $63(a4); bne.b $7e14a */
                push_word(m, r, 0x31u);            /* 0x07E13E */
                push_long(m, r, 0x0007E148u);      /* 0x07E142 */
                if (sub_0B562A(m, r) < 0) return -1;
                r->a[7] += 2u;                     /* 0x07E148 */
            }
        }
    }

    r->a[7] += 4u;                                 /* 0x07E14A rts */
    return 0;
}
