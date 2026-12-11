/* ROM 0x0965A0: multi-phase boss movement and weapon-pattern state machine
 * (phases 0..5 in A4+0xE8: target X selection via 0x09712A, rise, descent,
 * burst fire via 0x097088 / 0x096F0E / 0x096C8C, hover fire, and drift via
 * 0x097282). */
#include "gl_auto.h"

/* ROM 0x09712A: pick target X coordinate A4+0x64 from active player(s). */
static int sGl_09712A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2;
    uint32_t a0;

    d0 = (d0 & 0xFFFFFF00u) | (rd8(m, a5 - 0x34EFu) & 0x03u); /* 0x09712A */
    if ((uint8_t)d0 == 3u) {                    /* 0x097136 bne.b $9714e */
        /* 0x097138..0x09714C (no capture reaches it yet, not counted) */
        a0 = a5 - 0x34ECu;
        r->a[1] = a5 - 0x33ECu;
        d0 = rd32(m, a0 + 0x08u);
        d2 = rd32(m, r->a[1] + 0x08u);
        d2 += d0;
        d2 = (uint32_t)((int32_t)d2 >> 1);
    } else {
        a0 = a5 - 0x34ECu;                      /* 0x09714E */
        if ((uint8_t)d0 != 1u) {                /* 0x097152 */
            a0 = a5 - 0x33ECu;                  /* 0x097158 */
        }
        d2 = rd32(m, a0 + 0x08u);               /* 0x09715C */
    }
    r->a[0] = a0;

    if ((int32_t)d2 <= -0x4000 || (int32_t)d2 >= 0x4000) { /* 0x097160..0x09716E */
        d0 = 0x00004000u;                       /* 0x09719A */
        d1 = rd32(m, a4 + 0x08u);               /* 0x0971A0 */
        if ((int32_t)d2 <= (int32_t)d1) {       /* 0x0971A4 */
            d0 = (uint32_t)(-(int32_t)d0);      /* 0x0971A8 */
        }
        d2 = d0;                                /* 0x0971AA */
    }

    d0 = rd32(m, a4 + 0x08u) - d2;              /* 0x097170..0x097174 */
    if ((d0 & 0x80000000u) != 0u) {             /* 0x097176 */
        d0 = (uint32_t)(-(int32_t)d0);          /* 0x097178 */
    }
    if ((int32_t)d0 <= 0x3000) {                /* 0x09717A..0x097180 */
        d0 = 0x00003000u;                       /* 0x097182 */
        d1 = rd32(m, a4 + 0x08u);               /* 0x097188 */
        if ((int32_t)d2 <= (int32_t)d1) {       /* 0x09718C */
            d0 = (uint32_t)(-(int32_t)d0);      /* 0x097190 */
        }
        d2 = d0 + rd32(m, a4 + 0x08u);          /* 0x097192..0x097194 */
    }

    wr32(m, a4 + 0x64u, d2);                    /* 0x0971AE */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[7] += 4u;                              /* 0x0971B2 rts */
    return 0;
}

/* ROM 0x009E5E: cosine table lookup (int16)0x9F76[(uint8)D0]. */
static void sGl_009E5E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu); /* 0x009E62 */
    r->a[0] = 0x00009F76u;                      /* 0x009E5E */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x00009F76u + (uint32_t)idx * 2u); /* 0x009E66..0x009E6A */
    r->a[7] += 4u;                              /* 0x009E6C rts */
}

/* ROM 0x009E4E: sine table lookup (int16)0x9EF6[(uint8)D0]. */
static void sGl_009E4E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu); /* 0x009E52 */
    r->a[0] = 0x00009EF6u;                      /* 0x009E4E */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x00009EF6u + (uint32_t)idx * 2u); /* 0x009E56..0x009E5A */
    r->a[7] += 4u;                              /* 0x009E5C rts */
}

