/* ROM 0x0A1702: tick continue countdown / challenger join handler and run per-frame game loop objects. */
#include "pb_auto.h"

/* ROM 0x000F1E: advance 32-bit LCG RNG at A5-0x250A and return high word in D0. */
static int sPb_000F1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t seed = rd32(m, r->a[5] - 0x250Au);     /* 0x000F1E move.l -$250a(a5),d0 */
    int32_t prod = (int32_t)seed * 7;               /* 0x000F22 muls.l #$7,d0 */
    uint32_t next = (uint32_t)prod + 5u;            /* 0x000F2A addq.l #$5,d0 */

    wr32(m, r->a[5] - 0x250Au, next);               /* 0x000F2C move.l d0,-$250a(a5) */
    r->d[0] = (next >> 16) | (next << 16);          /* 0x000F30 swap d0 */
    r->a[7] += 4u;                                  /* 0x000F32 rts */
    return 0;
}

/* ROM 0x0A2D66: clear +0x3A/+0x3C words on player 1/2 objects when input bit 3 is clear. */
static int sPb_0A2D66(const f3mem_t *m, f3regs_t *r)
{
    if ((rd8(m, 0x0041F836u) & 0x08u) == 0u) {      /* 0x0A2D66..0x0A2D6E */
        r->a[0] = 0x00413410u;                      /* 0x0A2D70 */
        wr16(m, r->a[0] + 0x3Au, 0u);               /* 0x0A2D76 */
        wr16(m, r->a[0] + 0x3Cu, 0u);               /* 0x0A2D7A */
    }
    if ((rd8(m, 0x0041F837u) & 0x08u) == 0u) {      /* 0x0A2D7E..0x0A2D86 */
        r->a[0] = 0x00413510u;                      /* 0x0A2D88 */
        wr16(m, r->a[0] + 0x3Au, 0u);               /* 0x0A2D8E */
        wr16(m, r->a[0] + 0x3Cu, 0u);               /* 0x0A2D92 */
    }
    r->a[7] += 4u;                                  /* 0x0A2D96 rts */
    return 0;
}

/* ROM 0x0A81DC: select active player object/grid pointers and copy fields into 0x41F680..0x41F857. */
static int sPb_0A81DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0;

    if (rd8(m, 0x0041F85Eu) != 1u) {                /* 0x0A81DC..0x0A81E4 */
        /* 0x0A829E..0x0A8348 (no capture reaches it yet, not counted) */
        return -1;
    }
    a0 = 0x00413410u;
    r->a[0] = a0;                                   /* 0x0A81E8 */
    r->a[3] = 0x00415B90u;                          /* 0x0A81EE */
    r->a[4] = 0x00413610u;                          /* 0x0A81F4 */

    wr8(m, 0x0041F831u, rd8(m, 0x00407954u));       /* 0x0A81FA */
    wr8(m, 0x0041F832u, rd8(m, 0x00407955u));       /* 0x0A8204 */
    if (rd8(m, 0x0040AFE4u) != 0u) {                /* 0x0A820E..0x0A8214 */
        wr8(m, 0x0041F831u, rd8(m, 0x0040AFE1u));   /* 0x0A8216 */
        wr8(m, 0x0041F832u, rd8(m, 0x0040AFE2u));   /* 0x0A8220 */
    }
    if (rd16(m, 0x0041F76Cu) == 3u && rd8(m, 0x0041F85Eu) == 2u) { /* 0x0A822A..0x0A823C */
        wr8(m, 0x0041F831u, 0u);
        wr8(m, 0x0041F832u, 0u);
    }

    wr8(m, 0x0041F838u, rd8(m, 0x0041F836u));       /* 0x0A824E */
    wr8(m, 0x0041F83Bu, rd8(m, 0x0041F839u));       /* 0x0A8258 */
    wr8(m, 0x0041F83Eu, rd8(m, 0x0041F83Cu));       /* 0x0A8262 */
    wr8(m, 0x0041F841u, rd8(m, 0x0041F83Fu));       /* 0x0A826C */
    wr8(m, 0x0041F844u, rd8(m, 0x0041F842u));       /* 0x0A8276 */
    wr8(m, 0x0041F847u, rd8(m, 0x0041F845u));       /* 0x0A8280 */
    wr8(m, 0x0041F83Eu, (uint8_t)(rd8(m, 0x0041F83Eu) & ~0x80u)); /* 0x0A828A */
    wr8(m, 0x0041F83Bu, (uint8_t)(rd8(m, 0x0041F83Bu) | 0x01u));  /* 0x0A8292 */

    /* 0x0A829A bra.w $a8350 */
    wr16(m, 0x0041F784u, rd16(m, a0 + 0x30u));      /* 0x0A8350 */
    wr16(m, 0x0041F7B2u, rd16(m, a0 + 0x32u));      /* 0x0A8358 */
    wr16(m, 0x0041F7B8u, rd16(m, a0 + 0x34u));      /* 0x0A8360 */
    wr16(m, 0x0041F7BAu, rd16(m, a0 + 0x36u));      /* 0x0A8368 */
    wr16(m, 0x0041F7B6u, rd16(m, a0 + 0x38u));      /* 0x0A8370 */
    wr32(m, 0x0041F768u, rd32(m, a0 + 0xE0u));      /* 0x0A8378 */
    wr32(m, 0x0041F684u, rd32(m, a0 + 0x40u));      /* 0x0A8380 */
    wr32(m, 0x0041F68Cu, rd32(m, a0 + 0x44u));      /* 0x0A8388 */
    wr32(m, 0x0041F690u, rd32(m, a0 + 0x48u));      /* 0x0A8390 */
    wr8(m, 0x0041F82Eu, rd8(m, a0 + 0x4Cu));        /* 0x0A8398 */
    wr8(m, 0x0041F82Fu, rd8(m, a0 + 0x4Du));        /* 0x0A83A0 */
    wr8(m, 0x0041F849u, rd8(m, a0 + 0x4Eu));        /* 0x0A83A8 */
    wr8(m, 0x0041F84Au, rd8(m, a0 + 0x4Fu));        /* 0x0A83B0 */
    wr32(m, 0x0041F680u, rd32(m, a0 + 0x60u));      /* 0x0A83B8 */
    wr16(m, 0x0041F78Cu, rd16(m, a0 + 0x64u));      /* 0x0A83C0 */
    wr8(m, 0x0041F824u, rd8(m, a0 + 0x66u));        /* 0x0A83C8 */
    wr8(m, 0x0041F82Eu, rd8(m, a0 + 0x67u));        /* 0x0A83D0 */
    wr16(m, 0x0041F7AEu, rd16(m, a0 + 0x68u));      /* 0x0A83D8 */
    wr16(m, 0x0041F7B0u, rd16(m, a0 + 0x6Au));      /* 0x0A83E0 */
    wr8(m, 0x0041F82Au, rd8(m, a0 + 0x6Cu));        /* 0x0A83E8 */
    wr8(m, 0x0041F82Bu, rd8(m, a0 + 0x6Du));        /* 0x0A83F0 */
    wr8(m, 0x0041F855u, rd8(m, a0 + 0x6Eu));        /* 0x0A83F8 */
    wr8(m, 0x0041F849u, rd8(m, a0 + 0x6Fu));        /* 0x0A8400 */
    wr32(m, 0x0041F694u, rd32(m, a0 + 0x70u));      /* 0x0A8408 */
    wr8(m, 0x0041F857u, rd8(m, a0 + 0x74u));        /* 0x0A8410 */
    wr8(m, 0x0041F855u, rd8(m, a0 + 0x75u));        /* 0x0A8418 */
    wr8(m, 0x0041F856u, rd8(m, a0 + 0x76u));        /* 0x0A8420 */
    r->a[7] += 4u;                                  /* 0x0A8428 rts */
    return 0;
}

/* ROM 0x0A842A: commit staged player fields from 0x41F680..0x41F857 back into object A0. */
static int sPb_0A842A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];

    if (rd8(m, 0x0041F85Eu) == 1u) {                /* 0x0A842A..0x0A8432 */
        wr8(m, 0x0041F836u, rd8(m, 0x0041F838u));   /* 0x0A8436 */
        wr8(m, 0x0041F839u, rd8(m, 0x0041F83Bu));   /* 0x0A8440 */
        wr8(m, 0x0041F83Cu, rd8(m, 0x0041F83Eu));   /* 0x0A844A */
        wr8(m, 0x0041F83Fu, rd8(m, 0x0041F841u));   /* 0x0A8454 */
        wr8(m, 0x0041F842u, rd8(m, 0x0041F844u));   /* 0x0A845E */
        wr8(m, 0x0041F845u, rd8(m, 0x0041F847u));   /* 0x0A8468 */
    } else {
        /* 0x0A8474..0x0A84A6 (no capture reaches it yet, not counted) */
        return -1;
    }

    wr16(m, a0 + 0x32u, rd16(m, 0x0041F7B2u));      /* 0x0A84B0 */
    wr16(m, a0 + 0x34u, rd16(m, 0x0041F7B8u));      /* 0x0A84B8 */
    wr16(m, a0 + 0x36u, rd16(m, 0x0041F7BAu));      /* 0x0A84C0 */
    wr16(m, a0 + 0x38u, rd16(m, 0x0041F7B6u));      /* 0x0A84C8 */
    wr32(m, a0 + 0xE0u, rd32(m, 0x0041F768u));      /* 0x0A84D0 */
    wr32(m, a0 + 0x40u, rd32(m, 0x0041F684u));      /* 0x0A84D8 */
    wr32(m, a0 + 0x44u, rd32(m, 0x0041F68Cu));      /* 0x0A84E0 */
    wr32(m, a0 + 0x48u, rd32(m, 0x0041F690u));      /* 0x0A84E8 */
    wr8(m, a0 + 0x4Cu, rd8(m, 0x0041F82Eu));        /* 0x0A84F0 */
    wr8(m, a0 + 0x4Du, rd8(m, 0x0041F82Fu));        /* 0x0A84F8 */
    wr8(m, a0 + 0x4Eu, rd8(m, 0x0041F849u));        /* 0x0A8500 */
    wr8(m, a0 + 0x4Fu, rd8(m, 0x0041F84Au));        /* 0x0A8508 */
    wr32(m, a0 + 0x60u, rd32(m, 0x0041F680u));      /* 0x0A8510 */
    wr16(m, a0 + 0x64u, rd16(m, 0x0041F78Cu));      /* 0x0A8518 */
    wr8(m, a0 + 0x66u, rd8(m, 0x0041F824u));        /* 0x0A8520 */
    wr8(m, a0 + 0x67u, rd8(m, 0x0041F82Eu));        /* 0x0A8528 */
    wr16(m, a0 + 0x68u, rd16(m, 0x0041F7AEu));      /* 0x0A8530 */
    wr16(m, a0 + 0x6Au, rd16(m, 0x0041F7B0u));      /* 0x0A8538 */
    wr8(m, a0 + 0x6Cu, rd8(m, 0x0041F82Au));
    wr8(m, a0 + 0x6Du, rd8(m, 0x0041F82Bu));
    wr8(m, a0 + 0x6Eu, rd8(m, 0x0041F855u));
    wr8(m, a0 + 0x6Fu, rd8(m, 0x0041F849u));
    wr32(m, a0 + 0x70u, rd32(m, 0x0041F694u));
    wr8(m, a0 + 0x74u, rd8(m, 0x0041F857u));
    wr8(m, a0 + 0x75u, rd8(m, 0x0041F855u));
    wr8(m, a0 + 0x76u, rd8(m, 0x0041F856u));
    r->a[7] += 4u;                                  /* rts */
    return 0;
}

/* ROM 0x0B22F0: compact active flying-bubble slots at A3 and update 0x41F7B2/0x41F768. */
static int sPb_0B22F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a1 = r->a[3];
    uint16_t d0w = rd16(m, 0x0041F7B2u);

    r->a[7] = sp - 12u;                             /* 0x0B22F0 movem.l d0/a1-a2,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);

    r->d[0] = set_word(r->d[0], d0w);
    if (d0w != 0u) {                                /* 0x0B22FE */
        /* 0x0B2300..0x0B234E (no capture reaches it yet, not counted) */
        return -1;
    }
    wr16(m, 0x0041F7B2u, d0w);                      /* 0x0B2350 */
    wr32(m, 0x0041F768u, a1);                       /* 0x0B2356 */

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0B235C movem.l (a7)+,d0/a1-a2 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                              /* 0x0B2360 rts */
    return 0;
}

/* ROM 0x0B12CC: scan board A4 bottom-to-top to set danger-row flags in 0x41F83E/0x41F844. */
static int sPb_0B12CC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a1 = r->a[4];
    uint16_t d0w = rd16(m, 0x0041F788u);

    r->a[7] = sp - 8u;                              /* 0x0B12CC movem.l d0/a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);

    wr8(m, 0x0041F83Eu, (uint8_t)(rd8(m, 0x0041F83Eu) & ~0x02u)); /* 0x0B12D0 */
    wr8(m, 0x0041F844u, (uint8_t)(rd8(m, 0x0041F844u) & ~0x2Cu)); /* 0x0B12D8..0x0B12E8 */

    a1 += (uint32_t)(int32_t)(int16_t)(uint16_t)(d0w << 4); /* 0x0B12F0..0x0B12FC */
    r->d[1] = set_word(r->d[1], (uint16_t)(d0w << 4));
    do {                                            /* 0x0B12FE..0x0B134C */
        if ((rd8(m, a1) & 0x80u) != 0u) {
            uint8_t row = rd8(m, a1 + 5u);
            if (row >= 5u) {
                wr8(m, 0x0041F844u, (uint8_t)(rd8(m, 0x0041F844u) | 0x08u));
                if (row >= 7u) {
                    wr8(m, 0x0041F844u, (uint8_t)(rd8(m, 0x0041F844u) | 0x20u));
                    if (row >= 9u) {
                        wr8(m, 0x0041F83Eu, (uint8_t)(rd8(m, 0x0041F83Eu) | 0x02u));
                        if (row >= 0x0Bu) {
                            wr8(m, 0x0041F844u, (uint8_t)(rd8(m, 0x0041F844u) | 0x04u));
                            break;
                        }
                    }
                }
            }
        }
        a1 -= 0x10u;
        d0w = (uint16_t)(d0w - 1u);
    } while (d0w != 0xFFFFu);

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0B1350 movem.l (a7)+,d0/a1 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;                              /* 0x0B1354 rts */
    return 0;
}

