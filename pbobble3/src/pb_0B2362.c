/* ROM 0x0B2362: update all active particle/effect slots starting at A3 (count 0x41F7B2). */
#include "pb_auto.h"

/* ROM 0x000F1E: advance LCG seed at A5-0x250A (d0 = seed * 7 + 5) and return swapped words in D0. */
static int sub_000F1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x250Au;
    uint32_t d0 = rd32(m, addr);

    d0 = (uint32_t)((int32_t)d0 * 7);
    d0 += 5u;
    wr32(m, addr, d0);
    r->d[0] = (d0 >> 16) | (d0 << 16);
    r->a[7] += 4u;
    return 0;
}

/* 0x0B4E1C (no capture reaches it yet, not counted) */
static int sub_0B4E1C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t d0;
    uint32_t d1;
    uint8_t vx = rd8(m, a0 + 8u);
    uint8_t vy;

    d0 = (uint32_t)(vx & 0x7Fu);
    d1 = (uint32_t)rd8(m, a0 + 9u);
    if ((vx & 0x80u) == 0u) {
        d1 = (uint16_t)(d0 + d1);
        d0 = (d0 & 0xFFFFFF00u) | (d1 & 0x0Fu);
        wr8(m, a0 + 9u, (uint8_t)d0);
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 >> 4);
        wr16(m, a0 + 12u, (uint16_t)(rd16(m, a0 + 12u) + (uint16_t)d1));
    } else {
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d1 + d0);
        d1 = (d1 & 0xFFFFFF00u) | (d0 & 0xFFu);
        d0 = (d0 & 0xFFFFFF00u) | (d0 & 0x0Fu);
        wr8(m, a0 + 9u, (uint8_t)d0);
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 >> 4);
        wr16(m, a0 + 12u, (uint16_t)(rd16(m, a0 + 12u) - (uint16_t)d1));
    }

    vy = rd8(m, a0 + 10u);
    d0 = (uint32_t)(vy & 0x7Fu);
    d1 = (uint32_t)rd8(m, a0 + 11u);
    if ((vy & 0x80u) == 0u) {
        d1 = (uint16_t)(d0 + d1);
        d0 = (d0 & 0xFFFFFF00u) | (d1 & 0x0Fu);
        wr8(m, a0 + 11u, (uint8_t)d0);
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 >> 4);
        wr16(m, a0 + 14u, (uint16_t)(rd16(m, a0 + 14u) + (uint16_t)d1));
    } else {
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d1 + d0);
        d1 = (d1 & 0xFFFFFF00u) | (d0 & 0xFFu);
        d0 = (d0 & 0xFFFFFF00u) | (d0 & 0x0Fu);
        wr8(m, a0 + 11u, (uint8_t)d0);
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 >> 4);
        wr16(m, a0 + 14u, (uint16_t)(rd16(m, a0 + 14u) - (uint16_t)d1));
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0B2592: play sound 0x14 once and step upward-floating effect slot at A0. */
static int sub_0B2592(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];

    if ((rd8(m, a0 + 1u) & 0x01u) == 0u) {
        push_word(m, r, 0x0014u);
        push_long(m, r, 0x000B25A4u);
        if (Pb_003C72(m, r) < 0) {
            return -1;
        }
        r->a[7] += 2u;
        wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) | 0x01u));
    }

    if ((rd8(m, 0x0041F84Cu) & 0x01u) != 0u) {
        uint8_t t;
        wr16(m, a0 + 14u, (uint16_t)(rd16(m, a0 + 14u) - 1u));
        t = (uint8_t)(rd8(m, a0 + 3u) + 1u);
        wr8(m, a0 + 3u, t);
        if (t >= 0x18u) {
            wr8(m, a0 + 0u, 0u);
        }
    }

    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0B25D0: step table-driven XY motion for effect slot at A0 using random table index. */
static int sub_0B25D0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t d0;
    uint32_t a1;
    uint32_t a2;
    uint8_t step;

    if (rd8(m, a0 + 3u) == 0u) {
        push_long(m, r, 0x000B25DCu);
        sub_000F1E(m, r);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[0] & 0x0Fu);
        wr8(m, a0 + 3u, (uint8_t)r->d[0]);
    }

    d0 = (uint32_t)rd8(m, a0 + 3u);
    a1 = 0x000B264Au;
    a2 = rd32(m, a1 + d0 * 8u);
    a1 = rd32(m, a1 + 4u + d0 * 8u);

    d0 = (uint32_t)rd8(m, a0 + 9u);
    step = rd8(m, a2 + d0);
    d0 = step;
    if (step != 0x40u) {
        d0 = (uint16_t)(int16_t)(int8_t)step;
        wr16(m, a0 + 12u, (uint16_t)(rd16(m, a0 + 12u) + (uint16_t)d0));
        wr8(m, a0 + 9u, (uint8_t)(rd8(m, a0 + 9u) + 1u));
    }

    d0 = (uint32_t)rd8(m, a0 + 11u);
    step = rd8(m, a1 + d0);
    d0 = step;
    if (step != 0x40u) {
        d0 = (uint16_t)(int16_t)(int8_t)step;
        wr16(m, a0 + 14u, (uint16_t)(rd16(m, a0 + 14u) + (uint16_t)d0));
        wr8(m, a0 + 11u, (uint8_t)(rd8(m, a0 + 11u) + 1u));
    }

    {
        uint16_t y = rd16(m, a0 + 14u);
        if ((int16_t)y >= 0 && y >= 0x00E0u) {
            wr8(m, a0 + 0u, 0u);
            wr8(m, a0 + 1u, 0u);
            wr8(m, a0 + 2u, 0u);
        }
    }

    r->d[0] = d0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[7] += 4u;
    return 0;
}

