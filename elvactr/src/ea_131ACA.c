/* ROM 0x131ACA: repopulate the 0x20-byte record array at A5-0x4F70. Every 4th
 * frame (word at A5+0x34EE) it picks the next of the three rotation routines
 * selected by the long table at 0x131BD8 (which permute the three words at
 * A5+0x34F4), then fills up to 16 records (0x20 bytes each, first slot whose
 * word is zero, scanned over 0x9F+1 slots) with the value from that rotating
 * triple plus six Rng_Next (0x001338) fields. */
#include "ea_auto.h"

/* 0x131BD6 / 0x131BE8 / 0x131BF4 / 0x131C04: the four table entries of the
 * dispatch at 0x131B16/0x131B26. Entry 0 is a bare rts; the others swap two of
 * the three words at A0 (0<->1, 1<->2, 0<->2). Called with jsr (a2), so each
 * one pops its own return address. */
static void ea_131bd8(const f3mem_t *m, f3regs_t *r, uint32_t target, uint32_t a0)
{
    uint16_t d0;

    switch (target) {
    case 0x00131BD6u:                                /* rts */
        break;
    case 0x00131BE8u:                                /* 0x131BE8 swap 0,1 */
        d0 = rd16(m, a0 + 2u);
        wr16(m, a0 + 2u, rd16(m, a0));
        wr16(m, a0, d0);
        break;
    case 0x00131BF4u:                                /* 0x131BF4 swap 1,2 */
        d0 = rd16(m, a0 + 4u);
        wr16(m, a0 + 4u, rd16(m, a0 + 2u));
        wr16(m, a0 + 2u, d0);
        break;
    default:                                         /* 0x131C04 swap 0,2 */
        d0 = rd16(m, a0);
        wr16(m, a0, rd16(m, a0 + 4u));
        wr16(m, a0 + 4u, d0);
        break;
    }
    r->a[7] += 4u;                                   /* the callee's rts */
}

int Ea_131ACA(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d5 = r->d[5], d6 = r->d[6], d7 = r->d[7];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2];

    /* 0x131ACA */
    {
        uint16_t v = (uint16_t)(rd16(m, a5 + 0x34EEu) - 1u);

        wr16(m, a5 + 0x34EEu, v);
        if ((int16_t)v > 0)                          /* 0x131ACE bgt */
            goto done;
    }
    wr16(m, a5 + 0x34EEu, 4u);                       /* 0x131AD2 */
    a0 = a5 + 0x34F4u;                               /* 0x131AD8 */
    a1 = 0x00131BD8u;                                /* 0x131ADC lea (pc) */

    d5 = set_word(d5, (uint16_t)(rd16(m, a5 + 0x34F0u) + 1u)); /* 0x131AE0 */
    wr16(m, a5 + 0x34F0u, (uint16_t)d5);
    d5 = set_word(d5, (uint16_t)((uint16_t)d5 & 7u));          /* 0x131AE8 */
    d6 = set_word(d6, 0xFFF0u);                      /* 0x131AEC */
    d7 = set_word(d7, 0x000Fu);                      /* 0x131AF0 */

loop:                                                /* 0x131AF4 */
    d0 = set_word(d0, rd16(m, a5 + 0x34F2u));
    if ((int16_t)(uint16_t)d0 >= 0)                  /* 0x131AF8 bpl */
        goto have_d3;

    /* 0x131AFC: (re)seed the rotating triple, then permute it twice */
    wr16(m, a0, 1u);
    wr16(m, a0 + 2u, 2u);
    wr16(m, a0 + 4u, 3u);
    push_long(m, r, 0x131B12u);                      /* 0x131B0C jsr $1338 */
    Ea_001338(m, r);
    d0 = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 3u));
    a2 = rd32(m, a1 + 4u * (uint32_t)(int32_t)(int16_t)(uint16_t)d0);
    push_long(m, r, 0x131B1Cu);                      /* 0x131B1A jsr (a2) */
    ea_131bd8(m, r, a2, a0);
    push_long(m, r, 0x131B22u);                      /* 0x131B1C jsr $1338 */
    Ea_001338(m, r);
    d0 = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 3u));
    a2 = rd32(m, a1 + 4u * (uint32_t)(int32_t)(int16_t)(uint16_t)d0);
    push_long(m, r, 0x131B2Cu);                      /* 0x131B2A jsr (a2) */
    ea_131bd8(m, r, a2, a0);
    wr16(m, a5 + 0x34F2u, 2u);                       /* 0x131B2C */
    d0 = set_word(d0, 2u);                           /* 0x131B32 move.w #2,d0 */

