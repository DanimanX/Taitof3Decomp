/* ROM 0x0ACAE8: animate and draw main-bubble sprite when queued next-bubble slot A0+0x11 is active. */
#include "pb_auto.h"

/* ROM 0x000F1E: advance LCG RNG at A5-0x250A and return high word in D0.w. */
static int sub_000F1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x250Au;
    uint32_t d0 = (uint32_t)((int32_t)rd32(m, addr) * 7) + 5u;
    wr32(m, addr, d0);
    r->d[0] = (d0 >> 16) | (d0 << 16);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0AC320: select warning/hurry-up sprite palette/ID in D2.w from bubble type A0+0x02 and game mode. */
static int sub_0AC320(const f3mem_t *m, f3regs_t *r)
{
    uint8_t type = rd8(m, r->a[0] + 2u);
    uint16_t d2;

    if (type >= 9u) {
        if (type == 0x21u) d2 = 0x019Bu;
        else if (type == 0x24u) d2 = 0x019Au;
        else if (type == 0x23u) d2 = 0x019Cu;
        else if (type == 0x22u) d2 = 0x019Bu;
        else d2 = 0x0190u;
    } else {
        if (rd16(m, 0x0041F76Cu) == 1u) {
            d2 = (rd16(m, 0x0041F76Eu) == 2u) ? 0x0176u : 0x0116u;
        } else {
            d2 = 0x0115u;
        }
    }

    r->d[2] = set_word(r->d[2], d2);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0ADFE2: draw sprite via Pb_002A70 with playfield screen offsets and D3.b=0. */
static int sub_0ADFE2(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0, d1;

    push_long(m, r, r->d[3]);
    r->d[3] &= 0xFFFFFF00u;
    push_long(m, r, 0x000ADFEAu);

    r->a[7] -= 16u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);

    d0 = (uint16_t)(r->d[0] + rd16(m, 0x0041F784u));
    d1 = (uint16_t)(r->d[1] + rd16(m, 0x0041F786u));
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);

    push_word(m, r, (uint16_t)r->d[3]);
    push_word(m, r, (uint16_t)r->d[2]);
    push_word(m, r, d1);
    push_word(m, r, d0);
    push_word(m, r, 0u);
    push_long(m, r, r->a[1]);
    push_long(m, r, 0x000AE02Cu);
    if (Pb_002A70(m, r) < 0)
        return -1;
    r->a[7] += 14u;

    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] += 4u;

    r->d[3] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;
    return 0;
}

/* partial 0x0AE0BE: look up static sprite frame 0 pointer A1 and palette D2.w in 0x0C80DC table. */
static int sub_0AE0BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, 0x000C80DCu + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[2] * 4));
    uint16_t d2w = rd16(m, a1);

    if (d2w == 0xFFFFu) {
        r->d[2] = (uint32_t)(uint16_t)((uint16_t)rd8(m, r->a[0] + 2u) - 1u + 0x0108u);
    } else {
        r->d[2] = set_word(r->d[2], d2w);
    }
    r->a[1] = rd32(m, a1 + 4u);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0AE0E8: advance animation timer/frame on object A0 for table entry D2.w -> A1/D2.w. */
