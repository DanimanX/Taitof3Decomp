/* ROM 0x0A99E0: stage-clear bonus evaluation: reset bonus state, test
 * stage-clear bonus condition (0x0A9DF8) and bonus condition table (0x0A9DA0),
 * spawn bonus item via 0x0AFC24, and flush pending bonus via 0x0AF970. */
#include "bb_auto.h"

/* ROM 0x0A9DF8: bonus stage-clear check. */
static int h_0A9DF8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d1;

    r->d[0] = r->d[0] & 0xFFFF0000u;                    /* 0x0A9DF8 clr.w d0 */
    if ((int16_t)rd16(m, a5 + 0x00F6u) >= 0x15)        /* 0x0A9DFA-0x0A9E00 */
        goto clear_c;
    if (rd8(m, a5 + 0x0206u) == 0u &&                   /* 0x0A9E04-0x0A9E08 */
        rd8(m, a5 + 0x6A66u) != 0u)                     /* 0x0A9E0A-0x0A9E0E */
        goto clear_c;
    d1 = (uint16_t)(rd16(m, a5 + 0x00F8u) + 2u);        /* 0x0A9E12-0x0A9E16 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    if (d1 != rd16(m, a5 + 0x01E2u))                    /* 0x0A9E18-0x0A9E1C */
        goto clear_c;
    wr16(m, a5 + 0x6A50u, 0x00FBu);                     /* 0x0A9E1E */
    r->sr = (uint16_t)(r->sr | 1u);                     /* 0x0A9E24 ori.b #1,ccr */
    r->a[7] += 4u;                                      /* 0x0A9E28 rts */
    return 0;

clear_c:
    r->sr = (uint16_t)(r->sr & ~1u);                    /* 0x0A9E2E andi.b #$fe,ccr */
    r->a[7] += 4u;                                      /* 0x0A9E32 rts */
    return 0;
}

/* ROM 0x0AF970: spawn pending item in A5+0x6CE3 via 0x0AFC24 and clear it. */
static int h_0AF970(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = rd8(m, a5 + 0x6CE3u) & 7u;            /* 0x0AF970-0x0AF974 */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (d0 != 0u) {                                     /* 0x0AF978 beq $af992 */
        /* 0x0AF97A (no capture reaches it yet, not counted) */
        d0 = rd16(m, 0x000AF960u + (uint32_t)(int32_t)(int16_t)d0 * 2u);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        push_word(m, r, d0);                            /* 0x0AF97E */
        push_word(m, r, 0u);                            /* 0x0AF980 */
        push_word(m, r, 0u);                            /* 0x0AF984 */
        push_long(m, r, 0x000AF98Eu);                   /* 0x0AF988 jsr $afc24 */
        if (Bb_0AFC24(m, r) < 0)
            return -1;
        r->a[7] += 6u;                                  /* 0x0AF98E lea 6(a7),a7 */
    }
    wr8(m, a5 + 0x6CE3u, 0u);                           /* 0x0AF992 */
    r->a[7] += 4u;                                      /* 0x0AF996 rts */
    return 0;
}

/* 0x0B0D88 (no capture reaches it yet, not counted) */
static void h_0B0D88(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sv_d7 = r->d[7];
    int16_t i;

    wr32(m, r->a[7] - 4u, sv_d7);
    r->a[7] -= 4u;
    for (i = 3; i >= 0; i--) {
        wr32(m, a5 + 0x6D0Cu + (uint32_t)(int32_t)i * 4u, 0u);
        wr32(m, a5 + 0x6D1Cu + (uint32_t)(int32_t)i * 4u, 0u);
    }
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 8u;
}

