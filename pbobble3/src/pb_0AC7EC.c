/* ROM 0x0AC7EC: update animation and draw sprite for bubble/effect object A0. */
#include "pb_auto.h"

/* ROM 0x000F1E: advance LCG RNG at A5-0x250A and return high word in D0.w. */
static int sub_000F1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x250Au;
    uint32_t d0 = (uint32_t)((int32_t)rd32(m, addr) * 7) + 5u; /* 0x000F1E..0x000F2A */
    wr32(m, addr, d0);                                  /* 0x000F2C */
    r->d[0] = (d0 >> 16) | (d0 << 16);                  /* 0x000F30 */
    r->a[7] += 4u;                                      /* 0x000F32 */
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

    push_long(m, r, r->d[3]);                           /* 0x0ADFE2 */
    r->d[3] &= 0xFFFFFF00u;                             /* 0x0ADFE6 */
    push_long(m, r, 0x000ADFEAu);                       /* 0x0ADFE8 */

    r->a[7] -= 16u;                                     /* 0x0AE008 */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);

    d0 = (uint16_t)(r->d[0] + rd16(m, 0x0041F784u));    /* 0x0AE00C */
    d1 = (uint16_t)(r->d[1] + rd16(m, 0x0041F786u));    /* 0x0AE012 */
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);

    push_word(m, r, (uint16_t)r->d[3]);                 /* 0x0AE018 */
    push_word(m, r, (uint16_t)r->d[2]);                 /* 0x0AE01A */
    push_word(m, r, d1);                                /* 0x0AE01C */
    push_word(m, r, d0);                                /* 0x0AE01E */
    push_word(m, r, 0u);                                /* 0x0AE020 */
    push_long(m, r, r->a[1]);                           /* 0x0AE024 */
    push_long(m, r, 0x000AE02Cu);                       /* 0x0AE026 */
    if (Pb_002A70(m, r) < 0)
        return -1;
    r->a[7] += 14u;                                     /* 0x0AE02C */

    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x0AE030 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] += 4u;                                      /* 0x0AE034 */

    r->d[3] = rd32(m, r->a[7]);                         /* 0x0ADFEA */
    r->a[7] += 4u;
    r->a[7] += 4u;                                      /* 0x0ADFEE */
    return 0;
}

/* ROM 0x0AE0BE: fetch first frame pointer A1 and base ID D2.w for animation index D2.w. */
static int sub_0AE0BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = rd32(m, 0x000C80DCu + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[2] * 4));
    uint16_t d2w = rd16(m, a1);

    if (d2w == 0xFFFFu) {
        r->d[2] = (uint32_t)(uint16_t)((uint16_t)rd8(m, a0 + 2u) - 1u + 0x0108u);
    } else {
        r->d[2] = set_word(r->d[2], d2w);
    }
    a1 += 4u;
    r->a[1] = rd32(m, a1);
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