/* ROM 0x0AFEA6: run bubble grid update / danger scan. */
static int sPb_0AFEA6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp;
    int rc;

    wr8(m, 0x0041F83Eu, (uint8_t)(rd8(m, 0x0041F83Eu) & ~0x01u)); /* 0x0AFEA6 */
    push_long(m, r, 0x000AFEB4u);                   /* 0x0AFEAE jsr $b22f0.l */
    rc = sPb_0B22F0(m, r);
    if (rc < 0) return rc;
    push_long(m, r, 0x000AFEBAu);                   /* 0x0AFEB4 jsr $8cba6.l */
    rc = Pb_08CBA6(m, r);
    if (rc < 0) return rc;
    push_long(m, r, 0x000AFEC0u);                   /* 0x0AFEBA jsr $8d01a.l */
    rc = Pb_08D01A(m, r);
    if (rc < 0) return rc;
    wr8(m, 0x0041F867u, 0u);                        /* 0x0AFEC0 */

    sp = r->a[7];
    r->a[7] = sp - 20u;                             /* 0x0AFEC6 movem.l a0-a4,-(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    wr32(m, r->a[7] + 16u, r->a[4]);

    push_long(m, r, 0x000AFECEu);                   /* 0x0AFECA bsr.w $b12cc */
    rc = sPb_0B12CC(m, r);
    if (rc < 0) return rc;

    if ((rd8(m, 0x0041F841u) & 0x08u) != 0u ||
        (rd8(m, 0x0041F838u) & 0x40u) != 0u ||
        (rd8(m, r->a[0]) & 0x80u) != 0u ||
        (rd8(m, 0x0041F838u) & 0x08u) != 0u) {
        /* 0x0AFECE..0x0AFF04 (no capture reaches it yet, not counted) */
        return -1;
    }
    wr8(m, r->a[0] + 0x1Eu, 0u);                    /* 0x0AFF08 */
    if (rd16(m, 0x0041F76Cu) != 1u) {               /* 0x0AFF0C */
        /* 0x0AFF18..0x0AFF4A (no capture reaches it yet, not counted) */
        return -1;
    }
    if ((rd8(m, 0x0041F838u) & 0x01u) == 0u) {      /* 0x0AFF52..0x0AFF5A */
        /* 0x0AFF5E..0x0AFFE4 (no capture reaches it yet, not counted) */
        return -1;
    }

    /* 0x0B0098..0x0B00EA */
    if ((rd8(m, 0x0041F867u) & 0x01u) != 0u) return -1;
    if ((rd8(m, 0x0041F867u) & 0x02u) != 0u) return -1;
    if ((rd8(m, 0x0041F867u) & 0x04u) != 0u) return -1;
    wr8(m, 0x0041F867u, 0u);                        /* 0x0B00E0 */
    r->a[0] = rd32(m, r->a[7] + 0u);                /* 0x0B00E6 movem.l (a7)+,a0-a4 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp + 4u;                              /* 0x0B00EA rts */
    return 0;
}

/* ROM 0x0B5062: process launcher aim/fire input (delegates to 0x0B04CA when not CPU/demo). */
static int sPb_0B5062(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t mode = rd16(m, 0x0041F76Cu);
    uint16_t state = rd16(m, 0x0041F772u);
    int rc;

    if (rd8(m, 0x0040AFE5u) == 1u) {                /* 0x0B5062..0x0B506A */
        /* 0x0B50BE (no capture reaches it yet, not counted) */
        return -1;
    }

    /* 0x0B04CA */
    if (mode == 3u || mode == 2u) {                 /* 0x0B04CA..0x0B04DC */
        if (state == 1u) return -1;
    }
    if (state == 2u) {                              /* 0x0B0512..0x0B051A */
        return -1;
    }

    if ((rd8(m, 0x0041F831u) & 0x04u) != 0u) {      /* 0x0B0556..0x0B055E */
        int8_t ang = (int8_t)(rd8(m, a0 + 0x10u) - 1u); /* 0x0B0650 */
        if (ang < (int8_t)0xC4u) ang = (int8_t)0xC4u;
        wr8(m, a0 + 0x10u, (uint8_t)ang);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)ang;
        if (((uint8_t)ang & 7u) == 0u) {            /* 0x0B067E..0x0B06A8 */
            uint16_t sfx = ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) ? 2u : 5u;
            push_word(m, r, sfx);
            push_long(m, r, (sfx == 2u) ? 0x000B0698u : 0x000B06A8u);
            rc = Pb_003C72(m, r);
            if (rc < 0) return rc;
            r->a[7] += 2u;
        }
    } else if ((rd8(m, 0x0041F831u) & 0x08u) != 0u) { /* 0x0B0562..0x0B056A */
        int8_t ang = (int8_t)(rd8(m, a0 + 0x10u) + 1u); /* 0x0B0666 */
        if (ang > (int8_t)0x3Cu) ang = (int8_t)0x3Cu;
        wr8(m, a0 + 0x10u, (uint8_t)ang);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)ang;
        if (((uint8_t)ang & 7u) == 0u) {
            uint16_t sfx = ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) ? 2u : 5u;
            push_word(m, r, sfx);
            push_long(m, r, (sfx == 2u) ? 0x000B0698u : 0x000B06A8u);
            rc = Pb_003C72(m, r);
            if (rc < 0) return rc;
            r->a[7] += 2u;
        }
    } else if ((rd8(m, 0x0041F831u) & 0x01u) != 0u && rd8(m, a0 + 0x10u) != 0u) { /* 0x0B056E..0x0B058C */
        int8_t ang = (int8_t)rd8(m, a0 + 0x10u);
        if (ang < 0) {
            ang = (int8_t)(ang + 1);
            if (ang > 0x3C) ang = 0x3C;
        } else {
            ang = (int8_t)(ang - 1);
            if (ang < (int8_t)0xC4u) ang = (int8_t)0xC4u;
        }
        wr8(m, a0 + 0x10u, (uint8_t)ang);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)ang;
        if (((uint8_t)ang & 7u) == 0u) {
            uint16_t sfx = ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) ? 2u : 5u;
            push_word(m, r, sfx);
            push_long(m, r, (sfx == 2u) ? 0x000B0698u : 0x000B06A8u);
            rc = Pb_003C72(m, r);
            if (rc < 0) return rc;
            r->a[7] += 2u;
        }
    }
    r->a[7] += 4u;                                  /* 0x0B06AC rts */
    return 0;
}

/* ROM 0x0B2362: tick flying bubbles in A3 (returns immediately when 0x41F7B2 == 0). */
static int sPb_0B2362(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->a[7] = sp - 20u;                             /* 0x0B2362 movem.l a0-a4,-(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    wr32(m, r->a[7] + 16u, r->a[4]);

    wr16(m, 0x0041F7B4u, rd16(m, r->a[0] + 0x1Au)); /* 0x0B2366 */
    r->a[0] = r->a[3];                              /* 0x0B236E */
    r->d[0] = set_word(r->d[0], rd16(m, 0x0041F7B2u)); /* 0x0B2370 */
    if ((uint16_t)r->d[0] != 0u) {                  /* 0x0B2376 */
        /* 0x0B237A..0x0B242A (no capture reaches it yet, not counted) */
        return -1;
    }

    r->a[0] = rd32(m, r->a[7] + 0u);                /* 0x0B242E movem.l (a7)+,a0-a4 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp + 4u;                              /* 0x0B2432 rts */
    return 0;
}

/* ROM 0x0AE092: look up sprite pointer A1 and palette D2.w in 0x0C80DC table. */
static int sPb_0AE092(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2w = (uint16_t)r->d[2];
    uint32_t a1 = rd32(m, 0x000C80DCu + (uint32_t)(int32_t)(int16_t)d2w * 4u);
    uint16_t pal = rd16(m, a1);

    if (pal == 0xFFFFu) {
        pal = (uint16_t)((uint16_t)rd8(m, r->a[0] + 2u) - 1u + 0x0108u);
    }
    r->d[2] = set_word(r->d[2], pal);
    a1 += 4u;
    r->a[1] = rd32(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[3] * 4u);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0AE0BE: look up static sprite frame 0 pointer A1 and palette D2.w in 0x0C80DC table. */
static int sPb_0AE0BE(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2w = (uint16_t)r->d[2];
    uint32_t a1 = rd32(m, 0x000C80DCu + (uint32_t)(int32_t)(int16_t)d2w * 4u);
    uint16_t pal = rd16(m, a1);

    if (pal == 0xFFFFu) {
        pal = (uint16_t)((uint16_t)rd8(m, r->a[0] + 2u) - 1u + 0x0108u);
    }
    r->d[2] = set_word(r->d[2], pal);
    a1 += 4u;
    r->a[1] = rd32(m, a1);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0ADFE2 / 0x0ADFF4: emit sprite A1 at (D0.w + 0x41F784, D1.w + 0x41F786) with prio D3.b. */
static int sPb_0ADFE2_or_F4(const f3mem_t *m, f3regs_t *r, uint8_t prio, uint32_t ret_sub)
{
    uint16_t d0w, d1w, d2w;
    int rc;

    push_long(m, r, r->d[3]);                       /* movem.l d3,-(a7) */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | prio;
    push_long(m, r, ret_sub);                       /* bsr.b $ae008 */

    r->a[7] -= 16u;                                 /* 0x0AE008 movem.l d0-d3,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);

    d0w = (uint16_t)((uint16_t)r->d[0] + rd16(m, 0x0041F784u)); /* 0x0AE00C */
    d1w = (uint16_t)((uint16_t)r->d[1] + rd16(m, 0x0041F786u)); /* 0x0AE012 */
    d2w = (uint16_t)r->d[2];
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);

    push_word(m, r, (uint16_t)r->d[3]);             /* 0x0AE018 */
    push_word(m, r, d2w);                           /* 0x0AE01A */
    push_word(m, r, d1w);                           /* 0x0AE01C */
    push_word(m, r, d0w);                           /* 0x0AE01E */
    push_word(m, r, 0u);                            /* 0x0AE020 */
    push_long(m, r, r->a[1]);                       /* 0x0AE024 */
    push_long(m, r, 0x000AE02Cu);                   /* 0x0AE026 jsr $2a70.l */
    rc = Pb_002A70(m, r);
    if (rc < 0) return rc;
    r->a[7] += 14u;                                 /* 0x0AE02C */

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0AE030 movem.l (a7)+,d0-d3 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] += 4u;                                  /* 0x0AE034 rts */

    r->d[3] = rd32(m, r->a[7]);                     /* movem.l (a7)+,d3 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* rts */
    return 0;
}

/* ROM 0x0A9216: trigger random bubble sparkle animation on board A4 or player A0. */
static int sPb_0A9216(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t d0w;
    int rc;

    r->a[7] = sp - 20u;                             /* 0x0A9216 movem.l a0-a4,-(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    wr32(m, r->a[7] + 16u, r->a[4]);

    push_long(m, r, 0x000A9220u);                   /* 0x0A921A jsr $f1e.l */
    rc = sPb_000F1E(m, r);
    if (rc < 0) return rc;

    d0w = (uint16_t)r->d[0];
    if (rd16(m, 0x0041F76Eu) == 1u) {               /* 0x0A9220..0x0A9248 */
        d0w &= 0x01FFu;
        while (d0w >= 0x0180u) d0w -= 0x0180u;
    } else {
        d0w &= 0x00FFu;
        while (d0w >= 0x0090u) d0w -= 0x0090u;
    }
    r->d[0] = set_word(r->d[0], d0w);

    if (d0w == 0u) {                                /* 0x0A924A..0x0A924C */
        if ((rd8(m, r->a[0]) & 0x80u) != 0u && rd8(m, r->a[0] + 2u) != 0u &&
            rd8(m, r->a[0] + 2u) < 9u && (rd8(m, r->a[0] + 1u) & 0x30u) == 0u) {
            wr8(m, r->a[0] + 1u, (uint8_t)(rd8(m, r->a[0] + 1u) | 0x18u));
            wr8(m, r->a[0] + 6u, 0u);
            wr8(m, r->a[0] + 7u, 0u);
        }
    } else if (d0w == 1u) {                         /* 0x0A9250..0x0A9254 */
        if ((rd8(m, r->a[0]) & 0x80u) != 0u && rd8(m, r->a[0] + 0x11u) != 0u &&
            rd8(m, r->a[0] + 0x11u) < 9u && (rd8(m, r->a[0] + 0xDFu) & 0x10u) == 0u) {
            wr8(m, r->a[0] + 0xDFu, (uint8_t)(rd8(m, r->a[0] + 0xDFu) | 0x18u));
            wr8(m, r->a[0] + 0x12u, 0u);
            wr8(m, r->a[0] + 0x13u, 0u);
        }
    } else {
        uint32_t a1 = r->a[4] + (uint32_t)(int32_t)(int16_t)(uint16_t)(d0w << 4); /* 0x0A9258..0x0A925C */
        r->d[0] = set_word(r->d[0], (uint16_t)(d0w << 4));
        r->a[1] = a1;
        if ((rd8(m, a1) & 0x80u) != 0u && rd8(m, a1 + 2u) != 0u &&
            rd8(m, a1 + 2u) < 9u && (rd8(m, a1 + 1u) & 0x36u) == 0u) {
            wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) | 0x18u));
            wr8(m, a1 + 6u, 0u);
            wr8(m, a1 + 7u, 0u);
        }
    }

    r->a[0] = rd32(m, r->a[7] + 0u);                /* 0x0A9320 movem.l (a7)+,a0-a4 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp + 4u;                              /* 0x0A9324 rts */
    return 0;
}

/* ROM 0x0ACFDA: draw playfield background frame, pulley wheel, and ceiling/chain sprites. */
static int sPb_0ACFDA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t d0w, d2w, idx;
    uint32_t a2;
    uint8_t d3b;
    int rc;

    r->a[7] = sp - 20u;                             /* 0x0ACFDA movem.l a0-a4,-(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    wr32(m, r->a[7] + 16u, r->a[4]);

    /* 0x0ACFDE bsr.w $acff4 */
    push_long(m, r, 0x000ACFE2u);
    d2w = (rd16(m, 0x0041F76Eu) == 1u) ? 0x002Bu : 0x001Bu;
    r->d[0] = set_word(r->d[0], 8u);
    r->d[1] = set_word(r->d[1], 0x009Du);
    r->d[2] = set_word(r->d[2], d2w);
    push_long(m, r, 0x000AD014u);
    rc = sPb_0AE0BE(m, r); if (rc < 0) return rc;
    push_long(m, r, 0x000AD01Au);
    rc = sPb_0ADFE2_or_F4(m, r, 0u, 0x000ADFEA); if (rc < 0) return rc;
    r->a[7] += 4u;                                  /* 0x0AD01A rts */

    /* 0x0ACFE2 bsr.w $ad01c */
    push_long(m, r, 0x000ACFE6u);
    idx = (rd16(m, 0x0041F76Cu) == 2u || rd16(m, 0x0041F76Cu) == 3u)
          ? rd16(m, 0x0041F77Cu) : rd16(m, 0x0041F782u);
    a2 = 0x000AD0BAu + (uint32_t)(int32_t)(int16_t)(uint16_t)(idx << 3);
    r->a[2] = a2;
    d3b = (uint8_t)(rd8(m, r->a[0] + 0x10u) + 0x40u);
    while (d3b >= 9u) d3b = (uint8_t)(d3b - 9u);
    r->d[3] = set_word(r->d[3], (uint16_t)(int16_t)(int8_t)d3b);
    if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {
        r->d[2] = set_word(r->d[2], rd16(m, a2 + 6u));
        push_long(m, r, 0x000AD072u);
        rc = sPb_0AE092(m, r); if (rc < 0) return rc;
        d0w = rd16(m, a2);
        if (rd16(m, 0x0041F76Eu) == 1u) d0w = (uint16_t)(d0w + 0x48u);
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], rd16(m, a2 + 4u));
        push_long(m, r, 0x000AD08Cu);
        rc = sPb_0ADFE2_or_F4(m, r, 0u, 0x000ADFEAu); if (rc < 0) return rc;
    } else {
        r->d[2] = set_word(r->d[2], (uint16_t)(rd16(m, a2 + 6u) + 1u));
        push_long(m, r, 0x000AD09Cu);
        rc = sPb_0AE092(m, r); if (rc < 0) return rc;
        d0w = rd16(m, a2 + 2u);
        if (rd16(m, 0x0041F76Eu) == 1u) d0w = (uint16_t)(d0w + 0x48u);
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], rd16(m, a2 + 4u));
        push_long(m, r, 0x000AD0B8u);
        rc = sPb_0ADFE2_or_F4(m, r, 1u, 0x000ADFFEu); if (rc < 0) return rc;
    }
    r->a[7] += 4u;                                  /* 0x0AD0B8 rts */

    /* 0x0ACFE6 bsr.w $ad1ac */
    push_long(m, r, 0x000ACFEAu);
    a2 = 0x000AD232u + (uint32_t)(int32_t)(int16_t)(uint16_t)(idx << 1);
    r->a[2] = a2;
    if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {
        d0w = 0x005Cu;
        if (rd16(m, 0x0041F76Eu) == 1u) d0w = (uint16_t)(d0w + 0x48u);
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], 0x00AEu);
        r->d[2] = set_word(r->d[2], rd16(m, a2));
        push_long(m, r, 0x000AD200u);
        rc = sPb_0AE0BE(m, r); if (rc < 0) return rc;
        push_long(m, r, 0x000AD206u);
        rc = sPb_0ADFE2_or_F4(m, r, 0u, 0x000ADFEAu); if (rc < 0) return rc;
    } else {
        d0w = 0x0014u;
        if (rd16(m, 0x0041F76Eu) == 1u) d0w = (uint16_t)(d0w + 0x48u);
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], 0x00AEu);
        r->d[2] = set_word(r->d[2], (uint16_t)(rd16(m, a2) + 1u));
        push_long(m, r, 0x000AD22Au);
        rc = sPb_0AE0BE(m, r); if (rc < 0) return rc;
        push_long(m, r, 0x000AD230u);
        rc = sPb_0ADFE2_or_F4(m, r, 0u, 0x000ADFEAu); if (rc < 0) return rc;
    }
    r->a[7] += 4u;                                  /* 0x0AD230 rts */

    /* 0x0ACFEA bsr.w $ad240 */
    push_long(m, r, 0x000ACFEEu);
    a2 = 0x000AD2C6u + (uint32_t)(int32_t)(int16_t)(uint16_t)(idx << 1);
    r->a[2] = a2;
    if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {
        d0w = 0x0058u;
        if (rd16(m, 0x0041F76Eu) == 1u) d0w = (uint16_t)(d0w + 0x48u);
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], 0x00C6u);
        r->d[2] = set_word(r->d[2], rd16(m, a2));
        push_long(m, r, 0x000AD294u);
        rc = sPb_0AE0BE(m, r); if (rc < 0) return rc;
        push_long(m, r, 0x000AD29Au);
        rc = sPb_0ADFE2_or_F4(m, r, 0u, 0x000ADFEAu); if (rc < 0) return rc;
    } else {
        d0w = 0x0018u;
        if (rd16(m, 0x0041F76Eu) == 1u) d0w = (uint16_t)(d0w + 0x48u);
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], 0x00C6u);
        r->d[2] = set_word(r->d[2], (uint16_t)(rd16(m, a2) + 1u));
        push_long(m, r, 0x000AD2BEu);
        rc = sPb_0AE0BE(m, r); if (rc < 0) return rc;
        push_long(m, r, 0x000AD2C4u);
        rc = sPb_0ADFE2_or_F4(m, r, 0u, 0x000ADFEAu); if (rc < 0) return rc;
    }
    r->a[7] += 4u;                                  /* 0x0AD2C4 rts */

    r->a[0] = rd32(m, r->a[7] + 0u);                /* 0x0ACFEE movem.l (a7)+,a0-a4 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp + 4u;                              /* 0x0ACFF2 rts */
    return 0;
}

