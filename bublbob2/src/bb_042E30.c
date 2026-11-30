/* ROM 0x042E30: player bubble step (object A6, player D7): first 0x01BB92
 * checks whether the bubble caught an enemy. A bubble still being blown out
 * (no bit 1 at A6+1, no caught enemy at A6+0x22) counts the shot timer
 * A5+0x402+2*D7 down, picks its frame from 0x042EEC and moves by its speed
 * A6+0x2C and the player's drift A5+0x372+4*D7; when the timer runs out it
 * becomes a floating bubble (lifetime A5+0x1CC, animation 0x044DF6, slot in
 * the ring A5+0x35C). A floating bubble ages (0x0430E6 colours, 0x04314C
 * wobble), drifts (0x04322E) and carries its enemy along, and pops
 * (animation 0x045064, state 3) when its lifetime ends. */
#include "bb_auto.h"

static int und;                                /* set when the untranslated catch path of 0x01BB92 is taken */

static void pushl(const f3mem_t *m, f3regs_t *r, uint32_t v) { r->a[7] -= 4u; wr32(m, r->a[7], v); }

static void anim(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    pushl(m, r, r->a[6]);                      /* pea (a6) */
    push_long(m, r, ret);                      /* bsr.w 0x0431AE */
    Bb_0431AE(m, r);
    r->a[7] += 4u;                             /* adda.w #4,a7 */
}

/* 0x01BB92 (catch path not translated yet, not counted): does the bubble SP+4 catch one of the 16 enemies at A5-0x3EB8
 * (0x80 apart; alive, not caught, not dying, catchable state)? On a box hit
 * (0x016ADE) the enemy is linked to the bubble and put in state 1. */
static void h_01BB92(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7] - 20u;
    uint32_t a1 = rd32(m, r->a[7] + 4u), a0 = r->a[5] - 0x3EB8u;
    uint32_t d2 = 0u;
    uint16_t d0 = 0x0Fu, d1;

    wr32(m, sp, r->d[0]); wr32(m, sp + 4u, r->d[1]); wr32(m, sp + 8u, r->d[2]); /* 0x01BB92 movem.l */
    wr32(m, sp + 12u, r->a[0]); wr32(m, sp + 16u, r->a[1]);
    r->a[7] = sp;
    for (;;) {
        if ((rd8(m, a0) & 0x80u) && !(rd8(m, a0 + 1u) & 0x40u) && !(rd8(m, a0 + 3u) & 0x80u)) { /* 0x01BBA4-0x01BBB6 */
            uint16_t s = rd16(m, a0 + 0x58u);

            if (rd16(m, a0 + 0x3Eu) != 0u || s == 0u || s == 4u || s == 5u) { /* 0x01BBC0-0x01BBDC */
                pushl(m, r, a0);               /* 0x01BBDE pea (a0) */
                pushl(m, r, a1);               /* 0x01BBE0 pea (a1) */
                r->a[7] -= 2u; wr16(m, r->a[7], 0u); /* 0x01BBE2 */
                r->d[0] = (r->d[0] & 0xFFFF0000u) | d0; r->d[2] = d2;
                r->a[0] = a0; r->a[1] = a1;
                push_long(m, r, 0x0001BBECu);  /* 0x01BBE6 jsr 0x016ADE */
                Bb_016ADE(m, r);
                d1 = rd16(m, r->a[7]);         /* 0x01BBEC */
                r->a[7] += 0x0Au;
                if (d1 != 0u) {                /* 0x01BBF4 */
                    und = 1;                   /* catch path: not translated yet */
                    break;
                }
            }
        }
        d2 += 1u;                              /* 0x01BC4A */
        a0 += 0x80u;
        d0 = (uint16_t)(d0 - 1u);              /* dbra */
        if (d0 == 0xFFFFu)
            break;
    }
    r->d[0] = rd32(m, sp); r->d[1] = rd32(m, sp + 4u); r->d[2] = rd32(m, sp + 8u); /* 0x01BC54 movem.l (a7)+ */
    r->a[0] = rd32(m, sp + 12u); r->a[1] = rd32(m, sp + 16u);
    r->a[7] = sp + 24u;                        /* rts */
}

/* ROM 0x0430E6: colour by remaining lifetime: >= 300 unchanged, >= 180
 * colour 0x9A, >= 60 the warning animation 0x044DFC (and the caught enemy gets
 * bit 4), below that it flashes (0x043148 by the low 2 bits) */