/* ROM 0x0AC426: animate bubble A0 in mode 2 using character-specific pose tables at 0x0AC720. */
static int sub_0AC426(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint8_t type = rd8(m, a0 + 2u);
    uint16_t d0w, d2w, d4w;
    uint32_t a2;

    if (type >= 9u) {
        if (type >= 0x25u) {
            d2w = (uint8_t)((uint8_t)(type - 0x25u) + 0xD8u);
        } else {
            d2w = (uint16_t)((uint16_t)type - 0x0018u);
        }
        r->d[2] = (uint32_t)d2w;
        push_long(m, r, 0x000AC516u);
        sub_0AE0E8(m, r);
        r->a[7] += 4u;
        return 0;
    }

    a2 = 0x000AC720u;
    if (rd16(m, 0x0041F76Eu) == 2u) {
        d0w = (uint16_t)((rd16(m, 0x0041F804u) & 1u) + 1u);
    } else if (rd16(m, 0x0041F76Cu) == 1u) {
        d0w = 0u;
    } else {
        d0w = (uint16_t)((rd16(m, 0x0041F806u) & 1u) + 1u);
    }
    a2 = rd32(m, a2 + (uint32_t)((int32_t)(int16_t)d0w * 4));
    d2w = (uint16_t)(((uint16_t)type - 1u) << 3);
    a2 += (uint32_t)(int32_t)(int16_t)d2w;
    r->d[0] = set_word(r->d[0], d0w);

    if ((rd8(m, a0) & 0x18u) != 0u) {
        d4w = 0u;
        d2w = rd16(m, a2);
        r->d[4] = set_word(r->d[4], d4w);
        r->d[2] = (uint32_t)d2w;
        push_long(m, r, a2);
        push_long(m, r, 0x000AC4F2u);
        sub_0AE0BE(m, r);
    } else {
        if ((rd8(m, a0 + 1u) & 0x08u) != 0u) {
            wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) & ~0x08u));
            push_long(m, r, 0x000AC4AEu);
            sub_000F1E(m, r);
            d4w = (uint16_t)(r->d[0] & 3u);
            if (d4w == 3u)
                d4w = 2u;
            wr8(m, a0 + 8u, (uint8_t)d4w);
        }
        d4w = rd8(m, a0 + 8u);
        d2w = rd16(m, a2 + (uint32_t)((int32_t)(int16_t)d4w * 2));
        r->d[4] = (uint32_t)d4w;
        r->d[2] = (uint32_t)d2w;
        push_long(m, r, a2);
        if ((rd8(m, a0 + 1u) & 0x10u) != 0u) {
            push_long(m, r, 0x000AC4DEu);
            sub_0AE0E8(m, r);
            if ((rd8(m, a0) & 0x04u) != 0u) {
                wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) & ~0x10u));
            }
        } else {
            push_long(m, r, 0x000AC4F2u);
            sub_0AE0BE(m, r);
        }
    }

    a2 = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[2] = a2;
    r->d[2] = set_word(r->d[2], rd16(m, a2 + 6u));
    r->a[7] += 4u;
    return 0;
}

