/* ROM 0x047446: Decrement A4+0x1DC countdown; while >= 0 run 0x047164, else switch A4+0x1B4 to 0x04745C, set A4+0x1DC=0xF000, and fall into 0x04745C. */
#include "gl_auto.h"

/* 0x025676: call 0x0256AA then tail-call 0x025930. */
static int sub_25676(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0002567Au);                                       /* 0x025676 jsr $256aa(pc) */
    if (Gl_0256AA(m, r) < 0)
        return -1;
    return Gl_025930(m, r);                                             /* 0x02567A bra.w $25930 */
}

/* 0x04732E: award 0x2000, bump A5-0x4732, set A4+0x1BA, and tail-jump to 0x044BAA. */
static int sub_4732E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = 0x00002000u;                                              /* 0x04732E move.l #$2000,d0 */
    push_long(m, r, 0x0004733Au);                                       /* 0x047334 jsr $1f24.l */
    if (Gl_001F24(m, r) < 0)
        return -1;
    wr16(m, r->a[5] - 0x4732u,
         (uint16_t)(rd16(m, r->a[5] - 0x4732u) + 2u));                  /* 0x04733A addq.w #$2,-$4732(a5) */
    wr8(m, a4 + 0x01BAu, 0xFFu);                                        /* 0x04733E st.b $1ba(a4) */
    r->d[3] = set_word(r->d[3], (uint16_t)(rd16(m, r->a[5] - 0x7F0Au) & 0x0001u)); /* 0x047342..0x047346 */
    r->a[0] = 0x00044C0Au;                                              /* 0x04734A lea.l $44c0a(pc),a0 */
    r->a[2] = a4 + 0x01C0u;                                             /* 0x04734E lea.l $1c0(a4),a2 */
    return Gl_044BAA(m, r);                                             /* 0x047352 jmp $44baa(pc) */
}

