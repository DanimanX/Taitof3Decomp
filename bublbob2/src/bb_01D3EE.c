/* ROM 0x01D3EE: track the end of enemy activity and time the round transition.
 * Fixed (Codewhale, stack check): 0x0AFCC2 writes its d4-d7/a1-a2 save frame
 * and 0x0AF452 is entered through its bsr (return address 0x0AF450 pushed). */
#include "bb_auto.h"

/* ROM 0x0AFCC2: convert eligible bubbles to items. */
static int convert_bubbles(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5];
    uint32_t d4 = r->d[4], d5 = r->d[5], d6 = r->d[6], d7 = r->d[7];
    uint32_t a1 = r->a[1], a2 = r->a[2];

    wr32(m, sp - 24u, d4);                                 /* 0x0AFCC2 movem.l d4-d7/a1-a2,-(a7) */
    wr32(m, sp - 20u, d5);
    wr32(m, sp - 16u, d6);
    wr32(m, sp - 12u, d7);
    wr32(m, sp - 8u, a1);
    wr32(m, sp - 4u, a2);
    r->a[7] = sp - 24u;
    r->d[6] = set_word(r->d[6], rd16(m, sp + 4u));                   /* 0x0AFCC6 */
    r->a[2] = 0x401948u;                                   /* 0x0AFCCA */
    for (int i = 23; i >= 0; --i, r->a[2] += 0x40u) {     /* 0x0AFCD0, 0x0AFD1E-0x0AFD24 */
        uint32_t bubble = r->a[2];
        uint8_t state = rd8(m, bubble + 0x2Bu);
        r->d[7] = set_word(r->d[7], (uint16_t)i);
        if (!(rd8(m, bubble) & 0x80u) ||
            (state != 0u && state != 1u && state != 6u))    /* 0x0AFCD4-0x0AFCEE */
            continue;
        r->a[1] = rd32(m, bubble + 0x22u);                  /* 0x0AFCF0 */
        if (r->a[1])
            wr8(m, r->a[1] + 1u, rd8(m, r->a[1] + 1u) & 0xBFu); /* 0x0AFCF4-0x0AFCFC */
        wr16(m, a5 + 0x35Au, rd16(m, a5 + 0x35Au) - 1u);  /* 0x0AFD02 */
        wr32(m, bubble, 0u);                               /* 0x0AFD06 */
        r->d[4] = set_word(r->d[4], rd16(m, bubble + 6u));           /* 0x0AFD08 */
        r->d[5] = set_word(r->d[5], rd16(m, bubble + 0xAu));         /* 0x0AFD0C */
        push_word(m, r, (uint16_t)r->d[6]);                 /* 0x0AFD10 */
        push_word(m, r, (uint16_t)r->d[4]);                 /* 0x0AFD12 */
        push_word(m, r, (uint16_t)r->d[5]);                 /* 0x0AFD14 */
        push_long(m, r, 0x0AFD1Au);                        /* 0x0AFD16 */
        if (Bb_0AFC24(m, r) < 0)
            return -1;
        r->a[7] += 6u;                                      /* 0x0AFD1A */
    }
    r->d[4] = d4; r->d[5] = d5; r->d[6] = d6; r->d[7] = d7; /* 0x0AFD28 movem.l (a7)+,d4-d7/a1-a2 */
    r->a[1] = a1; r->a[2] = a2;
    r->a[7] = sp + 4u;                                      /* 0x0AFD2C */
    return 0;
}

/* ROM 0x0AF452: choose a conversion item from the scores. */
static int score_reward(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    wr16(m, a5 + 0x6CAEu, 2u);                             /* 0x0AF452 */
    r->a[3] = a5 - 0x3280u;                                /* 0x0AF458 */
    r->a[2] = a5 + 0x6CF4u;                                /* 0x0AF45C */
    r->d[1] &= 0xFFFFFF00u;                                /* 0x0AF464 */
    for (int player = 1; player >= 0; --player) {            /* 0x0AF460, 0x0AF498 */
        r->d[6] = set_word(r->d[6], (uint16_t)player);
        if (rd8(m, r->a[3] + player) != 2u) {              /* 0x0AF466 */
            r->d[1] |= 0xFFu;                              /* 0x0AF46E */
            continue;
        }
        r->a[1] = a5 + 0x230u;                             /* 0x0AF472 */
        uint32_t score = rd32(m, r->a[1] + 4u * player);   /* 0x0AF476 */
        r->d[5] = score % 10u;                             /* 0x0AF47A */
        wr8(m, r->a[2] + player, (uint8_t)r->d[5]);         /* 0x0AF482 */
        r->d[5] = (score / 10u) % 10u;                     /* 0x0AF486 */
        r->d[4] = score / 100u;
        wr8(m, r->a[2] + 4u + player, (uint8_t)r->d[5]);   /* 0x0AF48E */
        if (r->d[5] == rd8(m, r->a[2] + player))           /* 0x0AF492 */
            goto reward;
    }
    r->d[6] = set_word(r->d[6], 0xFFFFu);                            /* 0x0AF498 */
    if (!(r->d[1] & 0x80u)) {                              /* 0x0AF49C */
        r->d[4] = set_word(r->d[4], 1u);                             /* 0x0AF4A0 */
        r->d[6] = set_word(r->d[6], 0u);                             /* 0x0AF4A4 */
        for (unsigned i = 0; i < 2u; ++i) {
            unsigned offset = 4u * i;
            uint8_t digit = rd8(m, r->a[2] + offset);
            r->d[5] = (r->d[5] & 0xFFFFFF00u) | digit;     /* 0x0AF4A6 */
            if (digit != rd8(m, r->a[2] + offset + 1u))    /* 0x0AF4AA */
                goto clear;
            r->d[6] = set_word(r->d[6], (uint16_t)(offset + 4u));    /* 0x0AF4B0 */
            r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] - 1u));   /* 0x0AF4B2 */
        }
        r->d[5] = set_word(r->d[5], (uint16_t)((r->d[5] & 15u) + 10u)); /* 0x0AF4B6-0x0AF4BE */
        goto reward;
    }

