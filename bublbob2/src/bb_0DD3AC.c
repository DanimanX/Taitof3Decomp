/* ROM 0x0DD3AC: update the boss's movement or attack phase, then handle hits and defeat. 
 * Fixed: bsr/jsr return pushes, 0x0C8014+0x0174B2 frames, 0x0BDC16 movem, and the 0x042694 dispatcher registers.
 */
#include "bb_auto.h"

/* ROM 0x0BDC16: measure angle and distance between two 16.16 positions
 * (the movem.l d0-d4/a0-a2,-(a7) save is part of its frame). */
static void h_0BDC16(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t y, x, factor;
    unsigned octant = 0u, index = 32u;
    int16_t ratio;
    uint16_t angle;

    wr32(m, sp - 32u, r->d[0]);                    /* 0x0BDC16 movem.l d0-d4/a0-a2,-(a7) */
    wr32(m, sp - 28u, r->d[1]);
    wr32(m, sp - 24u, r->d[2]);
    wr32(m, sp - 20u, r->d[3]);
    wr32(m, sp - 16u, r->d[4]);
    wr32(m, sp - 12u, r->a[0]);
    wr32(m, sp - 8u, r->a[1]);
    wr32(m, sp - 4u, r->a[2]);
    y = rd32(m, sp + 18u) - rd32(m, sp + 10u);     /* 0x0BDC1A-0x0BDC2C */
    x = rd32(m, sp + 22u) - rd32(m, sp + 14u);     /* 0x0BDC1E-0x0BDC3A */
    if (y & 0x80000000u) {
        octant = 1u;
        y = 0u - y;
    } else if (y == 0u) {
        y = 1u;
    }
    if (x & 0x80000000u) {
        octant += 2u;
        x = 0u - x;
    } else if (x == 0u) {
        x = 1u;
    }
    if ((int32_t)y >= (int32_t)x) {
        uint32_t tmp = x;
        x = y;
        y = tmp;
        octant += 4u;
    }
    ratio = (int16_t)((y << 8) / x);
    while (ratio <= (int16_t)rd16(m, 0x0BDC9Cu + 2u * (index - 1u))) {
        if (--index == 0u)
            break;
    }
    angle = (uint16_t)index;
    if (rd16(m, 0x0BDCDEu + 4u * octant) != 0u)
        angle = (uint16_t)(0u - angle);
    angle = (uint16_t)(angle + rd16(m, 0x0BDCDCu + 4u * octant));
    factor = rd16(m, 0x0BDCFCu + 2u * index);
    wr32(m, sp + 4u, (factor * (x >> 16)) << 4);
    wr8(m, sp + 8u, (uint8_t)angle);
    r->a[7] += 4u;
}