/* 0x047164: damp velocity, integrate position, test hits, and draw. */
static int sub_47164(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    for (unsigned i = 0; i < 3u; ++i) {                                 /* 0x047164 movem.l $1cc(a4), d0-d2 ; asr.l #4 ; sub.l */
        uint32_t v = rd32(m, a4 + 0x01CCu + 4u * i);
        v -= (uint32_t)((int32_t)v >> 4);
        wr32(m, a4 + 0x01CCu + 4u * i, v);
    }
    for (unsigned i = 0; i < 3u; ++i) {                                 /* 0x04717C movem.l $1cc(a4), d0-d2 ; add.l */
        r->d[i] = rd32(m, a4 + 0x01CCu + 4u * i);
        wr32(m, a4 + 0x01C0u + 4u * i, rd32(m, a4 + 0x01C0u + 4u * i) + r->d[i]);
    }

    if ((int16_t)rd16(m, a4 + 0x01B2u) < 0)                             /* 0x04718E tst.w $1b2(a4) ; 0x047192 bmi.w $47286 */
        goto l_47286;
    if (rd32(m, a4 + 0x01C8u) != 0u)                                    /* 0x047196 tst.l $1c8(a4) ; 0x04719A bne.w $4725a */
        goto l_4725A;
    if (rd8(m, a4 + 0x01BAu) == 0u) {                                   /* 0x04719E tst.b $1ba(a4) ; 0x0471A2 bne.b $471fc */
        r->d[2] = rd32(m, a4 + 0x01C0u);                                /* 0x0471A4 */
        r->d[4] = rd32(m, a4 + 0x01C4u);                                /* 0x0471A8 */
        r->d[3] = r->d[2];                                              /* 0x0471AC */
        r->d[5] = r->d[4];                                              /* 0x0471AE */
        r->d[2] -= 0x00000800u;                                         /* 0x0471B0 */
        r->d[3] += 0x00000800u;                                         /* 0x0471B6 */
        r->d[4] -= 0x00004800u;                                         /* 0x0471BC */
        r->d[5] -= 0x00002000u;                                         /* 0x0471C2 */
        push_long(m, r, 0x000471CEu);                                   /* 0x0471C8 jsr $25676.l */
        if (sub_25676(m, r) < 0)
            return -1;
        r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);                 /* 0x0471CE */
        if ((uint16_t)r->d[1] != 0u) {                                  /* 0x0471D0 */
            if (rd8(m, a4 + 0x6Fu) == 0u) {                             /* 0x0471D2 */
                r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x3FFFu)); /* 0x0471D8 */
                w = (uint16_t)(rd16(m, a4 + 0x01B2u) - (uint16_t)r->d[0]);
                wr16(m, a4 + 0x01B2u, w);                               /* 0x0471DC */
                if ((int16_t)w < 0)                                     /* 0x0471E0 */
                    return -1;
                if ((int16_t)w <= 0x23) {                               /* 0x0471E4 */
                    push_long(m, r, 0x000471F0u);                       /* 0x0471EC */
                    if (sub_4732E(m, r) < 0)
                        return -1;
                }
            }
            if ((int16_t)rd16(m, a4 + 0x01B8u) < 0)                     /* 0x0471F0 */
                wr16(m, a4 + 0x01B8u, 1u);                              /* 0x0471F6 */
        }
    }

    r->d[2] = rd32(m, a4 + 0x01C0u);                                    /* 0x0471FC */
    r->d[4] = rd32(m, a4 + 0x01C4u);                                    /* 0x047200 */
    r->d[3] = r->d[2];                                                  /* 0x047204 */
    r->d[5] = r->d[4];                                                  /* 0x047206 */
    r->d[2] -= 0x00001000u;                                             /* 0x047208 */
    r->d[3] += 0x00001000u;                                             /* 0x04720E */
    r->d[4] -= 0x00002000u;                                             /* 0x047214 */
    r->d[5] += 0x00003800u;                                             /* 0x04721A */
    push_long(m, r, 0x00047226u);                                       /* 0x047220 jsr $25676.l */
    if (sub_25676(m, r) < 0)
        return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);                     /* 0x047226 */
    if ((uint16_t)r->d[1] != 0u) {                                      /* 0x047228 */
        if (rd8(m, a4 + 0x6Fu) == 0u) {                                 /* 0x04722A */
            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x3FFFu)); /* 0x047230 */
            w = (uint16_t)(rd16(m, a4 + 0x01B2u) - (uint16_t)r->d[0]);
            wr16(m, a4 + 0x01B2u, w);                                   /* 0x047234 */
            if ((int16_t)w < 0)                                         /* 0x047238 */
                return -1;
            if (rd8(m, a4 + 0x01BAu) == 0u && (int16_t)w <= 0x23) {    /* 0x04723C..0x047248 */
                push_long(m, r, 0x0004724Eu);                           /* 0x04724A */
                if (sub_4732E(m, r) < 0)
                    return -1;
            }
        }
        if ((int16_t)rd16(m, a4 + 0x01B8u) < 0)                         /* 0x04724E */
            wr16(m, a4 + 0x01B8u, 1u);                                  /* 0x047254 */
    }

l_4725A:
    r->a[0] = a4 + 0x01D8u;                                             /* 0x04725A */
    push_long(m, r, 0x00047264u);                                       /* 0x04725E jsr $307f8.l */
    if (Gl_0307F8(m, r) < 0)
        return -1;
    if ((uint16_t)r->d[1] != 0u) {                                      /* 0x047264 */
        if (rd8(m, a4 + 0x6Fu) == 0u) {                                 /* 0x047266 */
            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[1] & 0x3FFFu)); /* 0x04726C..0x04726E */
            w = (uint16_t)(rd16(m, a4 + 0x01B2u) - (uint16_t)r->d[0]);
            wr16(m, a4 + 0x01B2u, w);                                   /* 0x047272 */
            if ((int16_t)w < 0)                                         /* 0x047276 */
                return -1;
        }
        if ((int16_t)rd16(m, a4 + 0x01B8u) < 0)                         /* 0x04727A */
            wr16(m, a4 + 0x01B8u, 1u);                                  /* 0x047280 */
    }

