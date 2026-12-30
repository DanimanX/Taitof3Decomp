/* ROM 0x0A8F18: main per-frame gameplay update (RNG bubble anim, UI, player anim, bubble board, shots, overlays) */
#include "pb_auto.h"

/* ROM 0x000F1E: advance LCG seed at A5-0x250A and return swapped word in D0 */
static int sub_000F1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = rd32(m, a5 - 0x250Au);            /* 0x000F1E */

    d0 = (uint32_t)((int32_t)d0 * 7) + 5u;          /* 0x000F22..0x000F2A */
    wr32(m, a5 - 0x250Au, d0);                      /* 0x000F2C */
    r->d[0] = (d0 >> 16) | (d0 << 16);              /* 0x000F30 */
    r->a[7] += 4u;                                  /* 0x000F32 rts */
    return 0;
}

/* ROM 0x0A9216: randomly flag one board bubble for animation */
static int sub_0A9216(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;
    uint32_t a0, a1;

    push_long(m, r, r->a[4]);                       /* 0x0A9216 movem.l a0-a4,-(a7) */
    push_long(m, r, r->a[3]);
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);

    push_long(m, r, 0x000A9220u);                   /* 0x0A921A */
    sub_000F1E(m, r);

    d0w = (uint16_t)r->d[0];
    if (rd16(m, 0x0041F76Eu) != 1u) {               /* 0x0A9220 */
        d0w &= 0x00FFu;                             /* 0x0A922A */
        while (d0w >= 0x0090u) {                    /* 0x0A922E..0x0A9238 */
            d0w = (uint16_t)(d0w - 0x0090u);
        }
    } else {
        d0w &= 0x01FFu;                             /* 0x0A923A */
        while (d0w >= 0x0180u) {                    /* 0x0A923E..0x0A9248 */
            d0w = (uint16_t)(d0w - 0x0180u);
        }
    }
    r->d[0] = set_word(r->d[0], d0w);

    a0 = r->a[0];
    if (d0w == 0u) {                                /* 0x0A924A */
        if ((rd8(m, a0) & 0x80u) != 0u) {           /* 0x0A92B6 */
            uint8_t b2 = rd8(m, a0 + 2u);
            if (b2 != 0u && b2 < 9u) {
                uint8_t b1 = rd8(m, a0 + 1u);
                if ((b1 & 0x30u) == 0u) {
                    wr8(m, a0 + 1u, (uint8_t)(b1 | 0x18u));
                    wr8(m, a0 + 6u, 0u);
                    wr8(m, a0 + 7u, 0u);
                }
            }
        }
    } else if (d0w == 1u) {                         /* 0x0A9250 */
        if ((rd8(m, a0) & 0x80u) != 0u) {           /* 0x0A92F0 */
            uint8_t b11 = rd8(m, a0 + 0x11u);
            if (b11 != 0u && b11 < 9u) {
                uint8_t bdf = rd8(m, a0 + 0xDFu);
                if ((bdf & 0x10u) == 0u) {
                    wr8(m, a0 + 0xDFu, (uint8_t)(bdf | 0x18u));
                    wr8(m, a0 + 0x12u, 0u);
                    wr8(m, a0 + 0x13u, 0u);
                }
            }
        }
    } else {
        d0w = (uint16_t)(d0w << 4);                 /* 0x0A9258 */
        r->d[0] = set_word(r->d[0], d0w);
        a1 = r->a[4] + (uint32_t)(int32_t)(int16_t)d0w; /* 0x0A925A..0x0A925C */
        if ((rd8(m, a1) & 0x80u) != 0u) {           /* 0x0A925E */
            uint8_t b2 = rd8(m, a1 + 2u);
            if (b2 != 0u && b2 < 9u) {
                uint8_t b1 = rd8(m, a1 + 1u);
                if ((b1 & 0x36u) == 0u) {
                    wr8(m, a1 + 1u, (uint8_t)(b1 | 0x18u));
                    wr8(m, a1 + 6u, 0u);
                    wr8(m, a1 + 7u, 0u);
                }
            }
        }
    }

    r->a[0] = rd32(m, r->a[7] + 0u);                /* 0x0A9320 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->a[7] += 4u;                                  /* 0x0A9324 rts */
    return 0;
}

/* ROM 0x0ADF38: apply playfield offset when mode 41F76E == 2 */
static int sub_0ADF38(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, 0x0041F76Eu) == 2u) {               /* 0x0ADF38 */
        /* 0x0ADF42 (no capture reaches it yet, not counted) */
        return -1;
    }
    r->a[7] += 4u;                                  /* 0x0ADF8C rts */
    return 0;
}

/* ROM 0x0AE008: emit sprite call to Pb_002A70 with screen offset 41F784/41F786 */
static int sub_0AE008(const f3mem_t *m, f3regs_t *r)
{
    uint16_t x, y;

    push_long(m, r, r->d[3]);                       /* 0x0AE008 movem.l d0-d3,-(a7) */
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    x = (uint16_t)((uint16_t)r->d[0] + rd16(m, 0x0041F784u)); /* 0x0AE00C */
    r->d[0] = set_word(r->d[0], x);
    y = (uint16_t)((uint16_t)r->d[1] + rd16(m, 0x0041F786u)); /* 0x0AE012 */
    r->d[1] = set_word(r->d[1], y);

    push_word(m, r, (uint16_t)r->d[3]);             /* 0x0AE018 */
    push_word(m, r, (uint16_t)r->d[2]);             /* 0x0AE01A */
    push_word(m, r, y);                             /* 0x0AE01C */
    push_word(m, r, x);                             /* 0x0AE01E */
    push_word(m, r, 0u);                            /* 0x0AE020 */
    push_long(m, r, r->a[1]);                       /* 0x0AE024 */
    push_long(m, r, 0x000AE02Cu);                   /* 0x0AE026 jsr 0x2A70 */
    Pb_002A70(m, r);
    r->a[7] += 14u;                                 /* 0x0AE02C */

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0AE030 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] += 4u;                                  /* 0x0AE034 rts */
    return 0;
}

/* ROM 0x0ADFE2: draw sprite with flip D3.b=0 */
static int sub_0ADFE2(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[3]);                       /* 0x0ADFE2 */
    r->d[3] &= 0xFFFFFF00u;                         /* 0x0ADFE6 clr.b d3 */
    push_long(m, r, 0x000ADFEAu);                   /* 0x0ADFE8 */
    sub_0AE008(m, r);
    r->d[3] = rd32(m, r->a[7]);                     /* 0x0ADFEA */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x0ADFEE rts */
    return 0;
}

/* ROM 0x0ADFDE: apply playfield offset via 0ADF38 then draw sprite with flip D3.b=0 */
static int sub_0ADFDE(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000ADFE2u);                   /* 0x0ADFDE bsr.w 0xADF38 */
    if (sub_0ADF38(m, r) < 0) {
        return -1;
    }
    return sub_0ADFE2(m, r);                        /* fallthrough to 0x0ADFE2 */
}

/* ROM 0x0ADFF4: draw sprite with flip D3.b=1 */
static int sub_0ADFF4(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[3]);                       /* 0x0ADFF4 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | 1u;         /* 0x0ADFF8 */
    push_long(m, r, 0x000ADFFEu);                   /* 0x0ADFFC */
    sub_0AE008(m, r);
    r->d[3] = rd32(m, r->a[7]);                     /* 0x0ADFFE */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x0AE002 rts */
    return 0;
}

/* ROM 0x0AE004: adjust coords via 0ADF38 then emit sprite */
static int sub_0AE004(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000AE008u);                   /* 0x0AE004 bsr.w 0xADF38 */
    if (sub_0ADF38(m, r) < 0) {
        return -1;
    }
    return sub_0AE008(m, r);                        /* fallthrough to 0x0AE008 */
}

/* ROM 0x0AE092: look up sprite table entry 0xC80DC[D2.w] and frame D3.w */
static int sub_0AE092(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, 0x000C80DCu + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[2] * 4u); /* 0x0AE092..0x0AE098 */
    uint16_t d2w = rd16(m, a1);                     /* 0x0AE09C */

    if (d2w == 0xFFFFu) {                           /* 0x0AE09E */
        d2w = (uint16_t)((uint16_t)rd8(m, r->a[0] + 2u) - 1u + 0x0108u); /* 0x0AE0A4..0x0AE0AE */
    }
    r->d[2] = set_word(r->d[2], d2w);
    a1 += 4u;                                       /* 0x0AE0B2 */
    r->a[1] = rd32(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[3] * 4u); /* 0x0AE0B8 */
    r->a[7] += 4u;                                  /* 0x0AE0BC rts */
    return 0;
}

/* ROM 0x0AE0BE: look up sprite table entry 0xC80DC[D2.w] first frame */
static int sub_0AE0BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, 0x000C80DCu + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[2] * 4u); /* 0x0AE0BE..0x0AE0C4 */
    uint16_t d2w = rd16(m, a1);                     /* 0x0AE0C8 */

    if (d2w == 0xFFFFu) {                           /* 0x0AE0CA */
        d2w = (uint16_t)((uint16_t)rd8(m, r->a[0] + 2u) - 1u + 0x0108u);
    }
    r->d[2] = set_word(r->d[2], d2w);
    a1 += 4u;                                       /* 0x0AE0DE */
    r->a[1] = rd32(m, a1);                          /* 0x0AE0E4 */
    r->a[7] += 4u;                                  /* 0x0AE0E6 rts */
    return 0;
}

/* ROM 0x0AE0E8: step sprite animation for object A0 using table 0xC80DC[D2.w] */
static int sub_0AE0E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1;
    uint16_t d2w;
    uint8_t d0b, d1b;

    push_long(m, r, r->d[1]);                       /* 0x0AE0E8 */
    push_long(m, r, r->d[0]);
    wr8(m, a0, (uint8_t)(rd8(m, a0) & ~0x04u));     /* 0x0AE0EC bclr #2,(a0) */

    a1 = rd32(m, 0x000C80DCu + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[2] * 4u); /* 0x0AE0F0..0x0AE0F6 */
    d2w = rd16(m, a1);                              /* 0x0AE0FA */
    a1 += 2u;
    if (d2w == 0xFFFFu) {                           /* 0x0AE0FC */
        d2w = (uint16_t)((uint16_t)rd8(m, a0 + 2u) - 1u + 0x0108u);
    }
    r->d[2] = set_word(r->d[2], d2w);

    d0b = rd8(m, a1++);                             /* 0x0AE110 */
    if (d0b == 0u) {
        r->d[2] = set_word(r->d[2], 0xFFFFu);       /* 0x0AE152 */
    } else {
        d1b = rd8(m, a1++);                         /* 0x0AE114 */
        if (d1b == 0u || rd8(m, a0 + 7u) >= d1b) {  /* 0x0AE116..0x0AE11E */
            wr8(m, a0 + 7u, 0u);                    /* 0x0AE128 */
            wr8(m, a0 + 6u, (uint8_t)(rd8(m, a0 + 6u) + 1u)); /* 0x0AE12C */
        } else {
            wr8(m, a0 + 7u, (uint8_t)(rd8(m, a0 + 7u) + 1u)); /* 0x0AE120 */
        }
        if (rd8(m, a0 + 6u) >= d0b) {               /* 0x0AE132..0x0AE138 */
            wr8(m, a0 + 7u, 0u);                    /* 0x0AE13A */
            wr8(m, a0 + 6u, 0u);                    /* 0x0AE13E */
            wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x04u)); /* 0x0AE142 */
        }
        r->a[1] = rd32(m, a1 + (uint32_t)rd8(m, a0 + 6u) * 4u); /* 0x0AE146..0x0AE14C */
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0AE156 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                  /* 0x0AE15A rts */
    return 0;
}

/* ROM 0x0ACFF4: draw board ceiling/header frame sprite */
static int sub_0ACFF4(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2w = 0x001Bu;

    r->d[0] = set_word(r->d[0], 8u);                /* 0x0ACFF4 */
    r->d[1] = set_word(r->d[1], 0x009Du);           /* 0x0ACFF8 */
    if (rd16(m, 0x0041F76Eu) == 1u) {               /* 0x0AD000 */
        d2w = 0x002Bu;                              /* 0x0AD00A */
    }
    r->d[2] = set_word(r->d[2], d2w);
    push_long(m, r, 0x000AD014u);                   /* 0x0AD00E */
    sub_0AE0BE(m, r);
    push_long(m, r, 0x000AD01Au);                   /* 0x0AD014 */
    sub_0ADFE2(m, r);
    r->a[7] += 4u;                                  /* 0x0AD01A rts */
    return 0;
}