static int sub_0AE0E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1;
    uint16_t d2w;
    uint8_t d0b, d1b;

    r->a[7] -= 8u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);

    wr8(m, a0, (uint8_t)(rd8(m, a0) & ~0x04u));
    a1 = rd32(m, 0x000C80DCu + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[2] * 4));
    d2w = rd16(m, a1);
    a1 += 2u;
    if (d2w == 0xFFFFu) {
        r->d[2] = (uint32_t)(uint16_t)((uint16_t)rd8(m, a0 + 2u) - 1u + 0x0108u);
    } else {
        r->d[2] = set_word(r->d[2], d2w);
    }

    d0b = rd8(m, a1++);
    if (d0b == 0u) {
        r->d[2] = set_word(r->d[2], 0xFFFFu);
    } else {
        d1b = rd8(m, a1++);
        if (d1b == 0u || d1b <= rd8(m, a0 + 7u)) {
            wr8(m, a0 + 7u, 0u);
            wr8(m, a0 + 6u, (uint8_t)(rd8(m, a0 + 6u) + 1u));
        } else {
            wr8(m, a0 + 7u, (uint8_t)(rd8(m, a0 + 7u) + 1u));
        }
        if (d0b <= rd8(m, a0 + 6u)) {
            wr8(m, a0 + 7u, 0u);
            wr8(m, a0 + 6u, 0u);
            wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x04u));
        }
        a1 = rd32(m, a1 + (uint32_t)rd8(m, a0 + 6u) * 4u);
    }

    r->a[1] = a1;
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0AC518: animate bubble A0 in mode 2 using character-specific pose tables and bit-4 clear. */
static int sub_0AC518(const f3mem_t *m, f3regs_t *r)
{
    uint32_t entry_pc = r->pc;
    uint32_t a0 = r->a[0];
    uint8_t type = rd8(m, a0 + 2u);                     /* 0x0AC518..0x0AC51A */
    uint16_t d0w, d2w, d4w;
    uint8_t d0b;
    uint32_t a2;

    switch (entry_pc) {
    case 0x000AC536u:
        a2 = r->a[2];
        goto L_0AC536;
    case 0x000AC5D8u:
        goto L_0AC5D8;
    default:
        break;
    }

    if (type >= 9u) {                                   /* 0x0AC51E..0x0AC522 */
        if (type >= 0x25u) {                            /* 0x0AC5E8..0x0AC5EC */
            d2w = (uint8_t)((uint8_t)(type - 0x25u) + 0xD8u); /* 0x0AC5EE..0x0AC5F2 */
            r->d[2] = (uint32_t)d2w;
            goto L_0AC5FC;                              /* 0x0AC5F6 */
        }
        d2w = (uint16_t)((uint16_t)type - 0x0018u);     /* 0x0AC5F8 */
        r->d[2] = (uint32_t)d2w;
L_0AC5FC:
        push_long(m, r, 0x000AC602u);                   /* 0x0AC5FC jsr $ae0e8 */
        sub_0AE0E8(m, r);
        goto L_0AC602;
    }

    a2 = 0x000AC720u;                                   /* 0x0AC526 */
    if (rd16(m, 0x0041F76Eu) == 2u) {                   /* 0x0AC52C..0x0AC534 */
        d0w = (uint16_t)((rd16(m, 0x0041F804u) & 1u) + 1u); /* 0x0AC546..0x0AC550 */
        goto L_0AC564;                                  /* 0x0AC554 */
    }

L_0AC536:
    /* The game never reaches 0x0AC536..0x0AC560 normally because 0x0ACB84 only calls 0x0AC518 when 41F76E==2. */
    if (rd16(m, 0x0041F76Cu) == 1u) {                   /* 0x0AC536..0x0AC53E */
        d0w = 0u;                                       /* 0x0AC540 */
        goto L_0AC564;                                  /* 0x0AC544 */
    }
    d0w = (uint16_t)((rd16(m, 0x0041F806u) & 1u) + 1u); /* 0x0AC556..0x0AC560 */

L_0AC564:
    a2 = rd32(m, a2 + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x0AC564 */
    d2w = (uint16_t)(((uint16_t)type - 1u) << 3);       /* 0x0AC568..0x0AC572 */
    a2 += (uint32_t)(int32_t)(int16_t)d2w;              /* 0x0AC574 */
    r->d[0] = set_word(r->d[0], d0w);

    d0b = rd8(m, a0) & 0x18u;                           /* 0x0AC576..0x0AC578 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    if (d0b != 0u) {                                    /* 0x0AC57C */
        d4w = 0u;                                       /* 0x0AC57E */
        d2w = rd16(m, a2);                              /* 0x0AC580 */
        r->d[4] = set_word(r->d[4], d4w);
        r->d[2] = (uint32_t)d2w;
        push_long(m, r, a2);                            /* 0x0AC584 */
        goto L_0AC5D6;                                  /* 0x0AC588 */
    }

    if ((rd8(m, a0 + 1u) & 0x08u) != 0u) {              /* 0x0AC58C..0x0AC592 */
        wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) & ~0x08u)); /* 0x0AC594 */
        push_long(m, r, 0x000AC5A0u);                   /* 0x0AC59A jsr $f1e */
        sub_000F1E(m, r);
        d4w = (uint16_t)(r->d[0] & 3u);                 /* 0x0AC5A0..0x0AC5A2 */
        if (d4w == 3u)                                  /* 0x0AC5A6..0x0AC5AA */
            d4w = 2u;                                   /* 0x0AC5AC */
        wr8(m, a0 + 8u, (uint8_t)d4w);                  /* 0x0AC5B0 */
    }
    d4w = rd8(m, a0 + 8u);                              /* 0x0AC5B4..0x0AC5B6 */
    d2w = rd16(m, a2 + (uint32_t)((int32_t)(int16_t)d4w * 2)); /* 0x0AC5BA */
    r->d[4] = (uint32_t)d4w;
    r->d[2] = (uint32_t)d2w;
    push_long(m, r, a2);                                /* 0x0AC5BE */

L_0AC5C2:
    push_long(m, r, 0x000AC5C8u);                       /* 0x0AC5C2 jsr $ae0e8 */
    sub_0AE0E8(m, r);
    if ((rd8(m, a0) & 0x04u) != 0u) {                   /* 0x0AC5C8..0x0AC5CC */
        wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) & ~0x10u)); /* 0x0AC5CE */
        goto L_0AC5DE;                                  /* 0x0AC5D4 */
    }
    goto L_0AC5DE;

L_0AC5D6:
    goto L_0AC5C2;                                      /* 0x0AC5D6 */

L_0AC5D8:
    /* Dead code in ROM (skipped by 0x0AC5D4 and 0x0AC5D6); reached only by mid-routine injection. */
    push_long(m, r, 0x000AC5DEu);                       /* 0x0AC5D8 jsr $ae0be */
    sub_0AE0BE(m, r);