/* ROM 0x03C830: allocate a bullet slot via 0x03C61C and set directional velocity. */
static int sGl_03C830(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t speed;
    uint8_t ang;
    int32_t v;

    push_long(m, r, 0x0003C834u);               /* 0x03C830 jsr $3c61c(pc) */
    if (Gl_03C61C(m, r) < 0) return -1;
    if (r->a[1] == 0u) {                        /* 0x03C642 popped 0x3C834, return to caller */
        r->a[7] += 4u;
        return 0;
    }

    r->d[4] = set_word(r->d[4], (uint16_t)(((r->d[4] & 0x0003u) << 4) + rd16(m, a5 - 0x5CF0u))); /* 0x03C834..0x03C83A */
    speed = rd16(m, 0x0003C59Cu + (uint32_t)(int16_t)(uint16_t)r->d[4] * 2u); /* 0x03C83E */
    r->d[4] = set_word(r->d[4], speed);

    if (rd8(m, a5 - 0x34EFu) == 0u) {           /* 0x03C844..0x03C848 */
        /* 0x03C87A..0x03C884 (no capture reaches it yet, not counted) */
        wr32(m, r->a[1], 0xFFFFFFFFu);
        r->a[1] = 0u;
        r->a[7] += 4u;
        return 0;
    }

    ang = (uint8_t)r->d[5];
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | ang;    /* 0x03C84C */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | ang;    /* 0x03C84E */
    push_long(m, r, 0x0003C856u);               /* 0x03C850 jsr $9e5e.l */
    sGl_009E5E(m, r);
    v = (int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)speed; /* 0x03C856 */
    v = (int32_t)((uint32_t)v << 6);            /* 0x03C858 asl.l #6, d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)((uint32_t)v >> 16); /* 0x03C85A..0x03C85C */
    wr32(m, r->a[1] + 0x14u, r->d[0]);          /* 0x03C85E */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[1]; /* 0x03C862 */
    push_long(m, r, 0x0003C86Au);               /* 0x03C864 jsr $9e4e.l */
    sGl_009E4E(m, r);
    v = (int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)speed; /* 0x03C86A */
    v = (int32_t)((uint32_t)v << 6);            /* 0x03C86C */
    r->d[0] = (uint32_t)(int32_t)(int16_t)((uint32_t)v >> 16); /* 0x03C86E..0x03C870 */
    wr32(m, r->a[1] + 0x18u, r->d[0]);          /* 0x03C872 */
    r->a[7] += 4u;                              /* 0x03C878 rts */
    return 0;
}