/* ROM 0x0AD01C: draw launcher turret sprite for current aim angle */
static int sub_0AD01C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w, d1w, d2w;
    uint32_t a2;
    uint8_t d3b;

    a2 = 0x000AD0BAu;                               /* 0x0AD01C */
    if (rd16(m, 0x0041F76Cu) == 2u || rd16(m, 0x0041F76Cu) == 3u) { /* 0x0AD022..0x0AD034 */
        d0w = rd16(m, 0x0041F77Cu);                 /* 0x0AD03E */
    } else {
        d0w = rd16(m, 0x0041F782u);                 /* 0x0AD036 */
    }
    d0w = (uint16_t)(d0w << 3);                     /* 0x0AD044 */
    a2 += (uint32_t)(int32_t)(int16_t)d0w;          /* 0x0AD046 */
    r->a[2] = a2;

    d3b = (uint8_t)(rd8(m, r->a[0] + 0x10u) + 0x40u); /* 0x0AD048..0x0AD04C */
    while (d3b >= 9u) {                             /* 0x0AD050..0x0AD05A */
        d3b = (uint8_t)(d3b - 9u);
    }
    r->d[3] = set_word(r->d[3], (uint16_t)(int16_t)(int8_t)d3b); /* 0x0AD05C */

    if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {      /* 0x0AD05E */
        r->d[2] = set_word(r->d[2], rd16(m, a2 + 6u)); /* 0x0AD068 */
        push_long(m, r, 0x000AD072u);               /* 0x0AD06C */
        sub_0AE092(m, r);
        d0w = rd16(m, a2);                          /* 0x0AD072 */
        if (rd16(m, 0x0041F76Eu) == 1u) {           /* 0x0AD074 */
            d0w = (uint16_t)(d0w + 0x48u);          /* 0x0AD07E */
        }
        r->d[0] = set_word(r->d[0], d0w);
        d1w = rd16(m, a2 + 4u);                     /* 0x0AD082 */
        r->d[1] = set_word(r->d[1], d1w);
        push_long(m, r, 0x000AD08Cu);               /* 0x0AD086 */
        sub_0ADFE2(m, r);
    } else {
        d2w = (uint16_t)(rd16(m, a2 + 6u) + 1u);    /* 0x0AD08E..0x0AD092 */
        r->d[2] = set_word(r->d[2], d2w);
        push_long(m, r, 0x000AD09Cu);               /* 0x0AD096 */
        sub_0AE092(m, r);
        d0w = rd16(m, a2 + 2u);                     /* 0x0AD09C */
        if (rd16(m, 0x0041F76Eu) == 1u) {           /* 0x0AD0A0 */
            d0w = (uint16_t)(d0w + 0x48u);          /* 0x0AD0AA */
        }
        r->d[0] = set_word(r->d[0], d0w);
        d1w = rd16(m, a2 + 4u);                     /* 0x0AD0AE */
        r->d[1] = set_word(r->d[1], d1w);
        push_long(m, r, 0x000AD0B8u);               /* 0x0AD0B2 */
        sub_0ADFF4(m, r);
    }

    r->a[7] += 4u;                                  /* 0x0AD0B8 rts */
    return 0;
}

/* ROM 0x0AD1AC: draw left/right corner overlay sprite 1 */
static int sub_0AD1AC(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w, d2w;
    uint32_t a2 = 0x000AD232u;

    if (rd16(m, 0x0041F76Cu) == 2u || rd16(m, 0x0041F76Cu) == 3u) {
        d0w = rd16(m, 0x0041F77Cu);
    } else {
        d0w = rd16(m, 0x0041F782u);
    }
    d0w = (uint16_t)(d0w << 1);                     /* 0x0AD1D4 */
    a2 += (uint32_t)(int32_t)(int16_t)d0w;
    r->a[2] = a2;

    if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {      /* 0x0AD1D8 */
        d0w = 0x005Cu;                              /* 0x0AD1E2 */
        if (rd16(m, 0x0041F76Eu) == 1u) {
            d0w = (uint16_t)(d0w + 0x48u);
        }
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], 0x00AEu);       /* 0x0AD1F4 */
        r->d[2] = set_word(r->d[2], rd16(m, a2));   /* 0x0AD1F8 */
        push_long(m, r, 0x000AD200u);               /* 0x0AD1FA */
        sub_0AE0BE(m, r);
        push_long(m, r, 0x000AD206u);               /* 0x0AD200 */
        sub_0ADFE2(m, r);
    } else {
        d0w = 0x0014u;                              /* 0x0AD208 */
        if (rd16(m, 0x0041F76Eu) == 1u) {
            d0w = (uint16_t)(d0w + 0x48u);
        }
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], 0x00AEu);       /* 0x0AD21A */
        d2w = (uint16_t)(rd16(m, a2) + 1u);         /* 0x0AD21E..0x0AD220 */
        r->d[2] = set_word(r->d[2], d2w);
        push_long(m, r, 0x000AD22Au);               /* 0x0AD224 */
        sub_0AE0BE(m, r);
        push_long(m, r, 0x000AD230u);               /* 0x0AD22A */
        sub_0ADFE2(m, r);
    }
    r->a[7] += 4u;                                  /* 0x0AD230 rts */
    return 0;
}

/* ROM 0x0AD240: draw left/right corner overlay sprite 2 */
static int sub_0AD240(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w, d2w;
    uint32_t a2 = 0x000AD2C6u;

    if (rd16(m, 0x0041F76Cu) == 2u || rd16(m, 0x0041F76Cu) == 3u) {
        d0w = rd16(m, 0x0041F77Cu);
    } else {
        d0w = rd16(m, 0x0041F782u);
    }
    d0w = (uint16_t)(d0w << 1);                     /* 0x0AD268 */
    a2 += (uint32_t)(int32_t)(int16_t)d0w;
    r->a[2] = a2;

    if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {      /* 0x0AD26C */
        d0w = 0x0058u;                              /* 0x0AD276 */
        if (rd16(m, 0x0041F76Eu) == 1u) {
            d0w = (uint16_t)(d0w + 0x48u);
        }
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], 0x00C6u);       /* 0x0AD288 */
        r->d[2] = set_word(r->d[2], rd16(m, a2));   /* 0x0AD28C */
        push_long(m, r, 0x000AD294u);               /* 0x0AD28E */
        sub_0AE0BE(m, r);
        push_long(m, r, 0x000AD29Au);               /* 0x0AD294 */
        sub_0ADFE2(m, r);
    } else {
        d0w = 0x0018u;                              /* 0x0AD29C */
        if (rd16(m, 0x0041F76Eu) == 1u) {
            d0w = (uint16_t)(d0w + 0x48u);
        }
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], 0x00C6u);       /* 0x0AD2AE */
        d2w = (uint16_t)(rd16(m, a2) + 1u);         /* 0x0AD2B2..0x0AD2B4 */
        r->d[2] = set_word(r->d[2], d2w);
        push_long(m, r, 0x000AD2BEu);               /* 0x0AD2B8 */
        sub_0AE0BE(m, r);
        push_long(m, r, 0x000AD2C4u);               /* 0x0AD2BE */
        sub_0ADFE2(m, r);
    }
    r->a[7] += 4u;                                  /* 0x0AD2C4 rts */
    return 0;
}

/* ROM 0x0ACFDA: draw launcher frame, turret, and corner overlays */
static int sub_0ACFDA(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[4]);                       /* 0x0ACFDA movem.l a0-a4,-(a7) */
    push_long(m, r, r->a[3]);
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);

    push_long(m, r, 0x000ACFE2u);                   /* 0x0ACFDE */
    sub_0ACFF4(m, r);
    push_long(m, r, 0x000ACFE6u);                   /* 0x0ACFE2 */
    sub_0AD01C(m, r);
    push_long(m, r, 0x000ACFEAu);                   /* 0x0ACFE6 */
    sub_0AD1AC(m, r);
    push_long(m, r, 0x000ACFEEu);                   /* 0x0ACFEA */
    sub_0AD240(m, r);

    r->a[0] = rd32(m, r->a[7] + 0u);                /* 0x0ACFEE */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->a[7] += 4u;                                  /* 0x0ACFF2 rts */
    return 0;
}

/* partial 0x0AD2D4: VS pressure meter (only active when 41F76E == 2) */
static int sub_0AD2D4(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, 0x0041F76Eu) == 2u) {               /* 0x0AD2D4 */
        /* 0x0AD2E0 (no capture reaches it yet, not counted) */
        return -1;
    }
    r->a[7] += 4u;                                  /* 0x0AD524 rts */
    return 0;
}

/* ROM 0x0AE15C: trigger voice/SFX from table on state change */
static int sub_0AE15C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t m2 = rd16(m, 0x0041F772u);
    uint32_t a0 = r->a[0];
    uint16_t d0w, d1w, snd;
    uint32_t tbl;

    push_long(m, r, r->a[1]);                       /* 0x0AE15C */
    if (m2 != 0x001Au && m2 != 0x0010u && m2 != 0x0011u) { /* 0x0AE160..0x0AE180 */
        d1w = 0u;                                   /* 0x0AE184 */
        d0w = rd8(m, a0 + 0x3Fu);                   /* 0x0AE186..0x0AE188 */
        if (d0w != 0u) {                            /* 0x0AE18C */
            d1w = (uint16_t)(d0w * 0x14u);          /* 0x0AE18E..0x0AE196 */
            d0w = 0xFFFFu;
        }
        d0w = rd8(m, a0 + 0x56u);                   /* 0x0AE19A..0x0AE19C */
        if ((uint8_t)d0w == 5u && rd16(m, a0 + 0xCCu) < 7u) { /* 0x0AE1A0..0x0AE1AC */
            r->d[0] = set_word(r->d[0], d0w);
            r->d[1] = set_word(r->d[1], d1w);
            r->a[1] = rd32(m, r->a[7]);
            r->a[7] += 4u;
            r->a[7] += 4u;
            return 0;
        }
        d0w = (uint16_t)((d0w << 1) + d1w);         /* 0x0AE1B0..0x0AE1B2 */
        r->d[1] = set_word(r->d[1], d1w);
        if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {  /* 0x0AE1B4 */
            tbl = 0x000AE23Au;                      /* 0x0AE202 */
        } else if (rd16(m, 0x0041F76Cu) != 3u) {    /* 0x0AE1BE */
            tbl = 0x000AE302u;                      /* 0x0AE1C8 */
        } else if (m2 == 0x001Au || m2 == 0x000Au) { /* 0x0AE1D0..0x0AE1E2 */
            tbl = (rd8(m, 0x0041F87Cu) == 1u) ? 0x000AE3CAu : 0x000AE302u;
        } else {
            tbl = (rd8(m, 0x0041F85Eu) == 1u) ? 0x000AE3CAu : 0x000AE302u;
        }
        snd = rd16(m, tbl + (uint32_t)(int32_t)(int16_t)d0w); /* 0x0AE208 */
        r->d[0] = set_word(r->d[0], snd);
        wr16(m, a0 + 0x8Au, snd);                   /* 0x0AE20C */
        if (snd != 0xFFFFu) {                       /* 0x0AE210 */
            if (snd != rd16(m, a0 + 0x8Cu)) {       /* 0x0AE21A */
                push_word(m, r, snd);               /* 0x0AE220 */
                push_long(m, r, 0x000AE228u);       /* 0x0AE222 jsr 0x3C72 */
                Pb_003C72(m, r);
                r->a[7] += 2u;                      /* 0x0AE228 */
                wr16(m, a0 + 0x8Cu, rd16(m, a0 + 0x8Au)); /* 0x0AE22C..0x0AE230 */
            }
        } else {
            wr16(m, a0 + 0x8Cu, rd16(m, a0 + 0x8Au));
        }
    }

    r->a[1] = rd32(m, r->a[7]);                     /* 0x0AE234 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x0AE238 rts */
    return 0;
}

/* ROM 0x0AF15E: load character sprite coordinates and flip D3.b */
static int sub_0AF15E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d3w = rd8(m, a0 + 0x3Fu);              /* 0x0AF15E..0x0AF160 */
    uint32_t a2 = rd32(m, 0x000AF594u + (uint32_t)d3w * 4u); /* 0x0AF164 */
    uint16_t d0w, d1w, d2w;

    r->a[2] = a2;
    if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {      /* 0x0AF16C */
        r->d[3] = (r->d[3] & 0xFFFFFF00u) | 1u;     /* 0x0AF178 */
        d2w = rd16(m, a2 + 4u);                     /* 0x0AF17C */
        d1w = rd16(m, a2 + 8u);                     /* 0x0AF180 */
        d0w = rd16(m, a2 + 10u);                    /* 0x0AF184 */
        if (rd16(m, 0x0041F76Eu) == 1u) {           /* 0x0AF188 */
            d0w = (uint16_t)(d0w + 0x48u);          /* 0x0AF194 */
        }
    } else {
        r->d[3] &= 0xFFFFFF00u;                     /* 0x0AF19A clr.b d3 */
        d2w = rd16(m, a2 + 6u);                     /* 0x0AF19C */
        if ((rd8(m, 0x0040AFE5u) == 2u && rd8(m, 0x0040796Au) == 0u) ||
            (rd16(m, 0x0041F76Cu) == 3u &&
             (((rd16(m, 0x0041F772u) == 0x001Au || rd16(m, 0x0041F772u) == 0x000Au) &&
               rd8(m, 0x0041F87Cu) == 1u) ||
              (rd16(m, 0x0041F772u) != 0x001Au && rd16(m, 0x0041F772u) != 0x000Au &&
               rd8(m, 0x0041F85Eu) == 1u)))) {
            d2w = rd16(m, a2 + 4u);                 /* 0x0AF1E6 */
        }
        d1w = rd16(m, a2 + 8u);                     /* 0x0AF1EA */
        d0w = rd16(m, a2 + 12u);                    /* 0x0AF1EE */
        if (rd16(m, 0x0041F76Eu) == 1u) {           /* 0x0AF1F2 */
            d0w = (uint16_t)(d0w + 0x48u);          /* 0x0AF1FE */
        }
        if (rd8(m, a0 + 0x3Fu) == 8u) {             /* 0x0AF20E */
            /* 0x0AF218 (no capture reaches it yet, not counted) */
            return -1;
        }
    }
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->a[7] += 4u;                                  /* 0x0AF2C2 rts */
    return 0;
}