/* ROM 0x0DD5AC: load the attack threshold from the difficulty table. */
static void load_threshold(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd16(m, r->a[5] + 0x6D3Cu);      /* 0x0DD5AC-0x0DD5AE */
    wr8(m, r->a[5] + 0x6F3Du,
        rd8(m, 0x0DD5BAu + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x0DD5B2 */
    r->a[7] += 4u;                              /* 0x0DD5B8 rts */
}

/* ROM 0x0DDA26: update the palette, blink timer, hit counters, and defeat animation. */
static void update_damage(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];
    uint32_t base = r->a[5];
    uint8_t blink = rd8(m, obj + 0x72u);

    wr8(m, obj + 0x0Eu, (rd8(m, obj + 0x76u) & 1u) ? 0xAEu : 0xAAu); /* 0x0DDA26-0x0DDA36 */
    if (blink != 0u) {                          /* 0x0DDA3C-0x0DDA40 */
        wr8(m, obj + 0x72u, blink - 1u);       /* 0x0DDA42 */
        wr8(m, obj, rd8(m, obj) ^ 4u);         /* 0x0DDA46-0x0DDA4A */
    } else {
        wr8(m, obj, rd8(m, obj) | 4u);         /* 0x0DDA4C */
    }
    if (rd8(m, obj + 3u) & 0x10u) {            /* 0x0DDA50-0x0DDA56 */
        if (!(rd8(m, obj + 0x76u) & 2u)) {     /* 0x0DDA58-0x0DDA5E */
            wr16(m, obj + 0x60u, rd16(m, obj + 0x60u) - 1u); /* 0x0DDA60 */
            wr16(m, base + 0x6F0Cu, rd16(m, base + 0x6F0Cu) - 1u); /* 0x0DDA64 */
        }
        wr8(m, obj + 3u, rd8(m, obj + 3u) & ~0x10u); /* 0x0DDA68 */
        if (rd8(m, obj + 0x72u) == 0u)         /* 0x0DDA6E-0x0DDA72 */
            wr8(m, obj + 0x0Eu, 0x78u);        /* 0x0DDA74 */
        wr8(m, obj + 0x72u, 4u);               /* 0x0DDA7A */
    }
    if ((int16_t)rd16(m, obj + 0x60u) <= 0) {  /* 0x0DDA80-0x0DDA86 */
        wr32(m, r->a[4], 0x0DCC24u);           /* 0x0DDA88 */
        wr32(m, obj + 0x26u, 0x0DC668u);       /* 0x0DDA8E */
        wr32(m, obj + 0x2Au, 0x0DC668u);       /* 0x0DDA96 */
        wr16(m, obj + 0x2Eu, 0u);              /* 0x0DDA9E */
        wr8(m, obj + 2u, rd8(m, obj + 2u) | 0x20u); /* 0x0DDAA2 */
        wr8(m, obj + 0x70u, 0u);               /* 0x0DDAA8 */
        wr8(m, obj + 0x73u, 0u);               /* 0x0DDAAC */
        wr8(m, obj + 0x0Eu, 0xACu);            /* 0x0DDAB0 */
    }                                           /* 0x0DDAB6 */
    r->a[7] += 4u;                              /* 0x0DDAB6 rts */
}

/* ROM 0x0174B2: find and clear the first inactive effect slot; the movem.l
 * d0-d2/a0,-(a7) save is part of the frame. Args: ret, +4 result.l,
 * +8 count-1.w, +10 stride.w, +12 base.l. */
static void h_0174B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t E = r->a[7];
    uint32_t a0 = rd32(m, E + 12u);             /* 0x0174B6 movea.l $1c(a7), a0 */
    uint16_t d0 = rd16(m, E + 8u);              /* 0x0174BA move.w $18(a7), d0 */
    uint16_t d1 = rd16(m, E + 10u);             /* 0x0174BE move.w $1a(a7), d1 */
    uint32_t d2 = 0u;                           /* 0x0174C2 moveq #$0, d2 */

    wr32(m, E - 16u, r->d[0]);                  /* 0x0174B2 movem.l d0-d2/a0,-(a7) */
    wr32(m, E - 12u, r->d[1]);
    wr32(m, E - 8u, r->d[2]);
    wr32(m, E - 4u, r->a[0]);
    r->a[7] = E - 16u;
    for (;;) {
        if ((rd8(m, a0) & 0x80u) == 0u) {        /* 0x0174C4-0x0174C8 */
            wr8(m, a0 + 0u, 0u);                /* 0x0174CA */
            wr8(m, a0 + 1u, 0u);                /* 0x0174CE */
            wr8(m, a0 + 2u, 0u);                /* 0x0174D4 */
            wr8(m, a0 + 3u, 0u);                /* 0x0174DA */
            wr8(m, a0 + 0x0Fu, 0u);             /* 0x0174E0 */
            wr32(m, E + 4u, a0);                /* 0x0174E6 move.l a0, $14(a7) */
            wr16(m, E + 8u, (uint16_t)d2);      /* 0x0174EA move.w d2, $18(a7) */
            break;
        }
        a0 += (uint32_t)(int32_t)(int16_t)d1;   /* 0x0174F0 adda.w d1, a0 */
        d2 += 1u;                               /* 0x0174F2 addq.l #$1, d2 */
        d0 = (uint16_t)(d0 - 1u);               /* 0x0174F4 dbra d0 */
        if (d0 == 0xFFFFu)
            break;
    }
    r->a[7] = E + 4u;                           /* 0x0174F8 movem.l (a7)+ ; 0x0174FC rts */
}

/* ROM 0x0C8014: initialize the effect for command 0x5B and apply its first
 * animation frame; movem.l d0-d1/a0/a6,-(a7) and the 0x174B2 frame included. */