have_d3:                                             /* 0x131B36 */
    d3 = set_word(d3, rd16(m, a0 + 2u * (uint32_t)(int32_t)(int16_t)(uint16_t)d0));
    wr16(m, a5 + 0x34F2u, (uint16_t)(rd16(m, a5 + 0x34F2u) - 1u)); /* 0x131B3A */
    a2 = a5 - 0x4F70u;                               /* 0x131B3E */
    d2 = 0x00000020u;                                /* 0x131B42 moveq #$20 */
    d1 = set_word(d1, 0x009Fu);                      /* 0x131B44 */

scan:                                                /* 0x131B48 */
    if (rd16(m, a2) != 0u)                           /* 0x131B4A bne */
        goto busy;

    wr16(m, a2, (uint16_t)d3);                       /* 0x131B4E */
    push_long(m, r, 0x131B56u);                      /* 0x131B50 jsr $1338 */
    Ea_001338(m, r);
    d0 = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 3u));
    /* 0x131B5C divu.w #2,d0 ; swap d0 -> low word = remainder */
    {
        uint16_t n = (uint16_t)d0;
        uint16_t q = (uint16_t)(n / 2u), rem = (uint16_t)(n % 2u);

        d0 = ((uint32_t)q << 16) | rem;
        wr16(m, a2 + 2u, rem);                       /* 0x131B62 */
    }
    push_long(m, r, 0x131B6Cu);                      /* 0x131B66 jsr $1338 */
    Ea_001338(m, r);
    d0 = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 3u));
    wr16(m, a2 + 4u, (uint16_t)d0);                  /* 0x131B70 */
    wr16(m, a2 + 6u, (uint16_t)d5);                  /* 0x131B74 */
    push_long(m, r, 0x131B7Eu);                      /* 0x131B78 jsr $1338 */
    Ea_001338(m, r);
    d0 = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x3Fu));
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 0x0050u)); /* 0x131B82 */
    wr16(m, a2 + 8u, (uint16_t)d0);                  /* 0x131B86 */
    push_long(m, r, 0x131B90u);                      /* 0x131B8A jsr $1338 */
    Ea_001338(m, r);
    d0 = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x000Fu));
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d6)); /* 0x131B94 */
    wr16(m, a2 + 12u, (uint16_t)d0);                 /* 0x131B96 */
    push_long(m, r, 0x131BA0u);                      /* 0x131B9A jsr $1338 */
    Ea_001338(m, r);
    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]; /* 0x131BA0 ext.l */
    d0 = (d0 << 4);                                  /* 0x131BA2 */
    d0 += 0x00180000u;                               /* 0x131BA4 */
    wr32(m, a2 + 16u, d0);                           /* 0x131BAA */
    push_long(m, r, 0x131BB4u);                      /* 0x131BAE jsr $1338 */
    Ea_001338(m, r);
    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]; /* 0x131BB4 ext.l */
    d0 = (d0 << 2);                                  /* 0x131BB6 */
    d0 += 0xFFFC0000u;                               /* 0x131BB8 */
    wr32(m, a2 + 20u, d0);                           /* 0x131BBE */
    goto outer_next;                                 /* 0x131BC2 bra */

busy:                                                /* 0x131BC6 */
    a2 += d2;                                        /* 0x131BC6 adda.l d2,a2 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 1u)); /* 0x131BC8 dbra d1 */
    if ((uint16_t)d1 != 0xFFFFu)
        goto scan;
    goto done;                                       /* 0x131BCC rts */

outer_next:                                          /* 0x131BCE */
    d6 = set_word(d6, (uint16_t)((uint16_t)d6 + 0x10u));
    d7 = set_word(d7, (uint16_t)((uint16_t)d7 - 1u)); /* 0x131BD2 dbra d7 */
    if ((uint16_t)d7 != 0xFFFFu)
        goto loop;

done:                                                /* 0x131BD6 rts */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[5] = d5;
    r->d[6] = d6;
    r->d[7] = d7;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[7] += 4u;
    return 0;
}