/* ROM 0x096C8C: burst bullet fan emitter in state 3. */
static int sGl_096C8C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t diff, prev;
    uint32_t rng;
    uint8_t b5, b6;

    if (rd16(m, a4 + 0xC8u) != 3u) {            /* 0x096C8C..0x096C92 */
        r->a[7] += 4u;                          /* 0x096D4A rts */
        return 0;
    }
    if ((rd8(m, a4 + 0x75u) & 0x02u) == 0u) {   /* 0x096C96..0x096C9C */
        wr8(m, a4 + 0x75u, (uint8_t)(rd8(m, a4 + 0x75u) | 0x02u)); /* 0x096C9E */
        wr8(m, a4 + 0x82u, 0xC0u);              /* 0x096CA4 */
        wr16(m, a4 + 0x100u, 0x8000u);          /* 0x096CAA */
        diff = rd16(m, a5 - 0x5CF0u);           /* 0x096CB0 */
        r->d[0] = set_word(r->d[0], diff);
        r->a[0] = 0x00096D5Cu + (uint32_t)(int16_t)diff * 2u; /* 0x096CB4 */
        wr16(m, a4 + 0xFEu, rd16(m, r->a[0])); /* 0x096CBA */
        r->a[0] = 0x00096D4Cu;                  /* 0x096CBE */
        wr8(m, a4 + 0x80u, rd8(m, 0x00096D4Cu + (uint32_t)(int16_t)diff)); /* 0x096CC2 */
        wr8(m, a4 + 0x81u, 0x0Fu);              /* 0x096CC8 */
        wr16(m, a4 + 0xFCu, 0u);                /* 0x096CCE */
    }
    if (rd8(m, a4 + 0x81u) != 0u) {             /* 0x096CD2..0x096CD6 */
        wr8(m, a4 + 0x81u, (uint8_t)(rd8(m, a4 + 0x81u) - 1u)); /* 0x096CD8 */
        r->a[7] += 4u;                          /* 0x096CDC..0x096D4A */
        return 0;
    }

    prev = rd8(m, a4 + 0xFCu);                  /* 0x096CDE */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)prev;
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0xFEu)); /* 0x096CE2 */
    wr16(m, a4 + 0xFCu, (uint16_t)(rd16(m, a4 + 0xFCu) + (uint16_t)r->d[1])); /* 0x096CE6 */
    if (rd8(m, a4 + 0xFCu) == (uint8_t)prev) {   /* 0x096CEA..0x096CEE */
        r->a[7] += 4u;
        return 0;
    }

    r->d[0] = rd32(m, a4 + 0x08u);              /* 0x096CF0 */
    r->d[1] = rd32(m, a4 + 0x0Cu) - 0x1800u;    /* 0x096CF4..0x096CF8 */
    r->d[4] = 2u;                               /* 0x096CFE */
    rng = rd32(m, a5 - 0x7F0Au);                /* 0x096D00 */
    for (;;) {
        rng = (rng >> 3) | (rng << 29);         /* 0x096D04 ror.l #3, d7 */
        b5 = (uint8_t)(rng & 0x3Fu);            /* 0x096D06..0x096D08 */
        b6 = (uint8_t)(b5 - rd8(m, a4 + 0x100u)); /* 0x096D0C..0x096D0E */
        if ((int8_t)b6 < 0) b6 = (uint8_t)(-(int8_t)b6); /* 0x096D12..0x096D14 */
        if ((int8_t)b6 >= 8) break;             /* 0x096D16..0x096D1A */
        wr8(m, a4 + 0x101u, (uint8_t)(rd8(m, a4 + 0x101u) + 1u)); /* 0x096D1C */
        if ((int8_t)rd8(m, a4 + 0x101u) >= 4) break; /* 0x096D20..0x096D26 */
    }
    r->d[7] = rng;
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | b6;
    wr8(m, a4 + 0x100u, b5);                    /* 0x096D28 */
    b5 = (uint8_t)((uint8_t)(b5 - 0x1Fu) + rd8(m, a4 + 0x82u)); /* 0x096D2C..0x096D30 */
    r->d[5] = (rng & 0xFFFFFF00u) | b5;
    r->a[0] = a4 + 0x08u;                       /* 0x096D34 */
    push_long(m, r, 0x00096D3Eu);               /* 0x096D38 jsr $3c830.l */
    if (sGl_03C830(m, r) < 0) return -1;
    wr8(m, a4 + 0x80u, (uint8_t)(rd8(m, a4 + 0x80u) - 1u)); /* 0x096D3E */
    if (rd8(m, a4 + 0x80u) == 0u) {             /* 0x096D42 */
        wr8(m, a4 + 0x75u, (uint8_t)(rd8(m, a4 + 0x75u) & ~0x02u)); /* 0x096D44 */
    }
    r->a[7] += 4u;                              /* 0x096D4A rts */
    return 0;
}