/* ROM 0x0AD0EC: draw launcher aiming arrow at player angle. */
static int sPb_0AD0EC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    int8_t ang = (int8_t)rd8(m, r->a[0] + 0x10u);
    uint16_t d0w, d3w;
    int rc;

    r->a[7] = sp - 20u;                             /* 0x0AD0EC movem.l a0-a4,-(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    wr32(m, r->a[7] + 16u, r->a[4]);

    if (ang >= 0) {
        d3w = (uint16_t)(int16_t)ang;
        r->d[3] = set_word(r->d[3], d3w);
        r->d[2] = set_word(r->d[2], 0x001Eu);
        push_long(m, r, 0x000AD102u);
        rc = sPb_0AE092(m, r); if (rc < 0) return rc;
        d0w = (rd16(m, 0x0041F76Eu) == 1u) ? 0x0070u : 0x0028u;
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], 0x0096u);
        push_long(m, r, 0x000AD11Eu);
        rc = sPb_0ADFE2_or_F4(m, r, 0u, 0x000ADFEAu); if (rc < 0) return rc;
    } else {
        d3w = (uint16_t)(int16_t)(int8_t)(-(int8_t)ang);
        r->d[3] = set_word(r->d[3], d3w);
        r->d[2] = set_word(r->d[2], 0x001Eu);
        push_long(m, r, 0x000AD12Eu);
        rc = sPb_0AE092(m, r); if (rc < 0) return rc;
        d0w = (rd16(m, 0x0041F76Eu) == 1u) ? 0x0070u : 0x0028u;
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], 0x0096u);
        push_long(m, r, 0x000AD14Au);
        rc = sPb_0ADFE2_or_F4(m, r, 1u, 0x000ADFFEu); if (rc < 0) return rc;
    }

    r->a[0] = rd32(m, r->a[7] + 0u);                /* 0x0AD14A movem.l (a7)+,a0-a4 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp + 4u;                              /* 0x0AD14E rts */
    return 0;
}

/* ROM 0x0AC052: draw ceiling tiles / handle crush when ceiling reaches board. */
static int sPb_0AE0E8(const f3mem_t *m, f3regs_t *r);

static int sPb_0AC052(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t d0w;
    uint32_t a0;
    int rc;

    r->a[7] = sp - 20u;                             /* 0x0AC052 movem.l a0-a4,-(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    wr32(m, r->a[7] + 16u, r->a[4]);

    wr16(m, 0x0041F7B4u, rd16(m, r->a[0] + 0x1Au)); /* 0x0AC056 */
    a0 = r->a[4];                                   /* 0x0AC05E */
    d0w = rd16(m, 0x0041F788u);                     /* 0x0AC060 */
    do {                                            /* 0x0AC066..0x0AC178 */
        r->a[7] -= 8u;                              /* 0x0AC066 movem.l d0/a0,-(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, a0);
        r->a[0] = a0;
        if ((rd8(m, a0) & 0x80u) != 0u && rd8(m, a0 + 2u) == 0x20u) {
            uint16_t fe = rd16(m, 0x0041F76Eu);
            if (fe != 0u && fe != 1u && rd8(m, a0 + 5u) == 0u) {
                goto next_tile;
            }
            if (rd16(m, 0x0041F772u) >= 6u && (rd8(m, 0x0041F838u) & 0x01u) == 0u) {
                return -1;
            }
            {
                uint16_t d2w, x, y;
                uint32_t tbl = (rd8(m, a0 + 5u) != 0u) ? 0x000AC1CAu : 0x000AC1ECu;
                uint32_t a1;
                for (;;) {
                    wr8(m, a0 + 6u, (uint8_t)(rd8(m, a0 + 6u) + 1u));
                    d2w = rd8(m, a0 + 6u) >> 1;
                    d2w = rd16(m, tbl + (uint32_t)d2w * 2u);
                    if ((int16_t)d2w >= 0) break;
                    wr8(m, a0 + 6u, 0u);
                }
                r->a[1] = 0x0001F6A6u;
                x = rd16(m, a0 + 0x0Cu);
                y = (uint16_t)(0xFFF8u + rd16(m, a0 + 0x0Eu));
                if ((rd8(m, 0x0041F838u) & 0x01u) == 0u) {
                    if ((rd8(m, 0x0041F838u) & 0x04u) != 0u) {
                        x = (uint16_t)(x - rd16(m, 0x0041F7B4u));
                    } else {
                        x = (uint16_t)(x + rd16(m, 0x0041F7B4u));
                    }
                }
                r->d[0] = set_word(r->d[0], x);
                r->d[1] = set_word(r->d[1], y);
                r->d[2] = set_word(r->d[2], d2w);
                push_long(m, r, 0x000AC120u);
                rc = sPb_0ADFE2_or_F4(m, r, 0u, 0x000ADFEAu); if (rc < 0) return rc;

                {
                    uint16_t idx = 0u;
                    if (rd16(m, 0x0041F76Cu) == 1u && rd16(m, 0x0041F76Eu) != 2u) {
                        idx = (uint16_t)((rd16(m, 0x0041F782u) & 3u) + 1u);
                    }
                    a1 = rd32(m, 0x000AC182u + (uint32_t)idx * 4u);
                }
                r->a[1] = a1;
                d2w = (rd8(m, a0 + 5u) != 0u) ? 0x017Fu : 0x01C0u;
                x = rd16(m, a0 + 0x0Cu);
                y = (uint16_t)(0xFFF8u + rd16(m, a0 + 0x0Eu));
                if ((rd8(m, 0x0041F838u) & 0x01u) == 0u) {
                    if ((rd8(m, 0x0041F838u) & 0x04u) != 0u) {
                        x = (uint16_t)(x - rd16(m, 0x0041F7B4u));
                    } else {
                        x = (uint16_t)(x + rd16(m, 0x0041F7B4u));
                    }
                }
                r->d[0] = set_word(r->d[0], x);
                r->d[1] = set_word(r->d[1], y);
                r->d[2] = set_word(r->d[2], d2w);
                push_long(m, r, 0x000AC16Eu);
                rc = sPb_0ADFE2_or_F4(m, r, 0u, 0x000ADFEAu); if (rc < 0) return rc;
            }
        }
    next_tile:
        r->d[0] = rd32(m, r->a[7] + 0u);
        a0 = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        a0 += 0x10u;
        d0w = (uint16_t)(d0w - 1u);
        r->d[0] = set_word(r->d[0], d0w);
    } while (d0w != 0xFFFFu);
    r->a[0] = a0;

    r->a[0] = rd32(m, r->a[7] + 0u);                /* 0x0AC17C movem.l (a7)+,a0-a4 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp + 4u;                              /* 0x0AC180 rts */
    return 0;
}

/* ROM 0x0AC320: select palette override D2.w for bubble A0. */
static int sPb_0AC320(const f3mem_t *m, f3regs_t *r)
{
    uint8_t t = rd8(m, r->a[0] + 2u);
    uint16_t d2w;

    if (t >= 9u) {
        if (t == 0x21u || t == 0x22u) d2w = 0x019Bu;
        else if (t == 0x24u) d2w = 0x019Au;
        else if (t == 0x23u) d2w = 0x019Cu;
        else d2w = 0x0190u;
    } else if (rd16(m, 0x0041F76Cu) == 1u) {
        d2w = (rd16(m, 0x0041F76Eu) == 2u) ? 0x0176u : 0x0116u;
    } else {
        d2w = 0x0115u;
    }
    r->d[2] = set_word(r->d[2], d2w);
    r->a[7] += 4u;                                  /* 0x0AC38E rts */
    return 0;
}

/* ROM 0x0AC20C: resolve sprite pointer A1 and palette D1.w for grid bubble A0. */
static int sPb_0AC20C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d2w;
    int rc;

    if (rd16(m, 0x0041F76Eu) == 2u) {
        return -1;
    }
    push_long(m, r, r->d[0]);                       /* 0x0AC218 movem.l d0,-(a7) */
    if (rd16(m, 0x0041F76Cu) == 1u) {
        if ((rd8(m, a0 + 1u) & 0x20u) != 0u) {
            d2w = rd8(m, a0 + 2u);
            if (d2w < 9u) {
                d2w = (uint16_t)(d2w - 1u + 0x0098u);
                r->d[2] = set_word(r->d[2], d2w);
                push_long(m, r, 0x000AC24Au);
                rc = sPb_0AE0E8(m, r); if (rc < 0) return rc;
                if ((rd8(m, a0) & 0x04u) != 0u) {
                    wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) & ~0x20u));
                    wr8(m, a0 + 6u, 0u);
                    wr8(m, a0 + 7u, 0u);
                } else {
                    goto after_anim;
                }
            } else {
                goto fallback_type;
            }
        }
        d2w = rd8(m, a0 + 2u);
        if (d2w >= 9u) goto fallback_type;
        d2w = (uint16_t)(d2w + 0x008Fu);
    } else {
        d2w = rd8(m, a0 + 2u);
        if (d2w >= 9u) goto fallback_type;
        d2w = (uint16_t)(d2w + 0x00CFu);
    }
    r->d[2] = set_word(r->d[2], d2w);
    if ((rd8(m, a0 + 1u) & 0x10u) != 0u) {
        push_long(m, r, 0x000AC27Eu);
        rc = sPb_0AE0E8(m, r); if (rc < 0) return rc;
        if ((rd8(m, a0) & 0x04u) != 0u) {
            wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) & ~0x10u));
        }
    } else {
        push_long(m, r, 0x000AC292u);
        rc = sPb_0AE0BE(m, r); if (rc < 0) return rc;
    }
    goto after_anim;

fallback_type:
    d2w = rd8(m, a0 + 2u);
    if (d2w >= 9u) {
        d2w = (d2w >= 0x25u) ? (uint16_t)((uint8_t)(d2w - 0x25u) + 0xD8u) : (uint16_t)(d2w - 0x18u);
    } else {
        d2w = (uint16_t)(d2w - 1u);
    }
    r->d[2] = set_word(r->d[2], d2w);
    push_long(m, r, 0x000AC2D4u);
    rc = sPb_0AE0E8(m, r); if (rc < 0) return rc;

after_anim:
    {
        uint8_t t = rd8(m, a0 + 2u);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | t;
        if (t < 9u || t < 0x30u) {
            if ((rd8(m, a0 + 1u) & 0x01u) != 0u && (rd8(m, 0x0041F84Cu) & 0x02u) != 0u) {
                r->d[2] = set_word(r->d[2], 0x014Fu);
            }
        }
        if (rd16(m, 0x0041F772u) >= 6u) {
            uint16_t fl = rd16(m, 0x0041F7BAu);
            r->d[0] = set_word(r->d[0], fl);
            if ((uint8_t)fl >= rd8(m, a0 + 3u)) {
                push_long(m, r, 0x000AC314u);
                rc = sPb_0AC320(m, r); if (rc < 0) return rc;
            }
        }
    }
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[2] & 0x00FFu); /* 0x0AC314..0x0AC316 */
    r->d[0] = rd32(m, r->a[7]);                     /* 0x0AC31A movem.l (a7)+,d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x0AC31E rts */
    return 0;
}