l_47286:
    r->d[3] = 0x2Au;                                                    /* 0x047286 */
    if (rd32(m, a4 + 0x01C8u) != 0u)                                    /* 0x047288 */
        r->d[3] = 0x30u;                                                /* 0x04728E */
    w = rd16(m, a4 + 0x01B8u);                                          /* 0x047290 */
    if ((int16_t)w >= 0) {                                              /* 0x047294 */
        w = (uint16_t)(w - 1u);                                         /* 0x047296 */
        wr16(m, a4 + 0x01B8u, w);
        if ((int16_t)w >= 0)                                            /* 0x04729A */
            r->d[3] = 2u;                                               /* 0x04729C */
    }

    r->a[0] = 0x000C1438u;                                              /* 0x04729E */
    r->d[0] = rd32(m, a4 + 0x01C0u);                                    /* 0x0472A4 */
    r->d[1] = rd32(m, a4 + 0x01C4u);
    r->d[2] = rd32(m, a4 + 0x01C8u);                                    /* 0x0472AA */
    if (r->d[2] == 0u) {                                                /* 0x0472AE */
        push_long(m, r, 0x000472B6u);                                   /* 0x0472B0 jsr $2d904.l */
        if (Gl_02D904(m, r) < 0)
            return -1;
    } else {
        push_long(m, r, 0x000472BEu);                                   /* 0x0472B8 jsr $29ab2.l */
        if (Gl_029AB2(m, r) < 0)
            return -1;
    }

    r->a[0] = 0x000C1426u;                                              /* 0x0472BE */
    r->d[5] = rd8(m, a4 + 0x01BAu) != 0u ? 1u : 0u;                     /* 0x0472C4..0x0472CC */
    r->d[0] = rd32(m, a4 + 0x01C0u);                                    /* 0x0472CE */
    r->d[1] = rd32(m, a4 + 0x01C4u);
    r->d[2] = rd32(m, a4 + 0x01C8u);                                    /* 0x0472D4 */
    if (r->d[2] == 0u) {                                                /* 0x0472D8 */
        push_long(m, r, 0x000472E0u);                                   /* 0x0472DA jsr $2db44.l */
        if (Gl_02DB44(m, r) < 0)
            return -1;
    } else {
        r->d[2] += 0x100u;                                              /* 0x0472E2 */
        push_long(m, r, 0x000472EEu);                                   /* 0x0472E8 jsr $29bd8.l */
        if (Gl_029BD8(m, r) < 0)
            return -1;
    }

    wr16(m, a4 + 0x01BCu, (uint16_t)r->d[0]);                           /* 0x0472EE */
    wr16(m, a4 + 0x01BEu, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x01BBu, (uint8_t)r->d[4]);                             /* 0x0472F4 */
    w = rd16(m, a4 + 0x01B2u);                                          /* 0x0472F8 */
    r->d[2] = set_word(r->d[2], w);
    if ((int16_t)w < 0) {                                               /* 0x0472FC */
        r->a[7] += 4u;                                                  /* 0x04732C rts */
        return 0;
    }

    r->a[0] = a4 + 0x01D8u;                                             /* 0x0472FE */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x01BCu);        /* 0x047302 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x01BEu);
    r->d[5] = rd32(m, a4 + 0x01C0u);                                    /* 0x047308 */
    r->d[6] = rd32(m, a4 + 0x01C4u);
    r->d[7] = rd32(m, a4 + 0x01C8u);
    if (r->d[7] == 0u) {                                                /* 0x04730E */
        uint32_t d1_hi = r->d[1] & 0xFFFFFF00u;
        int rc = Gl_0306E6(m, r);                                       /* 0x047312 jmp $306e6.l */
        r->d[1] = d1_hi | (r->d[1] & 0xFFu);
        return rc;
    }
    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);                        /* 0x047318 swap d2 */
    r->d[2] = set_word(r->d[2], 2u);                                    /* 0x04731A */
    r->d[3] = set_word(r->d[3], 6u);                                    /* 0x04731E */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x01BBu);           /* 0x047322 */
    return Gl_030446(m, r);                                             /* 0x047326 jmp $30446.l */
}

int Gl_047446(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w = (uint16_t)(rd16(m, a4 + 0x01DCu) - 1u);                /* 0x047446 subq.w #$1,$1dc(a4) */
    wr16(m, a4 + 0x01DCu, w);
    if ((int16_t)w >= 0)                                                /* 0x04744A bpl.w $47164 */
        return sub_47164(m, r);
    wr32(m, a4 + 0x01B4u, 0x0004745Cu);                                 /* 0x04744E move.l #$4745c,$1b4(a4) */
    wr16(m, a4 + 0x01DCu, 0xF000u);                                     /* 0x047456 move.w #$f000,$1dc(a4) */
    return Gl_04745C(m, r);                                             /* falls into 0x04745C */
}