static int spawn_charge(const f3mem_t *m, f3regs_t *r)
{
    uint32_t E = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_a0 = r->a[0], sv_a6 = r->a[6];
    uint32_t parent, obj;

    wr32(m, E - 16u, sv_d0);                    /* 0x0C8014 movem.l d0-d1/a0/a6,-(a7) */
    wr32(m, E - 12u, sv_d1);
    wr32(m, E - 8u, sv_a0);
    wr32(m, E - 4u, sv_a6);
    r->a[7] = E - 16u;
    parent = rd32(m, r->a[7] + 0x22u);          /* 0x0C8018 movea.l $22(a7), a0 */
    r->a[0] = parent;
    push_long(m, r, r->a[5] - 0x60B8u);         /* 0x0C801C pea.l -$60b8(a5) */
    push_word(m, r, 0x0040u);                   /* 0x0C8020 */
    push_word(m, r, 0x002Bu);                   /* 0x0C8024 */
    push_long(m, r, 0u);                        /* 0x0C8028 */
    push_long(m, r, 0x000C8034u);               /* 0x0C802E jsr $174b2.l */
    h_0174B2(m, r);
    obj = rd32(m, r->a[7]);                     /* 0x0C8034 movea.l (a7), a6 */
    r->a[6] = obj;
    r->a[7] += 0x0Cu;                           /* 0x0C8036 lea $c(a7), a7 */
    if (obj == 0u) {                            /* 0x0C803A-0x0C8040 */
        wr8(m, parent + 2u, rd8(m, parent + 2u) | 0x20u); /* 0x0C8042 */
    } else {
        wr8(m, obj, 0x8Cu);                     /* 0x0C804C */
        wr8(m, obj + 1u, 0u);                   /* 0x0C8050 */
        wr8(m, obj + 2u, 0u);                   /* 0x0C8056 */
        wr16(m, obj + 4u, 0u);                  /* 0x0C805C */
        wr16(m, obj + 0x10u, 0u);               /* 0x0C8062 */
        wr16(m, obj + 0x18u, 0x2828u);          /* 0x0C8068 */
        wr16(m, obj + 0x16u, 0u);               /* 0x0C806E */
        wr16(m, obj + 0x12u, rd16(m, parent + 0x12u)); /* 0x0C8074 */
        wr16(m, obj + 0x12u, (uint16_t)(rd16(m, obj + 0x12u) - 2u)); /* 0x0C807A */
        wr8(m, obj + 0xEu, 0xAAu);              /* 0x0C807E */
        wr8(m, obj + 1u, rd8(m, obj + 1u) | 0x80u); /* 0x0C8084 */
        wr8(m, obj + 2u, rd8(m, obj + 2u) | 0x40u); /* 0x0C808A */
        wr8(m, obj + 3u, rd8(m, obj + 3u) | 0x40u); /* 0x0C8090 */
        wr32(m, obj + 0x38u, 0x0C36B0u);        /* 0x0C8096 */
        wr16(m, obj + 0x3Eu, 0xFFFFu);          /* 0x0C809E */
        wr16(m, obj + 0x3Cu, 0u);               /* 0x0C80A4 */
        wr32(m, obj + 0x30u, parent);           /* 0x0C80A8 */
        wr32(m, obj + 0x34u, rd32(m, r->a[7] + 0x1Eu)); /* 0x0C80AC */
        wr8(m, obj + 0x14u, rd8(m, r->a[7] + 0x15u)); /* 0x0C80B2 */
        wr8(m, obj + 0x22u, 7u);                /* 0x0C80B8 */
        push_long(m, r, obj);                   /* 0x0C80BE pea.l (a6) */
        push_long(m, r, 0x000C80C6u);           /* 0x0C80C0 jsr $431ae.l */
        if (Bb_0431AE(m, r) < 0)
            return -1;
        r->a[7] += 4u;                          /* 0x0C80C6 adda.w #$4, a7 */
        wr32(m, obj + 6u, rd32(m, r->a[7] + 0x1Au));  /* 0x0C80CA */
        wr32(m, obj + 0xAu, rd32(m, r->a[7] + 0x16u)); /* 0x0C80D0 */
        wr16(m, obj + 0xAu, (uint16_t)(rd16(m, obj + 0xAu) - 0x24u)); /* 0x0C80D6 */
    }
    r->d[0] = sv_d0;                            /* 0x0C80DC movem.l (a7)+ */
    r->d[1] = sv_d1;
    r->a[0] = sv_a0;
    r->a[6] = sv_a6;
    r->a[7] = E + 4u;                           /* 0x0C80E0 rts */
    return 0;
}