/* 0x0B2838 (no capture reaches it yet, not counted) */
static int sub_0B2838(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1;
    uint32_t d0;
    uint8_t step;

    if ((rd8(m, a0 + 1u) & 0x01u) == 0u) {
        push_word(m, r, 0x0015u);
        push_long(m, r, 0x000B284Au);
        if (Pb_003C72(m, r) < 0) {
            return -1;
        }
        r->a[7] += 2u;
        wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) | 0x01u));
    }

    d0 = (uint16_t)(rd8(m, a0 + 6u) - 2u);
    if (rd16(m, 0x0041F76Eu) == 1u) {
        a1 = rd32(m, 0x000B2928u + (uint32_t)((int32_t)(int16_t)d0 * 4));
    } else {
        a1 = rd32(m, 0x000B28C4u + (uint32_t)((int32_t)(int16_t)d0 * 4));
    }

    d0 = (uint32_t)(uint16_t)(rd8(m, a0 + 7u) << 2);
    a1 += (uint32_t)(int32_t)(int16_t)d0;
    wr16(m, a0 + 12u, rd16(m, a1 + 0u));
    d0 = rd16(m, a1 + 2u);
    a1 = rd32(m, 0x000B298Cu + (uint32_t)((int32_t)(int16_t)d0 * 4));

    d0 = (uint32_t)rd8(m, a0 + 3u);
    step = rd8(m, a1 + d0);
    d0 = step;
    if (step == 0x40u) {
        wr8(m, a0 + 0u, 0u);
        wr8(m, a0 + 1u, 0u);
        wr8(m, a0 + 6u, 0u);
        wr8(m, a0 + 7u, 0u);
    } else {
        d0 = (uint16_t)(int16_t)(int8_t)step;
        wr16(m, a0 + 14u, (uint16_t)(rd16(m, a0 + 14u) + (uint16_t)d0));
        wr8(m, a0 + 3u, (uint8_t)(rd8(m, a0 + 3u) + 1u));
    }

    r->d[0] = d0;
    r->a[1] = a1;
    r->a[7] += 4u;
    return 0;
}

/* 0x0B2492 (no capture reaches it yet, not counted) */
static int sub_0B2492(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t d0 = r->d[0];
    uint8_t t;

    if (rd8(m, a0 + 2u) == 0x20u) {
        r->a[7] += 4u;
        return 0;
    }

    if ((rd8(m, a0 + 0u) & 0x40u) == 0u) {
        uint8_t lo = (uint8_t)(rd8(m, a0 + 1u) & 0x0Fu);
        d0 = (d0 & 0xFFFFFF00u) | lo;
        if (lo != 0u || rd8(m, a0 + 3u) != 0u) {
            t = rd8(m, a0 + 3u);
            wr8(m, a0 + 3u, (uint8_t)(t - 1u));
            if (t == 0u) {
                d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((d0 & 0xFFu) - 1u);
                wr8(m, a0 + 1u, (uint8_t)((rd8(m, a0 + 1u) & 0xF0u) | (d0 & 0xFFu)));
            }
            r->d[0] = d0;
            r->a[7] += 4u;
            return 0;
        }
        wr8(m, a0 + 0u, (uint8_t)(rd8(m, a0 + 0u) | 0x40u));
    }

    r->a[1] = 0x000B2510u;
    t = rd8(m, a0 + 3u);
    wr8(m, a0 + 10u, rd8(m, 0x000B2510u + t));
    t = (uint8_t)(t + 1u);
    if (t >= 0x3Fu) {
        t = 0x3Fu;
    }
    wr8(m, a0 + 3u, t);
    wr8(m, a0 + 8u, 0u);

    r->d[0] = t;
    push_long(m, r, 0x000B24FCu);
    sub_0B4E1C(m, r);

    if (rd16(m, a0 + 14u) >= 0x00E0u) {
        wr8(m, a0 + 0u, 0u);
        wr8(m, a0 + 1u, 0u);
        wr8(m, a0 + 2u, 0u);
    }

    r->a[7] += 4u;
    return 0;
}

