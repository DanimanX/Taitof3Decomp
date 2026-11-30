/* ROM 0x042E02: bubble object handler (A6): clears +0x10 and jumps through
 * the state table 0x042E14 by the state byte +0x2B: 0 shot, 1 float, 2 pop,
 * 3 popping (inside 0x042E30), 4 burst by the player (0x042FA6), 5 burst by
 * a chain (0x04309E), 6 bursting animation (0x0430CA). */
#include "bb_auto.h"

static void pushl(const f3mem_t *m, f3regs_t *r, uint32_t v) { r->a[7] -= 4u; wr32(m, r->a[7], v); }
static void pushw(const f3mem_t *m, f3regs_t *r, uint16_t v) { r->a[7] -= 2u; wr16(m, r->a[7], v); }

static void anim(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    pushl(m, r, r->a[6]);                      /* pea (a6) */
    push_long(m, r, ret);                      /* bsr.w 0x0431AE */
    Bb_0431AE(m, r);
    r->a[7] += 4u;                             /* adda.w #4,a7 */
}

/* ROM 0x005FE6: add the long SP+4 to player SP+8's score A5+0x230+4p (capped
 * at 99,999,999) during play (A5-0x326B == 2) and keep the high score
 * A5+0x220 / its owner A5+0x240 (ties go to the later name A5+0x242+2p).
 * d0-d1 are saved and restored; d2 is used. */
static void h_005FE6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t p, d1;
    uint16_t d2;

    if (rd8(m, a5 - 0x326Bu) != 2u)            /* 0x005FEA */
        goto out;
    p = (uint32_t)(int32_t)(int16_t)rd16(m, sp + 8u); /* 0x005FF2 */
    d1 = rd32(m, a5 + 0x230u + p * 4u) + rd32(m, sp + 4u); /* 0x005FF6-0x005FFC */
    if (!((d1 - 0x05F5E0FFu) & 0x80000000u))   /* 0x006000 cmpi.l ; bmi */
        d1 = 0x05F5E0FFu;
    wr32(m, a5 + 0x230u + p * 4u, d1);         /* 0x00600E */
    if ((d1 - rd32(m, a5 + 0x220u)) & 0x80000000u) /* 0x006014 cmp.l ; bmi */
        goto out;
    if (d1 == rd32(m, a5 + 0x220u)) {          /* 0x00601A bne */
        d2 = rd16(m, a5 + 0x242u + p * 2u);    /* 0x00601C */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
        if ((uint16_t)(d2 - rd16(m, a5 + 0x240u)) & 0x8000u) /* 0x006022 cmp.w ; bmi */
            goto out;
    }
    wr32(m, a5 + 0x220u, d1);                  /* 0x006028 */
    wr16(m, a5 + 0x240u, rd16(m, a5 + 0x242u + p * 2u)); /* 0x00602C */
out:
    r->a[7] += 4u;                             /* 0x006034 movem.l (a7)+,d0-d1 ; rts */
}

static void score(const f3mem_t *m, f3regs_t *r, uint32_t pts, uint32_t ret)
{
    pushw(m, r, rd8(m, r->a[6] + 0x15u));      /* moveq #0,d0 ; move.b $15(a6),d0 ; move.w d0,-(a7) */
    r->d[0] = rd8(m, r->a[6] + 0x15u);
    pushl(m, r, pts);                          /* pea pts.w */
    push_long(m, r, ret);                      /* jsr 0x005FE6 */
    h_005FE6(m, r);
    r->a[7] += 6u;                             /* adda.w #6,a7 */
}

/* ROM 0x043B82: chain reaction: while the bubble A6 is floating (bit 5 of
 * +1), every other floating bubble (state 1) touching the bubble SP+4 (hit
 * box 0x1313 during the test, 0x1212 after) bursts too (state 4) for the same
 * player. d0/d4/a0/a1 are saved and restored. */