/* ROM 0x042694: dispatch the fixed, zero-extra-word effect command from 0x0DD440. */
static int dispatch_charge(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t descriptor = 0x0426DEu + 0x5Bu * 8u;
    uint16_t command = rd16(m, sp + 4u);

    push_movem(m, r, 0x471Fu);                 /* 0x042694 movem.l d0-d4/a0-a2/a6,-(a7) */
    uint32_t mv = r->a[7];
    r->a[6] = rd32(m, sp + 6u);                /* 0x042698 movea.l $2a(a7), a6 */
    r->d[0] = set_word(r->d[0], command);      /* 0x04269C move.w $28(a7), d0 */
    r->a[1] = rd32(m, descriptor);             /* 0x0426A4 movea.l (a0)+, a1 */
    r->a[0] = descriptor + 4u;
    r->d[1] = rd32(m, sp + 14u);               /* 0x0426A6 move.l $32(a7), d1 */
    r->d[2] = rd32(m, sp + 10u);               /* 0x0426AA move.l $2e(a7), d2 */
    r->a[2] = sp + 0x14u;                      /* 0x0426AE lea $36(a7), a2 */
    r->d[3] = set_word(r->d[3], 0xFFFFu);      /* 0x0426B6 move.w (a2)+,d3 ; subq */
    r->d[4] = set_word(r->d[4], 0x12u);        /* 0x0426B2 move.w #$12, d4 */
    push_long(m, r, r->a[6]);                  /* 0x0426C8 pea.l (a6) */
    push_long(m, r, r->a[1]);                  /* 0x0426CA pea.l (a1) */
    push_long(m, r, r->d[1]);                  /* 0x0426CC move.l d1, -(a7) */
    push_long(m, r, r->d[2]);                  /* 0x0426CE move.l d2, -(a7) */
    push_word(m, r, command);                  /* 0x0426D0 move.w d0, -(a7) */
    push_long(m, r, 0x0426D6u);                /* 0x0426D2 jsr ([a0]) */
    if (spawn_charge(m, r) < 0)
        return -1;
    r->a[7] = sp + 4u;                         /* 0x0426D6 adda.w d4,a7 ; rts */
    for (unsigned i = 0; i < 5u; ++i)          /* 0x0426D8 movem.l (a7)+ */
        r->d[i] = rd32(m, mv + i * 4u);
    r->a[0] = rd32(m, mv + 20u);
    r->a[1] = rd32(m, mv + 24u);
    r->a[2] = rd32(m, mv + 28u);
    r->a[6] = rd32(m, mv + 32u);
    return 0;
}

static int launch_toward_center(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];
    uint16_t angle;

    r->a[7] += 0x10u;                          /* 0x0DD446 */
    wr32(m, obj + 0x26u, 0x0DC684u);            /* 0x0DD44A */
    wr32(m, obj + 0x2Au, rd32(m, obj + 0x26u)); /* 0x0DD452 */
    wr16(m, obj + 0x2Eu, 0u);                  /* 0x0DD458 */
    push_long(m, r, 0x00A00000u);               /* 0x0DD45C */
    push_long(m, r, 0x00800000u);               /* 0x0DD462 */
    push_long(m, r, rd32(m, obj + 6u));         /* 0x0DD468 */
    push_long(m, r, rd32(m, obj + 0xAu));       /* 0x0DD46C */
    push_word(m, r, 0u);                       /* 0x0DD470 */
    push_long(m, r, 0u);                       /* 0x0DD474 */
    push_long(m, r, 0x0DD480u);                /* 0x0DD47A */
    h_0BDC16(m, r);
    angle = rd16(m, r->a[7] + 4u);             /* 0x0DD480 */
    r->a[7] += 0x16u;                          /* 0x0DD484 */
    angle >>= 8;                               /* 0x0DD488 */
    r->d[0] = set_word(r->d[0], angle);
    push_word(m, r, angle);                    /* 0x0DD48A */
    push_word(m, r, 0x10u);                    /* 0x0DD48C */
    push_long(m, r, 0u);                       /* 0x0DD490 */
    push_long(m, r, 0u);                       /* 0x0DD496 */
    push_long(m, r, 0x0DD4A2u);                /* 0x0DD49C */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    wr32(m, obj + 0x68u, rd32(m, r->a[7] + 4u)); /* 0x0DD4A2 */
    wr32(m, obj + 0x6Cu, rd32(m, r->a[7]));      /* 0x0DD4A8 */
    r->a[7] += 0xCu;                           /* 0x0DD4AC */
    wr8(m, obj + 0x73u, rd8(m, obj + 0x73u) + 1u); /* 0x0DD4B0 */
    r->a[7] += 4u;                             /* 0x0DD4B4 */
    return 0;
}

