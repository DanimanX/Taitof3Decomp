/* ROM 0x03E09A: initialize an enemy/missile path follower in A4, run initial
 * path ticks via 0x03E280/0x03E308, handle collision/damage via 0x025632, and
 * queue its sprite via 0x02DA84 (or despawn off-screen). */
#include "gl_auto.h"

/* ROM 0x009E4E: D0.l = (int16)0x9EF6[(uint8)D0] (sine table), A0 = 0x9EF6. */
static void sub_9E4E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);                        /* 0x009E52 andi.w #$ff, d0 */

    r->a[0] = 0x00009EF6u;                                             /* 0x009E4E lea.l $9ef6(pc), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x00009EF6u + (uint32_t)idx * 2u)); /* 0x009E56 move.w (a0,d0.w*2), d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x009E5A ext.l d0 */
    r->a[7] += 4u;                                                     /* 0x009E5C rts */
}

/* ROM 0x009E5E: D0.l = (int16)0x9F76[(uint8)D0] (cosine table), A0 = 0x9F76. */
static void sub_9E5E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);                        /* 0x009E62 andi.w #$ff, d0 */

    r->a[0] = 0x00009F76u;                                             /* 0x009E5E lea.l $9f76(pc), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x00009F76u + (uint32_t)idx * 2u)); /* 0x009E66 move.w (a0,d0.w*2), d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x009E6A ext.l d0 */
    r->a[7] += 4u;                                                     /* 0x009E6C rts */
}

/* ROM 0x03E308: integrate velocity/position A4+0x74/0x78 -> A4+0x18/0x1C ->
 * A4+0x08/0x0C and update facing angle A4+0x38 via 0x03A9AE. */
static int sub_3E308(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t d0, d1;

    d0 = rd32(m, a4 + 0x74u);                                          /* 0x03E308 */
    d1 = rd32(m, a4 + 0x18u);                                          /* 0x03E30C */
    d0 = (uint32_t)((int32_t)(d0 - d1) >> 6);                          /* 0x03E310..0x03E312 */
    d1 += d0;                                                          /* 0x03E314 */
    wr32(m, a4 + 0x18u, d1);                                           /* 0x03E316 */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d1);                     /* 0x03E31A */

    d0 = rd32(m, a4 + 0x78u);                                          /* 0x03E31E */
    d1 = rd32(m, a4 + 0x1Cu);                                          /* 0x03E322 */
    d0 = (uint32_t)((int32_t)(d0 - d1) >> 6);                          /* 0x03E326..0x03E328 */
    d1 += d0;                                                          /* 0x03E32A */
    wr32(m, a4 + 0x1Cu, d1);                                           /* 0x03E32C */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d1);                     /* 0x03E330 */

    r->d[0] = d0;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x70u);            /* 0x03E334 */
    r->d[1] = set_word(d1, rd16(m, a4 + 0x7Cu));                       /* 0x03E338 */
    push_long(m, r, 0x03E342u);                                        /* 0x03E33C jsr $3a9ae.l */
    if (Gl_03A9AE(m, r) < 0)
        return -1;
    r->d[0] = 0u;                                                      /* 0x03E342 moveq #0, d0 */
    r->a[7] = sp + 4u;                                                 /* 0x03E344 rts */
    return 0;
}

/* ROM 0x03E280: advance path script if timer expires, else run 0x03E308.
 * Returns 1 when script ended (< 0 word, Z=0 on return), 0 when normal (Z=1). */