int Pb_0AC7EC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint8_t type = rd8(m, a0 + 2u);
    uint16_t d0w, d1w, d4w;

    if (type >= 0x31u && type < 0x39u) {                /* 0x0AC7EC..0x0AC7FC */
        r->d[2] = (uint32_t)(uint16_t)((uint16_t)type - 0x0030u + 0x0067u); /* 0x0AC7FE..0x0AC808 */
        push_long(m, r, 0x000AC812u);                   /* 0x0AC80C jsr $ae0e8 */
        sub_0AE0E8(m, r);
        r->d[0] = set_word(r->d[0], rd16(m, a0 + 0x0Cu)); /* 0x0AC812 */
        r->d[1] = set_word(r->d[1], rd16(m, a0 + 0x0Eu)); /* 0x0AC816 */
        goto L_0AC9C0;                                  /* 0x0AC81A */
    }
    if (type == 0x39u) {                                /* 0x0AC81E..0x0AC824 */
        r->d[2] = (uint32_t)(uint16_t)((uint16_t)rd8(m, a0 + 8u) + 0x002Cu); /* 0x0AC826..0x0AC82C */
        push_long(m, r, 0x000AC836u);                   /* 0x0AC830 jsr $ae0be */
        sub_0AE0BE(m, r);
        r->d[0] = set_word(r->d[0], rd16(m, a0 + 0x0Cu)); /* 0x0AC836 */
        r->d[1] = set_word(r->d[1], rd16(m, a0 + 0x0Eu)); /* 0x0AC83A */
        r->d[2] = set_word(r->d[2], 0x0126u);           /* 0x0AC83E */
        goto L_0AC9C0;                                  /* 0x0AC842 */
    }
    if (type == 0x3Au) {                                /* 0x0AC846..0x0AC84C */
        r->d[2] = (uint32_t)rd8(m, a0 + 4u);            /* 0x0AC84E..0x0AC850 */
        push_long(m, r, 0x000AC85Au);                   /* 0x0AC854 jsr $ae0e8 */
        sub_0AE0E8(m, r);
        if (rd8(m, a0 + 4u) == 0x8Au && (rd8(m, a0) & 0x04u) != 0u) { /* 0x0AC85A..0x0AC866 */
            wr8(m, a0, 0u);                             /* 0x0AC868 clr.b (a0) */
            r->a[7] += 4u;                              /* 0x0AC9C6 rts */
            return 0;
        }
        r->d[0] = set_word(r->d[0], rd16(m, a0 + 0x0Cu)); /* 0x0AC86E */
        r->d[1] = set_word(r->d[1], rd16(m, a0 + 0x0Eu)); /* 0x0AC872 */
        goto L_0AC9C0;                                  /* 0x0AC876 */
    }
    if (type >= 0x40u && type < 0x48u) {                /* 0x0AC87A..0x0AC88A */
        r->d[2] = (uint32_t)(uint16_t)((uint16_t)type + 0x0060u); /* 0x0AC88C..0x0AC892 */
        push_long(m, r, 0x000AC89Cu);                   /* 0x0AC896 jsr $ae0e8 */
        sub_0AE0E8(m, r);
        r->d[0] = set_word(r->d[0], rd16(m, a0 + 0x0Cu)); /* 0x0AC89C */
        r->d[1] = set_word(r->d[1], rd16(m, a0 + 0x0Eu)); /* 0x0AC8A0 */
        goto L_0AC9C0;                                  /* 0x0AC8A4 */
    }
    if (type >= 0x48u && type < 0x4Du) {                /* 0x0AC8A8..0x0AC8AE */
        r->d[2] = (uint32_t)(uint16_t)((uint16_t)type - 0x0048u + 0x00CBu); /* 0x0AC8B0..0x0AC8BA */
        push_long(m, r, 0x000AC8C4u);                   /* 0x0AC8BE jsr $ae0be */
        sub_0AE0BE(m, r);
        r->d[0] = set_word(r->d[0], rd16(m, a0 + 0x0Cu)); /* 0x0AC8C4 */
        r->d[1] = set_word(r->d[1], rd16(m, a0 + 0x0Eu)); /* 0x0AC8C8 */
        r->d[2] = set_word(r->d[2], 0x0126u);           /* 0x0AC8CC */
        goto L_0AC9C0;                                  /* 0x0AC8D0 */
    }
    if (type >= 0x51u && type < 0x59u) {                /* 0x0AC8D4..0x0AC8E2 */
        r->d[2] = (uint32_t)(uint16_t)((uint16_t)type + 0x0080u); /* 0x0AC8E4..0x0AC8EA */
        push_long(m, r, 0x000AC8F4u);                   /* 0x0AC8EE jsr $ae0e8 */
        sub_0AE0E8(m, r);
        r->d[0] = set_word(r->d[0], rd16(m, a0 + 0x0Cu)); /* 0x0AC8F4 */
        r->d[1] = set_word(r->d[1], rd16(m, a0 + 0x0Eu)); /* 0x0AC8F8 */
        goto L_0AC9C0;                                  /* 0x0AC8FC */
    }
    if (type == 0x60u) {                                /* 0x0AC900..0x0AC906 */
        r->d[2] = set_word(r->d[2], 0x0089u);           /* 0x0AC908 */
        push_long(m, r, 0x000AC912u);                   /* 0x0AC90C jsr $ae0e8 */
        sub_0AE0E8(m, r);
        r->d[0] = set_word(r->d[0], rd16(m, a0 + 0x0Cu)); /* 0x0AC912 */
        r->d[1] = set_word(r->d[1], rd16(m, a0 + 0x0Eu)); /* 0x0AC916 */
        goto L_0AC9C0;                                  /* 0x0AC91A */
    }

    if (type == 0u || type == 0xFFu) {                  /* 0x0AC91E..0x0AC92E */
        r->a[7] += 4u;                                  /* 0x0AC9C6 rts */
        return 0;
    }

    if ((rd8(m, a0) & 0x20u) != 0u) {                   /* 0x0AC932..0x0AC936 */
        if (type == 0x21u) {                            /* 0x0AC93A..0x0AC940 */
            r->d[2] = set_word(r->d[2], 0x0028u);       /* 0x0AC944 */
            push_long(m, r, 0x000AC94Eu);               /* 0x0AC948 jsr $ae0e8 */
            sub_0AE0E8(m, r);
            if ((rd8(m, a0) & 0x04u) != 0u) {           /* 0x0AC94E..0x0AC952 */
                wr8(m, a0 + 0u, 0u);                    /* 0x0AC98A */
                wr8(m, a0 + 1u, 0u);                    /* 0x0AC98C */
                wr8(m, a0 + 2u, 0u);                    /* 0x0AC990 */
                r->a[7] += 4u;                          /* 0x0AC9C6 rts */
                return 0;
            }
            d4w = 0u;                                   /* 0x0AC956 */
            r->d[4] = set_word(r->d[4], d4w);
        } else {
            if (rd16(m, 0x0041F76Cu) == 1u && rd16(m, 0x0041F76Eu) != 2u) { /* 0x0AC95A..0x0AC96C */
                r->d[2] = (uint32_t)(uint16_t)((uint16_t)type + 0x00A7u); /* 0x0AC96E..0x0AC974 */
            } else {
                r->d[2] = set_word(r->d[2], 0x000Du);   /* 0x0AC97A */
            }
            push_long(m, r, 0x000AC97Eu);               /* 0x0AC97E jsr $ae0e8 */
            sub_0AE0E8(m, r);
            if ((rd8(m, a0) & 0x04u) != 0u) {           /* 0x0AC984..0x0AC988 */
                wr8(m, a0 + 0u, 0u);                    /* 0x0AC98A */
                wr8(m, a0 + 1u, 0u);                    /* 0x0AC98C */
                wr8(m, a0 + 2u, 0u);                    /* 0x0AC990 */
                r->a[7] += 4u;                          /* 0x0AC9C6 rts */
                return 0;
            }
            if (rd16(m, 0x0041F76Cu) == 1u && rd16(m, 0x0041F76Eu) != 2u) { /* 0x0AC996..0x0AC9A8 */
                d4w = 0xFFF8u;                          /* 0x0AC9AA */
            } else {
                d4w = 0xFFF0u;                          /* 0x0AC9B0 */
            }
            r->d[4] = set_word(r->d[4], d4w);
        }
        r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a0 + 0x0Cu) + d4w)); /* 0x0AC9B4..0x0AC9B8 */
        r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a0 + 0x0Eu) + d4w)); /* 0x0AC9BA..0x0AC9BE */
        goto L_0AC9C0;
    }

    if (rd16(m, 0x0041F76Eu) == 2u) {                   /* 0x0AC9C8..0x0AC9D0 */
        push_long(m, r, 0x000ACA90u);                   /* 0x0ACA8C bsr.w $ac426 */
        sub_0AC426(m, r);
        type = rd8(m, a0 + 2u);                         /* 0x0ACA90 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | type;
        if (type < 0x30u) {                             /* 0x0ACA94..0x0ACA9E */
            if (rd16(m, 0x0041F772u) >= 6u) {           /* 0x0ACAA0..0x0ACAA8 */
                d0w = rd16(m, 0x0041F7BAu);             /* 0x0ACAAA */
                r->d[0] = set_word(r->d[0], d0w);
                if ((uint8_t)d0w >= rd8(m, a0 + 3u)) {  /* 0x0ACAB0..0x0ACAB4 */
                    push_long(m, r, 0x000ACABAu);       /* 0x0ACAB6 bsr.w $ac320 */
                    sub_0AC320(m, r);
                }
            }
        }
        d0w = rd16(m, a0 + 0x0Cu);                      /* 0x0ACABA */
        if ((rd8(m, 0x0041F838u) & 0x01u) == 0u) {      /* 0x0ACABE..0x0ACAC6 */
            if ((rd8(m, 0x0041F838u) & 0x04u) != 0u) {  /* 0x0ACAC8..0x0ACAD0 */
                d0w = (uint16_t)(d0w - rd16(m, 0x0041F7B4u)); /* 0x0ACAD2 */
            } else {
                d0w = (uint16_t)(d0w + rd16(m, 0x0041F7B4u)); /* 0x0ACADA */
            }
        }
        d1w = rd16(m, a0 + 0x0Eu);                      /* 0x0ACAE0 */
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], d1w);
        goto L_0AC9C0;
    }

    if (rd16(m, 0x0041F76Cu) == 1u) {                   /* 0x0AC9D4..0x0AC9DC */
        if (type < 9u) {                                /* 0x0AC9DE..0x0AC9E8 */
            r->d[2] = (uint32_t)(uint16_t)((uint16_t)type + 0x008Fu); /* 0x0AC9EA..0x0AC9F0 */
        } else if (type >= 0x25u) {                     /* 0x0ACA02..0x0ACA06 */
            r->d[2] = (uint32_t)(uint8_t)((uint8_t)(type - 0x25u) + 0xD8u); /* 0x0ACA08..0x0ACA0C */
        } else {
            r->d[2] = (uint32_t)(uint16_t)((uint16_t)type - 0x0018u); /* 0x0ACA12 */
        }
    } else {
        if (type < 9u) {                                /* 0x0AC9F6..0x0ACA00 */
            r->d[2] = (uint32_t)(uint8_t)(type - 1u);   /* 0x0ACA18 */
        } else if (type >= 0x25u) {                     /* 0x0ACA02..0x0ACA06 */
            r->d[2] = (uint32_t)(uint8_t)((uint8_t)(type - 0x25u) + 0xD8u);
        } else {
            r->d[2] = (uint32_t)(uint16_t)((uint16_t)type - 0x0018u);
        }
    }
    push_long(m, r, 0x000ACA22u);                       /* 0x0ACA1C jsr $ae0e8 */
    sub_0AE0E8(m, r);

    type = rd8(m, a0 + 2u);                             /* 0x0ACA22 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | type;
    if (type < 0x30u) {                                 /* 0x0ACA26..0x0ACA30 */
        if ((rd8(m, 0x0041F838u) & 0x01u) != 0u || (rd8(m, a0) & 0x10u) == 0u) { /* 0x0ACA32..0x0ACA40 */
            if (rd16(m, 0x0041F772u) >= 6u) {           /* 0x0ACA44..0x0ACA4C */
                d0w = rd16(m, 0x0041F7BAu);             /* 0x0ACA4E */
                r->d[0] = set_word(r->d[0], d0w);
                if ((uint8_t)d0w >= rd8(m, a0 + 3u)) {  /* 0x0ACA54..0x0ACA58 */
                    push_long(m, r, 0x000ACA5Eu);       /* 0x0ACA5A bsr.w $ac320 */
                    sub_0AC320(m, r);
                }
            }
        }
    }

    d0w = rd16(m, a0 + 0x0Cu);                          /* 0x0ACA5E */
    if ((rd8(m, 0x0041F838u) & 0x01u) == 0u) {          /* 0x0ACA62..0x0ACA6A */
        if ((rd8(m, 0x0041F838u) & 0x04u) != 0u) {      /* 0x0ACA6C..0x0ACA74 */
            d0w = (uint16_t)(d0w - rd16(m, 0x0041F7B4u)); /* 0x0ACA76 */
        } else {
            d0w = (uint16_t)(d0w + rd16(m, 0x0041F7B4u)); /* 0x0ACA7E */
        }
    }
    d1w = rd16(m, a0 + 0x0Eu);                          /* 0x0ACA84 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);

L_0AC9C0:
    push_long(m, r, 0x000AC9C6u);                       /* 0x0AC9C0 jsr $adfe2 */
    if (sub_0ADFE2(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                      /* 0x0AC9C6 rts */
    return 0;
}