/* partial 0x0ABDAE: draw ceiling + static board bubbles in A4. */
static int sPb_0ABDAE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t d2w;
    int rc;

    r->a[7] = sp - 20u;                             /* 0x0ABDAE movem.l a0-a4,-(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    wr32(m, r->a[7] + 16u, r->a[4]);

    push_long(m, r, 0x000ABDB6u);                   /* 0x0ABDB2 bsr.w $ac052 */
    rc = sPb_0AC052(m, r);
    if (rc < 0) return rc;

    wr16(m, 0x0041F7B4u, rd16(m, r->a[0] + 0x1Au)); /* 0x0ABDB6 */
    r->a[0] = r->a[4];                              /* 0x0ABDBE */
    d2w = 0x000Eu;                                  /* 0x0ABDC0 */
    for (;;) {
        uint16_t d3w = rd8(m, 0x0041F828u);
        uint16_t d0w;
        r->d[2] = set_word(r->d[2], d2w);
        push_long(m, r, r->d[2]);                   /* 0x0ABDC4 movem.l d2,-(a7) */
        r->d[3] = d3w;
        if (d3w == 0u) {
            r->d[2] = rd32(m, r->a[7]);
            r->a[7] += 4u;
            break;
        }
        d3w = (uint16_t)(d3w - 1u);
        d0w = 0u;
        r->d[3] = set_word(r->d[3], d3w);
        r->d[0] = set_word(r->d[0], d0w);
        do {
            uint8_t fl, ty;
            int drew = 0;
            r->a[7] -= 8u;                          /* 0x0ABDE2 movem.l d3/a0,-(a7) */
            wr32(m, r->a[7] + 0u, r->d[3]);
            wr32(m, r->a[7] + 4u, r->a[0]);
            fl = rd8(m, r->a[0]);
            ty = rd8(m, r->a[0] + 2u);
            if ((fl & 0x80u) != 0u) {
                if (rd16(m, 0x0041F76Cu) != 1u && rd16(m, 0x0041F772u) == 1u) {
                    return -1;
                }
                if (ty != 0u && ty != 0xFFu && ty != 0x20u) {
                    if (rd16(m, 0x0041F772u) >= 6u && (rd8(m, 0x0041F838u) & 0x01u) == 0u &&
                        (uint8_t)rd16(m, 0x0041F7BAu) >= rd8(m, r->a[0] + 3u)) {
                        return -1;
                    }
                    if (rd16(m, 0x0041F76Eu) == 0u || rd16(m, 0x0041F76Eu) == 1u ||
                        rd8(m, r->a[0] + 5u) != 0u) {
                        if (d0w == 0u) {
                            r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x0Cu));
                            r->d[2] = set_word(r->d[2], rd16(m, r->a[0] + 0x0Eu));
                        }
                        r->a[7] -= 8u;              /* 0x0ABFC8 movem.l d1-d2,-(a7) */
                        wr32(m, r->a[7] + 0u, r->d[1]);
                        wr32(m, r->a[7] + 4u, r->d[2]);
                        push_long(m, r, 0x000ABFD0u);
                        rc = sPb_0AC20C(m, r); if (rc < 0) return rc;
                        push_long(m, r, r->a[0]);   /* 0x0ABFD0 */
                        r->a[0] = r->a[1];          /* 0x0ABFD4 */
                        push_long(m, r, r->d[0]);   /* 0x0ABFD6 */
                        push_long(m, r, 0x000ABFE0u);
                        rc = Pb_002C7E(m, r); if (rc < 0) return rc;
                        r->d[0] = rd32(m, r->a[7]);
                        r->a[7] += 4u;
                        d0w = (uint16_t)((uint16_t)r->d[0] + 1u);
                        r->d[0] = set_word(r->d[0], d0w);
                        r->a[0] = rd32(m, r->a[7]);
                        r->a[7] += 4u;
                        r->d[1] = rd32(m, r->a[7] + 0u);
                        r->d[2] = rd32(m, r->a[7] + 4u);
                        r->a[7] += 8u;
                        drew = 1;
                    }
                }
            }
            if (!drew) {                            /* 0x0ABF7A..0x0ABF9E */
                if ((rd16(m, 0x0041F76Eu) == 0u || rd16(m, 0x0041F76Eu) == 1u ||
                     rd8(m, r->a[0] + 5u) != 0u) && d0w != 0u) {
                    uint16_t x = (uint16_t)r->d[1];
                    uint16_t y = (uint16_t)r->d[2];
                    push_long(m, r, 0x000ABF9Cu);   /* 0x0ABF98 bsr.w $ac014 */
                    push_long(m, r, r->a[0]);
                    if ((rd8(m, 0x0041F838u) & 0x01u) == 0u) {
                        if ((rd8(m, 0x0041F838u) & 0x04u) != 0u) {
                            x = (uint16_t)(x - rd16(m, 0x0041F7B4u));
                        } else {
                            x = (uint16_t)(x + rd16(m, 0x0041F7B4u));
                        }
                    }
                    x = (uint16_t)(x + rd16(m, 0x0041F784u));
                    y = (uint16_t)(y + rd16(m, 0x0041F786u));
                    r->d[1] = set_word(r->d[1], x);
                    r->d[2] = set_word(r->d[2], y);
                    push_long(m, r, 0x000AC04Cu);
                    rc = Pb_002C9C(m, r); if (rc < 0) return rc;
                    r->a[0] = rd32(m, r->a[7]);
                    r->a[7] += 4u;
                    r->a[7] += 4u;                  /* 0x0AC050 rts */
                    d0w = 0u;                       /* 0x0ABF9C clr.w d0 */
                    r->d[0] = set_word(r->d[0], d0w);
                }
            }
            r->d[3] = rd32(m, r->a[7] + 0u);
            r->a[0] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;
            r->a[0] += 0x10u;
            d3w = (uint16_t)((uint16_t)r->d[3] - 1u);
            r->d[3] = set_word(r->d[3], d3w);
        } while (d3w != 0xFFFFu);

        if (d0w != 0u) {                            /* 0x0ABFFE */
            uint16_t x = (uint16_t)r->d[1];
            uint16_t y = (uint16_t)r->d[2];
            push_long(m, r, 0x000AC006u);           /* 0x0AC002 bsr.w $ac014 */
            push_long(m, r, r->a[0]);               /* 0x0AC014 movem.l a0,-(a7) */
            if ((rd8(m, 0x0041F838u) & 0x01u) == 0u) {
                if ((rd8(m, 0x0041F838u) & 0x04u) != 0u) {
                    x = (uint16_t)(x - rd16(m, 0x0041F7B4u));
                } else {
                    x = (uint16_t)(x + rd16(m, 0x0041F7B4u));
                }
            }
            x = (uint16_t)(x + rd16(m, 0x0041F784u));
            y = (uint16_t)(y + rd16(m, 0x0041F786u));
            r->d[1] = set_word(r->d[1], x);
            r->d[2] = set_word(r->d[2], y);
            push_long(m, r, 0x000AC04Cu);
            rc = Pb_002C9C(m, r); if (rc < 0) return rc;
            r->a[0] = rd32(m, r->a[7]);
            r->a[7] += 4u;
            r->a[7] += 4u;                          /* 0x0AC050 rts */
        }
        d2w = (uint16_t)rd32(m, r->a[7]);
        r->a[7] += 4u;
        d2w = (uint16_t)(d2w - 1u);
        if (d2w == 0xFFFFu) {
            r->d[2] = set_word(r->d[2], d2w);
            break;
        }
    }

    r->a[0] = rd32(m, r->a[7] + 0u);                /* 0x0AC00E movem.l (a7)+,a0-a4 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp + 4u;                              /* 0x0AC012 rts */
    return 0;
}

/* ROM 0x0AE0E8: step animated sprite frame for bubble/effect A0 from 0x0C80DC table. */
static int sPb_0AE0E8(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2w = (uint16_t)r->d[2];
    uint32_t a1;
    uint16_t pal;
    uint8_t nframes, delay, fr, tm;

    r->a[7] -= 8u;                                  /* 0x0AE0E8 movem.l d0-d1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);

    wr8(m, r->a[0], (uint8_t)(rd8(m, r->a[0]) & ~0x04u)); /* 0x0AE0EC */
    a1 = rd32(m, 0x000C80DCu + (uint32_t)(int32_t)(int16_t)d2w * 4u);
    pal = rd16(m, a1);
    a1 += 2u;
    if (pal == 0xFFFFu) {
        pal = (uint16_t)((uint16_t)rd8(m, r->a[0] + 2u) - 1u + 0x0108u);
    }
    r->d[2] = set_word(r->d[2], pal);

    nframes = rd8(m, a1++);
    if (nframes == 0u) {
        r->d[2] = set_word(r->d[2], 0xFFFFu);
    } else {
        delay = rd8(m, a1++);
        tm = rd8(m, r->a[0] + 7u);
        if (delay != 0u && tm < delay) {
            wr8(m, r->a[0] + 7u, (uint8_t)(tm + 1u));
        } else {
            wr8(m, r->a[0] + 7u, 0u);
            wr8(m, r->a[0] + 6u, (uint8_t)(rd8(m, r->a[0] + 6u) + 1u));
        }
        fr = rd8(m, r->a[0] + 6u);
        if (fr >= nframes) {
            wr8(m, r->a[0] + 7u, 0u);
            wr8(m, r->a[0] + 6u, 0u);
            wr8(m, r->a[0], (uint8_t)(rd8(m, r->a[0]) | 0x04u));
            fr = 0u;
        }
        r->a[1] = rd32(m, a1 + (uint32_t)fr * 4u);
    }
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0ACFB6: draw active and queued launcher bubbles for player A0. */
static int sPb_0ACFB6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0];
    uint8_t b;
    int rc;

    r->a[7] = sp - 20u;                             /* 0x0ACFB6 movem.l a0-a4,-(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    wr32(m, r->a[7] + 16u, r->a[4]);

    if ((rd8(m, a0) & 0x80u) != 0u && ((rd8(m, a0) & 0x08u) != 0u || (rd8(m, a0) & 0x40u) != 0u)) {
        return -1;
    }

    /* 0x0ACFD0 bsr.w $acba2 */
    push_long(m, r, 0x000ACFD4u);
    if (rd16(m, 0x0041F76Eu) == 2u) return -1;
    b = rd8(m, a0 + 0x11u);
    if (b != 0u && b != 0xFFu) {
        uint16_t d2w = b;
        uint16_t x, y;
        r->d[2] = d2w;
        if (d2w >= 9u) {
            d2w = (d2w >= 0x25u) ? (uint16_t)((uint8_t)(d2w - 0x25u) + 0xD8u) : (uint16_t)(d2w - 0x18u);
        } else if (rd16(m, 0x0041F76Cu) == 1u) {
            uint8_t s6 = rd8(m, a0 + 6u), s7 = rd8(m, a0 + 7u);
            d2w = (uint16_t)(d2w + 0x8Fu);
            r->d[2] = set_word(r->d[2], d2w);
            r->a[7] -= 8u;
            wr32(m, r->a[7] + 0u, r->d[0]);
            wr32(m, r->a[7] + 4u, r->d[1]);
            wr8(m, a0 + 6u, rd8(m, a0 + 0x12u));
            wr8(m, a0 + 7u, rd8(m, a0 + 0x13u));
            push_long(m, r, 0x000ACC10u);
            rc = sPb_0AE0E8(m, r); if (rc < 0) return rc;
            wr8(m, a0 + 0x12u, rd8(m, a0 + 6u));
            wr8(m, a0 + 0x13u, rd8(m, a0 + 7u));
            wr8(m, a0 + 6u, s6);
            wr8(m, a0 + 7u, s7);
            r->d[0] = rd32(m, r->a[7] + 0u);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;
            goto draw_next;
        } else {
            d2w = (uint16_t)(d2w - 1u);
        }
        r->d[2] = set_word(r->d[2], d2w);
        {
            uint8_t s6 = rd8(m, a0 + 6u), s7 = rd8(m, a0 + 7u);
            r->a[7] -= 8u;
            wr32(m, r->a[7] + 0u, r->d[0]);
            wr32(m, r->a[7] + 4u, r->d[1]);
            wr8(m, a0 + 6u, rd8(m, a0 + 0x12u));
            wr8(m, a0 + 7u, rd8(m, a0 + 0x13u));
            push_long(m, r, 0x000ACC4Cu);
            rc = sPb_0AE0E8(m, r); if (rc < 0) return rc;
            wr8(m, a0 + 0x12u, rd8(m, a0 + 6u));
            wr8(m, a0 + 0x13u, rd8(m, a0 + 7u));
            wr8(m, a0 + 6u, s6);
            wr8(m, a0 + 7u, s7);
            r->d[0] = rd32(m, r->a[7] + 0u);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;
        }
    draw_next:
        if ((rd8(m, 0x0041F838u) & 0x01u) != 0u) {  /* 0x0ACC64..0x0ACC84 */
            uint8_t saved_t = rd8(m, a0 + 2u);
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | saved_t;
            push_long(m, r, r->d[0]);
            wr8(m, a0 + 2u, rd8(m, a0 + 0x11u));
            push_long(m, r, 0x000ACC80u);
            rc = sPb_0AC320(m, r); if (rc < 0) return rc;
            r->d[0] = rd32(m, r->a[7]);
            r->a[7] += 4u;
            wr8(m, a0 + 2u, (uint8_t)r->d[0]);
        }
        x = ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) ? 0x0060u : 0x0020u;
        if (rd16(m, 0x0041F76Eu) == 1u) x = (uint16_t)(x + 0x48u);
        y = 0x00BEu;
        r->d[0] = set_word(r->d[0], x);
        r->d[1] = set_word(r->d[1], y);
        push_long(m, r, 0x000AC9C6u);
        rc = sPb_0ADFE2_or_F4(m, r, 0u, 0x000ADFEAu); if (rc < 0) return rc;
    }
    r->a[7] += 4u;                                  /* 0x0AC9C6 rts */

    r->a[0] = rd32(m, r->a[7] + 0u);                /* 0x0ACFD4 movem.l (a7)+,a0-a4 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp + 4u;                              /* 0x0ACFD8 rts */
    return 0;
}