int Bb_0A99E0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t cnt;

    cnt = (uint16_t)(rd16(m, a5 + 0x6A6Cu) + 1u);       /* 0x0A99E0 */
    wr16(m, a5 + 0x6A6Cu, cnt);
    if (cnt == 0u)                                      /* 0x0A99E4 bcc */
        wr16(m, a5 + 0x6A6Cu, 0xFFFFu);                 /* 0x0A99E6 */

    if ((int16_t)rd16(m, a5 + 0x00F6u) < 0x15) {        /* 0x0A99EC-0x0A99F2 */
        uint16_t d0 = 2u;                               /* 0x0A99F4 */
        if ((int16_t)rd16(m, a5 + 0x00F6u) >= 0x12)     /* 0x0A99F8-0x0A99FE */
            d0 = 1u;                                    /* 0x0A9A00 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        if (d0 == rd16(m, a5 + 0x00F8u)) {              /* 0x0A9A04-0x0A9A08 */
            /* 0x0A9A0A (no capture reaches it yet, not counted) */
            return -1;                                  /* 0x0A9A20 jsr $42694 (untranslated) */
        }
    }

    wr8(m, a5 + 0x6CE6u, 0u);                           /* 0x0A9A2A */
    wr8(m, a5 + 0x6CE4u, 0u);                           /* 0x0A9A2E */
    wr8(m, a5 + 0x6CF3u, 0u);                           /* 0x0A9A32 */
    wr16(m, a5 + 0x6A50u, 0u);                          /* 0x0A9A36 */
    wr16(m, a5 + 0x6CAAu, 0u);                          /* 0x0A9A3A */
    wr8(m, a5 + 0x6A61u, (uint8_t)(rd8(m, a5 + 0x6A61u) & 0x0Cu)); /* 0x0A9A3E */
    wr8(m, a5 + 0x01FBu, 0u);                           /* 0x0A9A44 */
    wr8(m, a5 + 0x6A60u, 0u);                           /* 0x0A9A48 */
    wr8(m, a5 + 0x6A62u, 0u);                           /* 0x0A9A4C */
    wr32(m, a5 + 0x6C9Cu, 0u);                          /* 0x0A9A50 */
    wr32(m, a5 + 0x6CA0u, 0u);                          /* 0x0A9A54 */

    push_long(m, r, 0x000A9A5Cu);                       /* 0x0A9A58 bsr.w $a9df8 */
    if (h_0A9DF8(m, r) < 0)
        return -1;

    if (!(r->sr & 1u)) {                                /* 0x0A9A5C bcs $a9aac */
        uint16_t d0 = rd16(m, a5 + 0x01E2u);            /* 0x0A9A5E */
        uint16_t d5, d6, d7;
        uint32_t a6, a4;

        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        if (d0 == rd16(m, a5 + 0x00F8u) ||              /* 0x0A9A62-0x0A9A66 */
            (int16_t)rd16(m, a5 + 0x00F6u) >= 0x15) {   /* 0x0A9A6A-0x0A9A70 */
            /* 0x0A9AFA (no capture reaches it yet, not counted) */
            push_long(m, r, 0x000A9B00u);
            h_0B0D88(m, r);
            goto call_af970;
        }
        a6 = 0x000A9518u;                               /* 0x0A9A74 */
        d5 = (uint16_t)(rd8(m, a5 + 0x6D43u) & 3u);     /* 0x0A9A7E-0x0A9A82 */
        d5 = (uint16_t)(d5 + d5);                       /* 0x0A9A86 */
        a4 = a6 + 8u + (uint32_t)(int32_t)(int16_t)d5;  /* 0x0A9A78-0x0A9A88 */
        r->a[6] = a6;
        r->a[4] = a4;
        d6 = 0u;                                        /* 0x0A9A8A */
        d5 = 0u;                                        /* 0x0A9A8C */
        d7 = 0x003Cu;                                   /* 0x0A9A8E */
        for (;;) {
            uint16_t idx = rd8(m, a6 + 5u + (uint32_t)(int32_t)(int16_t)d5) & 7u; /* 0x0A9A92-0x0A9A96 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | idx;
            r->d[5] = (r->d[5] & 0xFFFF0000u) | d5;
            r->d[6] = (r->d[6] & 0xFFFF0000u) | d6;
            r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
            push_long(m, r, 0x000A9AA0u);               /* 0x0A9A9A jsr ([$a9b84,pc,d0.w*4]) -> 0x0A9DA0 */
            if (Bb_0A9DA0(m, r) < 0)
                return -1;
            if (r->sr & 1u)                             /* 0x0A9AA0 bcs $a9aac */
                break;
            d6 = (uint16_t)(d6 + 1u);                   /* 0x0A9AA2 */
            d5 = (uint16_t)(d5 + 0x10u);                /* 0x0A9AA4 */
            if (d7-- == 0u) {                           /* 0x0A9AA8 dbra d7,$a9a92 */
                r->d[5] = (r->d[5] & 0xFFFF0000u) | d5;
                r->d[6] = (r->d[6] & 0xFFFF0000u) | d6;
                r->d[7] = (r->d[7] & 0xFFFF0000u) | 0xFFFFu;
                break;
            }
        }
    }

    {
        uint32_t a1 = rd32(m, a5 + 0x6A48u);            /* 0x0A9AB0 */
        uint32_t d0 = (uint32_t)rd8(m, a1 + 4u) << 3;   /* 0x0A9AAC-0x0A9AB8 */
        uint32_t d1 = (uint32_t)rd8(m, a1 + 5u) << 3;   /* 0x0A9AAE-0x0A9ABE */
        uint16_t d5 = (uint16_t)(rd16(m, a5 + 0x00F6u) & 0x1Fu); /* 0x0A9AC0-0x0A9AC4 */
        a1 = rd32(m, 0x000A9BA4u + (uint32_t)(int32_t)(int16_t)d5 * 4u); /* 0x0A9AC8 */
        d5 = (uint16_t)(rd16(m, a5 + 0x00F8u) - 1u);    /* 0x0A9ACE-0x0A9AD2 */
        d5 = (uint16_t)(rd16(m, a1 + (uint32_t)(int32_t)(int16_t)d5 * 2u) & 0x0Fu); /* 0x0A9AD4-0x0A9AD8 */
        d5 = rd16(m, 0x000A9D8Eu + (uint32_t)(int32_t)(int16_t)d5 * 2u); /* 0x0A9ADC */
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[5] = (r->d[5] & 0xFFFF0000u) | d5;
        r->a[1] = a1;
        push_word(m, r, d5);                            /* 0x0A9AE2 */
        push_word(m, r, (uint16_t)d0);                  /* 0x0A9AE4 */
        push_word(m, r, (uint16_t)d1);                  /* 0x0A9AE6 */
        push_long(m, r, 0x000A9AEEu);                   /* 0x0A9AE8 jsr $afc24 */
        if (Bb_0AFC24(m, r) < 0)
            return -1;
        r->a[7] += 6u;                                  /* 0x0A9AEE lea 6(a7),a7 */
    }

call_af970:
    push_long(m, r, 0x000A9AF8u);                       /* 0x0A9AF2 jsr $af970 */
    if (h_0AF970(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                      /* 0x0A9AF8 rts */
    return 0;
}