static void h_0430E6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint32_t p = a5 + 0x402u + (uint32_t)(int32_t)(int16_t)r->d[7] * 2u;
    uint16_t v = rd16(m, p);

    if ((int16_t)(uint16_t)(v - 0x12Cu) >= 0)  /* 0x0430E6 cmpi.w #$12c ; bpl */
        goto out;
    if ((int16_t)(uint16_t)(v - 0xB4u) >= 0) { /* 0x0430F0 */
        wr8(m, a6 + 0x0Eu, 0x9Au);             /* 0x043140 */
        goto out;
    }
    if ((int16_t)(uint16_t)(v - 0x3Cu) >= 0) { /* 0x0430FA */
        uint32_t a0;

        wr8(m, a6 + 0x0Eu, 0u);                /* 0x043114 */
        wr32(m, a6 + 0x38u, 0x00044DFCu);      /* 0x04311A */
        anim(m, r, 0x00043128u);               /* 0x043122-0x043128 */
        a0 = rd32(m, a6 + 0x22u);              /* 0x04312C */
        r->a[0] = a0;
        if (a0 != 0u)
            wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) | 0x10u)); /* 0x043138 */
        goto out;
    }
    r->d[0] = v & 3u;                          /* 0x043104 bfextu {14:2} */
    wr8(m, a6 + 0x0Eu, rd8(m, 0x00043148u + r->d[0])); /* 0x04310C */
out:
    r->a[7] += 4u;                             /* 0x043146 rts */
}

/* ROM 0x04314C: wobble: the counters A5+0x432+D7 / A5+0x44A+D7 count down and
 * index (x16/10) the scale tables 0x04318C / 0x04319D into +0x11 / +0x10 */
static void h_04314C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], d7 = (uint32_t)(int32_t)(int16_t)r->d[7];
    uint32_t d0;
    int k;

    for (k = 0; k < 2; k++) {
        uint32_t c = a5 + (k ? 0x44Au : 0x432u) + d7;

        d0 = rd8(m, c);                        /* 0x043152 / 0x04316E moveq #0 ; move.b */
        if (d0 != 0u)
            wr8(m, c, (uint8_t)(d0 - 1u));     /* subq.b #1 */
        d0 = (uint16_t)(d0 << 4);              /* lsl.w #4 */
        d0 = ((d0 % 10u) << 16) | (d0 / 10u);  /* divu.w #$a */
        wr8(m, a6 + (k ? 0x10u : 0x11u), rd8(m, (k ? 0x0004319Du : 0x0004318Cu) + (uint32_t)(int32_t)(int16_t)d0));
    }
    r->d[0] = d0;
    r->a[7] += 4u;                             /* 0x04318A rts */
}