static int orbit(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];
    uint32_t base = r->a[5];
    uint16_t timer;
    uint8_t angle;

    r->d[0] = rd8(m, obj + 0x62u);             /* 0x0DD52E-0x0DD530 */
    push_word(m, r, r->d[0]);                  /* 0x0DD534 */
    push_word(m, r, 0x20u);                    /* 0x0DD536 */
    push_long(m, r, 0u);                       /* 0x0DD53A */
    push_long(m, r, 0u);                       /* 0x0DD540 */
    push_long(m, r, 0x0DD54Cu);                /* 0x0DD546 */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7] + 4u);           /* 0x0DD54C */
    r->d[1] = rd32(m, r->a[7]);                /* 0x0DD550 */
    r->a[7] += 0xCu;                           /* 0x0DD552 */
    wr32(m, obj + 6u, rd32(m, obj + 6u) + r->d[0]); /* 0x0DD556 */
    wr32(m, obj + 0xAu, rd32(m, obj + 0xAu) + r->d[1]); /* 0x0DD55A */
    angle = (uint8_t)(rd8(m, obj + 0x62u) + (rd8(m, base + 0x6F3Cu) ? -2 : 2)); /* 0x0DD55E-0x0DD56A */
    wr8(m, obj + 0x62u, angle);
    if (angle == 0x40u || angle == 0xC0u)      /* 0x0DD56E-0x0DD57C */
        wr8(m, obj + 3u, rd8(m, obj + 3u) ^ 1u); /* 0x0DD57E */
    timer = (uint16_t)(rd16(m, obj + 0x64u) - 1u);
    wr16(m, obj + 0x64u, timer);                /* 0x0DD584 */
    if (timer & 0x8000u) {                      /* 0x0DD588 */
        uint8_t threshold = rd8(m, base + 0x6F3Du);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | threshold; /* 0x0DD58A */
        if ((int8_t)threshold > (int8_t)rd8(m, base + 0x6E97u)) { /* 0x0DD58E-0x0DD592 */
            timer = rd16(m, obj + 0x78u) >> 3;
            r->d[0] = set_word(r->d[0], timer); /* 0x0DD594-0x0DD598 */
            wr16(m, obj + 0x64u, timer);        /* 0x0DD59A */
            wr8(m, obj + 0x74u, 0u);           /* 0x0DD59E */
            wr8(m, obj + 0x76u, rd8(m, obj + 0x76u) | 0x40u); /* 0x0DD5A2 */
        }
    }
    r->a[7] += 4u;                             /* 0x0DD5A8 */
    return 0;
}