clear:
    /* 0x0AFD2E (no capture reaches it yet, not counted): mark each active bubble. */
    for (uint32_t bubble = 0x401948u; bubble < 0x401F48u; bubble += 0x40u) /* 0x0AF4C0, 0x0AFD32-0x0AFD4E */
        if (rd8(m, bubble) & 0x80u)
            wr8(m, bubble + 0x2Bu, 5u);
    r->a[7] += 4u;                                          /* 0x0AF4C6 rts */
    return 0;

reward:
    r->d[6] = set_word(r->d[6], rd16(m, 0x0AF5D4u + 2u * (int16_t)r->d[5])); /* 0x0AF4CA */
    /* 0x0AF4D2 bra.w 0x0AF43A: continue in the caller's tail with the bsr
     * return address 0x0AF450 still on the stack (0x0AF44A pops it). */
    return 1;
}

/* ROM 0x0AF3E4: handle the round-end bubble reward. */
static int reward_bubbles(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t world = rd16(m, a5 + 0xF6u);
    if (world == 1u) {                                      /* 0x0AF3E4 */
        push_word(m, r, 0x139u);                            /* 0x0AF3EC */
        push_word(m, r, 0u);                                /* 0x0AF3F0 */
        push_word(m, r, 0u);                                /* 0x0AF3F4 */
        push_long(m, r, 0x0AF3FEu);                         /* 0x0AF3F8 */
        if (Bb_0AFC24(m, r) < 0)
            return -1;
        r->a[7] += 6u;                                      /* 0x0AF3FE */
    }
    wr16(m, a5 + 0x6CAEu, 0u);                              /* 0x0AF402 */
    wr8(m, a5 + 0x6A61u, rd8(m, a5 + 0x6A61u) | 1u);      /* 0x0AF406 */
    uint16_t override = rd16(m, a5 + 0x6CAAu);               /* 0x0AF40C */
    if (override) {
        r->d[0] = set_word(r->d[0], (uint16_t)(override - 1u));       /* 0x0AF4D6-0x0AF4DA */
        r->d[1] = set_word(r->d[1], rd16(m, 0x0AF5B4u + 2u * (int16_t)r->d[0])); /* 0x0AF4DC */
        push_word(m, r, (uint16_t)r->d[1]);                 /* 0x0AF4E2 */
        push_long(m, r, 0x0AF4EAu);                         /* 0x0AF4E4 */
        if (convert_bubbles(m, r) < 0)
            return -1;
        r->a[7] += 2u;                                      /* 0x0AF4EA */
        if ((uint16_t)r->d[0] <= 0xBu) {                   /* 0x0AF4EE */
            r->d[1] = set_word(r->d[1], rd16(m, 0x0AF594u + 2u * (uint16_t)r->d[0])); /* 0x0AF4F6 */
            push_word(m, r, (uint16_t)r->d[1]);             /* 0x0AF4FC */
            push_word(m, r, 0xA0u);                         /* 0x0AF4FE */
            push_word(m, r, 0u);                            /* 0x0AF502 */
            push_long(m, r, 0x0AF50Cu);                     /* 0x0AF506 */
            if (Bb_0AFC24(m, r) < 0)
                return -1;
            r->a[7] += 6u;                                  /* 0x0AF50C */
        }
        goto out;
    }

    wr16(m, a5 + 0x6CAEu, 1u);                              /* 0x0AF414 */
    r->d[6] = set_word(r->d[6], (uint16_t)(world - 1u));              /* 0x0AF41A-0x0AF41E */
    r->a[1] = rd32(m, 0x0AF514u + 4u * (int16_t)r->d[6]); /* 0x0AF420 */
    for (;;) {
        uint16_t stage = rd16(m, r->a[1]);
        r->d[6] = set_word(r->d[6], stage);                           /* 0x0AF426 */
        if (stage & 0x8000u) {                              /* 0x0AF428 */
            push_long(m, r, 0x0000AF450u);                  /* 0x0AF44C bsr.w 0x0AF452 */
            if (!score_reward(m, r))
                goto out;
            break;
        }
        if (stage == rd16(m, a5 + 0xF8u)) {                 /* 0x0AF42A */
            r->d[6] = set_word(r->d[6], rd16(m, r->a[1] + 2u));      /* 0x0AF436 */
            break;
        }
        r->a[1] += 4u;                                      /* 0x0AF430 */
    }
    wr16(m, a5 + 0x6CACu, (uint16_t)r->d[6]);              /* 0x0AF43A */
    push_word(m, r, (uint16_t)r->d[6]);                     /* 0x0AF43E */
    push_long(m, r, 0x0AF446u);                             /* 0x0AF440 */
    if (convert_bubbles(m, r) < 0)
        return -1;
out:
    r->a[7] = sp + 4u;                                      /* 0x0AF44A, 0x0AF450 */
    return 0;
}