/* partial 0x0AF6D4: character 5 overlay animation (no-op unless +0x3F(A0) == 5) */
static int sub_0AF6D4(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[2]);                       /* 0x0AF6D4 */
    if (rd8(m, r->a[0] + 0x3Fu) == 5u) {            /* 0x0AF6D8 */
        /* 0x0AF6E2 (no capture reaches it yet, not counted) */
        return -1;
    }
    r->d[2] = rd32(m, r->a[7]);                     /* 0x0AF834 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x0AF838 rts */
    return 0;
}

/* partial 0x0AE492: advance and draw character animation */
static int sub_0AE492(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1, a2;
    uint16_t d2w, d3w;
    uint8_t d0b, d1b;

    push_long(m, r, r->a[0]);                       /* 0x0AE492 movem.l d0-d2/a0,-(a7) */
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    push_long(m, r, 0x000AE49Au);                   /* 0x0AE496 */
    if (sub_0AE15C(m, r) < 0) {
        return -1;
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0AE49A */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;

    push_long(m, r, r->d[1]);                       /* 0x0AE49E movem.l d0-d1,-(a7) */
    push_long(m, r, r->d[0]);

    d2w = (uint16_t)r->d[2];
    for (;;) {
        wr8(m, a0, (uint8_t)(rd8(m, a0) & ~0x04u)); /* 0x0AE4A2 */
        d3w = rd8(m, a0 + 0x3Fu);                   /* 0x0AE4A6..0x0AE4A8 */
        a2 = rd32(m, 0x000AF594u + (uint32_t)d3w * 4u); /* 0x0AE4AC */
        a2 = rd32(m, a2);                           /* 0x0AE4B4 */
        d3w = rd8(m, a2 + (uint32_t)(int32_t)(int16_t)d2w); /* 0x0AE4B6..0x0AE4B8 */
        r->d[3] = d3w;
        if (d3w != 0x00FFu) {                       /* 0x0AE4BC */
            break;
        }
        wr8(m, a0 + 0x56u, 0u);                     /* 0x0AE4C2 */
        d2w = 0u;                                   /* 0x0AE4C6 */
        wr8(m, a0 + 7u, 0u);                        /* 0x0AE4C8 */
        wr8(m, a0 + 6u, 0u);                        /* 0x0AE4CC */
    }
    r->a[2] = a2;

    a1 = rd32(m, 0x000C80DCu + (uint32_t)d3w * 4u); /* 0x0AE4D2..0x0AE4D8 */
    d2w = rd16(m, a1);                              /* 0x0AE4DC */
    a1 += 2u;
    if (d2w == 0xFFFFu) {                           /* 0x0AE4DE */
        d2w = (uint16_t)(rd8(m, a0 + 2u) - 1u);     /* 0x0AE4E4..0x0AE4EA */
    }
    r->d[2] = set_word(r->d[2], d2w);

    d0b = rd8(m, a1++);                             /* 0x0AE4EE */
    if (d0b == 0u) {
        r->a[1] = a1;
        r->d[2] = set_word(r->d[2], 0xFFFFu);       /* 0x0AE582 */
        push_long(m, r, 0x000AE58Au);               /* 0x0AE586 */
        if (sub_0AF6D4(m, r) < 0) {
            return -1;
        }
    } else {
        d1b = rd8(m, a1++);                         /* 0x0AE4F4 */
        if (d1b == 0x80u) {                         /* 0x0AE4F8 */
            if (rd8(m, a0 + 0x3Fu) == 7u) {         /* 0x0AE590 */
                /* 0x0AE59A (no capture reaches it yet, not counted) */
                return -1;
            }
            a2 = rd32(m, a1);                       /* 0x0AE65C */
            a1 += 4u;
            r->a[2] = a2;
            push_long(m, r, a1);                    /* 0x0AE65E */
            for (;;) {
                uint32_t cur = a1 + (uint32_t)rd8(m, a0 + 6u) * 2u; /* 0x0AE662..0x0AE66A */
                uint8_t cmd = rd8(m, cur);
                if (cmd == 0xFFu) {                 /* 0x0AE66C */
                    wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x04u)); /* 0x0AE6EA */
                    wr8(m, a0 + 7u, 0u);
                    wr8(m, a0 + 6u, 0u);
                    if (rd8(m, a0 + 0x3Fu) == 7u && rd8(m, a0 + 0x56u) == 6u) {
                        wr8(m, a0 + 6u, 5u);
                    }
                    a1 = rd32(m, r->a[7]);          /* 0x0AE70C */
                    r->a[7] += 4u;
                    a1 += (uint32_t)rd8(m, a0 + 6u) * 2u;
                    break;
                } else if (cmd == 0xFEu) {          /* 0x0AE674 */
                    /* 0x0AE6B2 (no capture reaches it yet, not counted) */
                    return -1;
                } else if (cmd == 0xFDu) {          /* 0x0AE67C */
                    a1 = rd32(m, r->a[7]);          /* 0x0AE6BA */
                    r->a[7] += 4u;
                    a1 += (uint32_t)((uint16_t)rd8(m, a0 + 6u) - 1u) * 2u;
                    wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x04u));
                    break;
                } else if (cmd >= 0x80u) {          /* 0x0AE684 */
                    wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x04u)); /* 0x0AE6A0 */
                    wr8(m, a0 + 6u, (uint8_t)(rd8(m, a0 + 6u) - (cmd & 0x0Fu)));
                    a1 = rd32(m, r->a[7]);
                    r->a[7] += 4u;
                    push_long(m, r, a1);
                } else {
                    uint8_t lim = rd8(m, cur + 1u); /* 0x0AE68C */
                    if (rd8(m, a0 + 7u) >= lim) {   /* 0x0AE690..0x0AE696 */
                        wr8(m, a0 + 7u, 0u);        /* 0x0AE6D4 */
                        wr8(m, a0 + 6u, (uint8_t)(rd8(m, a0 + 6u) + 1u));
                        a1 = rd32(m, r->a[7]);
                        r->a[7] += 4u;
                        push_long(m, r, a1);
                    } else {
                        wr8(m, a0 + 7u, (uint8_t)(rd8(m, a0 + 7u) + 1u)); /* 0x0AE698 */
                        a1 = rd32(m, r->a[7]);      /* 0x0AE70C */
                        r->a[7] += 4u;
                        a1 += (uint32_t)rd8(m, a0 + 6u) * 2u;
                        break;
                    }
                }
            }
            r->a[1] = rd32(m, a2 + (uint32_t)rd8(m, a1) * 4u); /* 0x0AE71A..0x0AE71E */
            push_long(m, r, 0x000AE726u);           /* 0x0AE722 */
            if (sub_0AF15E(m, r) < 0) {
                return -1;
            }
            wr16(m, a0 + 0xC0u, (uint16_t)r->d[0]); /* 0x0AE726 */
            wr16(m, a0 + 0xC2u, (uint16_t)r->d[1]); /* 0x0AE72A */
            push_long(m, r, 0x000AE732u);           /* 0x0AE72E */
            if (sub_0AE004(m, r) < 0) {
                return -1;
            }
            push_long(m, r, 0x000AE58Au);           /* 0x0AE732 -> 0x0AE586 */
            if (sub_0AF6D4(m, r) < 0) {
                return -1;
            }
        } else if (d1b >= 0x90u && (d1b & 0x0Fu) == 0u) { /* 0x0AE500..0x0AE534 */
            /* 0x0AE736 (no capture reaches it yet, not counted) */
            return -1;
        } else {
            if (d1b == 0u || rd8(m, a0 + 7u) >= d1b) { /* 0x0AE4F6..0x0AE53E */
                wr8(m, a0 + 7u, 0u);                /* 0x0AE548 */
                wr8(m, a0 + 6u, (uint8_t)(rd8(m, a0 + 6u) + 1u));
            } else {
                wr8(m, a0 + 7u, (uint8_t)(rd8(m, a0 + 7u) + 1u)); /* 0x0AE540 */
            }
            if (rd8(m, a0 + 6u) >= d0b) {           /* 0x0AE552 */
                wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x04u)); /* 0x0AE55A */
                wr8(m, a0 + 7u, 0u);
                wr8(m, a0 + 6u, 0u);
            }
            r->a[1] = rd32(m, a1 + (uint32_t)rd8(m, a0 + 6u) * 4u); /* 0x0AE566..0x0AE56C */
            push_long(m, r, 0x000AE574u);           /* 0x0AE570 */
            if (sub_0AF15E(m, r) < 0) {
                return -1;
            }
            push_long(m, r, r->d[3]);               /* 0x0AE574 */
            push_long(m, r, r->d[2]);
            push_long(m, r, r->d[1]);
            push_long(m, r, r->d[0]);
            push_long(m, r, 0x000AE57Cu);           /* 0x0AE578 */
            if (sub_0AE004(m, r) < 0) {
                return -1;
            }
            r->d[0] = rd32(m, r->a[7] + 0u);        /* 0x0AE57C */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->d[3] = rd32(m, r->a[7] + 12u);
            r->a[7] += 16u;
            push_long(m, r, 0x000AE58Au);           /* 0x0AE586 */
            if (sub_0AF6D4(m, r) < 0) {
                return -1;
            }
        }
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0AE58A */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                  /* 0x0AE58E rts */
    return 0;
}

/* ROM 0x0ABBF2: update player character animation state */
static int sub_0ABBF2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t d2 = rd8(m, a0 + 0x56u);               /* 0x0ABBF2..0x0ABBF4 */
    uint8_t d0b, d1b;

    r->d[2] = d2;
    if (rd8(m, a0 + 0x57u) != (uint8_t)d2) {        /* 0x0ABBF8 */
        if (rd8(m, a0 + 0x3Fu) == 5u && (uint8_t)d2 >= 2u && (uint8_t)d2 < 5u) { /* 0x0ABBFE..0x0ABC14 */
            wr8(m, 0x0041F841u, (uint8_t)(rd8(m, 0x0041F841u) & ~0x01u));
            wr8(m, a0 + 0xC8u, 0u);
            wr8(m, a0 + 0xC9u, 0u);
            wr8(m, a0 + 0xCAu, 0u);
        }
        wr8(m, a0 + 0x57u, (uint8_t)d2);            /* 0x0ABC2A */
        wr8(m, a0 + 0x58u, 0u);
        wr8(m, a0 + 0x59u, 0u);
        wr8(m, a0 + 0x5Cu, 0u);
        wr8(m, a0 + 0x5Du, 0u);
        wr8(m, a0 + 0xC4u, 0u);
        wr8(m, a0 + 0xC5u, 0u);
        wr8(m, a0 + 0xC6u, 0u);
        wr8(m, a0 + 0xC7u, 0u);
    }

    d0b = rd8(m, a0 + 6u);                          /* 0x0ABC4E */
    d1b = rd8(m, a0 + 7u);                          /* 0x0ABC52 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
    wr8(m, a0 + 6u, rd8(m, a0 + 0x58u));            /* 0x0ABC56 */
    wr8(m, a0 + 7u, rd8(m, a0 + 0x59u));            /* 0x0ABC5C */

    push_long(m, r, 0x000ABC68u);                   /* 0x0ABC62 jsr 0xAE492 */
    if (sub_0AE492(m, r) < 0) {
        return -1;
    }

    wr8(m, a0 + 0x58u, rd8(m, a0 + 6u));            /* 0x0ABC68 */
    wr8(m, a0 + 0x59u, rd8(m, a0 + 7u));            /* 0x0ABC6E */
    wr8(m, a0 + 6u, (uint8_t)r->d[0]);              /* 0x0ABC74 */
    wr8(m, a0 + 7u, (uint8_t)r->d[1]);              /* 0x0ABC78 */

    if ((rd8(m, a0) & 0x04u) != 0u) {               /* 0x0ABC7C */
        uint8_t s = rd8(m, a0 + 0x56u);
        if (s != 8u && s != 9u && s != 10u) {
            if ((rd8(m, 0x0041F83Eu) & 0x02u) != 0u) {
                wr8(m, a0 + 0x56u, 7u);
            } else if (rd16(m, 0x0041F76Cu) == 1u) {
                wr8(m, a0 + 0x56u, 1u);
            } else if ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) {
                wr8(m, a0 + 0x56u, ((rd8(m, 0x0041F83Cu) & 0x02u) != 0u) ? 6u : 1u);
            } else {
                wr8(m, a0 + 0x56u, ((rd8(m, 0x0041F83Du) & 0x02u) != 0u) ? 6u : 1u);
            }
        }
    }

    r->a[7] += 4u;                                  /* 0x0ABCE4 rts */
    return 0;
}