/* ROM 0x0ABBF2: update player character animation state and emit character sprite via 0x0AE492. */
static int sPb_0ABBF2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint8_t st = rd8(m, a0 + 0x56u);
    uint8_t s6, s7;
    uint32_t a2;
    uint8_t d3b, nfr, dly;
    uint32_t a1;
    uint16_t pal;
    int rc;

    r->d[2] = st;                                   /* 0x0ABBF2..0x0ABBF4 */
    if (st != rd8(m, a0 + 0x57u)) {                 /* 0x0ABBF8..0x0ABBFC */
        if (rd8(m, a0 + 0x3Fu) == 5u && st >= 2u && st < 5u) {
            wr8(m, 0x0041F841u, (uint8_t)(rd8(m, 0x0041F841u) & ~0x01u));
            wr8(m, a0 + 0xC8u, 0u);
            wr8(m, a0 + 0xC9u, 0u);
            wr8(m, a0 + 0xCAu, 0u);
        }
        wr8(m, a0 + 0x57u, st);
        wr8(m, a0 + 0x58u, 0u);
        wr8(m, a0 + 0x59u, 0u);
        wr8(m, a0 + 0x5Cu, 0u);
        wr8(m, a0 + 0x5Du, 0u);
        wr8(m, a0 + 0xC4u, 0u);
        wr8(m, a0 + 0xC5u, 0u);
        wr8(m, a0 + 0xC6u, 0u);
        wr8(m, a0 + 0xC7u, 0u);
    }

    s6 = rd8(m, a0 + 6u);                           /* 0x0ABC4E */
    s7 = rd8(m, a0 + 7u);                           /* 0x0ABC52 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | s6;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | s7;
    wr8(m, a0 + 6u, rd8(m, a0 + 0x58u));            /* 0x0ABC56 */
    wr8(m, a0 + 7u, rd8(m, a0 + 0x59u));            /* 0x0ABC5C */

    /* 0x0ABC62 jsr $ae492.l */
    push_long(m, r, 0x000ABC68u);
    r->a[7] -= 16u;                                 /* 0x0AE492 movem.l d0-d2/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    /* 0x0AE496 bsr.w $ae15c */
    push_long(m, r, 0x000AE49Au);
    push_long(m, r, r->a[1]);
    {
        uint16_t ch = rd8(m, a0 + 0x3Fu);
        uint16_t idx = (uint16_t)((ch * 0x14u) + ((uint16_t)rd8(m, a0 + 0x56u) << 1));
        uint32_t tbl = ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) ? 0x000AE23Au :
                       ((rd16(m, 0x0041F76Cu) == 3u && rd8(m, 0x0041F87Cu) == 1u) ||
                        (rd16(m, 0x0041F76Cu) != 3u && rd8(m, 0x0041F85Eu) == 1u)) ? 0x000AE3CAu : 0x000AE302u;
        uint16_t sfx = rd16(m, tbl + idx);
        wr16(m, a0 + 0x8Au, sfx);
        if (sfx != 0xFFFFu) {
            if (sfx != rd16(m, a0 + 0x8Cu)) {
                push_word(m, r, sfx);
                push_long(m, r, 0x000AE228u);
                rc = Pb_003C72(m, r); if (rc < 0) return rc;
                r->a[7] += 2u;
                wr16(m, a0 + 0x8Cu, sfx);
            }
        } else {
            wr16(m, a0 + 0x8Cu, sfx);
        }
    }
    r->a[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x0AE238 rts */

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0AE49A movem.l (a7)+,d0-d2/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;

    r->a[7] -= 8u;                                  /* 0x0AE49E movem.l d0-d1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);

    for (;;) {
        wr8(m, a0, (uint8_t)(rd8(m, a0) & ~0x04u)); /* 0x0AE4A2 */
        a2 = rd32(m, 0x000AF594u + (uint32_t)rd8(m, a0 + 0x3Fu) * 4u); /* 0x0AE4AC */
        a2 = rd32(m, a2);                           /* 0x0AE4B4 */
        d3b = rd8(m, a2 + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[2]); /* 0x0AE4B8 */
        if (d3b != 0xFFu) break;
        wr8(m, a0 + 0x56u, 0u);
        r->d[2] &= 0xFFFF0000u;
        wr8(m, a0 + 7u, 0u);
        wr8(m, a0 + 6u, 0u);
    }
    a1 = rd32(m, 0x000C80DCu + (uint32_t)d3b * 4u); /* 0x0AE4D2..0x0AE4D8 */
    pal = rd16(m, a1);                              /* 0x0AE4DC */
    a1 += 2u;
    if (pal == 0xFFFFu) {
        pal = (uint16_t)((uint16_t)rd8(m, a0 + 2u) - 1u + 0x0108u);
    }
    r->d[2] = set_word(r->d[2], pal);
    nfr = rd8(m, a1++);                             /* 0x0AE4EE */
    if (nfr == 0u) {
        r->d[2] = set_word(r->d[2], 0xFFFFu);
    } else {
        dly = rd8(m, a1++);                         /* 0x0AE4F4 */
        if (dly == 0xB0u) {                         /* 0x0AE94E..0x0AEAA0 */
            uint32_t seq_a2 = rd32(m, a1);
            uint32_t seq_a1 = a1 + 4u;
            uint32_t cur;
            uint16_t d4w, d5w, cx, cy, pal2;
            uint8_t prio;
            int8_t ox, oy;

            for (;;) {
                uint8_t idx = rd8(m, a0 + 6u);
                uint8_t cmd;
                cur = seq_a1 + (uint32_t)idx * 4u;
                cmd = rd8(m, cur);
                if (cmd == 0xFFu) {
                    wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x04u));
                    wr8(m, a0 + 7u, 0u);
                    wr8(m, a0 + 6u, 0u);
                    break;
                } else if (cmd == 0xFEu) {
                    wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x04u));
                    r->d[2] = set_word(r->d[2], 0xFFFFu);
                    goto after_anim_draw;
                } else if (cmd == 0xFDu) {
                    idx = (uint8_t)(idx - 1u);
                    cur = seq_a1 + (uint32_t)idx * 4u;
                    wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x04u));
                    goto exec_frame;
                } else if (cmd >= 0x80u) {
                    wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x04u));
                    wr8(m, a0 + 6u, (uint8_t)(idx - (cmd & 0x0Fu)));
                } else {
                    uint8_t dur = rd8(m, cur + 1u);
                    if (rd8(m, a0 + 7u) >= dur) {
                        wr8(m, a0 + 7u, 0u);
                        wr8(m, a0 + 6u, (uint8_t)(idx + 1u));
                    } else {
                        wr8(m, a0 + 7u, (uint8_t)(rd8(m, a0 + 7u) + 1u));
                        break;
                    }
                }
            }
            cur = seq_a1 + (uint32_t)rd8(m, a0 + 6u) * 4u;
        exec_frame:
            ox = (int8_t)rd8(m, cur + 2u);
            oy = (int8_t)rd8(m, cur + 3u);
            wr16(m, 0x0041F7CAu, (uint16_t)(int16_t)ox);
            wr16(m, 0x0041F7CCu, (uint16_t)(int16_t)oy);
            {
                uint32_t fptr;
                r->d[0] = 0u;                       /* 0x0AEA0E moveq #$0,d0 */
                fptr = rd32(m, seq_a2 + (uint32_t)rd8(m, cur) * 4u);
                d4w = rd16(m, fptr); fptr += 2u;
                wr16(m, 0x0041F7D4u, rd16(m, fptr)); fptr += 2u;
                r->a[1] = rd32(m, fptr); fptr += 4u;
                seq_a2 = fptr;
            }
            /* 0x0AEA24 bsr.w $af15e */
            push_long(m, r, seq_a2);
            push_long(m, r, 0x000AEA28u);
            r->d[3] = 0u;                           /* 0x0AF15E moveq #$0,d3 */
            {
                uint32_t ca2 = rd32(m, 0x000AF594u + (uint32_t)rd8(m, a0 + 0x3Fu) * 4u);
                if ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) return -1;
                prio = 1u;
                cx = rd16(m, ca2 + 0x0Au);
                cy = rd16(m, ca2 + 8u);
                pal2 = rd16(m, ca2 + 4u);
                if (rd16(m, 0x0041F76Eu) == 1u) cx = (uint16_t)(cx + 0x48u);
                if (rd8(m, a0 + 0x3Fu) == 8u) return -1;
                r->a[7] += 4u;
            }
            seq_a2 = rd32(m, r->a[7]);
            r->a[7] += 4u;

            if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {
                cx = (uint16_t)(cx - rd16(m, 0x0041F7CAu));
            } else {
                cx = (uint16_t)(cx + rd16(m, 0x0041F7CAu));
            }
            cy = (uint16_t)(cy + rd16(m, 0x0041F7CCu));
            wr16(m, a0 + 0xC0u, cx);
            wr16(m, a0 + 0xC2u, cy);
            r->d[0] = set_word(r->d[0], cx);
            r->d[1] = set_word(r->d[1], cy);
            r->d[2] = set_word(r->d[2], pal2);
            r->d[3] = (r->d[3] & 0xFFFFFF00u) | prio;
            r->d[4] = set_word(r->d[4], d4w);
            d5w = 0u;
            r->d[5] = set_word(r->d[5], d5w);

            for (;;) {
                uint8_t p = prio;
                r->a[7] -= 24u;                     /* 0x0AEA54 movem.l d0-d4/a2,-(a7) */
                wr32(m, r->a[7] + 0u, r->d[0]);
                wr32(m, r->a[7] + 4u, r->d[1]);
                wr32(m, r->a[7] + 8u, r->d[2]);
                wr32(m, r->a[7] + 12u, r->d[3]);
                wr32(m, r->a[7] + 16u, r->d[4]);
                wr32(m, r->a[7] + 20u, seq_a2);
                if ((uint8_t)d5w >= 2u) {
                    p = 0u;
                } else {
                    p = (uint8_t)((p + (uint8_t)d5w) & 1u);
                }
                r->d[3] = (r->d[3] & 0xFFFFFF00u) | p;
                push_long(m, r, 0x000AEA6Cu);       /* 0x0AEA68 bsr.w $ae004 */
                push_long(m, r, 0x000AE008u);       /* 0x0AE004 bsr.w $adf38 */
                if (rd16(m, 0x0041F76Eu) == 2u) return -1;
                r->a[7] += 4u;
                r->a[7] -= 16u;
                wr32(m, r->a[7] + 0u, r->d[0]);
                wr32(m, r->a[7] + 4u, r->d[1]);
                wr32(m, r->a[7] + 8u, r->d[2]);
                wr32(m, r->a[7] + 12u, r->d[3]);
                {
                    uint16_t sx = (uint16_t)((uint16_t)r->d[0] + rd16(m, 0x0041F784u));
                    uint16_t sy = (uint16_t)((uint16_t)r->d[1] + rd16(m, 0x0041F786u));
                    uint16_t sp2 = (uint16_t)r->d[2];
                    r->d[0] = set_word(r->d[0], sx);
                    r->d[1] = set_word(r->d[1], sy);
                    push_word(m, r, p);
                    push_word(m, r, sp2);
                    push_word(m, r, sy);
                    push_word(m, r, sx);
                    push_word(m, r, 0u);
                    push_long(m, r, r->a[1]);
                    push_long(m, r, 0x000AE02Cu);
                    rc = Pb_002A70(m, r); if (rc < 0) return rc;
                    r->a[7] += 14u;
                }
                r->d[0] = rd32(m, r->a[7] + 0u);
                r->d[1] = rd32(m, r->a[7] + 4u);
                r->d[2] = rd32(m, r->a[7] + 8u);
                r->d[3] = rd32(m, r->a[7] + 12u);
                r->a[7] += 16u;
                r->a[7] += 4u;                      /* 0x0AE034 rts */
                r->d[0] = rd32(m, r->a[7] + 0u);    /* 0x0AEA6C movem.l (a7)+,d0-d4/a2 */
                r->d[1] = rd32(m, r->a[7] + 4u);
                r->d[2] = rd32(m, r->a[7] + 8u);
                r->d[3] = rd32(m, r->a[7] + 12u);
                r->d[4] = rd32(m, r->a[7] + 16u);
                seq_a2 = rd32(m, r->a[7] + 20u);
                r->a[7] += 24u;
                r->a[2] = seq_a2;
                if (d4w == 0u) break;
                d4w = (uint16_t)(d4w - 1u);
                r->d[4] = set_word(r->d[4], d4w);
                if (prio != 0u) {
                    seq_a2 += 2u;
                    cx = (uint16_t)((uint16_t)r->d[0] + rd16(m, seq_a2));
                    seq_a2 += 2u;
                } else {
                    cx = (uint16_t)((uint16_t)r->d[0] + rd16(m, seq_a2));
                    seq_a2 += 4u;
                }
                if (rd16(m, 0x0041F7D4u) != 0u) {
                    r->d[2] = set_word(r->d[2], rd16(m, 0x0041F7D4u));
                }
                cy = (uint16_t)((uint16_t)r->d[1] + rd16(m, seq_a2));
                seq_a2 += 2u;
                d5w = rd16(m, seq_a2); seq_a2 += 2u;
                r->a[1] = rd32(m, seq_a2); seq_a2 += 4u;
                r->d[0] = set_word(r->d[0], cx);
                r->d[1] = set_word(r->d[1], cy);
                r->d[5] = set_word(r->d[5], d5w);
                r->a[2] = seq_a2;
            }
            goto after_anim_draw;
        }
        if (dly == 0x80u) {
            uint32_t seq_a2 = rd32(m, a1);
            uint32_t cur_a1 = a1 + 4u;
            if (rd8(m, a0 + 0x3Fu) == 7u && rd8(m, a0 + 0x56u) >= 2u && rd8(m, a0 + 0x56u) < 5u && rd8(m, a0 + 6u) >= 7u) {
                return -1;
            }
            r->a[2] = seq_a2;
            push_long(m, r, cur_a1);
            for (;;) {
                uint32_t cur = cur_a1 + (uint32_t)rd8(m, a0 + 6u) * 2u;
                uint8_t cmd = rd8(m, cur);
                if (cmd == 0xFFu) {
                    wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x04u));
                    wr8(m, a0 + 7u, 0u);
                    wr8(m, a0 + 6u, 0u);
                    if (rd8(m, a0 + 0x3Fu) == 7u && rd8(m, a0 + 0x56u) == 6u) {
                        wr8(m, a0 + 6u, 5u);
                    }
                    cur_a1 = rd32(m, r->a[7]);
                    r->a[7] += 4u;
                    cur_a1 += (uint32_t)rd8(m, a0 + 6u) * 2u;
                    break;
                } else if (cmd == 0xFEu) {
                    return -1;
                } else if (cmd == 0xFDu) {
                    cur_a1 = rd32(m, r->a[7]);
                    r->a[7] += 4u;
                    cur_a1 += (uint32_t)((uint16_t)rd8(m, a0 + 6u) - 1u) * 2u;
                    wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x04u));
                    break;
                } else if (cmd >= 0x80u) {
                    wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x04u));
                    wr8(m, a0 + 6u, (uint8_t)(rd8(m, a0 + 6u) - (cmd & 0x0Fu)));
                    cur_a1 = rd32(m, r->a[7]);
                    r->a[7] += 4u;
                    push_long(m, r, cur_a1);
                } else {
                    uint8_t lim = rd8(m, cur + 1u);
                    if (rd8(m, a0 + 7u) >= lim) {
                        wr8(m, a0 + 7u, 0u);
                        wr8(m, a0 + 6u, (uint8_t)(rd8(m, a0 + 6u) + 1u));
                        cur_a1 = rd32(m, r->a[7]);
                        r->a[7] += 4u;
                        push_long(m, r, cur_a1);
                    } else {
                        wr8(m, a0 + 7u, (uint8_t)(rd8(m, a0 + 7u) + 1u));
                        cur_a1 = rd32(m, r->a[7]);
                        r->a[7] += 4u;
                        cur_a1 += (uint32_t)rd8(m, a0 + 6u) * 2u;
                        break;
                    }
                }
            }
            r->d[1] = (uint32_t)(rd8(m, a0 + 6u) << 1);
            r->d[0] = (uint32_t)rd8(m, cur_a1);
            r->a[1] = rd32(m, seq_a2 + r->d[0] * 4u);
            push_long(m, r, 0x000AE726u);
            r->d[3] = 0u;
            {
                uint32_t ca2 = rd32(m, 0x000AF594u + (uint32_t)rd8(m, a0 + 0x3Fu) * 4u);
                uint8_t prio;
                uint16_t cx, cy;
                if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {
                    prio = 1u;
                    cx = rd16(m, ca2 + 0x0Au);
                    cy = rd16(m, ca2 + 8u);
                    r->d[2] = set_word(r->d[2], rd16(m, ca2 + 4u));
                    if (rd16(m, 0x0041F76Eu) == 1u) cx = (uint16_t)(cx + 0x48u);
                } else {
                    return -1;
                }
                if (rd8(m, a0 + 0x3Fu) == 8u) return -1;
                r->d[0] = set_word(r->d[0], cx);
                r->d[1] = set_word(r->d[1], cy);
                r->d[3] = (r->d[3] & 0xFFFFFF00u) | prio;
                r->a[2] = ca2;
                r->a[7] += 4u;
            }
            wr16(m, a0 + 0xC0u, (uint16_t)r->d[0]);
            wr16(m, a0 + 0xC2u, (uint16_t)r->d[1]);
            push_long(m, r, 0x000AE732u);
            push_long(m, r, 0x000AE008u);
            if (rd16(m, 0x0041F76Eu) == 2u) return -1;
            r->a[7] += 4u;
            r->a[7] -= 16u;
            wr32(m, r->a[7] + 0u, r->d[0]);
            wr32(m, r->a[7] + 4u, r->d[1]);
            wr32(m, r->a[7] + 8u, r->d[2]);
            wr32(m, r->a[7] + 12u, r->d[3]);
            {
                uint16_t d0w = (uint16_t)((uint16_t)r->d[0] + rd16(m, 0x0041F784u));
                uint16_t d1w = (uint16_t)((uint16_t)r->d[1] + rd16(m, 0x0041F786u));
                uint16_t d2w = (uint16_t)r->d[2];
                r->d[0] = set_word(r->d[0], d0w);
                r->d[1] = set_word(r->d[1], d1w);
                push_word(m, r, (uint16_t)r->d[3]);
                push_word(m, r, d2w);
                push_word(m, r, d1w);
                push_word(m, r, d0w);
                push_word(m, r, 0u);
                push_long(m, r, r->a[1]);
                push_long(m, r, 0x000AE02Cu);
                rc = Pb_002A70(m, r); if (rc < 0) return rc;
                r->a[7] += 14u;
            }
            r->d[0] = rd32(m, r->a[7] + 0u);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->d[3] = rd32(m, r->a[7] + 12u);
            r->a[7] += 16u;
            r->a[7] += 4u;
            goto after_anim_draw;
        }
        if (dly >= 0x80u && (dly & 0x0Fu) == 0u && dly <= 0xF0u) return -1;
        if (dly != 0u && rd8(m, a0 + 7u) < dly) {
            wr8(m, a0 + 7u, (uint8_t)(rd8(m, a0 + 7u) + 1u));
        } else {
            wr8(m, a0 + 7u, 0u);
            wr8(m, a0 + 6u, (uint8_t)(rd8(m, a0 + 6u) + 1u));
        }
        if (rd8(m, a0 + 6u) >= nfr) {
            wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x04u));
            wr8(m, a0 + 7u, 0u);
            wr8(m, a0 + 6u, 0u);
        }
        r->a[1] = rd32(m, a1 + (uint32_t)rd8(m, a0 + 6u) * 4u); /* 0x0AE56C */
        /* 0x0AE570 bsr.w $af15e */
        push_long(m, r, 0x000AE574u);
        r->d[3] = 0u;                               /* 0x0AF15E moveq #$0,d3 */
        {
            uint32_t ca2 = rd32(m, 0x000AF594u + (uint32_t)rd8(m, a0 + 0x3Fu) * 4u);
            uint8_t prio;
            uint16_t cx, cy;
            if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {
                prio = 1u;
                cx = rd16(m, ca2 + 0x0Au);
                cy = rd16(m, ca2 + 8u);
                r->d[2] = set_word(r->d[2], rd16(m, ca2 + 4u));
                if (rd16(m, 0x0041F76Eu) == 1u) cx = (uint16_t)(cx + 0x48u);
            } else {
                return -1;
            }
            if (rd8(m, a0 + 0x3Fu) == 8u) return -1;
            r->d[0] = set_word(r->d[0], cx);
            r->d[1] = set_word(r->d[1], cy);
            r->d[3] = (r->d[3] & 0xFFFFFF00u) | prio;
            r->a[2] = ca2;
            r->a[7] += 4u;                          /* 0x0AF2C2 rts */

            r->a[7] -= 16u;                         /* 0x0AE574 movem.l d0-d3,-(a7) */
            wr32(m, r->a[7] + 0u, r->d[0]);
            wr32(m, r->a[7] + 4u, r->d[1]);
            wr32(m, r->a[7] + 8u, r->d[2]);
            wr32(m, r->a[7] + 12u, r->d[3]);
            push_long(m, r, 0x000AE57Cu);           /* 0x0AE578 bsr.w $ae004 */
            push_long(m, r, 0x000AE008u);           /* 0x0AE004 bsr.w $adf38 */
            if (rd16(m, 0x0041F76Eu) == 2u) return -1;
            r->a[7] += 4u;                          /* 0x0ADF8C rts */
            r->a[7] -= 16u;                         /* 0x0AE008 movem.l d0-d3,-(a7) */
            wr32(m, r->a[7] + 0u, r->d[0]);
            wr32(m, r->a[7] + 4u, r->d[1]);
            wr32(m, r->a[7] + 8u, r->d[2]);
            wr32(m, r->a[7] + 12u, r->d[3]);
            {
                uint16_t d0w = (uint16_t)((uint16_t)r->d[0] + rd16(m, 0x0041F784u));
                uint16_t d1w = (uint16_t)((uint16_t)r->d[1] + rd16(m, 0x0041F786u));
                uint16_t d2w = (uint16_t)r->d[2];
                r->d[0] = set_word(r->d[0], d0w);
                r->d[1] = set_word(r->d[1], d1w);
                push_word(m, r, (uint16_t)r->d[3]);
                push_word(m, r, d2w);
                push_word(m, r, d1w);
                push_word(m, r, d0w);
                push_word(m, r, 0u);
                push_long(m, r, r->a[1]);
                push_long(m, r, 0x000AE02Cu);
                rc = Pb_002A70(m, r); if (rc < 0) return rc;
                r->a[7] += 14u;
            }
            r->d[0] = rd32(m, r->a[7] + 0u);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->d[3] = rd32(m, r->a[7] + 12u);
            r->a[7] += 16u;
            r->a[7] += 4u;                          /* 0x0AE034 rts */
            r->d[0] = rd32(m, r->a[7] + 0u);        /* 0x0AE57C movem.l (a7)+,d0-d3 */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->d[3] = rd32(m, r->a[7] + 12u);
            r->a[7] += 16u;
        }
    }

    /* 0x0AE586 bsr.w $af6d4 */
    after_anim_draw:
    if (rd8(m, a0 + 0x3Fu) == 5u) return -1;
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                  /* 0x0AE58E rts */

    wr8(m, a0 + 0x58u, rd8(m, a0 + 6u));
    wr8(m, a0 + 0x59u, rd8(m, a0 + 7u));
    wr8(m, a0 + 6u, s6);
    wr8(m, a0 + 7u, s7);
    if ((rd8(m, a0) & 0x04u) != 0u && st != 8u && st != 9u && st != 0x0Au) {
        if ((rd8(m, 0x0041F83Eu) & 0x02u) != 0u) {
            wr8(m, a0 + 0x56u, 7u);
        } else if (rd16(m, 0x0041F76Cu) == 1u) {
            wr8(m, a0 + 0x56u, 1u);
        } else {
            return -1;
        }
    }
    r->a[7] += 4u;                                  /* 0x0ABCE4 rts */
    return 0;
}