/* ROM 0x0C97C8 NOT translated in this build: model it here. Expire the four
 * special bubbles at A5-0x43B8: clear +0x36, set +0x31 = 1, set bit 7 of +1.
 * d0/a0 are saved and restored. */
static void h_0C97C8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a0 = r->a[5] - 0x43B8u;
    uint32_t sv0 = r->d[0], sva0 = r->a[0];
    int i;

    wr32(m, sp - 8u, sv0);                     /* 0x0C97C8 movem.l d0/a0,-(a7) */
    wr32(m, sp - 4u, sva0);
    r->a[7] = sp - 8u;
    for (i = 0; i < 4; i++, a0 += 0x40u) {     /* 0x0C97CC-0x0C97EE */
        if (rd8(m, a0) & 0x80u) {              /* 0x0C97D4 btst #7,(a0) */
            wr8(m, a0 + 0x36u, 0u);            /* 0x0C97DA */
            wr8(m, a0 + 0x31u, 1u);            /* 0x0C97DE */
            wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) | 0x80u)); /* 0x0C97E4 */
        }
    }
    r->d[0] = sv0;                             /* 0x0C97F2 movem.l (a7)+,d0/a0 */
    r->a[0] = sva0;
    r->a[7] = sp + 4u;                         /* 0x0C97F6 rts */
}

int Bb_01D3EE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    if (rd8(m, a5 + 0x1F6u) || rd8(m, a5 + 0x1FBu))        /* 0x01D3EE-0x01D3FA */
        goto out;
    if (rd8(m, a5 + 0x1F7u)) {                             /* 0x01D3FE */
        uint16_t timer = (uint16_t)(rd16(m, a5 + 0x18Cu) + 1u);
        wr16(m, a5 + 0x18Cu, timer);                        /* 0x01D404 */
        if (!((uint16_t)(timer - 0x190u) & 0x8000u))        /* 0x01D408-0x01D40E */
            wr8(m, a5 + 0x1F6u, 1u);                      /* 0x01D410 */
        goto out;
    }

    r->a[6] = a5 - 0x3EB8u;                               /* 0x01D418 */
    r->d[6] = 0u;                                          /* 0x01D420 */
    r->d[5] = 0u;                                          /* 0x01D422 */
    for (int i = 15; i >= 0; --i, r->a[6] += 0x80u) {       /* 0x01D41C, 0x01D44E-0x01D452 */
        uint32_t enemy = r->a[6];
        if (!(rd8(m, enemy) & 0x80u))                       /* 0x01D424 */
            continue;
        ++r->d[6];                                         /* 0x01D42A */
        if (rd8(m, a5 + 0x1F8u))                           /* 0x01D42C */
            continue;
        ++r->d[5];                                         /* 0x01D432 */
        uint16_t state = rd16(m, enemy + 0x58u);
        if (!rd16(m, enemy + 0x3Eu) && (state == 2u || state == 3u)) /* 0x01D434-0x01D44A */
            --r->d[5];                                     /* 0x01D44C */
    }
    r->d[7] = set_word(r->d[7], 0xFFFFu);                            /* 0x01D452 */
    if (!r->d[6])                                          /* 0x01D456 */
        wr8(m, a5 + 0x1F7u, 1u);                           /* 0x01D45A */
    if (!rd8(m, a5 + 0x1F8u) && !r->d[5]) {                /* 0x01D460-0x01D468 */
        wr8(m, a5 + 0x1F8u, 1u);                           /* 0x01D46A */
        wr8(m, a5 + 0x1F7u, 1u);                           /* 0x01D470 */
        push_long(m, r, 0x01D47Cu);                         /* 0x01D476 */
        if (reward_bubbles(m, r) < 0)
            return -1;
        push_long(m, r, 0x01D482u);                         /* 0x01D47C jsr 0x0C97C8 */
        h_0C97C8(m, r);
    }
out:
    r->a[7] += 4u;                                          /* 0x01D482 */
    return 0;
}