/* ROM 0x0DD5DA: dispatch the action phase indexed by object byte +0x74. */
static int update_action(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];
    uint32_t base = r->a[5];
    uint16_t timer;

    r->d[0] = rd8(m, obj + 0x74u);              /* 0x0DD5DA-0x0DD5DC */
    push_long(m, r, 0x0DD5E6u);                 /* 0x0DD5E0 jsr ([$dd5ea,pc,d0.w*4]) */
    switch (r->d[0]) {                          /* 0x0DD5E0: table at 0x0DD5EA */
    case 0:
        wr32(m, obj + 0x26u, 0x0DC674u);       /* 0x0DD5FA */
        wr32(m, obj + 0x2Au, rd32(m, obj + 0x26u)); /* 0x0DD602 */
        wr16(m, obj + 0x2Eu, 0u);              /* 0x0DD608 */
        wr32(m, base + 0x6E98u, rd32(m, obj + 6u)); /* 0x0DD60C */
        wr32(m, base + 0x6E9Cu, rd32(m, obj + 0xAu)); /* 0x0DD612 */
        wr8(m, obj + 0x74u, rd8(m, obj + 0x74u) + 1u); /* 0x0DD618-0x0DD61C */
        r->a[7] += 4u;                          /* 0x0DD5FA case rts */
        break;
    case 1:                                     /* 0x0DD61E-0x0DD624 */
        if (rd8(m, obj + 2u) & 0x80u) {
            wr8(m, obj + 2u, rd8(m, obj + 2u) | 0x10u); /* 0x0DD626 */
            wr16(m, obj + 0x64u, 0u);          /* 0x0DD62C */
            wr8(m, obj + 0x74u, rd8(m, obj + 0x74u) + 1u); /* 0x0DD630 */
        }                                       /* 0x0DD634 */
        r->a[7] += 4u;                          /* 0x0DD61E case rts */
        break;
    case 2:
        wr8(m, obj + 2u, rd8(m, obj + 2u) | 0x10u); /* 0x0DD636 */
        timer = (uint16_t)(rd16(m, obj + 0x64u) - 1u);
        wr16(m, obj + 0x64u, timer);            /* 0x0DD63C */
        if (timer & 0x8000u)                   /* 0x0DD640 */
            return -1;                         /* 0x0DD642 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;                          /* 0x0DD6A8 case rts */
        break;
    case 3:                                     /* 0x0DD6AA-0x0DD6B0 */
        if (rd8(m, obj + 2u) & 0x80u) {
            wr32(m, obj + 0x26u, 0x0DC630u);   /* 0x0DD6B2 */
            wr32(m, obj + 0x2Au, rd32(m, obj + 0x26u)); /* 0x0DD6BA */
            wr16(m, obj + 0x2Eu, 0u);          /* 0x0DD6C0 */
            wr8(m, obj + 0x74u, 0u);           /* 0x0DD6C4 */
            wr8(m, obj + 0x76u, rd8(m, obj + 0x76u) & ~0x40u); /* 0x0DD6C8 */
        }                                       /* 0x0DD6CE */
        r->a[7] += 4u;                          /* 0x0DD6AA case rts */
        break;
    default:
        return -1;
    }
    r->a[7] += 4u;                             /* 0x0DD5E6-0x0DD5E8 */
    return 0;
}
/* ROM 0x0DD3E6: initialize the orbit heading, animation, and timer. */
static void initialize_orbit(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];

    wr8(m, obj + 0x62u, 0u);                  /* 0x0DD3E6 */
    wr8(m, r->a[5] + 0x6F3Cu, 1u);            /* 0x0DD3EA */
    if (rd8(m, obj) & 2u) {                    /* 0x0DD3F0-0x0DD3F4 */
        wr8(m, obj + 0x62u, 0x80u);            /* 0x0DD3F6 */
        wr8(m, r->a[5] + 0x6F3Cu, 0u);        /* 0x0DD3FC */
    }
    wr32(m, obj + 0x26u, 0x0DC674u);           /* 0x0DD400 */
    wr32(m, obj + 0x2Au, rd32(m, obj + 0x26u)); /* 0x0DD408 */
    wr16(m, obj + 0x2Eu, 0u);                 /* 0x0DD40E */
    wr16(m, obj + 0x64u, rd16(m, obj + 0x78u)); /* 0x0DD412 */
    wr8(m, obj + 0x73u, rd8(m, obj + 0x73u) + 1u); /* 0x0DD418 */
    r->a[7] += 4u;                              /* 0x0DD41C rts */
}

/* ROM 0x0DD4B6: move toward (160, 128) and switch animation when within eight pixels on both axes. */
static void approach_center(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];
    uint16_t dx = (uint16_t)(rd16(m, obj + 6u) - 0xA0u); /* 0x0DD4B6-0x0DD4BA */
    uint16_t dy;

    if (dx & 0x8000u)                         /* 0x0DD4BE */
        dx = (uint16_t)(0u - dx);             /* 0x0DD4C0 */
    if ((int16_t)dx <= 8) {                    /* 0x0DD4C2-0x0DD4C6 */
        dy = (uint16_t)(rd16(m, obj + 0xAu) - 0x80u); /* 0x0DD4C8-0x0DD4CC */
        if (dy & 0x8000u)                     /* 0x0DD4D0 */
            dy = (uint16_t)(0u - dy);         /* 0x0DD4D2 */
        if ((int16_t)dy <= 8) {                /* 0x0DD4D4-0x0DD4D8 */
            r->d[0] = set_word(r->d[0], dy);
            wr8(m, obj + 0x73u, rd8(m, obj + 0x73u) + 1u); /* 0x0DD4DA */
            wr32(m, obj + 0x6Cu, 0u);          /* 0x0DD4DE */
            wr8(m, obj + 2u, rd8(m, obj + 2u) | 0x20u); /* 0x0DD4E2 */
            wr32(m, obj + 0x26u, 0x0DC6A4u);   /* 0x0DD4E8 */
            wr32(m, obj + 0x2Au, rd32(m, obj + 0x26u)); /* 0x0DD4F0 */
            wr16(m, obj + 0x2Eu, 0u);          /* 0x0DD4F6 */
            r->a[7] += 4u;                     /* 0x0DD50C rts */
            return;                             /* 0x0DD4FA */
        }
    }
    r->d[0] = rd32(m, obj + 0x68u);             /* 0x0DD4FC */
    wr32(m, obj + 6u, rd32(m, obj + 6u) + r->d[0]); /* 0x0DD500 */
    r->d[0] = rd32(m, obj + 0x6Cu);             /* 0x0DD504 */
    wr32(m, obj + 0xAu, rd32(m, obj + 0xAu) + r->d[0]); /* 0x0DD508 */
    r->a[7] += 4u;                              /* 0x0DD50C rts */
}