/* ROM 0x0AD526: VS pressure/hurry-up draw (only active when 41F76E == 2) */
static int sub_0AD526(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, 0x0041F76Eu) == 2u) {               /* 0x0AD526 */
        /* 0x0AD532 (no capture reaches it yet, not counted) */
        return -1;
    }
    r->a[7] += 4u;                                  /* 0x0AD542 rts */
    return 0;
}

/* ROM 0x0AD0EC: draw active and next bubbles in launcher */
static int sub_0AD0EC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0;
    int8_t d3b;
    uint16_t d0w;

    push_long(m, r, r->a[4]);                       /* 0x0AD0EC movem.l a0-a4,-(a7) */
    push_long(m, r, r->a[3]);
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);

    a0 = r->a[0];
    d3b = (int8_t)rd8(m, a0 + 0x10u);               /* 0x0AD0F0 */
    if (d3b >= 0) {                                 /* 0x0AD0F4 */
        r->d[3] = set_word(r->d[3], (uint16_t)(int16_t)d3b); /* 0x0AD0F6 */
        r->d[2] = set_word(r->d[2], 0x001Eu);       /* 0x0AD0F8 */
        push_long(m, r, 0x000AD102u);               /* 0x0AD0FC */
        sub_0AE092(m, r);
        d0w = 0x0028u;                              /* 0x0AD102 */
        if (rd16(m, 0x0041F76Eu) == 1u) {           /* 0x0AD106 */
            d0w = (uint16_t)(d0w + 0x48u);          /* 0x0AD110 */
        }
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], 0x0096u);       /* 0x0AD114 */
        push_long(m, r, 0x000AD11Eu);               /* 0x0AD118 */
        sub_0ADFE2(m, r);
    } else {
        d3b = (int8_t)(-d3b);                       /* 0x0AD120 neg.b d3 */
        r->d[3] = set_word(r->d[3], (uint16_t)(int16_t)d3b); /* 0x0AD122 */
        r->d[2] = set_word(r->d[2], 0x001Eu);       /* 0x0AD124 */
        push_long(m, r, 0x000AD12Eu);               /* 0x0AD128 */
        sub_0AE092(m, r);
        d0w = 0x0028u;                              /* 0x0AD12E */
        if (rd16(m, 0x0041F76Eu) == 1u) {           /* 0x0AD132 */
            d0w = (uint16_t)(d0w + 0x48u);          /* 0x0AD13C */
        }
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], 0x0096u);       /* 0x0AD140 */
        push_long(m, r, 0x000AD14Au);               /* 0x0AD144 */
        sub_0ADFF4(m, r);
    }

    r->a[0] = rd32(m, r->a[7] + 0u);                /* 0x0AD14A */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->a[7] += 4u;                                  /* 0x0AD14E rts */
    return 0;
}

/* ROM 0x0ABCE6: hurry-up warning countdown check */
static int sub_0ABCE6(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w, d1w, d3w;

    push_long(m, r, r->a[4]);                       /* 0x0ABCE6 movem.l a0-a4,-(a7) */
    push_long(m, r, r->a[3]);
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);

    if (rd16(m, 0x0041F772u) == 2u) {               /* 0x0ABCEA */
        d3w = 0u;                                   /* 0x0ABCF6 */
        d1w = 0u;                                   /* 0x0ABCF8 */
        d0w = (uint16_t)(0x0258u - rd16(m, r->a[0] + 0x54u)); /* 0x0ABCFA..0x0ABCFE */
        for (;;) {
            d1w = (uint16_t)(d1w + 0x001Eu);         /* 0x0ABD02 */
            if (d0w == d1w) {                       /* 0x0ABD06..0x0ABD08 */
                if (d0w == 0x1Eu || d0w == 0x5Au || d0w == 0x96u || d0w == 0xD2u || d0w == 0x10Eu) {
                    push_word(m, r, 0x001Au);       /* 0x0ABD3A */
                    push_long(m, r, 0x000ABD44u);   /* 0x0ABD3E */
                    Pb_003C72(m, r);
                    r->a[7] += 2u;                  /* 0x0ABD44 */
                }
                goto draw_warn;
            }
            if (d0w < d1w) {                        /* 0x0ABD0A bcs 0xABD48 */
draw_warn:
                if ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) { /* 0x0ABD48 */
                    d3w = (uint16_t)(d3w + 0x000Cu);
                    d0w = 0x0080u;
                } else {
                    d0w = 0xFFF0u;
                }
                if (rd16(m, 0x0041F76Eu) == 1u) {   /* 0x0ABD5A / 0x0ABD6A */
                    d0w = (uint16_t)(d0w + 0x0048u);
                }
                d1w = 0x00B0u;                      /* 0x0ABD78 */
                {
                    uint8_t ch = rd8(m, r->a[0] + 0x3Fu);
                    uint16_t d2w = (ch == 9u || ch == 0u || ch == 2u) ? 0x001Au : 0x0037u;
                    r->d[0] = set_word(r->d[0], d0w);
                    r->d[1] = set_word(r->d[1], d1w);
                    r->d[2] = set_word(r->d[2], d2w);
                    r->d[3] = set_word(r->d[3], d3w);
                }
                push_long(m, r, 0x000ABDA4u);       /* 0x0ABD9E */
                sub_0AE092(m, r);
                push_long(m, r, 0x000ABDAAu);       /* 0x0ABDA4 */
                if (sub_0ADFDE(m, r) < 0) {
                    return -1;
                }
                break;
            }
            d3w = (uint16_t)(d3w + 1u);             /* 0x0ABD0C */
            if (d3w >= 0x000Cu) {                   /* 0x0ABD10..0x0ABD14 */
                r->d[0] = set_word(r->d[0], d0w);
                r->d[1] = set_word(r->d[1], d1w);
                r->d[3] = set_word(r->d[3], d3w);
                break;
            }
        }
    }

    r->a[0] = rd32(m, r->a[7] + 0u);                /* 0x0ABD16 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->a[7] += 4u;                                  /* 0x0ABD1A rts */
    return 0;
}

/* partial 0x0B3CC6: raycast aim guide to find target bubble/ceiling */
static int sub_0B3CC6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0, a2, a3, a4;
    uint16_t d0w, d1w, d2w;
    uint16_t m6e = rd16(m, 0x0041F76Eu);

    push_long(m, r, r->a[4]);                       /* 0x0B3CC6 movem.l d0-d2/a0-a4,-(a7) */
    push_long(m, r, r->a[3]);
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    a0 = r->a[0];
    a4 = r->a[4];
    if (m6e == 0u) {                                /* 0x0B3CCA */
        a2 = ((rd8(m, 0x0041F838u) & 0x02u) != 0u) ? 0x001170C0u : 0x001172BCu;
    } else if (m6e == 1u) {                         /* 0x0B3CD4 */
        a2 = ((rd8(m, 0x0041F838u) & 0x02u) != 0u) ? 0x00180404u : 0x00180600u;
    } else {
        a2 = ((rd8(m, 0x0041F838u) & 0x02u) != 0u) ? 0x001540E4u : 0x001542E0u;
    }

    d0w = (uint16_t)((int16_t)(int8_t)rd8(m, a0 + 0x10u) << 2); /* 0x0B3D2A..0x0B3D30 */
    a2 += (uint32_t)(int32_t)(int16_t)d0w;          /* 0x0B3D32 */
    a2 = rd32(m, a2);                               /* 0x0B3D34 */
    d1w = 0u;                                       /* 0x0B3D36 */

    for (;;) {
        d2w = rd16(m, a2);                          /* 0x0B3D38 */
        if ((int16_t)d2w < 0) {                     /* 0x0B3D3A bmi */
            if (m6e == 0u || m6e == 1u) {           /* 0x0B3D6A..0x0B3D7C */
                wr16(m, 0x0041F78Cu, 0x2000u);      /* 0x0B3D7E */
            } else {
                wr32(m, 0x0041F680u, 0xFFFFFFFFu);  /* 0x0B3D8A */
                wr16(m, 0x0041F78Cu, rd16(m, a2 + 6u));
            }
            goto done;
        }
        a3 = a4 + (uint32_t)(int32_t)(int16_t)d2w;  /* 0x0B3D3E..0x0B3D40 */
        if ((rd8(m, a3) & 0x80u) != 0u) {           /* 0x0B3D42 */
            wr32(m, 0x0041F680u, a4 + (uint32_t)(int32_t)(int16_t)d2w); /* 0x0B3D5A */
            wr16(m, 0x0041F78Cu, rd16(m, a2 + 6u)); /* 0x0B3D60 */
            break;
        }
        d1w = (uint16_t)(d1w + 1u);                 /* 0x0B3D48 */
        a2 += 8u;                                   /* 0x0B3D4C */
    }

    if (m6e == 0u) {                                /* 0x0B3D9C */
        a2 = ((rd8(m, 0x0041F838u) & 0x02u) != 0u) ? 0x00132308u : 0x00132504u;
    } else if (m6e == 1u) {
        a2 = ((rd8(m, 0x0041F838u) & 0x02u) != 0u) ? 0x001A4DDCu : 0x001A4FD8u;
    } else {
        a2 = ((rd8(m, 0x0041F838u) & 0x02u) != 0u) ? 0x00167B9Cu : 0x00167D98u;
    }
    d0w = (uint16_t)((int16_t)(int8_t)rd8(m, a0 + 0x10u) << 2); /* 0x0B3DFC..0x0B3E02 */
    a2 = rd32(m, a2 + (uint32_t)(int32_t)(int16_t)d0w); /* 0x0B3E04..0x0B3E06 */
    a2 += (uint32_t)(uint16_t)(d1w * 10u);          /* 0x0B3E08..0x0B3E0E */
    wr8(m, 0x0041F855u, rd8(m, a2 + 8u));           /* 0x0B3E10 */
    wr8(m, 0x0041F856u, rd8(m, a2 + 9u));           /* 0x0B3E18 */
    d2w = rd16(m, a2);                              /* 0x0B3E20 */
    wr32(m, 0x0041F694u, a4 + (uint32_t)(int32_t)(int16_t)d2w); /* 0x0B3E22..0x0B3E26 */

done:
    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0B3E2C */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[3] = rd32(m, r->a[7] + 24u);
    r->a[4] = rd32(m, r->a[7] + 28u);
    r->a[7] += 32u;
    r->a[7] += 4u;                                  /* 0x0B3E30 rts */
    return 0;
}

/* partial 0x0B4EBE: advance fixed-point velocity of guide particle A0 */
static int sub_0B4EBE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t d0, d1;

    d0 = rd32(m, a0 + 0x20u) & 0x7FFFFFFFu;         /* 0x0B4EC8 / 0x0B4EEC */
    d1 = rd32(m, a0 + 0x28u) + d0;
    wr32(m, a0 + 0x28u, d1 & 0xFFFFu);
    if ((rd8(m, a0 + 0x20u) & 0x80u) == 0u) {       /* 0x0B4EBE */
        wr16(m, a0 + 0x0Cu, (uint16_t)(rd16(m, a0 + 0x0Cu) + (uint16_t)(d1 >> 16)));
    } else {
        wr16(m, a0 + 0x0Cu, (uint16_t)(rd16(m, a0 + 0x0Cu) - (uint16_t)(d1 >> 16)));
    }

    d0 = rd32(m, a0 + 0x24u) & 0x7FFFFFFFu;         /* 0x0B4F0E */
    d1 = rd32(m, a0 + 0x2Cu) + d0;
    wr32(m, a0 + 0x2Cu, d1 & 0xFFFFu);
    if ((rd8(m, a0 + 0x24u) & 0x80u) == 0u) {
        wr16(m, a0 + 0x0Eu, (uint16_t)(rd16(m, a0 + 0x0Eu) + (uint16_t)(d1 >> 16)));
    } else {
        wr16(m, a0 + 0x0Eu, (uint16_t)(rd16(m, a0 + 0x0Eu) - (uint16_t)(d1 >> 16)));
    }

    r->d[0] = d0 & 0xFFFFu;
    r->d[1] = (d1 >> 16) | (d1 << 16);
    r->a[7] += 4u;                                  /* 0x0B4F5E rts */
    return 0;
}