/* ROM 0x0A8F18: render playfield, characters, bubbles, and overlays. */
static int sPb_0A8F18(const f3mem_t *m, f3regs_t *r)
{
    uint16_t state = rd16(m, 0x0041F772u);
    int rc;

    if (state == 1u || state == 2u) {
        return -1;
    }
    push_long(m, r, 0x000A8F30u);                   /* 0x0A8F2C bsr.w $a9216 */
    rc = sPb_0A9216(m, r); if (rc < 0) return rc;
    push_long(m, r, 0x000A8F36u);                   /* 0x0A8F30 jsr $acfda.l */
    rc = sPb_0ACFDA(m, r); if (rc < 0) return rc;
    push_long(m, r, 0x000A8F3Au);                   /* 0x0A8F36 bsr.w $ad0ec */
    rc = sPb_0AD0EC(m, r); if (rc < 0) return rc;
    /* 0x0A8F3A jsr $abce6.l (returns immediately when state != 2) */
    if (state == 2u) return -1;
    /* 0x0A8F40 jsr $b497a.l (returns immediately when state != 1 && != 2 && 40afe4 == 0) */
    if ((rd8(m, 0x0041F838u) & 0x80u) != 0u && rd8(m, 0x0040AFE4u) != 0u) return -1;
    push_long(m, r, 0x000A8F4Cu);                   /* 0x0A8F46 jsr $abdae.l */
    rc = sPb_0ABDAE(m, r); if (rc < 0) return rc;
    /* 0x0A8F4C jsr $acd18.l (returns immediately when 41F7B2 == 0) */
    if (rd16(m, 0x0041F7B2u) != 0u) return -1;
    push_long(m, r, 0x000A8F58u);                   /* 0x0A8F52 jsr $acfb6.l */
    rc = sPb_0ACFB6(m, r); if (rc < 0) return rc;
    /* 0x0A8F58 jsr $ad2d4.l (returns immediately when 41F76E != 2) */
    if (rd16(m, 0x0041F76Eu) == 2u) return -1;
    push_long(m, r, 0x000A8F64u);                   /* 0x0A8F5E jsr $abbf2.l */
    rc = sPb_0ABBF2(m, r); if (rc < 0) return rc;
    /* 0x0A8F64 jsr $ad526.l (returns immediately when 41F76E != 2) */
    if (rd16(m, 0x0041F76Eu) == 2u) return -1;
    /* 0x0A8F6A jsr $afa34.l (returns immediately when 3f(a0) != 5 or 41F841 bit 0 == 0) */
    if (rd8(m, r->a[0] + 0x3Fu) == 5u && (rd8(m, 0x0041F841u) & 0x01u) != 0u) return -1;
    /* 0x0A8F70 jsr $a9f80.l (returns immediately on state 0x0A when 41F76C==1 and 41F83E bit 7==0) */
    if (rd16(m, 0x0041F76Cu) != 1u || (rd8(m, 0x0041F83Eu) & 0x80u) != 0u) return -1;

    r->a[7] += 4u;                                  /* 0x0A8F76 rts */
    return 0;
}

/* ROM 0x0B462E: accumulate score/clear pending-score queue and process bonus items via 0x0B1CB0. */
static int sPb_0B462E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0];
    uint32_t a2;
    uint8_t d0b;

    r->a[7] = sp - 36u;                             /* 0x0B462E movem.l d0-d3/a0-a4,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->a[0]);
    wr32(m, r->a[7] + 20u, r->a[1]);
    wr32(m, r->a[7] + 24u, r->a[2]);
    wr32(m, r->a[7] + 28u, r->a[3]);
    wr32(m, r->a[7] + 32u, r->a[4]);

    wr32(m, a0 + 0x7Cu, 0u);                        /* 0x0B4632 */
    wr32(m, 0x0041F6A8u, 0u);                       /* 0x0B463C */
    if ((rd8(m, 0x0041F838u) & 0x08u) == 0u && rd16(m, a0 + 0x3Cu) != 0u) {
        return -1;
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0B4746 movem.l (a7)+,d0-d3/a0-a4 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[0] = rd32(m, r->a[7] + 16u);
    r->a[1] = rd32(m, r->a[7] + 20u);
    r->a[2] = rd32(m, r->a[7] + 24u);
    r->a[3] = rd32(m, r->a[7] + 28u);
    r->a[4] = rd32(m, r->a[7] + 32u);
    r->a[7] = sp;

    /* 0x0B474A jsr $b1cb0.l */
    push_long(m, r, 0x000B4750u);
    r->a[7] -= 20u;                                 /* 0x0B1CB0 movem.l a0-a4,-(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    wr32(m, r->a[7] + 16u, r->a[4]);
    a2 = ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) ? 0x0041F6CCu : 0x0041F70Cu;
    for (d0b = 0u; d0b < 8u; d0b++) {
        if (rd32(m, a2) != 0u || rd32(m, a2 + 4u) != 0u) {
            return -1;
        }
        a2 += 8u;
    }
    r->a[0] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->a[7] += 4u;                                  /* 0x0B1CEA rts */

    r->a[7] += 4u;                                  /* 0x0B4750 rts */
    return 0;
}

/* ROM 0x0A9326: map ASCII char D0.b + font D1.b to sprite pointer A1. */
static int sPb_0A9326(const f3mem_t *m, f3regs_t *r)
{
    uint8_t d0b = (uint8_t)r->d[0];
    uint8_t d1b = (uint8_t)r->d[1];
    uint32_t a1;

    if (d1b >= 5u) {
        r->a[1] = 0x00017E24u;
        r->a[7] += 4u;
        return 0;
    }
    r->d[1] = set_word(r->d[1], (uint16_t)(int16_t)(int8_t)d1b);
    a1 = rd32(m, 0x000A9414u + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1] * 4u);
    if (d1b == 3u) {
        if (d0b < 0x30u || d0b >= 0x3Au) {
            r->a[1] = 0x00017E24u;
            r->a[7] += 4u;
            return 0;
        }
        d0b = (uint8_t)(d0b - 0x30u);
    } else if (d0b >= 0x30u && d0b < 0x3Au) {
        d0b = (uint8_t)(d0b - 0x30u);
    } else if (d0b >= 0x41u && d0b < 0x5Bu) {
        d0b = (uint8_t)((uint8_t)(d0b - 0x41u) + 0x0Au);
    } else if (d0b == 0x2Eu) {
        d0b = 0x25u;
    } else if (d0b == 0x2Cu) {
        d0b = 0x24u;
    } else if (d0b == 0x26u) {
        d0b = 0x26u;
    } else if (d0b == 0x2Du) {
        d0b = 0x2Au;
    } else if (d0b == 0x28u) {
        d0b = 0x28u;
    } else if (d0b == 0x29u) {
        d0b = 0x29u;
    } else {
        r->a[1] = 0x00017E24u;
        r->a[7] += 4u;
        return 0;
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    r->d[0] = set_word(r->d[0], (uint16_t)(int16_t)(int8_t)d0b);
    r->a[1] = rd32(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0] * 4u);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0A9BF8 / 0x0A9C68: draw small NUL-terminated ASCII string A1 at (D1.w, D2.w) with palette pal. */
static int sPb_0A9BF8_or_C68(const f3mem_t *m, f3regs_t *r, uint16_t pal,
                             uint32_t ret1, uint32_t ret2)
{
    int rc;

    r->d[0] &= 0xFFFF0000u;
    for (;;) {
        uint8_t ch;
        push_long(m, r, r->a[1]);
        r->a[7] -= 12u;
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);
        wr32(m, r->a[7] + 8u, r->d[2]);
        ch = rd8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | ch;
        if (ch == 0u) {
            r->d[0] = rd32(m, r->a[7] + 0u);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
            r->a[1] = rd32(m, r->a[7]);
            r->a[7] += 4u;
            r->a[7] += 4u;
            return 0;
        }
        if (ch == 0x20u) {
            r->d[0] = rd32(m, r->a[7] + 0u);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
        } else {
            uint8_t d3b;
            r->d[1] &= 0xFFFFFF00u;
            push_long(m, r, r->d[0]);
            push_long(m, r, ret1);
            rc = sPb_0A9326(m, r); if (rc < 0) return rc;
            r->d[0] = rd32(m, r->a[7]);
            r->a[7] += 4u;
            d3b = (uint8_t)r->d[0];
            r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3b;
            r->d[0] = rd32(m, r->a[7] + 0u);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
            if (d3b == 0x29u) {
                r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 4u));
            }
            push_word(m, r, 0u);
            push_word(m, r, pal);
            push_word(m, r, (uint16_t)r->d[2]);
            push_word(m, r, (uint16_t)r->d[1]);
            push_word(m, r, 0u);
            push_long(m, r, r->a[1]);
            push_long(m, r, ret2);
            rc = Pb_002A70(m, r); if (rc < 0) return rc;
            r->a[7] += 14u;
        }
        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 8u));
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 1u));
        r->a[1] = rd32(m, r->a[7]);
        r->a[7] += 4u;
    }
}