/* ROM 0x096F0E: scripted type-0x2B child spawner driven by table at 0x097C66. */
static int sGl_096F0E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t tbl;
    uint16_t d5, d6;

    if (rd16(m, a4 + 0xC8u) == 3u) {            /* 0x096F0E..0x096F14 */
        if ((rd8(m, a4 + 0x75u) & 0x01u) == 0u) { /* 0x096F18..0x096F1E */
            wr8(m, a4 + 0x75u, (uint8_t)(rd8(m, a4 + 0x75u) | 0x01u)); /* 0x096F20 */
            r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x5CF0u)); /* 0x096F26 */
            wr32(m, a4 + 0xF4u, 0x00097C66u);   /* 0x096F2A */
            tbl = 0x00097C66u;
            wr16(m, a4 + 0xFAu, rd16(m, tbl - 2u)); /* 0x096F32 */
            wr16(m, a4 + 0x7Cu, rd16(m, tbl));      /* 0x096F3C */
            wr16(m, a4 + 0x7Eu, 0u);            /* 0x096F44 */
        }
        while ((int16_t)rd16(m, a4 + 0x7Cu) < 0) { /* 0x096F48..0x096F4C */
            r->a[0] = 0x00097C66u;              /* 0x096F4E lea.l $97c66(pc),a0 */
            d5 = rd16(m, a4 + 0x7Eu);           /* 0x096F54 */
            r->d[5] = set_word(r->d[5], d5);
            tbl = rd32(m, a4 + 0xF4u);
            uint32_t entry = tbl + (uint32_t)(int16_t)d5 * 8u;
            r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, entry + 4u) + rd32(m, a4 + 0x08u); /* 0x096F60..0x096F74 */
            r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, entry + 6u) + rd32(m, a4 + 0x0Cu); /* 0x096F68..0x096F78 */
            r->d[2] = 0u;                       /* 0x096F5C */
            r->d[3] = 0x0000002Bu;              /* 0x096F7C */
            d6 = rd16(m, a5 - 0x5CF0u);         /* 0x096F8A */
            r->d[6] = set_word(r->d[6], d6);
            r->d[4] = ((uint32_t)rd16(m, entry + 2u) << 16) |
                      rd16(m, 0x00097C44u + (uint32_t)(int16_t)d6 * 2u); /* 0x096F80..0x096F8E */
            push_long(m, r, 0x00096F9Au);       /* 0x096F94 jsr $4221a.l */
            if (Gl_04221A(m, r) < 0) return -1;
            wr16(m, a4 + 0x7Eu, (uint16_t)(rd16(m, a4 + 0x7Eu) + 1u)); /* 0x096F9A */
            r->d[0] = set_word(r->d[0], rd16(m, a4 + 0xFAu)); /* 0x096F9E */
            if ((uint16_t)r->d[0] <= rd16(m, a4 + 0x7Eu)) { /* 0x096FA2..0x096FA6 */
                wr8(m, a4 + 0x75u, (uint8_t)(rd8(m, a4 + 0x75u) & ~0x01u)); /* 0x096FB6 */
                break;
            }
            d5 = rd16(m, a4 + 0x7Eu);           /* 0x096FA8 */
            r->d[5] = set_word(r->d[5], d5);
            tbl = rd32(m, a4 + 0xF4u);
            wr16(m, a4 + 0x7Cu, rd16(m, tbl + (uint32_t)(int16_t)d5 * 8u)); /* 0x096FAC */
        }
    }
    wr16(m, a4 + 0x7Cu, (uint16_t)(rd16(m, a4 + 0x7Cu) - 1u)); /* 0x096FBC */
    r->a[7] += 4u;                              /* 0x096FC0 rts */
    return 0;
}