/* partial 0x0B39F8: bounce guide particle A0 off playfield walls and ceiling */
static int sub_0B39F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d0w, d1w = 0u;
    int16_t x, y, lim;

    if ((rd8(m, a0 + 0x20u) & 0x80u) == 0u) {       /* 0x0B39FA */
        d0w = (uint16_t)((rd8(m, 0x0041F828u) << 4) - 0x0018u); /* 0x0B3A04..0x0B3A0E */
        x = (int16_t)rd16(m, a0 + 0x0Cu);
        if ((int16_t)d0w < x) {                     /* 0x0B3A12..0x0B3A16 */
            wr16(m, a0 + 0x0Cu, d0w);
            wr8(m, a0 + 0x20u, (uint8_t)(rd8(m, a0 + 0x20u) ^ 0x80u));
            d1w = 1u;
        }
    } else {
        d0w = 8u;                                   /* 0x0B3A1C */
        x = (int16_t)rd16(m, a0 + 0x0Cu);
        if ((int16_t)d0w > x) {                     /* 0x0B3A20..0x0B3A24 */
            wr16(m, a0 + 0x0Cu, d0w);
            wr8(m, a0 + 0x20u, (uint8_t)(rd8(m, a0 + 0x20u) ^ 0x80u));
            d1w = 1u;
        }
    }

    d0w = 0x000Eu;                                  /* 0x0B3A34 */
    if (rd16(m, 0x0041F76Eu) != 0u && rd16(m, 0x0041F76Eu) != 1u) {
        d0w = (uint16_t)(d0w - 8u);
    }
    if ((rd8(m, a0 + 0x24u) & 0x80u) != 0u) {       /* 0x0B3A50 */
        y = (int16_t)rd16(m, a0 + 0x0Eu);
        if ((int16_t)d0w > y) {                     /* 0x0B3A5A..0x0B3A5E */
            wr16(m, a0 + 0x0Eu, d0w);
            wr8(m, a0 + 0x24u, (uint8_t)(rd8(m, a0 + 0x24u) ^ 0x80u));
            d1w = 2u;
        }
    } else {
        d0w = (uint16_t)(d0w + 0x00E0u);            /* 0x0B3A70 */
        lim = (int16_t)d0w;
        y = (int16_t)rd16(m, a0 + 0x0Eu);
        if ((uint16_t)lim < (uint16_t)y) {          /* 0x0B3A74..0x0B3A78 bcc */
            wr8(m, a0, (uint8_t)(rd8(m, a0) & ~0x80u));
        }
    }

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[7] += 4u;                                  /* 0x0B3A7E rts */
    return 0;
}

/* ROM 0x0B4CBE: compute cell pointer A1 = A4 + (col + row * width) * 16 */
static int sub_0B4CBE(const f3mem_t *m, f3regs_t *r)
{
    int16_t col = (int16_t)(int8_t)r->d[1];         /* 0x0B4CC2 */
    int16_t row = (int16_t)(int8_t)r->d[2];         /* 0x0B4CC4 */
    uint16_t w = rd8(m, 0x0041F828u);               /* 0x0B4CC6..0x0B4CC8 */
    uint16_t idx;

    push_long(m, r, r->d[5]);                       /* 0x0B4CBE */
    idx = (uint16_t)((uint16_t)((uint16_t)row * w) + (uint16_t)col); /* 0x0B4CCE..0x0B4CD0 */
    idx = (uint16_t)(idx << 4);                     /* 0x0B4CD2 */
    r->d[1] = set_word(r->d[1], (uint16_t)col);
    r->d[2] = set_word(r->d[2], idx);
    r->a[1] = r->a[4] + (uint32_t)(int32_t)(int16_t)idx; /* 0x0B4CD4..0x0B4CD6 */
    r->d[5] = rd32(m, r->a[7]);                     /* 0x0B4CD8 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x0B4CDC rts */
    return 0;
}

/* ROM 0x0B1494: look up neighbor cell color D1.b in direction D0.b around A1 */
static int sub_0B1494(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t tbl;
    int16_t dir;
    int8_t c, row;

    push_long(m, r, r->a[1]);                       /* 0x0B1494 movem.l d0/d2/a1,-(a7) */
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[0]);

    if ((rd8(m, 0x0041F838u) & 0x02u) == 0u) {      /* 0x0B1498 */
        tbl = ((rd8(m, a1 + 5u) & 0x01u) != 0u) ? 0x000B1500u : 0x000B150Cu;
    } else {
        tbl = ((rd8(m, a1 + 5u) & 0x01u) == 0u) ? 0x000B1500u : 0x000B150Cu;
    }
    r->a[2] = tbl;

    dir = (int16_t)(int8_t)r->d[0];                 /* 0x0B14C2 */
    r->d[0] = set_word(r->d[0], (uint16_t)dir);
    c = (int8_t)((int8_t)rd8(m, tbl + (uint32_t)(dir * 2)) + (int8_t)rd8(m, a1 + 4u)); /* 0x0B14C4, 0x0B14CC */
    row = (int8_t)((int8_t)rd8(m, tbl + (uint32_t)(dir * 2 + 1)) + (int8_t)rd8(m, a1 + 5u)); /* 0x0B14C8, 0x0B14D0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)c;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)row;

    if ((uint8_t)row < 0x0Fu && row >= 0 && c >= 0 && (uint8_t)c < rd8(m, 0x0041F828u)) { /* 0x0B14D4..0x0B14E8 */
        push_long(m, r, 0x000B14EEu);               /* 0x0B14EA */
        sub_0B4CBE(m, r);
        r->a[2] = r->a[1];                          /* 0x0B14EE */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, r->a[2] + 2u); /* 0x0B14F0 */
    } else {
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;  /* 0x0B14F6 */
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0B14FA */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                                  /* 0x0B14FE rts */
    return 0;
}

/* ROM 0x0B497A: draw aim guide dots when guide power-up active */
static int sub_0B497A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a2;
    uint16_t m72 = rd16(m, 0x0041F772u);
    uint32_t d0, d1;
    uint16_t cnt1, cnt0, d3w, x, y;
    uint8_t ang, b2;

    if ((rd8(m, 0x0041F838u) & 0x80u) == 0u) {      /* 0x0B497A */
        r->a[7] += 4u;
        return 0;
    }
    if (rd8(m, 0x0040AFE4u) == 0u && m72 != 1u && m72 != 2u) { /* 0x0B4986..0x0B49A0 */
        r->a[7] += 4u;
        return 0;
    }
    if ((rd8(m, a0) & 0x80u) == 0u || (rd8(m, a0) & 0x08u) == 0u) { /* 0x0B49A4..0x0B49B0 */
        r->a[7] += 4u;
        return 0;
    }

    b2 = rd8(m, a0 + 0x10u);                        /* 0x0B49B4 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b2;
    if (b2 != rd8(m, a0 + 0x15u)) {                 /* 0x0B49B8 */
        uint16_t d0w;
        uint32_t d0l;
        wr8(m, a0 + 0x15u, b2);                     /* 0x0B49C0 */
        push_long(m, r, 0x000B49C8u);               /* 0x0B49C4 */
        sub_0B3CC6(m, r);
        d0w = rd16(m, 0x0041F78Cu);                 /* 0x0B49C8 */
        wr16(m, a0 + 0xB8u, d0w);                   /* 0x0B49CE */
        d0l = rd32(m, 0x0041F694u);                 /* 0x0B49D2 */
        r->d[0] = d0l;
        wr32(m, a0 + 0xBCu, d0l);                   /* 0x0B49D8 */
    }
    r->d[0] = set_word(r->d[0], rd16(m, a0 + 0xB8u)); /* 0x0B49DC */
    wr16(m, a0 + 0xBAu, (uint16_t)r->d[0]);         /* 0x0B49E0 */

    push_long(m, r, r->a[4]);                       /* 0x0B49E4 movem.l d0-d4/a0-a4,-(a7) */
    push_long(m, r, r->a[3]);
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    ang = rd8(m, a0 + 0x10u);                       /* 0x0B49E8 */
    if ((int8_t)ang >= 0) {                         /* 0x0B49EC */
        int16_t off0 = (int16_t)(int8_t)(0x40u - ang) * 4;
        int16_t off1 = (int16_t)(off0 - 0x100);
        d1 = rd32(m, 0x0000A65Cu + (uint32_t)(int32_t)off1) | 0x80000000u;
        d0 = rd32(m, 0x0000A65Cu + (uint32_t)(int32_t)off0);
    } else {
        int16_t off0 = (int16_t)(int8_t)(ang + 0x40u) * 4;
        int16_t off1 = (int16_t)(off0 - 0x100);
        d1 = rd32(m, 0x0000A65Cu + (uint32_t)(int32_t)off1) | 0x80000000u;
        d0 = rd32(m, 0x0000A65Cu + (uint32_t)(int32_t)off0) | 0x80000000u;
    }

    a2 = 0x0041CC10u;                               /* 0x0B4A3C */
    wr32(m, a2 + 0x20u, d0);                        /* 0x0B4A42 */
    wr32(m, a2 + 0x28u, 0u);
    wr32(m, a2 + 0x24u, d1);                        /* 0x0B4A4A */
    wr32(m, a2 + 0x2Cu, 0u);
    wr8(m, a2, 0x80u);                              /* 0x0B4A52 */
    wr8(m, a2 + 1u, 0u);
    wr16(m, a2 + 0x0Cu, rd16(m, a0 + 0x0Cu));       /* 0x0B4A5A */
    wr16(m, a2 + 0x0Eu, rd16(m, a0 + 0x0Eu));       /* 0x0B4A60 */
    wr8(m, a0 + 0x88u, 0u);                         /* 0x0B4A66 */
    wr8(m, a0 + 0x89u, 0u);                         /* 0x0B4A6A */

    r->d[0] = d0;
    r->d[1] = 0x0000000Fu;                          /* 0x0B4A6E */
    r->a[1] = 0x0000A65Cu;
    r->a[2] = a2;

    for (cnt1 = 15u; ; cnt1--) {
        push_long(m, r, r->d[1]);                   /* 0x0B4A72 */
        if (rd8(m, a0 + 0x89u) == 0u) {             /* 0x0B4A76 */
            wr8(m, a0 + 0x89u, 1u);                 /* 0x0B4A7C */
            cnt0 = (uint16_t)((rd16(m, 0x0041F84Cu) >> 2) & 0x0Eu); /* 0x0B4A82..0x0B4A8A */
        } else {
            cnt0 = 15u;                             /* 0x0B4A90 */
        }
        r->d[0] = set_word(r->d[0], cnt0);

        for (;;) {
            push_long(m, r, r->a[2]);               /* 0x0B4A94 movem.l d0/a0/a2,-(a7) */
            push_long(m, r, r->a[0]);
            push_long(m, r, r->d[0]);
            r->a[0] = a2;                           /* 0x0B4A98 */
            push_long(m, r, 0x000B4A9Eu);           /* 0x0B4A9A */
            sub_0B4EBE(m, r);
            push_long(m, r, 0x000B4AA2u);           /* 0x0B4A9E */
            sub_0B39F8(m, r);
            r->d[0] = rd32(m, r->a[7] + 0u);        /* 0x0B4AA2 */
            r->a[0] = rd32(m, r->a[7] + 4u);
            r->a[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;

            wr16(m, a0 + 0xBAu, (uint16_t)(rd16(m, a0 + 0xBAu) - 1u)); /* 0x0B4AA6 */
            if (rd16(m, a0 + 0xBAu) == 0u) {        /* 0x0B4AAC */
                r->d[1] = rd32(m, r->a[7]);         /* 0x0B4C52 */
                r->a[7] += 4u;
                goto pop_all;
            }
            cnt0 = (uint16_t)(cnt0 - 1u);
            if (cnt0 == 0xFFFFu) {                  /* 0x0B4AB0 dbra d0 */
                r->d[0] = set_word(r->d[0], 0xFFFFu);
                break;
            }
            r->d[0] = set_word(r->d[0], cnt0);
        }

        if (rd8(m, a0 + 0x88u) < 2u) {              /* 0x0B4AB4..0x0B4ABA */
            wr8(m, a0 + 0x88u, (uint8_t)(rd8(m, a0 + 0x88u) + 1u)); /* 0x0B4ABC */
        } else {
            uint8_t c2 = rd8(m, a0 + 2u);
            push_long(m, r, r->a[2]);               /* 0x0B4AC6 movem.l d1/a2,-(a7) */
            push_long(m, r, r->d[1]);
            if (rd16(m, 0x0041F78Cu) != 0x2000u) {  /* 0x0B4ACA */
                if (c2 == 0x21u || c2 == 0x22u) {   /* 0x0B4AD4..0x0B4AE2 */
                    r->a[1] = rd32(m, 0x0041F694u); /* 0x0B4AE4 */
                    r->d[0] &= 0xFFFFFF00u;         /* 0x0B4AEA */
                    for (;;) {
                        push_long(m, r, 0x000B4AF2u); /* 0x0B4AEC */
                        sub_0B1494(m, r);
                        if ((uint8_t)r->d[1] < 9u) { /* 0x0B4AF2 */
                            d3w = (uint16_t)((rd16(m, 0x0041F84Cu) & 7u) + 0x0108u);
                            goto got_col;
                        }
                        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] + 1u);
                        if ((uint8_t)r->d[0] >= 6u) {
                            break;
                        }
                    }
                    if (c2 == 0x21u) {
                        d3w = (uint16_t)((rd16(m, 0x0041F84Cu) & 7u) + 0x0108u);
                        goto got_col;
                    }
                    if (c2 == 0x22u) {
                        d3w = (uint16_t)((rd16(m, 0x0041F84Cu) & 7u) + 0x0108u);
                        goto got_col;
                    }
                } else {
                    r->a[1] = rd32(m, 0x0041F694u); /* 0x0B4B24 */
                    r->d[0] &= 0xFFFFFF00u;         /* 0x0B4B2A */
                    for (;;) {
                        push_long(m, r, 0x000B4B32u); /* 0x0B4B2C */
                        sub_0B1494(m, r);
                        if ((uint8_t)r->d[1] == c2) { /* 0x0B4B32 */
                            d3w = (uint16_t)((rd16(m, 0x0041F84Cu) & 7u) + 0x0108u);
                            goto got_col;
                        }
                        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] + 1u);
                        if ((uint8_t)r->d[0] >= 6u) {
                            break;
                        }
                    }
                }
            }
            if (c2 == 0x21u || c2 == 0x22u) {       /* 0x0B4B44..0x0B4B60 */
                d3w = (uint16_t)((rd16(m, 0x0041F84Cu) & 7u) + 0x0108u);
            } else {
                d3w = (uint16_t)((int16_t)(int8_t)(c2 - 1u) + 0x0108u); /* 0x0B4B64..0x0B4B6C */
            }
