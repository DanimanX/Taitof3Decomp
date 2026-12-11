/* ROM 0x096410: multi-phase boss movement and weapon-pattern state machine
 * (phases 0..5 in A4+0xE8: target X selection via 0x09712A, rise, descent,
 * burst fire via 0x097088 / 0x096F0E / 0x096E66, hover fire, and drift via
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

/* ROM 0x03A3B8: allocate a 0x180 object slot from 0x414208 / 0x418A08. */
static void sGl_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = 0u;
    uint8_t b;
    uint16_t n;
    int found = 0;

    push_long(m, r, r->d[7]);                   /* 0x03A3B8 move.l d7,-(a7) */
    b = (uint8_t)~rd8(m, a5 + 0x6209u);         /* 0x03A3BA not.b $6209(a5) */
    wr8(m, a5 + 0x6209u, b);
    if ((b & 0x80u) != 0u) {                    /* 0x03A3BE bmi 0x03A3DE */
        a1 = 0x00418A08u;                       /* 0x03A3DE */
        n = 0x2Fu;                              /* 0x03A3E4 */
        for (;;) {
            a1 -= 0x180u;                       /* 0x03A3E8 */
            if (rd16(m, a1) == 0u) { found = 1; break; } /* 0x03A3EC */
            if (n == 0u) break;                 /* 0x03A3F0 */
            n--;
        }
    } else {
        a1 = 0x00414208u;                       /* 0x03A3C0 */
        n = 0x2Fu;                              /* 0x03A3C6 */
        for (;;) {
            if (rd16(m, a1) == 0u) { found = 1; break; } /* 0x03A3CA */
            if (n == 0u) break;                 /* 0x03A3D2 */
            n--;
            a1 += 0x180u;                       /* 0x03A3CE */
        }
    }
    r->d[7] = rd32(m, r->a[7]);                 /* 0x03A3D6 / 0x03A3F4 */
    r->a[7] += 4u;
    if (!found) {
        a1 = 0u;                                /* 0x03A3D8 / 0x03A3F6 */
    } else {
        wr16(m, a1, (uint16_t)r->d[3]);         /* 0x03A3FC */
        wr32(m, a1 + 4u, rd32(m, 0x0003904Cu + (uint32_t)(int16_t)(uint16_t)r->d[3] * 4u)); /* 0x03A3FE */
        wr32(m, a1 + 8u, r->d[0]);              /* 0x03A406 */
        wr32(m, a1 + 12u, r->d[1]);
        wr32(m, a1 + 16u, r->d[2]);
        wr32(m, a1 + 0x40u, r->d[4]);           /* 0x03A40C */
        wr32(m, a1 + 0x3Cu, 0u);                /* 0x03A410 */
        wr16(m, a1 + 0x34u, 0u);                /* 0x03A414 */
        wr16(m, a1 + 0x3Au, 0u);                /* 0x03A418 */
        wr16(m, a1 + 0x24u, 0x07FFu);           /* 0x03A41C */
        wr16(m, a1 + 0x26u, 0x07FFu);           /* 0x03A422 */
    }
    r->a[1] = a1;
    r->a[7] += 4u;                              /* 0x03A42C rts */
}

/* ROM 0x096E66: scripted type-0x2A child spawner driven by table at 0x097C02. */
static int sGl_096E66(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t tbl;
    uint16_t d5;

    if (rd16(m, a4 + 0xC8u) == 3u) {            /* 0x096E66..0x096E6C */
        if ((rd8(m, a4 + 0x75u) & 0x04u) == 0u) { /* 0x096E70..0x096E76 */
            wr8(m, a4 + 0x75u, (uint8_t)(rd8(m, a4 + 0x75u) | 0x04u)); /* 0x096E78 */
            r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x5CF0u)); /* 0x096E7E */
            wr32(m, a4 + 0xF0u, 0x00097C02u);   /* 0x096E82 */
            tbl = 0x00097C02u;
            wr16(m, a4 + 0xF8u, rd16(m, tbl - 2u)); /* 0x096E8A */
            wr16(m, a4 + 0x78u, rd16(m, tbl));      /* 0x096E94 */
            wr16(m, a4 + 0x7Au, 0u);            /* 0x096E9C */
        }
        while ((int16_t)rd16(m, a4 + 0x78u) < 0) { /* 0x096EA0..0x096EA4 */
            d5 = rd16(m, a4 + 0x7Au);           /* 0x096EA6 */
            r->d[5] = set_word(r->d[5], d5);
            tbl = rd32(m, a4 + 0xF0u);
            uint32_t entry = tbl + (uint32_t)(int16_t)d5 * 8u;
            r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, entry + 4u) + rd32(m, a4 + 0x08u); /* 0x096EB2..0x096EC6 */
            r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, entry + 6u) + rd32(m, a4 + 0x0Cu); /* 0x096EBA..0x096ECA */
            r->d[2] = 0u;                       /* 0x096EAE */
            r->d[3] = 0x0000002Au;              /* 0x096ECE */
            r->d[4] = ((uint32_t)rd16(m, entry + 2u) << 16) | 0x0002u; /* 0x096ED2..0x096EDC */
            push_long(m, r, 0x00096EE6u);       /* 0x096EE0 jsr $3a3b8.l */
            sGl_03A3B8(m, r);
            wr16(m, a4 + 0x7Au, (uint16_t)(rd16(m, a4 + 0x7Au) + 1u)); /* 0x096EE6 */
            r->d[0] = set_word(r->d[0], rd16(m, a4 + 0xF8u)); /* 0x096EEA */
            if ((uint16_t)r->d[0] <= rd16(m, a4 + 0x7Au)) { /* 0x096EEE..0x096EF2 */
                wr8(m, a4 + 0x75u, (uint8_t)(rd8(m, a4 + 0x75u) & ~0x04u)); /* 0x096F02 */
                break;
            }
            d5 = rd16(m, a4 + 0x7Au);           /* 0x096EF4 */
            r->d[5] = set_word(r->d[5], d5);
            tbl = rd32(m, a4 + 0xF0u);
            wr16(m, a4 + 0x78u, rd16(m, tbl + (uint32_t)(int16_t)d5 * 8u)); /* 0x096EF8 */
        }
    }
    wr16(m, a4 + 0x78u, (uint16_t)(rd16(m, a4 + 0x78u) - 1u)); /* 0x096F08 */
    r->a[7] += 4u;                              /* 0x096F0C rts */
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