/* ROM 0x0AA012: draw "CONTINUE" and countdown digit for state 0x0A. */
static int sPb_0AA012(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t d0w, d1w, d2w, d3w;
    int rc;

    r->a[7] = sp - 20u;                             /* 0x0AA012 movem.l a0-a4,-(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    wr32(m, r->a[7] + 16u, r->a[4]);

    if (rd16(m, 0x0041F76Cu) == 1u && rd16(m, 0x0041F772u) == 0x0Bu) {
        r->a[0] = rd32(m, r->a[7] + 0u);
        r->a[1] = rd32(m, r->a[7] + 4u);
        r->a[2] = rd32(m, r->a[7] + 8u);
        r->a[3] = rd32(m, r->a[7] + 12u);
        r->a[4] = rd32(m, r->a[7] + 16u);
        r->a[7] = sp + 4u;
        return 0;
    }
    if (rd16(m, 0x0041F76Cu) != 1u || rd16(m, 0x0041F772u) != 0x0Au) {
        return -1;
    }
    /* 0x0AA108..0x0AA1E8 */
    wr16(m, 0x0040AF9Cu, 0x0028u);                  /* 0x0AA124 */
    push_long(m, r, 0x000AA132u);                   /* 0x0AA12C jsr $8d282.l */
    rc = Pb_08D282(m, r); if (rc < 0) return rc;

    if (rd16(m, 0x001FFFFEu) == 2u) {               /* 0x0AA132 */
        r->d[2] = set_word(r->d[2], 0x0070u);
        r->d[1] = set_word(r->d[1], 0x0090u);
        r->a[1] = 0x000AA38Au;
        push_long(m, r, 0x000AA14Eu);
        rc = sPb_0A9BF8_or_C68(m, r, 0x0126u, 0x000A9C20u, 0x000A9C4Cu);
        if (rc < 0) return rc;
    } else {
        d1w = 0x0060u;
        d2w = 0x0068u;
        d3w = 0x0130u;
        for (d0w = 0u; d0w < 8u; d0w++) {           /* 0x0AA15E..0x0AA19E */
            r->d[0] = set_word(r->d[0], d0w);
            r->d[1] = set_word(r->d[1], d1w);
            r->d[2] = set_word(r->d[2], d2w);
            r->d[3] = set_word(r->d[3], d3w);
            r->a[7] -= 16u;
            wr32(m, r->a[7] + 0u, r->d[0]);
            wr32(m, r->a[7] + 4u, r->d[1]);
            wr32(m, r->a[7] + 8u, r->d[2]);
            wr32(m, r->a[7] + 12u, r->d[3]);
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, 0x000AA62Au + d0w);
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | 2u;
            push_long(m, r, 0x000AA174u);
            rc = sPb_0A9326(m, r); if (rc < 0) return rc;
            r->d[0] = rd32(m, r->a[7] + 0u);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->d[3] = rd32(m, r->a[7] + 12u);
            r->a[7] += 16u;
            push_word(m, r, 0u);
            push_word(m, r, d3w);
            push_word(m, r, d2w);
            push_word(m, r, d1w);
            push_word(m, r, 0u);
            push_long(m, r, r->a[1]);
            push_long(m, r, 0x000AA18Eu);
            rc = Pb_002A70(m, r); if (rc < 0) return rc;
            r->a[7] += 14u;
            d1w = (uint16_t)(d1w + 0x10u);
        }
    }

    d1w = 0x0090u;
    d2w = 0x0090u;
    d3w = 0x0124u;
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);
    r->a[7] -= 12u;                                 /* 0x0AA1AC movem.l d1-d3,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->d[2]);
    wr32(m, r->a[7] + 8u, r->d[3]);
    {
        int16_t cnt = (int8_t)rd8(m, 0x0041F85Bu);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, 0x000AA634u + (uint32_t)(int32_t)cnt);
    }
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 3u;
    push_long(m, r, 0x000AA1CAu);                   /* 0x0AA1C6 bsr.w $a9326 */
    rc = sPb_0A9326(m, r); if (rc < 0) return rc;
    r->d[1] = rd32(m, r->a[7] + 0u);
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->d[3] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    push_word(m, r, 0u);
    push_word(m, r, d3w);
    push_word(m, r, d2w);
    push_word(m, r, d1w);
    push_word(m, r, 0u);
    push_long(m, r, r->a[1]);
    push_long(m, r, 0x000AA1E4u);
    rc = Pb_002A70(m, r); if (rc < 0) return rc;
    r->a[7] += 14u;

    r->a[0] = rd32(m, r->a[7] + 0u);                /* 0x0AA00C movem.l (a7)+,a0-a4 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp + 4u;                              /* 0x0AA010 rts */
    return 0;
}

/* ROM 0x0AB5DA: draw 3-digit decimal number D0.w (or "999+") at (D1.w, D2.w). */
static int sPb_0AB5DA(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d2w = (uint16_t)r->d[2];
    uint16_t d3w;
    int rc;

    wr8(m, 0x0041F7CAu, 0u);                        /* 0x0AB5DA */
    if (d0w >= 0x03E7u) {                           /* 0x0AB5E0 */
        r->a[1] = 0x000AB5F2u;
        push_long(m, r, 0x000AB5F0u);
        rc = sPb_0A9BF8_or_C68(m, r, 0x0127u, 0x000A9C90u, 0x000A9CBCu);
        if (rc < 0) return rc;
        r->a[7] += 4u;
        return 0;
    }
    d3w = 0u;                                       /* 0x0AB5F6 clr.w d3 */
    while (d0w >= 0x0064u) {
        d0w = (uint16_t)(d0w - 0x0064u);
        d3w = (uint16_t)(d3w + 1u);
        wr8(m, 0x0041F7CAu, 1u);
    }
    r->d[0] = set_word(r->d[0], d0w);
    r->d[3] = set_word(r->d[3], d3w);
    if (d3w != 0u || rd8(m, 0x0041F7CAu) != 0u) {
        r->a[7] -= 12u;
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);
        wr32(m, r->a[7] + 8u, r->d[2]);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, 0x000AA634u + (uint32_t)(int32_t)(int16_t)d3w);
        r->d[1] &= 0xFFFFFF00u;
        push_long(m, r, 0x000AB634u);
        rc = sPb_0A9326(m, r); if (rc < 0) return rc;
        r->d[0] = rd32(m, r->a[7] + 0u);
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->d[2] = rd32(m, r->a[7] + 8u);
        r->a[7] += 12u;
        push_word(m, r, 0u);
        push_word(m, r, 0x0126u);
        push_word(m, r, d2w);
        push_word(m, r, d1w);
        push_word(m, r, 0u);
        push_long(m, r, r->a[1]);
        push_long(m, r, 0x000AB650u);
        rc = Pb_002A70(m, r); if (rc < 0) return rc;
        r->a[7] += 14u;
    }
    d1w = (uint16_t)(d1w + 8u);
    r->d[1] = set_word(r->d[1], d1w);

    d3w = 0u;
    while (d0w >= 0x000Au) {
        d0w = (uint16_t)(d0w - 0x000Au);
        d3w = (uint16_t)(d3w + 1u);
        wr8(m, 0x0041F7CAu, 1u);
    }
    r->d[0] = set_word(r->d[0], d0w);
    r->d[3] = set_word(r->d[3], d3w);
    if (d3w != 0u || rd8(m, 0x0041F7CAu) != 0u) {
        r->a[7] -= 12u;
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);
        wr32(m, r->a[7] + 8u, r->d[2]);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, 0x000AA634u + (uint32_t)(int32_t)(int16_t)d3w);
        r->d[1] &= 0xFFFFFF00u;
        push_long(m, r, 0x000AB694u);
        rc = sPb_0A9326(m, r); if (rc < 0) return rc;
        r->d[0] = rd32(m, r->a[7] + 0u);
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->d[2] = rd32(m, r->a[7] + 8u);
        r->a[7] += 12u;
        push_word(m, r, 0u);
        push_word(m, r, 0x0126u);
        push_word(m, r, d2w);
        push_word(m, r, d1w);
        push_word(m, r, 0u);
        push_long(m, r, r->a[1]);
        push_long(m, r, 0x000AB6B0u);
        rc = Pb_002A70(m, r); if (rc < 0) return rc;
        r->a[7] += 14u;
    }
    d1w = (uint16_t)(d1w + 8u);
    r->d[1] = set_word(r->d[1], d1w);

    d3w = d0w;
    r->d[3] = set_word(r->d[3], d3w);
    r->a[7] -= 12u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, 0x000AA634u + (uint32_t)(int32_t)(int16_t)d3w);
    r->d[1] &= 0xFFFFFF00u;
    push_long(m, r, 0x000AB6CAu);
    rc = sPb_0A9326(m, r); if (rc < 0) return rc;
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    push_word(m, r, 0u);
    push_word(m, r, 0x0126u);
    push_word(m, r, d2w);
    push_word(m, r, d1w);
    push_word(m, r, 0u);
    push_long(m, r, r->a[1]);
    push_long(m, r, 0x000AB6E6u);
    rc = Pb_002A70(m, r); if (rc < 0) return rc;
    r->a[7] += 14u;
    r->a[7] += 4u;                                  /* 0x0AB6EA rts */
    return 0;
}

/* ROM 0x0AB078 / 0x0AB07E: draw player score or "PUSH START" / "INSERT COIN" prompt at (D1.w, 0). */
static int sPb_0AB078_or_7E(const f3mem_t *m, f3regs_t *r, uint16_t d1w)
{
    uint16_t mode = rd16(m, 0x0041F76Cu);
    uint16_t state = rd16(m, 0x0041F772u);
    int rc;

    r->d[1] = set_word(r->d[1], d1w);
    if (rd8(m, 0x0040796Fu) == 0u && rd8(m, 0x0040AFE5u) == 0u &&
        rd8(m, 0x0040AFE4u) == 0u && state != 0x0Au) {
        r->a[7] += 4u;
        return 0;
    }
    r->d[2] &= 0xFFFF0000u;                         /* 0x0AB0AA move.w #$0,d2 */
    if (mode == 8u) {
        if (rd16(m, 0x00405BE0u) == 0u) goto check_blink;
        if ((rd8(m, 0x0041F84Cu) & 0x20u) == 0u) {
            r->a[7] += 4u;
            return 0;
        }
        r->a[1] = 0x000AB13Cu;
        return sPb_0A9BF8_or_C68(m, r, 0x0127u, 0x000A9C90u, 0x000A9CBCu);
    }
    if (state == 1u || state == 2u) {
    check_blink:
        if ((rd8(m, 0x0041F84Cu) & 0x20u) != 0u) {
            return sPb_0A9BF8_or_C68(m, r, 0x0127u, 0x000A9C90u, 0x000A9CBCu);
        }
        r->a[1] = 0x000AB126u;
        return sPb_0A9BF8_or_C68(m, r, 0x0127u, 0x000A9C90u, 0x000A9CBCu);
    }
    if (state != 0x0Au) {
        if (rd16(m, 0x00405BE0u) == 0u) goto check_blink;
        if ((rd8(m, 0x0041F84Cu) & 0x20u) == 0u) {
            r->a[7] += 4u;
            return 0;
        }
        r->a[1] = 0x000AB13Cu;
        return sPb_0A9BF8_or_C68(m, r, 0x0127u, 0x000A9C90u, 0x000A9CBCu);
    }
    if ((rd8(m, 0x0041F84Cu) & 0x20u) != 0u) {
        return sPb_0A9BF8_or_C68(m, r, 0x0127u, 0x000A9C90u, 0x000A9CBCu);
    }
    r->a[1] = 0x000AB130u;
    rc = sPb_0A9BF8_or_C68(m, r, 0x0127u, 0x000A9C90u, 0x000A9CBCu);
    return rc;
}

/* partial 0x0AADEC: draw HUD headers ("ROUND", credits, continue timer) for P1/P2. */
static int sPb_0AADEC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t round_n;
    int rc;

    r->a[7] = sp - 8u;                              /* 0x0AADEC movem.l a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);

    if (rd8(m, 0x0040AFE4u) != 0u || rd16(m, 0x0041F76Cu) == 2u) {
        return -1;
    }
    /* 0x0AAE02 bsr.w $ab1a0 */
    push_long(m, r, 0x000AAE06u);
    r->d[1] = set_word(r->d[1], 0x0080u);
    r->d[2] = set_word(r->d[2], 0u);
    r->a[1] = 0x000AB1FAu;
    push_long(m, r, 0x000AB1B2u);
    rc = sPb_0A9BF8_or_C68(m, r, 0x0126u, 0x000A9C20u, 0x000A9C4Cu);
    if (rc < 0) return rc;
    r->d[1] = set_word(r->d[1], 0x00A8u);
    r->d[2] = set_word(r->d[2], 0u);
    round_n = (uint16_t)(rd16(m, 0x0041F776u) + 1u);
    r->d[0] = set_word(r->d[0], round_n);
    if (rd16(m, 0x0041F76Cu) == 1u && round_n >= 0x1Fu) {
        r->a[1] = 0x000AB200u;
        push_long(m, r, 0x000AB1F8u);
        rc = sPb_0A9BF8_or_C68(m, r, 0x0126u, 0x000A9C20u, 0x000A9C4Cu);
    } else {
        push_long(m, r, 0x000AB1ECu);
        rc = sPb_0AB5DA(m, r);
    }
    if (rc < 0) return rc;
    r->a[7] += 4u;                                  /* 0x0AB1F8 rts */

    if (rd8(m, 0x0040AFE5u) != 0u || rd8(m, 0x0040AFE4u) != 0u) {
        return -1;
    }
    /* P1 HUD */
    r->d[0] &= 0xFFFF0000u;                         /* 0x0AAE28 */
    push_long(m, r, r->a[0]);                       /* 0x0AAE2C movem.l a0,-(a7) */
    push_long(m, r, 0x000AAE36u);                   /* 0x0AAE30 jsr $8d1d2.l */
    rc = Pb_08D1D2(m, r); if (rc < 0) return rc;
    r->a[1] = r->a[0];                              /* 0x0AAE36 */
    r->a[0] = rd32(m, r->a[7]);                     /* 0x0AAE38 movem.l (a7)+,a0 */
    r->a[7] += 4u;
    r->d[0] = r->a[1];                              /* 0x0AAE3C */
    if (r->a[1] != 0u) {
        push_long(m, r, 0x000AAE46u);               /* 0x0AAE42 bsr.w $ab07e */
        rc = sPb_0AB078_or_7E(m, r, 8u);
        if (rc < 0) return rc;
    } else if (rd8(m, 0x0041F85Eu) == 3u || rd8(m, 0x0041F85Eu) == 1u) {
        if (rd16(m, 0x0041F772u) != 0x0Au) {
            push_long(m, r, 0x000AAEF6u);
            rc = Pb_0AAFF0(m, r);
            if (rc < 0) return rc;
        } else {
            /* 0x0AAEF8 bsr.w $ab20e */
            push_long(m, r, 0x000AAEFCu);
            r->d[1] = set_word(r->d[1], 8u);
            r->d[2] = set_word(r->d[2], 0u);
            {
                uint32_t idx = rd8(m, 0x0041F85Bu);
                r->d[0] = idx;
                r->a[1] = rd32(m, 0x000AB22Au + idx * 4u);
            }
            rc = sPb_0A9BF8_or_C68(m, r, 0x0127u, 0x000A9C90u, 0x000A9CBCu);
            if (rc < 0) return rc;
        }
    } else {
        return -1;
    }

    /* P2 HUD */
    if (rd8(m, 0x0040796Au) != 0u) {
        r->d[0] = set_word(r->d[0], 1u);
        push_long(m, r, r->a[0]);
        push_long(m, r, 0x000AAF24u);
        rc = Pb_08D1D2(m, r); if (rc < 0) return rc;
        r->a[1] = r->a[0];
        r->a[0] = rd32(m, r->a[7]);
        r->a[7] += 4u;
        r->d[0] = r->a[1];
        if (r->a[1] != 0u) {
            push_long(m, r, 0x000AAF34u);           /* 0x0AAF30 bsr.w $ab078 */
            rc = sPb_0AB078_or_7E(m, r, 0x00D0u);
            if (rc < 0) return rc;
        } else {
            if (rd8(m, 0x0041F85Eu) == 3u || rd8(m, 0x0041F85Eu) == 2u) return -1;
            if (rd8(m, 0x0040796Fu) != 0u || rd16(m, 0x0041F772u) == 0x0Au) {
                push_long(m, r, 0x000AAF80u);
                rc = Pb_0027E2(m, r); if (rc < 0) return rc;
                if ((uint8_t)r->d[0] == 0u) {
                    if ((rd8(m, 0x0041F84Cu) & 0x20u) != 0u) {
                        push_long(m, r, 0x000AAFEAu);
                        r->d[1] = set_word(r->d[1], 0x00D0u);
                        r->d[2] = set_word(r->d[2], 0u);
                        r->a[1] = 0x000AB044u;
                        rc = sPb_0A9BF8_or_C68(m, r, 0x0127u, 0x000A9C90u, 0x000A9CBCu);
                        if (rc < 0) return rc;
                    } else {
                        push_long(m, r, 0x000AAFEAu);
                        r->d[1] = set_word(r->d[1], 0x00D0u);
                        r->d[2] = set_word(r->d[2], 0u);
                        r->a[1] = 0x000AB15Au;
                        rc = sPb_0A9BF8_or_C68(m, r, 0x0127u, 0x000A9C90u, 0x000A9CBCu);
                        if (rc < 0) return rc;
                    }
                } else {
                    if ((rd8(m, 0x0041F84Cu) & 0x20u) != 0u) {
                        push_long(m, r, 0x000AAFEAu);
                        r->d[1] = set_word(r->d[1], 0x00D0u);
                        r->d[2] = set_word(r->d[2], 0u);
                        r->a[1] = 0x000AB068u;
                        rc = sPb_0A9BF8_or_C68(m, r, 0x0127u, 0x000A9C90u, 0x000A9CBCu);
                        if (rc < 0) return rc;
                    } else {
                        push_long(m, r, 0x000AAFEAu);
                        r->d[1] = set_word(r->d[1], 0x00D0u);
                        r->d[2] = set_word(r->d[2], 0u);
                        r->a[1] = 0x000AB15Au;
                        rc = sPb_0A9BF8_or_C68(m, r, 0x0127u, 0x000A9C90u, 0x000A9CBCu);
                        if (rc < 0) return rc;
                    }
                }
            }
        }
    }

    r->a[0] = rd32(m, r->a[7] + 0u);                /* 0x0AAFEA movem.l (a7)+,a0-a1 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;                              /* 0x0AAFEE rts */
    return 0;
}