got_col:
            r->d[3] = set_word(r->d[3], d3w);
            r->d[1] = rd32(m, r->a[7] + 0u);        /* 0x0B4B80 */
            r->a[2] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;

            x = (uint16_t)(rd16(m, a2 + 0x0Cu) + rd16(m, 0x0041F784u) + 6u); /* 0x0B4B84..0x0B4B8E */
            y = (uint16_t)(rd16(m, a2 + 0x0Eu) + rd16(m, 0x0041F786u) + 6u); /* 0x0B4B92..0x0B4B9C */
            r->d[1] = set_word(r->d[1], x);
            r->d[2] = set_word(r->d[2], y);
            push_word(m, r, 0u);                    /* 0x0B4BA0 */
            push_word(m, r, d3w);                   /* 0x0B4BA4 */
            push_word(m, r, y);                     /* 0x0B4BA6 */
            push_word(m, r, x);                     /* 0x0B4BA8 */
            push_word(m, r, 0u);                    /* 0x0B4BAA */
            push_long(m, r, 0x0001C93Eu);           /* 0x0B4BAE */
            push_long(m, r, 0x000B4BBAu);           /* 0x0B4BB4 */
            Pb_002A70(m, r);
            r->a[7] += 14u;                         /* 0x0B4BBA */
        }

        r->d[1] = rd32(m, r->a[7]);                 /* 0x0B4BBE */
        r->a[7] += 4u;
        if (cnt1 == 0u) {                           /* 0x0B4BC2 dbra d1 */
            r->d[1] = set_word(r->d[1], 0xFFFFu);
            break;
        }
        r->d[1] = set_word(r->d[1], (uint16_t)(cnt1 - 1u));
    }

pop_all:
    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0B4BC6 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->a[0] = rd32(m, r->a[7] + 20u);
    r->a[1] = rd32(m, r->a[7] + 24u);
    r->a[2] = rd32(m, r->a[7] + 28u);
    r->a[3] = rd32(m, r->a[7] + 32u);
    r->a[4] = rd32(m, r->a[7] + 36u);
    r->a[7] += 40u;
    r->a[7] += 4u;                                  /* 0x0B4BCA rts */
    return 0;
}

/* ROM 0x0AC19E: add cell X/Y and scroll offset 41F7B4 to D0.w, D1.w */
static int sub_0AC19E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d0w = (uint16_t)((uint16_t)r->d[0] + rd16(m, a0 + 0x0Cu)); /* 0x0AC19E */
    uint16_t d1w = (uint16_t)((uint16_t)r->d[1] + rd16(m, a0 + 0x0Eu)); /* 0x0AC1A2 */

    if ((rd8(m, 0x0041F838u) & 0x01u) == 0u) {      /* 0x0AC1A6 */
        if ((rd8(m, 0x0041F838u) & 0x04u) != 0u) {  /* 0x0AC1B0 */
            d0w = (uint16_t)(d0w - rd16(m, 0x0041F7B4u));
        } else {
            d0w = (uint16_t)(d0w + rd16(m, 0x0041F7B4u));
        }
    }
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[7] += 4u;                                  /* 0x0AC1C8 rts */
    return 0;
}

/* ROM 0x0AC052: draw top-row iron/special bubbles (type 0x20) */
static int sub_0AC052(const f3mem_t *m, f3regs_t *r)
{
    uint16_t cnt;

    push_long(m, r, r->a[4]);                       /* 0x0AC052 movem.l a0-a4,-(a7) */
    push_long(m, r, r->a[3]);
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);

    wr16(m, 0x0041F7B4u, rd16(m, r->a[0] + 0x1Au)); /* 0x0AC056 */
    r->a[0] = r->a[4];                              /* 0x0AC05E */
    cnt = rd16(m, 0x0041F788u);                     /* 0x0AC060 */
    r->d[0] = set_word(r->d[0], cnt);

    for (;;) {
        uint32_t a0 = r->a[0];
        push_long(m, r, a0);                        /* 0x0AC066 */
        push_long(m, r, r->d[0]);
        if ((rd8(m, a0) & 0x80u) != 0u && rd8(m, a0 + 2u) == 0x20u) { /* 0x0AC06A..0x0AC078 */
            uint16_t m6e = rd16(m, 0x0041F76Eu);
            if (m6e == 0u || m6e == 1u || rd8(m, a0 + 5u) != 0u) {
                uint32_t tbl;
                uint16_t idx, val, d0w;
                if (rd16(m, 0x0041F772u) >= 6u && (rd8(m, 0x0041F838u) & 0x01u) == 0u &&
                    (uint8_t)rd16(m, 0x0041F7BAu) >= rd8(m, a0 + 3u)) {
                    /* 0x0AC0B8 (no capture reaches it yet, not counted) */
                    return -1;
                }
                for (;;) {
                    wr8(m, a0 + 6u, (uint8_t)(rd8(m, a0 + 6u) + 1u)); /* 0x0AC0E4 */
                    idx = (uint16_t)(rd8(m, a0 + 6u) >> 1);
                    tbl = (rd8(m, a0 + 5u) != 0u) ? 0x000AC1CAu : 0x000AC1ECu;
                    val = rd16(m, tbl + (uint32_t)idx * 2u);
                    if ((int16_t)val >= 0) {        /* 0x0AC108 */
                        break;
                    }
                    wr8(m, a0 + 6u, 0u);            /* 0x0AC10A */
                }
                r->a[1] = 0x0001F6A6u;              /* 0x0AC0DE */
                r->a[2] = tbl;
                r->d[0] = set_word(r->d[0], 0u);    /* 0x0AC110 */
                r->d[1] = set_word(r->d[1], 0xFFF8u); /* 0x0AC112 */
                r->d[2] = set_word(r->d[2], val);
                push_long(m, r, 0x000AC11Au);       /* 0x0AC116 */
                sub_0AC19E(m, r);
                push_long(m, r, 0x000AC120u);       /* 0x0AC11A */
                sub_0ADFE2(m, r);

                d0w = 0u;                           /* 0x0AC126 */
                if (rd16(m, 0x0041F76Cu) == 1u && rd16(m, 0x0041F76Eu) != 2u) {
                    d0w = (uint16_t)((rd16(m, 0x0041F782u) & 3u) + 1u);
                }
                r->a[1] = rd32(m, 0x000AC182u + (uint32_t)d0w * 4u); /* 0x0AC14C */
                r->d[2] = set_word(r->d[2], (rd8(m, a0 + 5u) != 0u) ? 0x017Fu : 0x01C0u);
                r->d[0] = set_word(r->d[0], 0u);    /* 0x0AC15E */
                r->d[1] = set_word(r->d[1], 0xFFF8u); /* 0x0AC160 */
                push_long(m, r, 0x000AC168u);       /* 0x0AC164 */
                sub_0AC19E(m, r);
                push_long(m, r, 0x000AC16Eu);       /* 0x0AC168 */
                sub_0ADFE2(m, r);
            }
        }
        r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x0AC16E */
        r->a[0] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        r->a[0] += 0x10u;                           /* 0x0AC172 */
        if (cnt == 0u) {                            /* 0x0AC178 dbra d0 */
            r->d[0] = set_word(r->d[0], 0xFFFFu);
            break;
        }
        cnt = (uint16_t)(cnt - 1u);
        r->d[0] = set_word(r->d[0], cnt);
    }

    r->a[0] = rd32(m, r->a[7] + 0u);                /* 0x0AC17C */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->a[7] += 4u;                                  /* 0x0AC180 rts */
    return 0;
}

/* ROM 0x0AC014: flush batched row of board bubbles via Pb_002C9C */
static int sub_0AC014(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d2w = (uint16_t)r->d[2];

    push_long(m, r, r->a[0]);                       /* 0x0AC014 */
    if ((rd8(m, 0x0041F838u) & 0x01u) == 0u) {      /* 0x0AC018 */
        if ((rd8(m, 0x0041F838u) & 0x04u) != 0u) {  /* 0x0AC022 */
            d1w = (uint16_t)(d1w - rd16(m, 0x0041F7B4u));
        } else {
            d1w = (uint16_t)(d1w + rd16(m, 0x0041F7B4u));
        }
    }
    d1w = (uint16_t)(d1w + rd16(m, 0x0041F784u));    /* 0x0AC03A */
    d2w = (uint16_t)(d2w + rd16(m, 0x0041F786u));    /* 0x0AC040 */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    push_long(m, r, 0x000AC04Cu);                   /* 0x0AC046 jsr 0x2C9C */
    Pb_002C9C(m, r);
    r->a[0] = rd32(m, r->a[7]);                     /* 0x0AC04C */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x0AC050 rts */
    return 0;
}

/* ROM 0x0AC20C: select sprite & palette byte for board bubble A0 */
static int sub_0AC20C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint8_t typ;
    uint16_t d2w;

    if (rd16(m, 0x0041F76Eu) == 2u) {               /* 0x0AC20C */
        /* 0x0AC3D2 (no capture reaches it yet, not counted) */
        return -1;
    }

    push_long(m, r, r->d[0]);                       /* 0x0AC218 */
    if (rd16(m, 0x0041F76Cu) == 1u) {               /* 0x0AC21C */
        if ((rd8(m, a0 + 1u) & 0x20u) != 0u) {      /* 0x0AC228 */
            typ = rd8(m, a0 + 2u);
            if (typ < 9u) {
                r->d[2] = (uint32_t)(uint16_t)(typ - 1u + 0x98u);
                push_long(m, r, 0x000AC24Au);
                sub_0AE0E8(m, r);
                if ((rd8(m, a0) & 0x04u) != 0u) {
                    wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) & ~0x20u));
                    wr8(m, a0 + 6u, 0u);
                    wr8(m, a0 + 7u, 0u);
                }
                goto after_spr;
            }
            goto non_1p_col;
        }
        typ = rd8(m, a0 + 2u);                      /* 0x0AC260 */
        if (typ >= 9u) {                            /* 0x0AC26A */
            goto non_1p_col;
        }
        r->d[2] = (uint32_t)(uint16_t)(typ + 0x8Fu); /* 0x0AC26C */
        if ((rd8(m, a0 + 1u) & 0x10u) != 0u) {      /* 0x0AC270 */
            push_long(m, r, 0x000AC27Eu);           /* 0x0AC278 */
            sub_0AE0E8(m, r);
            if ((rd8(m, a0) & 0x04u) != 0u) {       /* 0x0AC27E */
                wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) & ~0x10u));
            }
        } else {
            push_long(m, r, 0x000AC292u);           /* 0x0AC28C */
            sub_0AE0BE(m, r);
        }
        goto after_spr;
    }

non_1p_col:
    typ = rd8(m, a0 + 2u);                          /* 0x0AC2A8 */
    if (typ < 9u) {
        d2w = (uint16_t)(uint8_t)(typ - 1u);
    } else if (typ < 0x25u) {
        d2w = (uint16_t)(typ - 0x18u);
    } else {
        d2w = (uint16_t)(uint8_t)(typ - 0x25u + 0xD8u);
    }
    r->d[2] = d2w;
    push_long(m, r, 0x000AC2D4u);                   /* 0x0AC2CE */
    sub_0AE0E8(m, r);

after_spr:
    typ = rd8(m, a0 + 2u);                          /* 0x0AC2D4 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | typ;
    if (typ < 9u || typ >= 0x30u) {
        if ((rd8(m, a0 + 1u) & 0x01u) != 0u && (rd8(m, 0x0041F84Cu) & 0x02u) != 0u) {
            r->d[2] = set_word(r->d[2], 0x014Fu);
        }
    }
    if (rd16(m, 0x0041F772u) >= 6u &&
        (uint8_t)rd16(m, 0x0041F7BAu) >= rd8(m, a0 + 3u)) {
        /* 0x0AC310 (no capture reaches it yet, not counted) */
        return -1;
    }
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[2] & 0x00FFu)); /* 0x0AC314..0x0AC316 */
    r->d[0] = rd32(m, r->a[7]);                     /* 0x0AC31A */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x0AC31E rts */
    return 0;
}