static void h_043B82(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a0 = r->a[5] - 0x66B8u, a1 = rd32(m, sp + 4u);
    uint32_t sv0 = r->d[0], sv4 = r->d[4], sva0 = r->a[0], sva1 = r->a[1];
    uint16_t d4;
    int i;

    wr32(m, sp - 16u, sv0); wr32(m, sp - 12u, sv4); /* 0x043B82 movem.l d0/d4/a0-a1,-(a7) */
    wr32(m, sp - 8u, sva0); wr32(m, sp - 4u, sva1);
    r->a[7] = sp - 16u;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x17u; /* 0x043B8A move.w #$17,d1 */
    wr16(m, a1 + 0x18u, 0x1313u);              /* 0x043B92 */
    if (rd8(m, r->a[6] + 1u) & 0x20u) {        /* 0x043B98 */
        for (i = 0x17; ; i--) {
            if ((rd8(m, a0) & 0x80u) && rd8(m, a0 + 0x2Bu) == 1u && a0 != a1 && (rd8(m, r->a[6] + 1u) & 0x20u)) { /* 0x043BA0-0x043BB2 */
                wr16(m, a0 + 0x18u, 0x1313u);  /* 0x043BBA */
                pushl(m, r, a0);               /* 0x043BC0 pea (a0) */
                pushl(m, r, a1);               /* 0x043BC2 pea (a1) */
                pushw(m, r, 0u);               /* 0x043BC4 */
                r->a[0] = a0; r->a[1] = a1;
                push_long(m, r, 0x00043BCEu);  /* 0x043BC8 jsr 0x016ADE */
                Bb_016ADE(m, r);
                d4 = rd16(m, r->a[7]);         /* 0x043BCE */
                r->d[4] = (r->d[4] & 0xFFFF0000u) | d4;
                r->a[7] += 0x0Au;              /* 0x043BD0 */
                wr16(m, a0 + 0x18u, 0x1212u);  /* 0x043BD4 */
                if (d4 != 0u) {                /* 0x043BDA */
                    wr8(m, a0 + 0x2Bu, 4u);    /* 0x043BDE */
                    wr8(m, a0 + 0x15u, rd8(m, a1 + 0x15u)); /* 0x043BE4 */
                }
            }
            a0 += 0x40u;                       /* 0x043BEA */
            r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(i - 1); /* dbra d1 */
            if (i == 0)
                break;
        }
    }
    wr16(m, a1 + 0x18u, 0x1212u);              /* 0x043BF2 */
    r->d[0] = sv0; r->d[4] = sv4; r->a[0] = sva0; r->a[1] = sva1; /* 0x043BF8 movem.l (a7)+ */
    r->a[7] = sp + 4u;                         /* 0x043BFC rts */
}

/* ROM 0x0430CA: bursting animation; the bubble is freed (A5+0x35A counts the
 * live ones) when it ends */
static void h_0430CA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    anim(m, r, 0x000430D0u);                   /* 0x0430CA-0x0430D0 */
    if (rd8(m, a6 + 2u) & 0x80u) {             /* 0x0430D4 */
        wr8(m, a6, (uint8_t)(rd8(m, a6) & ~0x80u)); /* 0x0430DC */
        wr16(m, r->a[5] + 0x35Au, (uint16_t)(rd16(m, r->a[5] + 0x35Au) - 1u)); /* 0x0430E0 */
    }
    r->a[7] += 4u;                             /* 0x0430E4 rts */
}

static void burst_anim(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    uint32_t a6 = r->a[6];

    wr8(m, a6 + 0x2Bu, 6u);
    wr32(m, a6 + 0x38u, 0x00045064u);
    wr16(m, a6 + 0x3Eu, 0xFFFFu);
    wr16(m, a6 + 0x3Cu, 0u);
    anim(m, r, ret);
}

/* ROM 0x042FA6: burst by the player +0x15: counts it (A5+0x224+p), sets off
 * the chain (0x043B82); a caught enemy is released as a bonus (100 points,
 * fruit value from 0x0AB614 by the player's chain count A5+0x22C+p, mode 0 /
 * action 8), an empty bubble gives 1 point and a pop sound (0x20 / 0x40). */