L_0AC5DE:
    a2 = rd32(m, r->a[7]);                              /* 0x0AC5DE movem.l (a7)+,a2 */
    r->a[7] += 4u;
    r->a[2] = a2;
    r->d[2] = set_word(r->d[2], rd16(m, a2 + 6u));     /* 0x0AC5E2 move.w $6(a2),d2 */
    goto L_0AC602;                                      /* 0x0AC5E6 */

L_0AC602:
    if (entry_pc == 0x000AC536u || entry_pc == 0x000AC5D8u) {
        r->pc = 0x000AC602u;
        return 0;
    }
    r->a[7] += 4u;                                      /* 0x0AC602 rts */
    return 0;
}

int Pb_0ACAE8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint8_t next;

    switch (r->pc) {
    case 0x000AC536u:
    case 0x000AC5D8u:
        return sub_0AC518(m, r);
    default:
        break;
    }

    next = rd8(m, a0 + 0x11u);
    if (rd16(m, 0x0041F76Eu) == 2u) {                   /* 0x0ACAE8..0x0ACAF0 */
        if (next == 0u || next == 0xFFu) {              /* 0x0ACB70..0x0ACB80 */
            r->a[7] += 4u;                              /* 0x0AC9C6 rts */
            return 0;
        }
        push_long(m, r, 0x000ACB88u);                   /* 0x0ACB84 bsr.w $ac518 */
        sub_0AC518(m, r);
        if ((rd8(m, 0x0041F838u) & 0x01u) != 0u) {      /* 0x0ACB88..0x0ACB90 */
            push_long(m, r, 0x000ACB96u);               /* 0x0ACB92 bsr.w $ac320 */
            sub_0AC320(m, r);
        }
        r->d[0] = set_word(r->d[0], rd16(m, a0 + 0x0Cu)); /* 0x0ACB96 */
        r->d[1] = set_word(r->d[1], rd16(m, a0 + 0x0Eu)); /* 0x0ACB9A */
        push_long(m, r, 0x000AC9C6u);                   /* 0x0ACB9E->0x0AC9C0 jsr $adfe2 */
        if (sub_0ADFE2(m, r) < 0)
            return -1;
        r->a[7] += 4u;                                  /* 0x0AC9C6 rts */
        return 0;
    }

    if (next == 0u || next == 0xFFu) {                  /* 0x0ACAF4..0x0ACB04 */
        r->a[7] += 4u;                                  /* 0x0AC9C6 rts */
        return 0;
    }

    {
        uint8_t type = rd8(m, a0 + 2u);                 /* 0x0ACB08..0x0ACB0A */
        if (type < 9u) {                                /* 0x0ACB0E..0x0ACB12 */
            if (rd16(m, 0x0041F76Cu) == 1u) {           /* 0x0ACB2A..0x0ACB32 */
                r->d[2] = (uint32_t)(uint16_t)((uint16_t)type + 0x008Fu); /* 0x0ACB34 */
                push_long(m, r, 0x000ACB3Eu);           /* 0x0ACB38 jsr $ae0e8 */
                sub_0AE0E8(m, r);
                goto L_0ACB56;                          /* 0x0ACB3E */
            } else {
                r->d[2] = (uint32_t)(uint16_t)((uint16_t)type - 1u); /* 0x0ACB40 */
                goto L_0ACB44;
            }
        } else {
            if (type >= 0x25u) {                        /* 0x0ACB14..0x0ACB18 */
                r->d[2] = (uint32_t)(uint8_t)((uint8_t)(type - 0x25u) + 0xD8u); /* 0x0ACB1A..0x0ACB1E */
                goto L_0ACB44;                          /* 0x0ACB22 */
            } else {
                r->d[2] = (uint32_t)(uint16_t)((uint16_t)type - 0x0018u); /* 0x0ACB24 */
                goto L_0ACB44;                          /* 0x0ACB28 */
            }
        }
    }

L_0ACB44:
    push_long(m, r, 0x000ACB4Au);                       /* 0x0ACB44 jsr $ae0e8 */
    sub_0AE0E8(m, r);
    if ((rd8(m, a0) & 0x04u) != 0u) {                   /* 0x0ACB4A..0x0ACB4E */
        wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) & ~0x10u)); /* 0x0ACB50 */
    }

L_0ACB56:
    if ((rd8(m, 0x0041F838u) & 0x01u) != 0u) {          /* 0x0ACB56..0x0ACB5E */
        push_long(m, r, 0x000ACB64u);                   /* 0x0ACB60 bsr.w $ac320 */
        sub_0AC320(m, r);
    }
    r->d[0] = set_word(r->d[0], rd16(m, a0 + 0x0Cu));     /* 0x0ACB64 */
    r->d[1] = set_word(r->d[1], rd16(m, a0 + 0x0Eu));     /* 0x0ACB68 */
    push_long(m, r, 0x000AC9C6u);                       /* 0x0ACB6C->0x0AC9C0 jsr $adfe2 */
    if (sub_0ADFE2(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                      /* 0x0AC9C6 rts */
    return 0;
}