/* partial 0x0ABDAE: batch-render board bubbles from A4 grid */
static int sub_0ABDAE(const f3mem_t *m, f3regs_t *r)
{
    uint16_t row, col, d0w;
    uint8_t cols;

    push_long(m, r, r->a[4]);                       /* 0x0ABDAE movem.l a0-a4,-(a7) */
    push_long(m, r, r->a[3]);
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);

    push_long(m, r, 0x000ABDB6u);                   /* 0x0ABDB2 */
    if (sub_0AC052(m, r) < 0) {
        return -1;
    }
    wr16(m, 0x0041F7B4u, rd16(m, r->a[0] + 0x1Au)); /* 0x0ABDB6 */
    r->a[0] = r->a[4];                              /* 0x0ABDBE */

    for (row = 14u; ; row--) {                      /* 0x0ABDC0 */
        r->d[2] = set_word(r->d[2], row);
        push_long(m, r, r->d[2]);                   /* 0x0ABDC4 */
        cols = rd8(m, 0x0041F828u);                 /* 0x0ABDC8..0x0ABDCA */
        if (cols == 0u) {
            r->d[3] = 0u;
            r->d[2] = rd32(m, r->a[7]);
            r->a[7] += 4u;
            break;
        }
        col = (uint16_t)(cols - 1u);                /* 0x0ABDDC */
        d0w = 0u;                                   /* 0x0ABDE0 */
        r->d[3] = (uint32_t)col;
        r->d[0] = set_word(r->d[0], d0w);

        for (;;) {
            uint32_t cell = r->a[0];
            push_long(m, r, cell);                  /* 0x0ABDE2 */
            push_long(m, r, r->d[3]);
            if ((rd8(m, cell) & 0x80u) != 0u) {     /* 0x0ABDE6 */
                uint8_t typ = rd8(m, cell + 2u);
                if (rd16(m, 0x0041F76Cu) != 1u && rd16(m, 0x0041F772u) == 1u) {
                    /* 0x0ABE06 (no capture reaches it yet, not counted) */
                    return -1;
                }
                if (typ == 0u || typ == 0xFFu || typ == 0x20u) { /* 0x0ABEE6..0x0ABEFA */
                    goto check_flush;
                }
                if (rd16(m, 0x0041F772u) >= 6u && (rd8(m, 0x0041F838u) & 0x01u) == 0u &&
                    (uint8_t)rd16(m, 0x0041F7BAu) >= rd8(m, cell + 3u)) {
                    /* 0x0ABF2A (no capture reaches it yet, not counted) */
                    return -1;
                }
                if (rd16(m, 0x0041F76Eu) != 0u && rd16(m, 0x0041F76Eu) != 1u &&
                    rd8(m, cell + 5u) == 0u) {
                    goto next_col;
                }
                if (d0w == 0u) {                    /* 0x0ABFBC */
                    r->d[1] = set_word(r->d[1], rd16(m, cell + 0x0Cu));
                    r->d[2] = set_word(r->d[2], rd16(m, cell + 0x0Eu));
                }
                push_long(m, r, r->d[2]);           /* 0x0ABFC8 */
                push_long(m, r, r->d[1]);
                push_long(m, r, 0x000ABFD0u);       /* 0x0ABFCC */
                if (sub_0AC20C(m, r) < 0) {
                    return -1;
                }
                push_long(m, r, cell);              /* 0x0ABFD0 */
                r->a[0] = r->a[1];                  /* 0x0ABFD4 */
                push_long(m, r, r->d[0]);           /* 0x0ABFD6 */
                push_long(m, r, 0x000ABFE0u);       /* 0x0ABFDA jsr 0x2C7E */
                Pb_002C7E(m, r);
                r->d[0] = rd32(m, r->a[7]);         /* 0x0ABFE0 */
                r->a[7] += 4u;
                d0w = (uint16_t)(d0w + 1u);         /* 0x0ABFE4 */
                r->d[0] = set_word(r->d[0], d0w);
                r->a[0] = rd32(m, r->a[7]);         /* 0x0ABFE8 */
                r->a[7] += 4u;
                r->d[1] = rd32(m, r->a[7] + 0u);    /* 0x0ABFEC */
                r->d[2] = rd32(m, r->a[7] + 4u);
                r->a[7] += 8u;
                goto next_col;
            }
check_flush:
            if (rd16(m, 0x0041F76Eu) == 0u || rd16(m, 0x0041F76Eu) == 1u ||
                rd8(m, cell + 5u) != 0u) {
                if (d0w != 0u) {                    /* 0x0ABF94 */
                    push_long(m, r, 0x000ABF9Cu);   /* 0x0ABF98 */
                    sub_0AC014(m, r);
                    d0w = 0u;                       /* 0x0ABF9C */
                    r->d[0] = set_word(r->d[0], 0u);
                }
            }
next_col:
            r->d[3] = rd32(m, r->a[7] + 0u);        /* 0x0ABFF0 */
            r->a[0] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;
            r->a[0] += 0x10u;                       /* 0x0ABFF4 */
            if (col == 0u) {                        /* 0x0ABFFA dbra d3 */
                r->d[3] = set_word(r->d[3], 0xFFFFu);
                break;
            }
            col = (uint16_t)(col - 1u);
            r->d[3] = set_word(r->d[3], col);
        }

        if (d0w != 0u) {                            /* 0x0ABFFE */
            push_long(m, r, 0x000AC006u);           /* 0x0AC002 */
            sub_0AC014(m, r);
        }
        r->d[2] = rd32(m, r->a[7]);                 /* 0x0AC006 */
        r->a[7] += 4u;
        if (row == 0u) {                            /* 0x0AC00A dbra d2 */
            r->d[2] = set_word(r->d[2], 0xFFFFu);
            break;
        }
    }

    r->a[0] = rd32(m, r->a[7] + 0u);                /* 0x0AC00E */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->a[7] += 4u;                                  /* 0x0AC012 rts */
    return 0;
}

/* ROM 0x0AC7EC: update and draw active shot/score/effect bubble A0 in A3 list */
static int sub_0AC7EC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint8_t t = rd8(m, a0 + 2u);
    uint16_t d0w, d1w, d2w, d4w;

    if (t >= 0x31u && t < 0x39u) {                  /* 0x0AC7EC..0x0AC7FC */
        r->d[2] = (uint32_t)(uint16_t)(t - 0x30u + 0x67u);
        push_long(m, r, 0x000AC812u);               /* 0x0AC80C */
        sub_0AE0E8(m, r);
        d0w = rd16(m, a0 + 0x0Cu);                  /* 0x0AC812 */
        d1w = rd16(m, a0 + 0x0Eu);                  /* 0x0AC816 */
        goto draw_at;
    }
    if (t == 0x39u) {                               /* 0x0AC81E */
        r->d[2] = (uint32_t)(uint16_t)(rd8(m, a0 + 8u) + 0x2Cu);
        push_long(m, r, 0x000AC836u);               /* 0x0AC830 */
        sub_0AE0BE(m, r);
        d0w = rd16(m, a0 + 0x0Cu);                  /* 0x0AC836 */
        d1w = rd16(m, a0 + 0x0Eu);                  /* 0x0AC83A */
        r->d[2] = set_word(r->d[2], 0x0126u);       /* 0x0AC83E */
        goto draw_at;
    }
    if (t == 0x3Au) {                               /* 0x0AC846 */
        r->d[2] = (uint32_t)rd8(m, a0 + 4u);
        push_long(m, r, 0x000AC85Au);               /* 0x0AC854 */
        sub_0AE0E8(m, r);
        if (rd8(m, a0 + 4u) == 0x8Au && (rd8(m, a0) & 0x04u) != 0u) {
            wr8(m, a0, 0u);                         /* 0x0AC868 */
            r->a[7] += 4u;                          /* 0x0AC9C6 rts */
            return 0;
        }
        d0w = rd16(m, a0 + 0x0Cu);
        d1w = rd16(m, a0 + 0x0Eu);
        goto draw_at;
    }
    if (t >= 0x40u && t < 0x48u) {                  /* 0x0AC87A..0x0AC88A */
        r->d[2] = (uint32_t)(uint16_t)(t + 0x60u);
        push_long(m, r, 0x000AC89Cu);               /* 0x0AC896 */
        sub_0AE0E8(m, r);
        d0w = rd16(m, a0 + 0x0Cu);                  /* 0x0AC89C */
        d1w = rd16(m, a0 + 0x0Eu);                  /* 0x0AC8A0 */
        goto draw_at;
    }
    if (t >= 0x48u && t < 0x4Du) {                  /* 0x0AC8A8..0x0AC8AE */
        r->d[2] = (uint32_t)(uint16_t)(t - 0x48u + 0xCBu);
        push_long(m, r, 0x000AC8C4u);               /* 0x0AC8BE */
        sub_0AE0BE(m, r);
        d0w = rd16(m, a0 + 0x0Cu);                  /* 0x0AC8C4 */
        d1w = rd16(m, a0 + 0x0Eu);                  /* 0x0AC8C8 */
        r->d[2] = set_word(r->d[2], 0x0126u);       /* 0x0AC8CC */
        goto draw_at;
    }
    if (t >= 0x51u && t < 0x59u) {                  /* 0x0AC8D4..0x0AC8E2 */
        r->d[2] = (uint32_t)(uint16_t)(t + 0x80u);
        push_long(m, r, 0x000AC8F4u);               /* 0x0AC8EE */
        sub_0AE0E8(m, r);
        d0w = rd16(m, a0 + 0x0Cu);
        d1w = rd16(m, a0 + 0x0Eu);
        goto draw_at;
    }
    if (t == 0x60u) {                               /* 0x0AC900 */
        r->d[2] = set_word(r->d[2], 0x0089u);
        push_long(m, r, 0x000AC912u);               /* 0x0AC90C */
        sub_0AE0E8(m, r);
        d0w = rd16(m, a0 + 0x0Cu);
        d1w = rd16(m, a0 + 0x0Eu);
        goto draw_at;
    }

    if (t == 0u || t == 0xFFu) {                    /* 0x0AC91E..0x0AC92E */
        r->a[7] += 4u;                              /* 0x0AC9C6 rts */
        return 0;
    }
    if ((rd8(m, a0) & 0x20u) != 0u) {               /* 0x0AC932 */
        if (t == 0x21u) {                           /* 0x0AC93A */
            r->d[2] = set_word(r->d[2], 0x0028u);
            push_long(m, r, 0x000AC94Eu);           /* 0x0AC948 */
            sub_0AE0E8(m, r);
            if ((rd8(m, a0) & 0x04u) != 0u) {
                wr8(m, a0, 0u);                     /* 0x0AC98A */
                wr8(m, a0 + 1u, 0u);
                wr8(m, a0 + 2u, 0u);
                r->a[7] += 4u;                      /* 0x0AC9C6 rts */
                return 0;
            }
            d4w = 0u;
            r->d[4] = set_word(r->d[4], d4w);
            d0w = rd16(m, a0 + 0x0Cu);
            d1w = rd16(m, a0 + 0x0Eu);
            goto draw_at;
        }
        if (rd16(m, 0x0041F76Cu) == 1u && rd16(m, 0x0041F76Eu) != 2u) { /* 0x0AC95A */
            r->d[2] = (uint32_t)(uint16_t)(t + 0xA7u);
        } else {
            r->d[2] = set_word(r->d[2], 0x000Du);
        }
        push_long(m, r, 0x000AC984u);               /* 0x0AC97E */
        sub_0AE0E8(m, r);
        if ((rd8(m, a0) & 0x04u) != 0u) {           /* 0x0AC984 */
            wr8(m, a0, 0u);                         /* 0x0AC98A */
            wr8(m, a0 + 1u, 0u);                    /* 0x0AC98C */
            wr8(m, a0 + 2u, 0u);                    /* 0x0AC990 */
            r->a[7] += 4u;                          /* 0x0AC9C6 rts */
            return 0;
        }
        d4w = (rd16(m, 0x0041F76Cu) == 1u && rd16(m, 0x0041F76Eu) != 2u) ? 0xFFF8u : 0xFFF0u;
        r->d[4] = set_word(r->d[4], d4w);
        d0w = (uint16_t)(rd16(m, a0 + 0x0Cu) + d4w); /* 0x0AC9B4 */
        d1w = (uint16_t)(rd16(m, a0 + 0x0Eu) + d4w); /* 0x0AC9BA */
        goto draw_at;
    }

    if (rd16(m, 0x0041F76Eu) == 2u) {               /* 0x0AC9C8 */
        /* 0x0ACA8C (no capture reaches it yet, not counted) */
        return -1;
    }
    if (rd16(m, 0x0041F76Cu) == 1u) {               /* 0x0AC9D4 */
        d2w = (t < 9u) ? (uint16_t)(t + 0x8Fu) :
              (t < 0x25u) ? (uint16_t)(t - 0x18u) :
              (uint16_t)(uint8_t)(t - 0x25u + 0xD8u);
    } else {
        d2w = (t < 9u) ? (uint16_t)(uint8_t)(t - 1u) :
              (t < 0x25u) ? (uint16_t)(t - 0x18u) :
              (uint16_t)(uint8_t)(t - 0x25u + 0xD8u);
    }
    r->d[2] = d2w;
    push_long(m, r, 0x000ACA22u);                   /* 0x0ACA1C */
    sub_0AE0E8(m, r);
    t = rd8(m, a0 + 2u);                            /* 0x0ACA22 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | t;
    if (t < 9u || t >= 0x30u) {
        if (((rd8(m, 0x0041F838u) & 0x01u) != 0u || (rd8(m, a0) & 0x10u) == 0u) &&
            rd16(m, 0x0041F772u) >= 6u && (uint8_t)rd16(m, 0x0041F7BAu) >= rd8(m, a0 + 3u)) {
            /* 0x0ACA5A (no capture reaches it yet, not counted) */
            return -1;
        }
    }
    d0w = rd16(m, a0 + 0x0Cu);                      /* 0x0ACA5E */
    if ((rd8(m, 0x0041F838u) & 0x01u) == 0u) {
        if ((rd8(m, 0x0041F838u) & 0x04u) != 0u) {
            d0w = (uint16_t)(d0w - rd16(m, 0x0041F7B4u));
        } else {
            d0w = (uint16_t)(d0w + rd16(m, 0x0041F7B4u));
        }
    }
    d1w = rd16(m, a0 + 0x0Eu);                      /* 0x0ACA84 */