/* 0x003EAC (no capture reaches it yet, not counted) */
static int sPb_003EAC_helper(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 32u;
    uint32_t a1 = 0x00C00000u;
    uint16_t d1w, d2w, d3w;
    int rc;

    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->a[0]);
    wr32(m, save_sp + 24u, r->a[1]);
    wr32(m, save_sp + 28u, r->a[2]);

    r->a[1] = a1;
    d1w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[3] = 0u;
    r->d[0] = 0u;
    d2w = 0x007Fu;
    d3w = 0u;

    for (;;) {
        uint32_t a2 = a5 - 0x1B54u;
        uint32_t idx = (uint32_t)(int32_t)(int16_t)d3w;
        uint8_t d4b = rd8(m, a2 + idx);

        r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;
        r->a[2] = a2;
        if (d4b != 0u) {
            wr8(m, a2 + idx, 0u);
            a2 = a5 - 0x1AD4u;
            wr16(m, a2, 0x0486u);
            wr8(m, a2 + 2u, d4b);
            wr8(m, a2 + 3u, 0u);
            r->a[2] = a2 + 4u;
            push_long(m, r, 0x00003EE2u);
            if ((rc = Pb_003C32(m, r)) < 0) return rc;

            a2 = a5 - 0x1AD4u;
            wr16(m, a2, 0x0382u);
            wr8(m, a2 + 2u, d4b);
            r->a[2] = a2 + 3u;
            push_long(m, r, 0x00003EF0u);
            if ((rc = Pb_003C32(m, r)) < 0) return rc;
        }
        d3w = (uint16_t)(d3w + 1u);
        r->d[3] = set_word(r->d[3], d3w);
        if (d2w-- == 0u) break;
    }

    d1w = (uint16_t)(r->d[1] & 0xFFFFu);
    d1w = (uint16_t)(d1w + d1w);
    wr16(m, a1 + 0x480u, d1w);

    r->d[0] = rd32(m, save_sp + 0u);
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->a[0] = rd32(m, save_sp + 20u);
    r->a[1] = rd32(m, save_sp + 24u);
    r->a[2] = rd32(m, save_sp + 28u);
    r->a[7] = sp + 4u;
    return 0;
}

/* 0x003E00 (no capture reaches it yet, not counted) */
static int sPb_003E00_helper(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 24u;
    uint32_t a1 = 0x00C00000u;
    uint32_t a0;
    uint16_t d0w, d1w;
    int rc;

    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[0]);
    wr32(m, save_sp + 16u, r->a[1]);
    wr32(m, save_sp + 20u, r->a[2]);

    d0w = rd16(m, save_sp + 0x1Cu);
    r->a[1] = a1;
    d1w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);
    r->d[1] = set_word(r->d[1], d1w);

    a0 = rd32(m, a5 - 0x1B5Cu);
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 4));
    d0w = rd8(m, a0);
    a0 += 1u;
    r->a[0] = a0;

    d0w = rd16(m, 0x00003E38u + (uint32_t)((int32_t)(int16_t)d0w * 2));
    r->d[0] = (uint32_t)d0w;
    push_long(m, r, 0x00003E2Cu);
    switch (0x00003E38u + (uint32_t)(int32_t)(int16_t)d0w) {
    case 0x00003E42u: {
        uint8_t ch = (uint8_t)(rd8(m, a0) & 0x7Fu);
        uint32_t a2 = a5 - 0x1B54u;
        uint8_t d2b = rd8(m, a2 + ch);

        r->d[0] = (uint32_t)ch;
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;
        r->a[2] = a2;
        if (d2b != 0u) {
            wr8(m, a2 + ch, 0u);
            a2 = a5 - 0x1AD4u;
            wr16(m, a2, 0x0486u);
            wr8(m, a2 + 2u, d2b);
            wr8(m, a2 + 3u, 0u);
            r->a[2] = a2 + 4u;
            push_long(m, r, 0x00003E6Au);
            if ((rc = Pb_003C32(m, r)) < 0) return rc;

            a2 = a5 - 0x1AD4u;
            wr16(m, a2, 0x0382u);
            wr8(m, a2 + 2u, d2b);
            r->a[2] = a2 + 3u;
            push_long(m, r, 0x00003E78u);
            if ((rc = Pb_003C32(m, r)) < 0) return rc;
        }
        r->a[7] += 4u;
        break;
    }
    case 0x00003E7Au:
        if ((rc = Pb_003E7A(m, r)) < 0) return rc;
        break;
    case 0x00003EAAu:
        r->a[7] += 4u;
        break;
    default:
        return -1;
    }

    d1w = (uint16_t)(r->d[1] & 0xFFFFu);
    d1w = (uint16_t)(d1w + d1w);
    wr16(m, a1 + 0x480u, d1w);

    r->d[0] = rd32(m, save_sp + 0u);
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[1] = rd32(m, save_sp + 16u);
    r->a[2] = rd32(m, save_sp + 20u);
    r->a[7] = sp + 4u;
    return 0;
}

/* 0x0A3122 (no capture reaches it yet, not counted) */
static int sPb_0A3122_helper(const f3mem_t *m, f3regs_t *r)
{
    int16_t snd = (int16_t)rd16(m, 0x0041F7F2u);
    int rc;

    if (snd <= 0) {
        push_long(m, r, 0x000A3120u);
        if ((rc = sPb_003EAC_helper(m, r)) < 0) return rc;
        r->a[7] += 4u;
        return 0;
    }

    push_word(m, r, (uint16_t)snd);
    push_long(m, r, 0x000A3138u);
    if ((rc = sPb_003E00_helper(m, r)) < 0) return rc;
    r->a[7] += 2u;
    r->a[7] += 4u;
    return 0;
}

/* Challenger-join helper for 0x0A173C..0x0A179A, 0x0A17AE..0x0A180C, 0x0A182C..0x0A188A, 0x0A189E..0x0A18FC. */
static int challenger_join(const f3mem_t *m, f3regs_t *r, uint8_t tag, uint32_t score_addr,
                           uint32_t ret1, uint32_t ret2, uint32_t ret3, uint32_t ret4,
                           uint32_t ret5, uint32_t ret6)
{
    uint32_t save_sp = r->a[7] - 16u;
    int rc;

    r->a[7] = save_sp;                              /* movem.l d0-d1/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);

    r->d[0] = set_word(r->d[0], rd16(m, 0x0041F776u));
    push_word(m, r, (uint16_t)r->d[0]);
    r->a[7] -= 2u;
    wr8(m, r->a[7], tag);                           /* move.b #tag, -(a7) */
    push_long(m, r, ret1);                          /* jsr $2176.l */
    if ((rc = Pb_002176(m, r)) < 0) return rc;
    r->a[7] += 4u;

    push_long(m, r, ret2);                          /* bsr.w $a3246 */
    if ((rc = Pb_0A3246(m, r)) < 0) return rc;
    push_long(m, r, r->a[1]);
    r->a[7] -= 2u;
    wr8(m, r->a[7], tag);
    push_long(m, r, ret3);                          /* jsr $22c4.l */
    if ((rc = Pb_0022C4(m, r)) < 0) return rc;
    r->a[7] += 6u;

    push_long(m, r, ret4);                          /* bsr.w $a31d6 */
    if ((rc = Pb_0A31D6(m, r)) < 0) return rc;
    push_long(m, r, r->a[1]);
    r->a[7] -= 2u;
    wr8(m, r->a[7], tag);
    push_long(m, r, ret5);                          /* jsr $22c4.l */
    if ((rc = Pb_0022C4(m, r)) < 0) return rc;
    r->a[7] += 6u;

    r->d[0] = rd32(m, save_sp + 0u);                /* movem.l (a7)+, d0-d1/a0-a1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[1] = rd32(m, save_sp + 12u);
    r->a[7] = save_sp + 16u;

    wr8(m, 0x0041F865u, 0u);
    wr8(m, 0x0041F863u, 1u);
    wr32(m, score_addr, 0u);
    push_long(m, r, ret6);                          /* bsr.w $a12e2 */
    if ((rc = Pb_0A12E2(m, r)) < 0) return rc;
    wr8(m, 0x00407B90u, 0u);
    r->a[7] += 4u;                                  /* rts */
    return 0;
}

int Pb_0A1702(const f3mem_t *m, f3regs_t *r)
{
    uint8_t d0b;
    int rc;

    d0b = (uint8_t)(rd8(m, 0x00407951u) & 0xFEu);   /* 0x0A1702..0x0A1708 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    if (d0b != 0u) {                                /* 0x0A170C */
        wr8(m, 0x0041F85Bu, 9u);                    /* 0x0A170E */
        wr8(m, 0x0041F85Cu, 0x45u);                 /* 0x0A1716 */
    }
    if (rd8(m, 0x0041F861u) == 1u) {                /* 0x0A171E..0x0A1726 */
        if (rd8(m, 0x0041F85Eu) != 2u) {            /* 0x0A172A..0x0A1732 */
            wr8(m, 0x0041F85Eu, 1u);                /* 0x0A1734 */
            /* 0x0A173C..0x0A179A */
            return challenger_join(m, r, 0u, 0x0041F6B0u,
                                   0x000A1752u, 0x000A1758u, 0x000A1764u,
                                   0x000A176Au, 0x000A1776u, 0x000A1794u);
        }
        wr8(m, 0x0041F858u, rd8(m, 0x0041F859u));   /* 0x0A179C */
        wr8(m, 0x0041F85Eu, 1u);                    /* 0x0A17A6 */
        /* 0x0A17AE..0x0A180C */
        return challenger_join(m, r, 0u, 0x0041F6B0u,
                               0x000A17C4u, 0x000A17CAu, 0x000A17D6u,
                               0x000A17DCu, 0x000A17E8u, 0x000A1806u);
    }
    if (rd8(m, 0x0041F861u) == 2u) {                /* 0x0A180E..0x0A1816 */
        if (rd8(m, 0x0041F85Eu) != 1u) {            /* 0x0A181A..0x0A1822 */
            wr8(m, 0x0041F85Eu, 2u);                /* 0x0A1824 */
            /* 0x0A182C..0x0A188A */
            return challenger_join(m, r, 1u, 0x0041F6B4u,
                                   0x000A1842u, 0x000A1848u, 0x000A1854u,
                                   0x000A185Au, 0x000A1866u, 0x000A1884u);
        }
        wr8(m, 0x0041F859u, rd8(m, 0x0041F858u));   /* 0x0A188C */
        wr8(m, 0x0041F85Eu, 2u);                    /* 0x0A1896 */
        /* 0x0A189E..0x0A18FC */
        return challenger_join(m, r, 1u, 0x0041F6B4u,
                               0x000A18B4u, 0x000A18BAu, 0x000A18C6u,
                               0x000A18CCu, 0x000A18D8u, 0x000A18F6u);
    }

    /* 0x0A18FE..0x0A1930 */
    {
        int dec = 1;
        if (rd8(m, 0x0041F85Eu) == 1u) {            /* 0x0A18FE..0x0A1906 */
            if ((rd8(m, 0x00407955u) & 0x10u) != 0u) dec = 0; /* 0x0A1908..0x0A1912 */
        } else if (rd8(m, 0x0041F85Eu) == 2u) {     /* 0x0A1914..0x0A191C */
            if ((rd8(m, 0x00407959u) & 0x10u) != 0u) dec = 0; /* 0x0A191E..0x0A1926 */
        }
        if (dec) {
            uint8_t c = rd8(m, 0x0041F85Cu);        /* 0x0A1928..0x0A1930 */
            wr8(m, 0x0041F85Cu, (uint8_t)(c - 1u));
            dec = (c == 0u) ? 1 : 0;
        } else {
            dec = 1;
        }
        if (dec) {
            uint8_t n;
            push_word(m, r, 0x001Au);               /* 0x0A1932 */
            push_long(m, r, 0x000A193Cu);           /* 0x0A1936 jsr $3c72.l */
            rc = Pb_003C72(m, r); if (rc < 0) return rc;
            r->a[7] += 2u;                          /* 0x0A193C */
            n = rd8(m, 0x0041F85Bu);                /* 0x0A1940..0x0A1948 */
            wr8(m, 0x0041F85Bu, (uint8_t)(n - 1u));
            if (n == 0u) {
                push_long(m, r, 0x000A194Eu);       /* 0x0A194A bsr.w $a3122 */
                rc = sPb_0A3122_helper(m, r); if (rc < 0) return rc;
                wr16(m, 0x0041F7DAu, 0u);           /* 0x0A194E clr.w $41f7da.l */
                wr16(m, 0x0041F774u, 0u);           /* 0x0A1954 clr.w $41f774.l */
                wr16(m, 0x0041F772u, 0x000Bu);      /* 0x0A195A move.w #$b, $41f772.l */
                wr8(m, 0x00407B90u, 0u);            /* 0x0A1962..0x0A1968 clr.b $407b90.l ; bra.b $a1972 */
            } else {
                wr8(m, 0x0041F85Cu, 0x45u);         /* 0x0A196A */
            }
        }
    }

    push_long(m, r, 0x000A1978u);                   /* 0x0A1972 jsr $a81dc.l */
    rc = sPb_0A81DC(m, r); if (rc < 0) return rc;
    push_long(m, r, 0x000A197Eu);                   /* 0x0A1978 jsr $afea6.l */
    rc = sPb_0AFEA6(m, r); if (rc < 0) return rc;
    push_long(m, r, 0x000A1984u);                   /* 0x0A197E jsr $b5062.l */
    rc = sPb_0B5062(m, r); if (rc < 0) return rc;
    push_long(m, r, 0x000A198Au);                   /* 0x0A1984 jsr $b2362.l */
    rc = sPb_0B2362(m, r); if (rc < 0) return rc;
    push_long(m, r, 0x000A1990u);                   /* 0x0A198A jsr $a8f18.l */
    rc = sPb_0A8F18(m, r); if (rc < 0) return rc;
    push_long(m, r, 0x000A1996u);                   /* 0x0A1990 jsr $b462e.l */
    rc = Pb_0B462E(m, r); if (rc < 0) return rc;
    push_long(m, r, 0x000A199Cu);                   /* 0x0A1996 jsr $a842a.l */
    rc = sPb_0A842A(m, r); if (rc < 0) return rc;
    push_long(m, r, 0x000A19A2u);                   /* 0x0A199C jsr $aa012.l */
    rc = sPb_0AA012(m, r); if (rc < 0) return rc;
    push_long(m, r, 0x000A19A8u);                   /* 0x0A19A2 jsr $aadec.l */
    rc = sPb_0AADEC(m, r); if (rc < 0) return rc;
    push_long(m, r, 0x000A19ACu);                   /* 0x0A19A8 bsr.w $a2d66 */
    rc = sPb_0A2D66(m, r); if (rc < 0) return rc;
    r->a[7] += 4u;                                  /* 0x0A19AC rts */
    return 0;
}