static int sub_3E280(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t a2, parent, d0, d1, d2;
    uint16_t timer, w;

    timer = (uint16_t)(rd16(m, a4 + 0x80u) - 1u);                      /* 0x03E280 subq.w #$1, $80(a4) */
    wr16(m, a4 + 0x80u, timer);
    if (timer == 0u) {                                                 /* 0x03E284 bne.w $3e308 */
        a2 = rd32(m, a4 + 0x68u);                                      /* 0x03E288 */
        w = rd16(m, a2);                                               /* 0x03E28E */
        a2 += 2u;
        d2 = (uint32_t)w;                                              /* 0x03E28C */
        r->a[2] = a2;
        r->d[2] = d2;
        if ((int16_t)w < 0) {                                          /* 0x03E290 bmi.w $3e346 */
            wr16(m, a4 + 0x80u, 1u);                                   /* 0x03E346 */
            wr32(m, a4 + 0x68u, a2);                                   /* 0x03E34C */
            r->a[7] = sp + 4u;                                         /* 0x03E350 rts */
            return 1;
        }
        wr16(m, a4 + 0x7Cu, rd16(m, a2)); a2 += 2u;                    /* 0x03E294 */
        wr16(m, a4 + 0x7Eu, rd16(m, a2)); a2 += 2u;                    /* 0x03E298 */
        wr16(m, a4 + 0x80u, rd16(m, a2)); a2 += 2u;                    /* 0x03E29C */
        wr32(m, a4 + 0x68u, a2);                                       /* 0x03E2A0 */
        r->a[2] = a2;

        parent = rd32(m, a4 + 0x6Cu);                                  /* 0x03E2A4 */
        if (rd8(m, parent + 0x62u) != 0u) {                            /* 0x03E2AC */
            uint8_t b = (uint8_t)(d2 & 0xFFu);
            b = (uint8_t)(0u - (uint8_t)(b - 0x40u)) + 0x40u;          /* 0x03E2AE..0x03E2B4 */
            d2 = (d2 & 0xFFFFFF00u) | b;
            r->d[2] = d2;
        }
        wr8(m, a4 + 0x70u, (uint8_t)(d2 & 0xFFu));                     /* 0x03E2B8 */

        if (rd16(m, a4 + 0x7Eu) == 0u) {                               /* 0x03E2BC..0x03E2C0 */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | (d2 & 0xFFu);          /* 0x03E2C2 */
            push_long(m, r, 0x03E2CAu);
            sub_9E5E(m, r);
            d0 = (uint32_t)((int32_t)r->d[0] >> 4);
            wr32(m, a4 + 0x74u, d0);

            r->d[0] = (d0 & 0xFFFFFF00u) | (d2 & 0xFFu);
            push_long(m, r, 0x03E2D8u);
            sub_9E4E(m, r);
            d0 = (uint32_t)((int32_t)r->d[0] >> 4);
            wr32(m, a4 + 0x78u, d0);
        } else {
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | (d2 & 0xFFu);          /* 0x03E2E0 */
            push_long(m, r, 0x03E2E8u);
            sub_9E5E(m, r);
            d0 = (uint32_t)((int32_t)r->d[0] >> 3);
            d1 = (uint32_t)((int32_t)d0 >> 2);
            d0 += d1;
            wr32(m, a4 + 0x74u, d0);

            r->d[0] = (d0 & 0xFFFFFF00u) | (d2 & 0xFFu);
            push_long(m, r, 0x03E2FCu);
            sub_9E4E(m, r);
            d0 = (uint32_t)((int32_t)r->d[0] >> 3);
            d1 = (uint32_t)((int32_t)d0 >> 2);
            d0 += d1;
            wr32(m, a4 + 0x78u, d0);
        }
    }
    return sub_3E308(m, r);
}

/* ROM 0x03A8EA: pick nearest active player target pointer into A1. */
static int sub_3A8EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = rd32(m, a4 + 0x08u);
    uint32_t d1 = rd32(m, a4 + 0x0Cu);
    uint8_t d4 = rd8(m, a5 - 0x34EEu);

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4;
    if (d4 == 0u || (d4 & 2u) == 0u) {                                 /* 0x03A8F4..0x03A8FA */
        r->a[1] = a5 - 0x34ECu;                                        /* 0x03A92A */
        r->a[7] = sp + 4u;                                             /* 0x03A92E */
        return 0;
    }
    if ((d4 & 1u) == 0u) {                                             /* 0x03A8FC..0x03A900 */
        r->a[1] = a5 - 0x33ECu;                                        /* 0x03A930 */
        r->a[7] = sp + 4u;                                             /* 0x03A934 */
        return 0;
    }

    push_long(m, r, d1);                                               /* 0x03A902 movem.l d0-d1, -(a7) */
    push_long(m, r, d0);
    r->d[2] = rd32(m, a5 - 0x34E4u);                                   /* 0x03A906 */
    r->d[3] = rd32(m, a5 - 0x34E0u);
    push_long(m, r, 0x03A912u);                                        /* 0x03A90C jsr $b7b6.l */
    if (Gl_00B7B6(m, r) < 0)
        return -1;
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[1]);                    /* 0x03A912 move.w d1, d4 */
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x03A914 movem.l (a7)+, d0-d1 */
    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[2] = rd32(m, a5 - 0x33E4u);                                   /* 0x03A918 */
    r->d[3] = rd32(m, a5 - 0x33E0u);
    push_long(m, r, 0x03A924u);                                        /* 0x03A91E jsr $b7b6.l */
    if (Gl_00B7B6(m, r) < 0)
        return -1;
    if ((uint16_t)r->d[1] <= (uint16_t)r->d[4]) {                      /* 0x03A924..0x03A926 */
        r->a[1] = a5 - 0x33ECu;                                        /* 0x03A930 */
    } else {
        r->d[1] = set_word(r->d[1], (uint16_t)r->d[4]);                /* 0x03A928 */
        r->a[1] = a5 - 0x34ECu;                                        /* 0x03A92A */
    }
    r->a[7] = sp + 4u;                                                 /* 0x03A92E / 0x03A934 rts */
    return 0;
}