int Bb_042E30(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint32_t d7 = (uint32_t)(int32_t)(int16_t)r->d[7];
    uint32_t tm = a5 + 0x402u + d7 * 2u, a0;
    uint32_t d0, d1;

    und = 0;
    pushl(m, r, a6);                           /* 0x042E30 pea (a6) */
    push_long(m, r, 0x00042E38u);              /* 0x042E32 jsr 0x01BB92 */
    h_01BB92(m, r);
    r->a[7] += 4u;                             /* 0x042E38 */
    if (und)
        return -1;
    if (!(rd8(m, a6 + 1u) & 0x02u) && rd32(m, a6 + 0x22u) == 0u) { /* 0x042E3C / 0x042E44 */
        uint8_t t = rd8(m, tm);                /* 0x042E4A */

        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(t - 1u); /* 0x042E50 subq.b #1 ; bcs */
        if (t != 0u) {
            wr8(m, tm, (uint8_t)(t - 1u));     /* 0x042E54 */
            d0 = (r->d[0] & 0xFFFF0000u) | (uint8_t)(t - 1u); /* 0x042E5A andi.w #$ff */
            d0 = (d0 & 0xFFFFu) * 6u;          /* 0x042E5E mulu.w #6 */
            d1 = rd8(m, tm + 1u);              /* 0x042E62-0x042E64 */
            d0 = ((d0 % d1) << 16) | (d0 / d1); /* 0x042E6A divu.w d1,d0 */
            wr16(m, a6 + 4u, rd16(m, 0x00042EECu + (uint32_t)(int32_t)(int16_t)d0 * 2u)); /* 0x042E6C */
            wr32(m, a6 + 6u, rd32(m, a6 + 6u) + rd32(m, a6 + 0x2Cu)); /* 0x042E72-0x042E76 */
            d0 = rd32(m, a5 + 0x372u + d7 * 4u); /* 0x042E7A */
            wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + d0); /* 0x042E80 */
            r->d[0] = d0;
            r->d[1] = d1;
            goto out;                          /* 0x042E84 bra 0x0430E4 */
        }
    }
    /* 0x042E88: the shot ends (hit a wall, caught an enemy or timed out):
     * it becomes a floating bubble */
    wr8(m, a6 + 0x2Bu, 1u);
    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) & ~0x40u)); /* 0x042E8E */
    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x40u)); /* 0x042E94 */
    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x20u)); /* 0x042E9A */
    wr16(m, a6 + 0x16u, 4u);                   /* 0x042EA0 */
    wr16(m, tm, rd16(m, a5 + 0x1CCu));         /* 0x042EA6 */
    wr32(m, a6 + 0x38u, 0x00044DF6u);          /* 0x042EAE */
    wr16(m, a6 + 0x3Eu, 0xFFFFu);              /* 0x042EB6 */
    wr16(m, a6 + 0x3Cu, 0u);                   /* 0x042EBC */
    anim(m, r, 0x00042EC8u);                   /* 0x042EC2-0x042EC8 */
    d0 = rd16(m, a5 + 0x36Cu);                 /* 0x042ECC */
    wr16(m, a5 + 0x36Cu, (uint16_t)(d0 + 1u)); /* 0x042ED0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (d0 & 3u); /* 0x042ED4 andi.w #3 */
    wr32(m, a5 + 0x35Cu + (d0 & 3u) * 4u, a6); /* 0x042ED8 */
    {
        uint32_t sv7 = r->d[7], sv4 = r->a[4], sv6 = r->a[6];
        uint16_t c0 = (uint16_t)((int16_t)rd16(m, a6 + 6u) >> 3), c1 = (uint16_t)((int16_t)rd16(m, a6 + 0x1Au) >> 3);

        r->a[7] -= 12u;                        /* 0x042EDE movem.l d7/a4/a6,-(a7) */
        wr32(m, r->a[7], sv7); wr32(m, r->a[7] + 4u, sv4); wr32(m, r->a[7] + 8u, sv6);
        push_long(m, r, 0x00042EE6u);          /* 0x042EE2 bsr.w 0x0433CC */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | c0; /* 0x0433CC-0x0433D6 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | c1;
        Bb_0433CC_scan(m, r, (c1 & 0x8000u) != 0u); /* bpl ; exg */
        r->d[7] = sv7; r->a[4] = sv4; r->a[6] = sv6; /* 0x042EE6 movem.l (a7)+ */
        r->a[7] += 12u;
    }
    /* 0x042EF8 */
    if ((rd8(m, a6 + 3u) & 0x20u) && rd32(m, a6 + 0x22u) == 0u)
        goto pop;
    push_long(m, r, 0x00042F0Cu);              /* 0x042F08 bsr.w 0x0430E6 */
    h_0430E6(m, r);
    push_long(m, r, 0x00042F10u);              /* 0x042F0C bsr.w 0x04314C */
    h_04314C(m, r);
    if (rd16(m, tm) == 0u)                     /* 0x042F10 */
        goto pop;
    wr16(m, tm, (uint16_t)(rd16(m, tm) - 1u)); /* 0x042F1A */
    push_long(m, r, 0x00042F24u);              /* 0x042F20 bsr.w 0x04322E */
    Bb_04322E(m, r);
    anim(m, r, 0x00042F2Au);                   /* 0x042F24-0x042F2A */
    a0 = rd32(m, a6 + 0x22u);                  /* 0x042F2E */
    r->a[0] = a0;
    if (a0 != 0u) {                            /* 0x042F32 */
        wr32(m, a0 + 6u, rd32(m, a6 + 6u));    /* 0x042F3C */
        wr32(m, a0 + 0x0Au, rd32(m, a6 + 0x0Au)); /* 0x042F42 */
    }
    goto out;
pop:
    /* 0x042F4C: lifetime over: pop */
    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) & ~0x20u));
    wr8(m, a6 + 0x0Eu, 0u);                    /* 0x042F52 */
    wr32(m, a6 + 0x38u, 0x00045064u);          /* 0x042F58 */
    wr16(m, a6 + 0x3Eu, 0xFFFFu);              /* 0x042F60 */
    wr16(m, a6 + 0x3Cu, 0u);                   /* 0x042F66 */
    wr8(m, a6 + 0x2Bu, 3u);                    /* 0x042F6C */
    a0 = rd32(m, a6 + 0x22u);                  /* 0x042F72 */
    r->a[0] = a0;
    if (a0 != 0u)
        wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) & ~0x40u)); /* 0x042F80 */
    anim(m, r, 0x00042F8Cu);                   /* 0x042F86-0x042F8C */
    if (rd8(m, a6 + 2u) & 0x80u) {             /* 0x042F90 */
        wr8(m, a6, (uint8_t)(rd8(m, a6) & ~0x80u)); /* 0x042F9A */
        wr16(m, a5 + 0x35Au, (uint16_t)(rd16(m, a5 + 0x35Au) - 1u)); /* 0x042F9E */
    }
out:
    r->a[7] += 4u;                             /* 0x0430E4 rts */
    return 0;
}