draw_at:
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    push_long(m, r, 0x000AC9C6u);                   /* 0x0AC9C0 jsr 0xADFE2 */
    sub_0ADFE2(m, r);
    r->a[7] += 4u;                                  /* 0x0AC9C6 rts */
    return 0;
}

/* partial 0x0ACD18: update and render active shot/falling bubbles in A3 list */
static int sub_0ACD18(const f3mem_t *m, f3regs_t *r)
{
    uint16_t cnt;

    push_long(m, r, r->a[4]);                       /* 0x0ACD18 movem.l a0-a4,-(a7) */
    push_long(m, r, r->a[3]);
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);

    wr16(m, 0x0041F7B4u, rd16(m, r->a[0] + 0x1Au)); /* 0x0ACD1C */
    r->a[0] = r->a[3];                              /* 0x0ACD24 */
    cnt = rd16(m, 0x0041F7B2u);                     /* 0x0ACD26 */
    r->d[0] = set_word(r->d[0], cnt);
    if (cnt != 0u) {                                /* 0x0ACD2C */
        cnt = (uint16_t)(cnt - 1u);                 /* 0x0ACD30 */
        r->d[0] = set_word(r->d[0], cnt);
        for (;;) {
            uint32_t cell = r->a[0];
            push_long(m, r, cell);                  /* 0x0ACD34 */
            push_long(m, r, r->d[0]);
            if ((rd8(m, cell) & 0x80u) != 0u) {     /* 0x0ACD38 */
                if (rd8(m, cell + 2u) == 0x20u) {   /* 0x0ACD40 */
                    /* 0x0ACD48 (no capture reaches it yet, not counted) */
                    return -1;
                }
                push_long(m, r, 0x000ACDB2u);       /* 0x0ACDAE */
                if (sub_0AC7EC(m, r) < 0) {
                    return -1;
                }
            }
            r->d[0] = rd32(m, r->a[7] + 0u);        /* 0x0ACDB2 */
            r->a[0] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;
            r->a[0] += 0x10u;                       /* 0x0ACDB6 */
            if (cnt == 0u) {                        /* 0x0ACDBC dbra d0 */
                r->d[0] = set_word(r->d[0], 0xFFFFu);
                break;
            }
            cnt = (uint16_t)(cnt - 1u);
            r->d[0] = set_word(r->d[0], cnt);
        }
    }

    r->a[0] = rd32(m, r->a[7] + 0u);                /* 0x0ACDC0 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->a[7] += 4u;                                  /* 0x0ACDC4 rts */
    return 0;
}

/* ROM 0x0ACAE8: draw loaded bubble in launcher */
static int sub_0ACAE8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint8_t typ;
    uint16_t d2w;

    if (rd16(m, 0x0041F76Eu) == 2u) {               /* 0x0ACAE8 */
        /* 0x0ACB70 (no capture reaches it yet, not counted) */
        return -1;
    }
    typ = rd8(m, a0 + 0x11u);                       /* 0x0ACAF4 */
    if (typ == 0u || typ == 0xFFu) {
        r->a[7] += 4u;                              /* 0x0AC9C6 rts */
        return 0;
    }
    d2w = rd8(m, a0 + 2u);                          /* 0x0ACB08..0x0ACB0A */
    if (d2w < 9u) {                                 /* 0x0ACB0E */
        if (rd16(m, 0x0041F76Cu) == 1u) {           /* 0x0ACB2A */
            r->d[2] = (uint32_t)(uint16_t)(d2w + 0x8Fu);
            push_long(m, r, 0x000ACB3Eu);           /* 0x0ACB38 */
            sub_0AE0E8(m, r);
            goto chk_flip;
        }
        d2w = (uint16_t)(d2w - 1u);
    } else if (d2w < 0x25u) {
        d2w = (uint16_t)(d2w - 0x18u);
    } else {
        d2w = (uint16_t)(uint8_t)(d2w - 0x25u + 0xD8u);
    }
    r->d[2] = d2w;
    push_long(m, r, 0x000ACB4Au);                   /* 0x0ACB44 */
    sub_0AE0E8(m, r);
    if ((rd8(m, a0) & 0x04u) != 0u) {
        wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) & ~0x10u));
    }

chk_flip:
    if ((rd8(m, 0x0041F838u) & 0x01u) != 0u) {      /* 0x0ACB56 */
        /* 0x0ACB60 (no capture reaches it yet, not counted) */
        return -1;
    }
    r->d[0] = set_word(r->d[0], rd16(m, a0 + 0x0Cu)); /* 0x0ACB64 */
    r->d[1] = set_word(r->d[1], rd16(m, a0 + 0x0Eu)); /* 0x0ACB68 */
    push_long(m, r, 0x000AC9C6u);                   /* 0x0ACB6C -> 0x0AC9C0 jsr 0xADFE2 */
    sub_0ADFE2(m, r);
    r->a[7] += 4u;                                  /* 0x0AC9C6 rts */
    return 0;
}

/* ROM 0x0ACBA2: draw next bubble preview */
static int sub_0ACBA2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d0w, d2w;
    uint8_t typ;

    if (rd16(m, 0x0041F76Eu) == 2u) {               /* 0x0ACBA2 */
        /* 0x0ACCB2 (no capture reaches it yet, not counted) */
        return -1;
    }
    typ = rd8(m, a0 + 0x11u);                       /* 0x0ACBAE */
    if (typ == 0u || typ == 0xFFu) {
        r->a[7] += 4u;                              /* 0x0AC9C6 rts */
        return 0;
    }

    d2w = typ;                                      /* 0x0ACBC2..0x0ACBC4 */
    if (d2w < 9u) {                                 /* 0x0ACBC8 */
        if (rd16(m, 0x0041F76Cu) == 1u) {           /* 0x0ACBE4 */
            d2w = (uint16_t)(d2w + 0x8Fu);
        } else {
            d2w = (uint16_t)(d2w - 1u);
        }
    } else if (d2w < 0x25u) {
        d2w = (uint16_t)(d2w - 0x18u);
    } else {
        d2w = (uint16_t)(uint8_t)(d2w - 0x25u + 0xD8u);
    }
    r->d[2] = d2w;

    push_long(m, r, r->d[1]);                       /* 0x0ACBF2 / 0x0ACC2E */
    push_long(m, r, r->d[0]);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a0 + 6u);
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a0 + 7u);
    wr8(m, a0 + 6u, rd8(m, a0 + 0x12u));
    wr8(m, a0 + 7u, rd8(m, a0 + 0x13u));
    push_long(m, r, 0x000ACC10u);
    sub_0AE0E8(m, r);
    wr8(m, a0 + 0x12u, rd8(m, a0 + 6u));
    wr8(m, a0 + 0x13u, rd8(m, a0 + 7u));
    wr8(m, a0 + 6u, (uint8_t)r->d[0]);
    wr8(m, a0 + 7u, (uint8_t)r->d[1]);
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    if ((rd8(m, 0x0041F838u) & 0x01u) != 0u) {      /* 0x0ACC64 */
        /* 0x0ACC6E (no capture reaches it yet, not counted) */
        return -1;
    }
    d0w = ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) ? 0x0060u : 0x0020u; /* 0x0ACC88 */
    if (rd16(m, 0x0041F76Eu) == 1u) {               /* 0x0ACC9C */
        d0w = (uint16_t)(d0w + 0x48u);
    }
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], 0x00BEu);           /* 0x0ACCAA */
    push_long(m, r, 0x000AC9C6u);                   /* 0x0ACCAE -> 0x0AC9C0 jsr 0xADFE2 */
    sub_0ADFE2(m, r);
    r->a[7] += 4u;                                  /* 0x0AC9C6 rts */
    return 0;
}

/* ROM 0x0ACFB6: draw loaded and next bubbles */
static int sub_0ACFB6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];

    push_long(m, r, r->a[4]);                       /* 0x0ACFB6 movem.l a0-a4,-(a7) */
    push_long(m, r, r->a[3]);
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);

    if ((rd8(m, a0) & 0x80u) != 0u && ((rd8(m, a0) & 0x08u) != 0u || (rd8(m, a0) & 0x40u) != 0u)) {
        push_long(m, r, 0x000ACFD0u);               /* 0x0ACFCC */
        if (sub_0ACAE8(m, r) < 0) {
            return -1;
        }
    }
    push_long(m, r, 0x000ACFD4u);                   /* 0x0ACFD0 */
    if (sub_0ACBA2(m, r) < 0) {
        return -1;
    }

    r->a[0] = rd32(m, r->a[7] + 0u);                /* 0x0ACFD4 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->a[7] += 4u;                                  /* 0x0ACFD8 rts */
    return 0;
}

/* partial 0x0AFA34: win/character extra overlay (only active when +0x3F(A0) == 5) */
static int sub_0AFA34(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[2]);                       /* 0x0AFA34 */
    if (rd8(m, r->a[0] + 0x3Fu) == 5u && (rd8(m, 0x0041F841u) & 0x01u) != 0u) {
        /* 0x0AFA4E (no capture reaches it yet, not counted) */
        return -1;
    }
    r->d[2] = rd32(m, r->a[7]);                     /* 0x0AFB46 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x0AFB4A rts */
    return 0;
}

/* partial 0x0A9F80: round clear / game over / continue overlays */
static int sub_0A9F80(const f3mem_t *m, f3regs_t *r)
{
    uint16_t m6c = rd16(m, 0x0041F76Cu);
    uint16_t m72 = rd16(m, 0x0041F772u);

    push_long(m, r, r->a[4]);                       /* 0x0A9F80 movem.l a0-a4,-(a7) */
    push_long(m, r, r->a[3]);
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);

    if (m6c != 1u && m72 == 8u && rd16(m, 0x0041F774u) != 0u) {
        /* 0x0A9FAA (no capture reaches it yet, not counted) */
        return -1;
    }
    if (m72 == 0x000Au || m72 == 0x001Au || m72 == 9u) {
        /* 0x0A9FF0 (no capture reaches it yet, not counted) */
        return -1;
    }

    r->a[0] = rd32(m, r->a[7] + 0u);                /* 0x0AA00C */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->a[7] += 4u;                                  /* 0x0AA010 rts */
    return 0;
}

int Pb_0A8F18(const f3mem_t *m, f3regs_t *r)
{
    uint16_t st = rd16(m, 0x0041F772u);

    if (st != 1u && st != 2u) {                     /* 0x0A8F18..0x0A8F2A */
        /* 0x0A8F2C (no capture reaches it yet, not counted) */
        return -1;
    }

    push_long(m, r, 0x000A8F7Cu);                   /* 0x0A8F78 */
    sub_0A9216(m, r);
    push_long(m, r, 0x000A8F82u);                   /* 0x0A8F7C */
    sub_0ACFDA(m, r);
    push_long(m, r, 0x000A8F88u);                   /* 0x0A8F82 */
    if (sub_0AD2D4(m, r) < 0) return -1;
    push_long(m, r, 0x000A8F8Eu);                   /* 0x0A8F88 */
    if (sub_0ABBF2(m, r) < 0) return -1;
    push_long(m, r, 0x000A8F94u);                   /* 0x0A8F8E */
    if (sub_0AD526(m, r) < 0) return -1;
    push_long(m, r, 0x000A8F98u);                   /* 0x0A8F94 */
    sub_0AD0EC(m, r);
    push_long(m, r, 0x000A8F9Eu);                   /* 0x0A8F98 */
    if (sub_0ABCE6(m, r) < 0) return -1;
    push_long(m, r, 0x000A8FA4u);                   /* 0x0A8F9E */
    sub_0B497A(m, r);
    push_long(m, r, 0x000A8FAAu);                   /* 0x0A8FA4 */
    if (sub_0ABDAE(m, r) < 0) return -1;
    push_long(m, r, 0x000A8FB0u);                   /* 0x0A8FA4 -> 0x0A8FAA */
    if (sub_0ACD18(m, r) < 0) return -1;
    push_long(m, r, 0x000A8FB6u);                   /* 0x0A8FB0 */
    if (sub_0ACFB6(m, r) < 0) return -1;
    push_long(m, r, 0x000A8FBCu);                   /* 0x0A8FB6 */
    if (sub_0AFA34(m, r) < 0) return -1;
    push_long(m, r, 0x000A8FC2u);                   /* 0x0A8FBC */
    if (sub_0A9F80(m, r) < 0) return -1;

    r->a[7] += 4u;                                  /* 0x0A8FC2 rts */
    return 0;
}