int Gl_0965A0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1;
    uint16_t phase;

    if (rd16(m, a4 + 0xE8u) == 0u) {            /* 0x0965A0 tst.w $e8(a4) ; bne */
        push_long(m, r, 0x000965ACu);           /* 0x0965A8 jsr $9712a(pc) */
        sGl_09712A(m, r);
        wr16(m, a4 + 0xE8u, 1u);                /* 0x0965AC */
        wr16(m, a4 + 0xEAu, 0u);                /* 0x0965B2 */
        wr16(m, a4 + 0xCEu, 0u);                /* 0x0965B6 */
    }

    phase = rd16(m, a4 + 0xE8u);
    if (phase == 2u) {                          /* 0x0965BA..0x0965C0 */
        push_long(m, r, 0x0009662Eu);           /* 0x09662A jsr $970da(pc) */
        if (Gl_0970DA(m, r) < 0) return -1;
        d0 = rd32(m, a4 + 0x08u);               /* 0x09662E */
        d1 = rd32(m, a4 + 0x64u) - d0;          /* 0x096632..0x096636 */
        d1 = (uint32_t)((int32_t)d1 >> 6);      /* 0x096638 */
        wr32(m, a4 + 0x18u, d1);                /* 0x09663A */
        wr32(m, a4 + 0x08u, d0 + d1);           /* 0x09663E */
        d0 = rd32(m, a4 + 0x1Cu);               /* 0x096642 */
        d1 = 0x00000280u - d0;                  /* 0x096646..0x09664C */
        d1 = (uint32_t)((int32_t)d1 >> 7);      /* 0x09664E */
        d0 += d1;                               /* 0x096650 */
        d1 = (uint32_t)((int32_t)d1 >> 1);      /* 0x096652 */
        d0 += d1;                               /* 0x096654 */
        wr32(m, a4 + 0x1Cu, d0);                /* 0x096656 */
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0); /* 0x09665A */
        if ((int32_t)d0 >= 0x20) {              /* 0x09665E..0x096666 */
            wr16(m, a4 + 0xE8u, (uint16_t)(rd16(m, a4 + 0xE8u) + 1u)); /* 0x09666A */
        }
        r->d[0] = d0;
        r->d[1] = d1;
    } else if (phase == 3u) {                   /* 0x0965C2..0x0965C8 */
        d0 = rd32(m, a4 + 0x08u);               /* 0x096672 */
        d1 = rd32(m, a4 + 0x64u) - d0;          /* 0x096676..0x09667A */
        d1 = (uint32_t)((int32_t)d1 >> 6);      /* 0x09667C */
        wr32(m, a4 + 0x18u, d1);                /* 0x09667E */
        wr32(m, a4 + 0x08u, d0 + d1);           /* 0x096682 */
        d0 = rd32(m, a4 + 0x1Cu);               /* 0x096686 */
        d1 = 0x00000280u - d0;                  /* 0x09668A..0x096690 */
        d1 = (uint32_t)((int32_t)d1 >> 7);      /* 0x096692 */
        d0 += d1;                               /* 0x096694 */
        d1 = (uint32_t)((int32_t)d1 >> 1);      /* 0x096696 */
        d0 += d1;                               /* 0x096698 */
        wr32(m, a4 + 0x1Cu, d0);                /* 0x09669A */
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0); /* 0x09669E */
        r->d[0] = d0;
        r->d[1] = d1;
        push_long(m, r, 0x000966A6u);           /* 0x0966A2 jsr $97088(pc) */
        if (Gl_097088(m, r) < 0) return -1;
        if (rd16(m, a4 + 0xC8u) != 2u) {        /* 0x0966A6..0x0966AC */
            push_long(m, r, 0x000966B4u);       /* 0x0966B0 jsr $96f0e(pc) */
            if (sGl_096F0E(m, r) < 0) return -1;
            push_long(m, r, 0x000966B8u);       /* 0x0966B4 jsr $96c8c(pc) */
            if (sGl_096C8C(m, r) < 0) return -1;
            wr16(m, a4 + 0xE8u, (uint16_t)(rd16(m, a4 + 0xE8u) + 1u)); /* 0x0966B8 */
        }
    } else if (phase == 4u) {                   /* 0x0965CC..0x0965D2 */
        d0 = rd32(m, a4 + 0x18u);               /* 0x0966BE */
        d1 = (uint32_t)((int32_t)d0 >> 8);      /* 0x0966C2..0x0966C4 */
        d0 -= d1;                               /* 0x0966C6 */
        wr32(m, a4 + 0x18u, d0);                /* 0x0966C8 */
        wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d0); /* 0x0966CC */
        d0 = rd32(m, a4 + 0x1Cu);               /* 0x0966D0 */
        d1 = 0x00000100u - d0;                  /* 0x0966D4..0x0966DA */
        d1 = (uint32_t)((int32_t)d1 >> 5);      /* 0x0966DC */
        d0 += d1;                               /* 0x0966DE */
        wr32(m, a4 + 0x1Cu, d0);                /* 0x0966E0 */
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0); /* 0x0966E4 */
        r->d[0] = d0;
        r->d[1] = d1;
        if ((rd8(m, a4 + 0x75u) & 0x01u) != 0u) { /* 0x0966E8..0x0966EE */
            push_long(m, r, 0x000966F4u);       /* 0x0966F0 jsr $96f0e(pc) */
            if (sGl_096F0E(m, r) < 0) return -1;
        }
        if ((rd8(m, a4 + 0x75u) & 0x02u) != 0u) { /* 0x0966F4..0x0966FA */
            push_long(m, r, 0x00096700u);       /* 0x0966FC jsr $96c8c(pc) */
            if (sGl_096C8C(m, r) < 0) return -1;
        }
        wr16(m, a4 + 0xCEu, (uint16_t)(rd16(m, a4 + 0xCEu) + 1u)); /* 0x096700 */
        if (rd16(m, a4 + 0xCEu) == 0x003Cu) {  /* 0x096704..0x09670A */
            wr16(m, a4 + 0xE8u, (uint16_t)(rd16(m, a4 + 0xE8u) + 1u)); /* 0x09670C */
            wr16(m, a4 + 0xEAu, 0u);            /* 0x096710 */
        }
    } else if (phase == 5u) {                   /* 0x0965D6..0x0965DC */
        push_long(m, r, 0x0009671Au);           /* 0x096716 jsr $97282(pc) */
        if (Gl_097282(m, r) < 0) return -1;
        wr16(m, a4 + 0xCEu, (uint16_t)(rd16(m, a4 + 0xCEu) + 1u)); /* 0x09671A */
        if (rd16(m, a4 + 0xCEu) == 0x0050u) {  /* 0x09671E..0x096724 */
            wr32(m, a4 + 0xE8u, 0u);            /* 0x096728 clr.l $e8(a4) */
            wr16(m, a4 + 0xCAu, (uint16_t)(rd16(m, a4 + 0xCAu) + 1u)); /* 0x09672C */
        }
    } else {                                    /* phase 1: 0x0965E0 */
        push_long(m, r, 0x000965E4u);           /* 0x0965E0 jsr $970da(pc) */
        if (Gl_0970DA(m, r) < 0) return -1;
        d0 = rd32(m, a4 + 0x08u);               /* 0x0965E4 */
        d1 = rd32(m, a4 + 0x64u) - d0;          /* 0x0965E8..0x0965EC */
        d1 = (uint32_t)((int32_t)d1 >> 6);      /* 0x0965EE */
        wr32(m, a4 + 0x18u, d1);                /* 0x0965F0 */
        wr32(m, a4 + 0x08u, d0 + d1);           /* 0x0965F4 */
        d0 = rd32(m, a4 + 0x1Cu);               /* 0x0965F8 */
        d1 = 0xFFFFFDC0u - d0;                  /* 0x0965FC..0x096602 */
        d1 = (uint32_t)((int32_t)d1 >> 3);      /* 0x096604 */
        d0 += d1;                               /* 0x096606 */
        wr32(m, a4 + 0x1Cu, d0);                /* 0x096608 */
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0); /* 0x09660C */
        wr16(m, a4 + 0xEAu, (uint16_t)(rd16(m, a4 + 0xEAu) + 1u)); /* 0x096610 */
        if (rd16(m, a4 + 0xEAu) == 0x001Eu) {  /* 0x096614..0x09661A */
            wr16(m, a4 + 0xE8u, (uint16_t)(rd16(m, a4 + 0xE8u) + 1u)); /* 0x09661E */
            wr16(m, a4 + 0xEAu, 0u);            /* 0x096622 */
        }
        r->d[0] = d0;
        r->d[1] = d1;
    }

    r->a[7] += 4u;                              /* 0x096726 / 0x096730 rts */
    return 0;
}