/* ROM 0x0DD50E: advance the movement phase when the animation finishes. */
static void finish_animation(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];

    if (rd8(m, obj + 2u) & 0x80u) {             /* 0x0DD50E-0x0DD514 */
        wr32(m, obj + 0x26u, 0x0DC630u);        /* 0x0DD516 */
        wr32(m, obj + 0x2Au, rd32(m, obj + 0x26u)); /* 0x0DD51E */
        wr16(m, obj + 0x2Eu, 0u);               /* 0x0DD524 */
        wr8(m, obj + 0x73u, rd8(m, obj + 0x73u) + 1u); /* 0x0DD528 */
    }
    r->a[7] += 4u;                              /* 0x0DD52C rts */
}

int Bb_0DD3AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];

    push_long(m, r, 0x0DD3B0u);                 /* 0x0DD3AC bsr.w $dd5ac */
    load_threshold(m, r);
    if (rd8(m, obj + 0x76u) & 0x40u) {          /* 0x0DD3B0-0x0DD3B6 */
        push_long(m, r, 0x0DD3BCu);             /* 0x0DD3B8 */
        if (update_action(m, r) < 0)
            return -1;
    } else {
        r->d[0] = rd8(m, obj + 0x73u);          /* 0x0DD3BE-0x0DD3C0 */
        switch (r->d[0]) {                       /* 0x0DD3C4: table at 0x0DD3D2 */
        case 0:
            push_long(m, r, 0x0DD3CAu);        /* 0x0DD3C4 jsr table */
            initialize_orbit(m, r);
            break;
        case 1:                                  /* 0x0DD41E-0x0DD424 */
            if (rd8(m, obj + 2u) & 0x80u) {
                push_long(m, r, 0x0DD3CAu);    /* 0x0DD3C4 */
                wr8(m, obj + 2u, rd8(m, obj + 2u) & ~0x20u); /* 0x0DD428 */
                push_word(m, r, 0u);           /* 0x0DD42E */
                push_long(m, r, rd32(m, obj + 6u)); /* 0x0DD432 */
                push_long(m, r, rd32(m, obj + 0xAu)); /* 0x0DD436 */
                push_long(m, r, obj);          /* 0x0DD43A */
                push_word(m, r, 0x5Bu);        /* 0x0DD43C */
                push_long(m, r, 0x0DD446u);    /* 0x0DD440 */
                if (dispatch_charge(m, r) < 0 || launch_toward_center(m, r) < 0)
                    return -1;
            }
            break;
        case 2:
            push_long(m, r, 0x0DD3CAu);        /* 0x0DD3C4 jsr table */
            approach_center(m, r);
            break;
        case 3:
            push_long(m, r, 0x0DD3CAu);        /* 0x0DD3C4 jsr table */
            finish_animation(m, r);
            break;
        case 4:
            push_long(m, r, 0x0DD3CAu);        /* 0x0DD3C4 */
            if (orbit(m, r) < 0)
                return -1;
            break;
        default:
            return -1;
        }
    }                                            /* 0x0DD3BC, 0x0DD3CA */
    push_long(m, r, 0x0DD3D0u);                 /* 0x0DD3CC bsr.w $dda26 */
    update_damage(m, r);
    r->a[7] += 4u;                              /* 0x0DD3D0 rts */
    return 0;
}