int Pb_0B2362(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0];
    uint16_t cnt;

    r->a[7] = sp - 20u;                             /* 0x0B2362 movem.l a0-a4, -(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    wr32(m, r->a[7] + 16u, r->a[4]);

    wr16(m, 0x0041F7B4u, rd16(m, r->a[0] + 0x1Au)); /* 0x0B2366 move.w $1a(a0), $41f7b4.l */
    r->a[0] = r->a[3];                              /* 0x0B236E movea.l a3, a0 */
    cnt = rd16(m, 0x0041F7B2u);                     /* 0x0B2370 move.w $41f7b2.l, d0 */
    d0 = set_word(d0, cnt);
    if (cnt != 0u) {                                /* 0x0B2376 beq.w $b242e */
        d0 = set_word(d0, (uint16_t)(cnt - 1u));    /* 0x0B237A subi.w #$1, d0 */
        for (;;) {
            uint32_t inner_sp = r->a[7];
            uint32_t slot = r->a[0];
            uint8_t flags;
            uint8_t kind;

            r->a[7] = inner_sp - 12u;               /* 0x0B237E movem.l d0/a0-a1, -(a7) */
            wr32(m, r->a[7] + 0u, d0);
            wr32(m, r->a[7] + 4u, slot);
            wr32(m, r->a[7] + 8u, r->a[1]);
            r->d[0] = d0;

            flags = rd8(m, slot + 0u);              /* 0x0B2382 btst.b #$7, (a0) */
            if ((flags & 0x80u) != 0u) {            /* 0x0B2386 beq.w $b2420 */
                kind = rd8(m, slot + 2u);           /* 0x0B238A..0x0B23C2 */
                if (kind >= 0x31u && kind < 0x39u) {
                    push_long(m, r, 0x000B23F6u);   /* 0x0B23F6 bsr.w $b25d0 */
                    if (sub_0B25D0(m, r) < 0) return -1;
                } else if (kind == 0x39u) {
                    push_long(m, r, 0x000B23FCu);   /* 0x0B23FC bsr.w $b2838 */
                    if (sub_0B2838(m, r) < 0) return -1;
                } else if (kind == 0x3Au) {
                    return -1;                      /* 0x0B240E bsr.w $b2ab8 */
                } else if (kind >= 0x40u && kind < 0x48u) {
                    push_long(m, r, 0x000B23F6u);   /* 0x0B23F6 bsr.w $b25d0 */
                    if (sub_0B25D0(m, r) < 0) return -1;
                } else if (kind >= 0x48u && kind < 0x4Du) {
                    push_long(m, r, 0x000B23F0u);   /* 0x0B23F0 bsr.w $b2592 */
                    if (sub_0B2592(m, r) < 0) return -1;
                } else if (kind == 0x60u) {
                    return -1;                      /* 0x0B2414 bsr.w $b2434 */
                } else {
                    uint8_t b = rd8(m, slot + 0u);  /* 0x0B23C6..0x0B23EA */
                    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
                    if ((b & 0xA0u) == 0xA0u) {
                        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xA0u; /* 0x0B23C8..0x0B23CC */
                        push_long(m, r, 0x000B240Cu); /* 0x0B2408 bsr.w $b2590 */
                        r->a[7] += 4u;              /* 0x0B2590 rts */
                    } else if ((b & 0x90u) == 0x90u) {
                        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0x90u; /* 0x0B23D4..0x0B23D8 */
                        push_long(m, r, 0x000B2402u); /* 0x0B2402 bsr.w $b2492 */
                        if (sub_0B2492(m, r) < 0) return -1;
                    } else if ((b & 0x88u) == 0x88u) {
                        return -1;                  /* 0x0B241A jsr $a8ea8.l */
                    } else {
                        wr8(m, slot + 0u, (uint8_t)(b & 0x7Fu)); /* 0x0B23EA bclr.b #$7, (a0) */
                    }
                }
            }

            d0 = rd32(m, inner_sp - 12u);           /* 0x0B2420 movem.l (a7)+, d0/a0-a1 */
            r->a[0] = rd32(m, inner_sp - 8u) + 0x10u; /* 0x0B2424 adda.l #$10, a0 */
            r->a[1] = rd32(m, inner_sp - 4u);
            r->a[7] = inner_sp;

            cnt = (uint16_t)(d0 - 1u);              /* 0x0B242A dbra d0, $b237e */
            d0 = set_word(d0, cnt);
            if (cnt == 0xFFFFu) {
                break;
            }
        }
    }

    r->d[0] = d0;
    r->a[0] = rd32(m, sp - 20u);                    /* 0x0B242E movem.l (a7)+, a0-a4 */
    r->a[1] = rd32(m, sp - 16u);
    r->a[2] = rd32(m, sp - 12u);
    r->a[3] = rd32(m, sp - 8u);
    r->a[4] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                              /* 0x0B2432 rts */
    return 0;
}