int Gl_03E09A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t parent, d0, d1;
    uint16_t w, d3w;
    int rc;

    wr16(m, a4 + 0x46u, 0x001Au);                                      /* 0x03E09A */
    if (rd8(m, a4 + 0x40u) != 0u)                                      /* 0x03E0A0..0x03E0A4 */
        wr16(m, a4 + 0x46u, 0x0038u);                                  /* 0x03E0A6 */

    r->d[0] = 0x00000E80u;                                             /* 0x03E0AC */
    wr32(m, a4 + 0x28u, 0x00000E80u);                                  /* 0x03E0B2 */
    wr32(m, a4 + 0x2Cu, 0x00000E80u);                                  /* 0x03E0B6 */
    wr16(m, a4 + 0x36u, 0x0008u);                                      /* 0x03E0BA */
    wr32(m, a4 + 0x10u, 0u);                                           /* 0x03E0C0 */
    wr16(m, a4 + 0x3Au, 0xFFFFu);                                      /* 0x03E0C4 */
    wr32(m, a4 + 0x20u, 0u);                                           /* 0x03E0CA */
    wr32(m, a4 + 0x18u, 0u);                                           /* 0x03E0CE */
    wr32(m, a4 + 0x1Cu, 0xFFFFFB00u);                                  /* 0x03E0D2 */
    wr16(m, a4 + 0x80u, 0x0001u);                                      /* 0x03E0DA */

    push_long(m, r, 0x03E0E4u);                                        /* 0x03E0E0 jsr $3e280(pc) */
    rc = sub_3E280(m, r);
    if (rc < 0)
        return -1;
    wr8(m, a4 + 0x38u, rd8(m, a4 + 0x70u));                            /* 0x03E0E4 */
    wr8(m, a4 + 0x39u, 0u);                                            /* 0x03E0EA */
    wr32(m, a4 + 0x04u, 0x0003E0F6u);                                  /* 0x03E0EE */

    push_long(m, r, 0x03E0FAu);                                        /* 0x03E0F6 jsr $3e280(pc) */
    rc = sub_3E280(m, r);
    if (rc < 0)
        return -1;
    if (rc == 0)                                                       /* 0x03E0FA bne.b $3e100 */
        goto at_3E1E0;

    wr32(m, a4 + 0x04u, 0x0003E108u);                                  /* 0x03E100 */
    parent = rd32(m, a4 + 0x6Cu);                                      /* 0x03E108 */
    d1 = rd32(m, parent + 0x68u);
    r->d[1] = d1;
    if (d1 == 0x80000000u) {                                           /* 0x03E110..0x03E116 */
        if ((int32_t)rd32(m, a4 + 0x0Cu) >= 0x7000) {                  /* 0x03E118..0x03E120 */
            push_long(m, r, 0x03E152u);                                /* 0x03E14E */
            if (sub_3E308(m, r) < 0)
                return -1;
            goto at_3E1E0;
        }
        push_long(m, r, 0x03E128u);                                    /* 0x03E122 jsr $3a8ea.l */
        if (sub_3A8EA(m, r) < 0)
            return -1;
        d1 = rd32(m, r->a[1] + 0x0Cu);                                 /* 0x03E128 */
        r->d[1] = d1;
        d0 = rd32(m, a4 + 0x0Cu) - 0xC000u;                            /* 0x03E12C..0x03E130 */
        r->d[0] = d0;
        if ((int32_t)d0 > (int32_t)d1) {                               /* 0x03E136..0x03E138 */
            push_long(m, r, 0x03E152u);                                /* 0x03E14E */
            if (sub_3E308(m, r) < 0)
                return -1;
            goto at_3E1E0;
        }
        wr32(m, rd32(m, a4 + 0x6Cu) + 0x68u, rd32(m, a4 + 0x0Cu));     /* 0x03E13A */
    } else {
        d0 = rd32(m, a4 + 0x0Cu);                                      /* 0x03E146 */
        r->d[0] = d0;
        if ((int32_t)d0 > (int32_t)d1) {                               /* 0x03E14A..0x03E14C */
            push_long(m, r, 0x03E152u);                                /* 0x03E14E */
            if (sub_3E308(m, r) < 0)
                return -1;
            goto at_3E1E0;
        }
    }

    /* 0x03E156 */
    wr32(m, a4 + 0x04u, 0x0003E15Eu);                                  /* 0x03E156 */
    push_long(m, r, 0x03E162u);                                        /* 0x03E15E jsr $3e280(pc) */
    rc = sub_3E280(m, r);
    if (rc < 0)
        return -1;
    if (rc == 0)                                                       /* 0x03E162 bne.b $3e168 */
        goto at_3E1E0;

    parent = rd32(m, a4 + 0x6Cu);                                      /* 0x03E168 */
    if (rd8(m, parent + 0x6Cu) != 0u)                                  /* 0x03E170 */
        wr8(m, parent + 0x6Cu, 0u);                                    /* 0x03E172 */
    wr32(m, a4 + 0x04u, 0x0003E182u);                                  /* 0x03E17A */

    push_long(m, r, 0x03E186u);                                        /* 0x03E182 jsr $3e280(pc) */
    rc = sub_3E280(m, r);
    if (rc < 0)
        return -1;
    if (rc == 0)                                                       /* 0x03E186 bne.b $3e18c */
        goto at_3E1E0;

    w = rd16(m, a4 + 0x02u);                                           /* 0x03E18C */
    w = (uint16_t)((w >> 7) | (w << 9));                               /* 0x03E190 ror.w #7, d0 */
    w = (uint16_t)(w + rd16(m, a5 - 0x7F0Au));                         /* 0x03E192 */
    w &= 0x1FFFu;                                                      /* 0x03E196 */
    r->d[0] = set_word(r->d[0], w);
    wr16(m, a4 + 0xA0u, w);                                            /* 0x03E19A */
    wr32(m, a4 + 0x04u, 0x0003E1A6u);                                  /* 0x03E19E */

    push_long(m, r, 0x03E1AAu);                                        /* 0x03E1A6 jsr $3e308(pc) */
    if (sub_3E308(m, r) < 0)
        return -1;

    w = (uint16_t)((rd16(m, a5 - 0x5CF0u) << 5) + 0x0100u);            /* 0x03E1AA..0x03E1B0 */
    r->d[0] = set_word(r->d[0], w);
    d3w = (uint16_t)(rd16(m, a4 + 0xA0u) - w);                         /* 0x03E1B4..0x03E1B8 */
    r->d[3] = set_word(r->d[3], d3w);
    wr16(m, a4 + 0xA0u, d3w);                                          /* 0x03E1BA */
    if ((int16_t)d3w < 0) {                                            /* 0x03E1BE bpl.b $3e1dc */
        wr16(m, a4 + 0xA0u, 0x1E00u);                                  /* 0x03E1C0 */
        r->d[0] = rd32(m, a4 + 0x08u);                                 /* 0x03E1C6 */
        r->d[1] = rd32(m, a4 + 0x0Cu);
        r->d[4] = 0x00010001u;                                         /* 0x03E1CC */
        r->a[0] = a4 + 0x08u;                                          /* 0x03E1D2 */
        push_long(m, r, 0x03E1DCu);                                    /* 0x03E1D6 jsr $3c6b8.l */
        if (Gl_03C6B8(m, r) < 0)
            return -1;
    }