int Gl_096410(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1;
    uint16_t phase;

    if (rd16(m, a4 + 0xE8u) == 0u) {            /* 0x096410 tst.w $e8(a4) ; bne */
        push_long(m, r, 0x0009641Cu);           /* 0x096418 jsr $9712a(pc) */
        sGl_09712A(m, r);
        wr16(m, a4 + 0xE8u, 1u);                /* 0x09641C */
        wr16(m, a4 + 0xEAu, 0u);                /* 0x096422 */
        wr16(m, a4 + 0xCEu, 0u);                /* 0x096426 */
    }

    phase = rd16(m, a4 + 0xE8u);
    if (phase == 2u) {                          /* 0x09642A..0x096430 */
        push_long(m, r, 0x0009649Eu);           /* 0x09649A jsr $970da(pc) */
        if (Gl_0970DA(m, r) < 0) return -1;
        d0 = rd32(m, a4 + 0x08u);               /* 0x09649E */
        d1 = rd32(m, a4 + 0x64u) - d0;          /* 0x0964A2..0x0964A6 */
        d1 = (uint32_t)((int32_t)d1 >> 6);      /* 0x0964A8 */
        wr32(m, a4 + 0x18u, d1);                /* 0x0964AA */
        wr32(m, a4 + 0x08u, d0 + d1);           /* 0x0964AE */
        d0 = rd32(m, a4 + 0x1Cu);               /* 0x0964B2 */
        d1 = 0x00000220u - d0;                  /* 0x0964B6..0x0964BC */
        d1 = (uint32_t)((int32_t)d1 >> 7);      /* 0x0964BE */
        d0 += d1;                               /* 0x0964C0 */
        d1 = (uint32_t)((int32_t)d1 >> 1);      /* 0x0964C2 */
        d0 += d1;                               /* 0x0964C4 */
        wr32(m, a4 + 0x1Cu, d0);                /* 0x0964C6 */
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0); /* 0x0964CA */
        if ((int32_t)d0 >= 0x20) {              /* 0x0964CE..0x0964D6 */
            wr16(m, a4 + 0xE8u, (uint16_t)(rd16(m, a4 + 0xE8u) + 1u)); /* 0x0964DA */
        }
        r->d[0] = d0;
        r->d[1] = d1;
    } else if (phase == 3u) {                   /* 0x096432..0x096438 */
        d0 = rd32(m, a4 + 0x08u);               /* 0x0964E2 */
        d1 = rd32(m, a4 + 0x64u) - d0;          /* 0x0964E6..0x0964EA */
        d1 = (uint32_t)((int32_t)d1 >> 6);      /* 0x0964EC */
        wr32(m, a4 + 0x18u, d1);                /* 0x0964EE */
        wr32(m, a4 + 0x08u, d0 + d1);           /* 0x0964F2 */
        d0 = rd32(m, a4 + 0x1Cu);               /* 0x0964F6 */
        d1 = 0x00000220u - d0;                  /* 0x0964FA..0x096500 */
        d1 = (uint32_t)((int32_t)d1 >> 7);      /* 0x096502 */
        d0 += d1;                               /* 0x096504 */
        d1 = (uint32_t)((int32_t)d1 >> 1);      /* 0x096506 */
        d0 += d1;                               /* 0x096508 */
        wr32(m, a4 + 0x1Cu, d0);                /* 0x09650A */
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0); /* 0x09650E */
        r->d[0] = d0;
        r->d[1] = d1;
        push_long(m, r, 0x00096516u);           /* 0x096512 jsr $97088(pc) */
        if (Gl_097088(m, r) < 0) return -1;
        if (rd16(m, a4 + 0xC8u) != 2u) {        /* 0x096516..0x09651C */
            push_long(m, r, 0x00096522u);       /* 0x09651E jsr $96f0e(pc) */
            if (sGl_096F0E(m, r) < 0) return -1;
            push_long(m, r, 0x00096526u);       /* 0x096522 jsr $96e66(pc) */
            sGl_096E66(m, r);
            wr16(m, a4 + 0xE8u, (uint16_t)(rd16(m, a4 + 0xE8u) + 1u)); /* 0x096526 */
        }
    } else if (phase == 4u) {                   /* 0x09643C..0x096442 */
        d0 = rd32(m, a4 + 0x18u);               /* 0x09652C */
        d1 = (uint32_t)((int32_t)d0 >> 8);      /* 0x096530..0x096532 */
        d0 -= d1;                               /* 0x096534 */
        wr32(m, a4 + 0x18u, d0);                /* 0x096536 */
        wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d0); /* 0x09653A */
        d0 = rd32(m, a4 + 0x1Cu);               /* 0x09653E */
        d1 = 0x00000170u - d0;                  /* 0x096542..0x096548 */
        d1 = (uint32_t)((int32_t)d1 >> 5);      /* 0x09654A */
        d0 += d1;                               /* 0x09654C */
        wr32(m, a4 + 0x1Cu, d0);                /* 0x09654E */
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0); /* 0x096552 */
        r->d[0] = d0;
        r->d[1] = d1;
        if ((rd8(m, a4 + 0x75u) & 0x01u) != 0u) { /* 0x096556..0x09655C */
            push_long(m, r, 0x00096562u);       /* 0x09655E jsr $96f0e(pc) */
            if (sGl_096F0E(m, r) < 0) return -1;
        }
        if ((rd8(m, a4 + 0x75u) & 0x04u) != 0u) { /* 0x096562..0x096568 */
            push_long(m, r, 0x0009656Eu);       /* 0x09656A jsr $96e66(pc) */
            sGl_096E66(m, r);
        }
        wr16(m, a4 + 0xCEu, (uint16_t)(rd16(m, a4 + 0xCEu) + 1u)); /* 0x09656E */
        if (rd16(m, a4 + 0xCEu) == 0x003Cu) {  /* 0x096572..0x096578 */
            wr16(m, a4 + 0xE8u, (uint16_t)(rd16(m, a4 + 0xE8u) + 1u)); /* 0x09657A */
            wr16(m, a4 + 0xEAu, 0u);            /* 0x09657E */
        }
    } else if (phase == 5u) {                   /* 0x096446..0x09644C */
        push_long(m, r, 0x00096588u);           /* 0x096584 jsr $97282(pc) */
        if (Gl_097282(m, r) < 0) return -1;
        wr16(m, a4 + 0xCEu, (uint16_t)(rd16(m, a4 + 0xCEu) + 1u)); /* 0x096588 */
        if (rd16(m, a4 + 0xCEu) == 0x0050u) {  /* 0x09658C..0x096592 */
            wr32(m, a4 + 0xE8u, 0u);            /* 0x096596 clr.l $e8(a4) */
            wr16(m, a4 + 0xCAu, (uint16_t)(rd16(m, a4 + 0xCAu) + 1u)); /* 0x09659A */
        }
    } else {                                    /* phase 1: 0x096450 */
        push_long(m, r, 0x00096454u);           /* 0x096450 jsr $970da(pc) */
        if (Gl_0970DA(m, r) < 0) return -1;
        d0 = rd32(m, a4 + 0x08u);               /* 0x096454 */
        d1 = rd32(m, a4 + 0x64u) - d0;          /* 0x096458..0x09645C */
        d1 = (uint32_t)((int32_t)d1 >> 6);      /* 0x09645E */
        wr32(m, a4 + 0x18u, d1);                /* 0x096460 */
        wr32(m, a4 + 0x08u, d0 + d1);           /* 0x096464 */
        d0 = rd32(m, a4 + 0x1Cu);               /* 0x096468 */
        d1 = 0xFFFFFDC0u - d0;                  /* 0x09646C..0x096472 */
        d1 = (uint32_t)((int32_t)d1 >> 3);      /* 0x096474 */
        d0 += d1;                               /* 0x096476 */
        wr32(m, a4 + 0x1Cu, d0);                /* 0x096478 */
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0); /* 0x09647C */
        wr16(m, a4 + 0xEAu, (uint16_t)(rd16(m, a4 + 0xEAu) + 1u)); /* 0x096480 */
        if (rd16(m, a4 + 0xEAu) == 0x001Eu) {  /* 0x096484..0x09648A */
            wr16(m, a4 + 0xE8u, (uint16_t)(rd16(m, a4 + 0xE8u) + 1u)); /* 0x09648E */
            wr16(m, a4 + 0xEAu, 0u);            /* 0x096492 */
        }
        r->d[0] = d0;
        r->d[1] = d1;
    }

    r->a[7] += 4u;                              /* 0x096594 / 0x09659E rts */
    return 0;
}