static void h_042FA6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], a0, p;

    wr8(m, a6 + 0x0Eu, 0u);                    /* 0x042FA6 */
    p = rd8(m, a6 + 0x15u);                    /* 0x042FAC-0x042FAE */
    r->d[0] = p;
    wr8(m, a5 + 0x224u + p, (uint8_t)(rd8(m, a5 + 0x224u + p) + 1u)); /* 0x042FB2 */
    pushl(m, r, a6);                           /* 0x042FB8 pea (a6) */
    push_long(m, r, 0x00042FBEu);              /* 0x042FBA jsr 0x043B82 */
    h_043B82(m, r);
    r->a[7] += 4u;                             /* 0x042FBE */
    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) & ~0x20u)); /* 0x042FC2 */
    burst_anim(m, r, 0x00042FE8u);             /* 0x042FC8-0x042FE8 */
    a0 = rd32(m, a6 + 0x22u);                  /* 0x042FEC */
    r->a[0] = a0;
    if (a0 != 0u) {
        uint32_t d1;

        score(m, r, 0x64u, 0x0004300Au);       /* 0x042FF8-0x04300A */
        p = rd8(m, a6 + 0x15u);                /* 0x04300E-0x043010 */
        r->d[0] = p;
        wr8(m, a0 + 0x51u, (uint8_t)p);        /* 0x043014 */
        d1 = rd8(m, a5 + 0x22Cu + p);          /* 0x043018-0x04301A */
        r->d[1] = d1;
        wr8(m, a5 + 0x22Cu + p, (uint8_t)(d1 + 1u)); /* 0x043020 */
        wr16(m, a0 + 0x5Cu, rd16(m, 0x000AB614u + d1 * 2u)); /* 0x043026 */
        wr16(m, a0 + 0x58u, 2u);               /* 0x043030 */
        pushl(m, r, a0);                       /* 0x043036 */
        pushw(m, r, 0u);
        push_long(m, r, 0x00043042u);          /* 0x04303C jsr 0x01BE54 */
        Bb_01BE54(m, r);
        r->a[7] += 6u;
        pushl(m, r, a0);                       /* 0x043046 */
        pushw(m, r, 8u);
        push_long(m, r, 0x00043052u);          /* 0x04304C jsr 0x01B308 */
        Bb_01B308(m, r);
        r->a[7] += 6u;
        wr8(m, a0 + 0x0Eu, 0x66u);             /* 0x043056 */
    } else {
        score(m, r, 1u, 0x00043070u);          /* 0x04305E-0x043070 */
        if (rd8(m, a5 + 0x21Cu) == 0u || rd8(m, a5 - 0x326Bu) == 2u) { /* 0x043074 / 0x04307A */
            pushw(m, r, rd16(m, a6 + 0x15u) != 0u ? 0x40u : 0x20u); /* 0x043082-0x04308E */
            push_long(m, r, 0x00043098u);      /* 0x043092 jsr 0x0F42E6 */
            Bb_0F42E6(m, r);
            r->a[7] += 2u;                     /* 0x043098 addq.l #2,a7 */
        }
    }
    h_0430CA(m, r);                            /* bra 0x0430CA */
}

/* 0x04309E (no capture reaches it yet, not counted): burst by a chain (no points) */
static void h_04309E(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[6] + 0x0Eu, 0u);               /* 0x04309E */
    r->d[0] = 0u;                              /* 0x0430A4 moveq #0,d0 */
    burst_anim(m, r, 0x000430C6u);             /* 0x0430A6-0x0430C6 */
    h_0430CA(m, r);                            /* falls into 0x0430CA */
}

int Bb_042E02(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], t;

    wr16(m, a6 + 0x10u, 0u);                   /* 0x042E02 */
    r->d[0] = rd8(m, a6 + 0x2Bu);              /* 0x042E08-0x042E0A */
    t = rd32(m, 0x00042E14u + r->d[0] * 4u);   /* 0x042E0E jmp ([$42e14,pc,d0.w*4]) */
    switch (t) {
    case 0x00042E30u: case 0x00042EF8u: case 0x00042F4Cu: case 0x00042F86u:
        return Bb_042E30_at(m, r, t);
    case 0x00042FA6u: h_042FA6(m, r); return 0;
    case 0x0004309Eu: h_04309E(m, r); return 0;
    case 0x000430CAu: h_0430CA(m, r); return 0;
    default: return -1;
    }
}