at_3E1E0:
    push_long(m, r, 0x03E1E6u);                                        /* 0x03E1E0 jsr $25632.l */
    if (Gl_025632(m, r) < 0)
        return -1;
    w = (uint16_t)r->d[1];                                             /* 0x03E1E6 move.w d1, d0 */
    r->d[0] = set_word(r->d[0], w);
    if (w != 0u) {                                                     /* 0x03E1E8 beq.b $3e202 */
        /* 0x03E1EA..0x03E1FE (no capture hits this yet, not counted) */
        uint16_t hp;
        w &= 0x3FFFu;
        r->d[0] = set_word(r->d[0], w);
        hp = (uint16_t)(rd16(m, a4 + 0x36u) - w);
        wr16(m, a4 + 0x36u, hp);
        if ((int16_t)hp < 0) {
            r->d[0] = 0x00000200u;                                     /* 0x03E24E */
            push_long(m, r, 0x03E25Au);
            if (Gl_001F24(m, r) < 0)
                return -1;
            wr16(m, a5 - 0x4732u, (uint16_t)(rd16(m, a5 - 0x4732u) + 1u));
            parent = rd32(m, a4 + 0x6Cu);
            wr16(m, parent + 0x64u, (uint16_t)(rd16(m, parent + 0x64u) - 1u));
            push_long(m, r, 0x03E26Cu);
            if (Gl_027CAE(m, r) < 0)
                return -1;
            r->d[4] = 0u;
            return -1;                                                 /* 0x03E26E jmp $3afba.l */
        }
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0)
            wr16(m, a4 + 0x3Au, 1u);
    }

    r->d[5] = (uint32_t)(uint8_t)((uint8_t)(rd8(m, a4 + 0x38u) + 8u) >> 4); /* 0x03E202..0x03E20A */
    r->a[0] = 0x000C0F82u;                                             /* 0x03E20C */
    d3w = rd16(m, a4 + 0x46u);                                         /* 0x03E212 */
    r->d[3] = set_word(r->d[3], d3w);
    w = rd16(m, a4 + 0x3Au);                                           /* 0x03E216 */
    r->d[0] = set_word(r->d[0], w);
    if ((int16_t)w >= 0) {                                             /* 0x03E21A bmi.b $3e226 */
        w--;                                                           /* 0x03E21C */
        r->d[0] = set_word(r->d[0], w);
        wr16(m, a4 + 0x3Au, w);                                        /* 0x03E21E */
        if ((int16_t)w >= 0)                                           /* 0x03E222 */
            r->d[3] = 2u;                                              /* 0x03E224 moveq #2, d3 */
    }

    r->d[0] = rd32(m, a4 + 0x08u);                                     /* 0x03E226 */
    r->d[1] = rd32(m, a4 + 0x0Cu);                                     /* 0x03E22A */
    push_long(m, r, 0x03E234u);                                        /* 0x03E22E jsr $2da84.l */
    if (Gl_02DA84(m, r) < 0)
        return -1;

    w = (uint16_t)((uint16_t)r->d[0] + 0x00E8u);                       /* 0x03E234 */
    r->d[0] = set_word(r->d[0], w);
    if (w > 0x01D0u)                                                   /* 0x03E238..0x03E23C */
        goto despawn;
    w = (uint16_t)((uint16_t)r->d[1] + 0x0100u);                       /* 0x03E240 */
    r->d[1] = set_word(r->d[1], w);
    if (w > 0x0200u)                                                   /* 0x03E244..0x03E248 */
        goto despawn;

    r->a[7] = sp + 4u;                                                 /* 0x03E24C rts */
    return 0;

despawn:
    parent = rd32(m, a4 + 0x6Cu);                                      /* 0x03E274 */
    wr16(m, parent + 0x64u, (uint16_t)(rd16(m, parent + 0x64u) - 1u));
    wr16(m, a4, 0u);                                                   /* 0x03E27C clr.w (a4) */
    r->a[7] = sp + 4u;                                                 /* 0x03E27E rts */
    return 0;
}
