/* ROM 0x0126AA: dynamic rank/difficulty calculation task and optional debug HUD overlay. */
#include "gl_auto.h"

/* ROM 0x001D58: print inline NUL-terminated string from return PC to tile RAM A0 (stride 0x80). */
static void sGl_001D58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, r->a[7]);                          /* 0x001D58 movea.l (a7), a1 */

    for (;;) {
        uint8_t ch = rd8(m, a1++);                           /* 0x001D5A move.b (a1)+, d1 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | ch;
        if (ch == 0u)                                        /* 0x001D5C beq.b $1d66 */
            break;
        wr16(m, r->a[0], (uint16_t)r->d[1]);                 /* 0x001D5E move.w d1, (a0) */
        r->a[0] += 0x80u;                                    /* 0x001D60..0x001D64 */
    }
    r->d[0] = (a1 + 1u) & ~1u;                               /* 0x001D66..0x001D6A */
    r->a[1] = a1;
    wr32(m, r->a[7], r->d[0]);                               /* 0x001D6E move.l d0, (a7) */
    r->a[7] += 4u;                                           /* 0x001D70 rts */
}

/* ROM 0x001DE4: print 5-digit decimal word D0.w right-aligned into tile RAM A0 (stride 0x80). */
static void sGl_001DE4(const f3mem_t *m, f3regs_t *r)
{
    uint16_t sv_d2 = (uint16_t)r->d[2];
    uint32_t d0 = r->d[0] & 0xFFFFu;
    uint32_t a0 = r->a[0];

    push_word(m, r, sv_d2);                                  /* 0x001DE4 move.w d2, -(a7) */
    if (d0 == 0u) {                                          /* 0x001DEC beq.b $1e2e */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x20u;           /* 0x001E2E move.b #$20, d1 */
        wr16(m, a0, (uint16_t)r->d[1]);
        wr16(m, a0 + 0x80u, (uint16_t)r->d[1]);
        wr16(m, a0 + 0x100u, (uint16_t)r->d[1]);
        wr16(m, a0 + 0x180u, (uint16_t)r->d[1]);
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x30u;           /* 0x001E40 move.b #$30, d1 */
        wr16(m, a0 + 0x200u, (uint16_t)r->d[1]);
        r->a[0] = a0 + 0x280u;                               /* 0x001E48 */
        r->d[0] = 0u;
        r->d[2] = set_word(r->d[2], rd16(m, r->a[7]));
        r->a[7] += 2u;
        r->a[7] += 4u;                                       /* 0x001E4E rts */
        return;
    }

    a0 += 0x280u;                                            /* 0x001DEE lea $280(a0), a0 */
    uint16_t d2w = 4u;                                       /* 0x001DF2 move.w #$4, d2 */
    for (;;) {
        uint16_t q = (uint16_t)(d0 / 10u);                   /* 0x001DF6 divu.w #$a, d0 */
        uint16_t rem = (uint16_t)(d0 % 10u);
        d0 = ((uint32_t)rem << 16) | q;
        if (d0 == 0u) {                                      /* 0x001DFA..0x001DFC */
            do {
                a0 -= 0x80u;                                 /* 0x001E1C */
                wr16(m, a0, 0u);                             /* 0x001E20 */
                d2w = (uint16_t)(d2w - 1u);                  /* 0x001E22 dbra d2, $1e1c */
            } while (d2w != 0xFFFFu);
            break;
        }
        d0 = (d0 << 16) | (d0 >> 16);                        /* 0x001DFE swap d0 */
        d0 = (d0 & 0xFFFFFF00u) | (uint8_t)(d0 + 0x30u);     /* 0x001E00 addi.b #$30, d0 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)d0;     /* 0x001E04 move.b d0, d1 */
        a0 -= 0x80u;                                         /* 0x001E06 */
        wr16(m, a0, (uint16_t)r->d[1]);                      /* 0x001E0A */
        d0 &= 0xFFFF0000u;                                   /* 0x001E0C clr.w d0 */
        d0 = (d0 << 16) | (d0 >> 16);                        /* 0x001E0E swap d0 */
        d2w = (uint16_t)(d2w - 1u);                          /* 0x001E10 dbra d2, $1df6 */
        if (d2w == 0xFFFFu)
            break;
    }
    r->a[0] = a0 + 0x280u;                                   /* 0x001E14 / 0x001E26 */
    r->d[0] = d0;
    r->d[2] = set_word(r->d[2], rd16(m, r->a[7]));           /* 0x001E18 / 0x001E2A */
    r->a[7] += 2u;
    r->a[7] += 4u;                                           /* 0x001E1A / 0x001E2C rts */
}

/* ROM 0x001E64: print 4-digit hex word D0.w into tile RAM A0 (stride 0x80). */
static void sGl_001E64(const f3mem_t *m, f3regs_t *r)
{
    uint16_t sv_d2 = (uint16_t)r->d[2];
    uint32_t d0 = r->d[0];

    push_word(m, r, sv_d2);                                  /* 0x001E64 move.w d2, -(a7) */
    push_word(m, r, 3u);                                     /* 0x001E66 move.w #$3, -(a7) */
    d0 = (d0 << 16) | (d0 >> 16);                            /* 0x001E6A swap d0 */
    for (;;) {
        d0 = (d0 << 4) | (d0 >> 28);                         /* 0x001E74 rol.l #$4, d0 */
        uint16_t d2w = (uint16_t)(d0 & 0xFu);                /* 0x001E76..0x001E78 */
        r->d[2] = set_word(r->d[2], d2w);
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, 0x00001E90u + d2w); /* 0x001E7C */
        wr16(m, r->a[0], (uint16_t)r->d[1]);                 /* 0x001E80 */
        r->a[0] += 0x80u;                                    /* 0x001E82 */
        uint16_t cnt = (uint16_t)(rd16(m, r->a[7]) - 1u);    /* 0x001E86 subq.w #$1, (a7) */
        wr16(m, r->a[7], cnt);
        if ((int16_t)cnt < 0)                                /* 0x001E88 bpl.b $1e74 */
            break;
    }
    r->d[0] = d0;
    r->a[7] += 2u;                                           /* 0x001E8A addq.w #$2, a7 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[7]));           /* 0x001E8C move.w (a7)+, d2 */
    r->a[7] += 2u;
    r->a[7] += 4u;                                           /* 0x001E8E rts */
}

/* ROM 0x012A16: lookup byte from Work RAM pointer table indexed by (-$5cee(a5) & 7). */
static void sGl_012A16(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = rd16(m, r->a[5] - 0x5CEEu) & 7u;          /* 0x012A16..0x012A1A */
    uint32_t ptr = rd32(m, 0x00012A26u + (uint32_t)idx * 4u); /* 0x012A1E */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, ptr);
    r->a[7] += 4u;                                           /* 0x012A24 rts */
}

int Gl_0126AA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = 0u;
    uint32_t d1, d2;

    wr16(m, a5 - 0x472Eu, 1u);                               /* 0x0126AA */
    wr16(m, a5 - 0x4728u, 1u);                               /* 0x0126B0 */
    wr16(m, a5 - 0x4732u, 0u);                               /* 0x0126B8 */
    wr16(m, a5 - 0x4730u, 0u);                               /* 0x0126BC */
    wr16(m, a5 - 0x472Cu, 0u);                               /* 0x0126C0 */
    wr16(m, a5 - 0x472Au, 0u);                               /* 0x0126C4 */

    if (rd16(m, a5 - 0x473Au) <= 0x4650u) {                  /* 0x0126C8..0x0126CE */
        d0 = set_word(d0, (uint16_t)(d0 + 1u));              /* 0x0126D0 */
        if (rd16(m, a5 - 0x473Au) <= 0x1C20u) {              /* 0x0126D2..0x0126D8 */
            d0 = set_word(d0, (uint16_t)(d0 + 1u));          /* 0x0126DA */
        }
    }

    d1 = rd16(m, a5 - 0x4736u);                              /* 0x0126DC..0x0126E0 */
    d2 = rd16(m, a5 - 0x4738u);                              /* 0x0126DE..0x0126E4 */
    d1 = (d1 + d2) >> 1;                                     /* 0x0126E8..0x0126EA */
    wr16(m, a5 - 0x4736u, (uint16_t)d1);                     /* 0x0126EC */

    if ((uint16_t)d1 > 0x3138u) {                            /* 0x0126F0..0x0126F4 */
        d0 = set_word(d0, (uint16_t)(d0 + 1u));              /* 0x0126F6 */
        if ((uint16_t)d1 > 0x5460u) {                        /* 0x0126F8..0x0126FC */
            d0 = set_word(d0, (uint16_t)(d0 + 1u));          /* 0x0126FE */
            if ((uint16_t)d1 > 0xA8C0u) {                    /* 0x012700..0x012704 */
                d0 = set_word(d0, (uint16_t)(d0 + 1u));      /* 0x012706 */
            }
        }
    }

    wr16(m, a5 - 0x4734u, rd16(m, 0x00012828u + (uint32_t)(int16_t)(uint16_t)d0 * 2u)); /* 0x012708 */
    wr16(m, a5 - 0x4738u, 0u);                               /* 0x012710 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;

    /* 0x012714 */
    if (rd16(m, a5 - 0x4738u) <= 0xFD20u) {                  /* 0x012714..0x01271A */
        wr16(m, a5 - 0x4738u, (uint16_t)(rd16(m, a5 - 0x4738u) + 1u)); /* 0x01271C */
    }

    push_long(m, r, 0x00012724u);                            /* 0x012720 jsr $12844(pc) */
    if (Gl_012844(m, r) < 0)
        return -1;
    push_long(m, r, 0x00012728u);                            /* 0x012724 jsr $128fc(pc) */
    if (Gl_0128FC(m, r) < 0)
        return -1;
    push_long(m, r, 0x0001272Cu);                            /* 0x012728 jsr $12a16(pc) */
    sGl_012A16(m, r);

    d0 = set_word(r->d[0], rd16(m, 0x00012834u + (uint32_t)(int16_t)(uint16_t)r->d[0] * 2u)); /* 0x01272C */
    d1 = set_word(r->d[1], (uint16_t)(rd16(m, a5 - 0x4730u) + rd16(m, a5 - 0x472Au) + 1u) >> 1); /* 0x012732..0x01273C */
    d0 = set_word(d0, (uint16_t)(d0 + d1));                  /* 0x01273E */
    if ((uint16_t)d0 > 0x000Fu)                              /* 0x012740..0x012744 */
        d0 = 0x000Fu;                                        /* 0x012746 */
    wr16(m, a5 - 0x5CF0u, (uint16_t)d0);                     /* 0x012748 */
    r->d[0] = d0;
    r->d[1] = d1;

    if (rd16(m, a5 - 0x5CDAu) != 0u) {                       /* 0x01274C..0x012750 */
        r->d[1] = set_word(r->d[1], 0x0200u);                /* 0x012754 */
        r->a[0] = 0x0061C044u;                               /* 0x012758 */
        push_long(m, r, 0x00012764u); sGl_001D58(m, r);      /* 0x01275E */

        r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x4732u));  /* 0x01276C */
        push_long(m, r, 0x00012776u); sGl_001DE4(m, r);      /* 0x012770 */
        push_long(m, r, 0x0001277Cu); sGl_001D58(m, r);      /* 0x012776 (inline ",\0") */
        r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x4730u));  /* 0x01277E */
        push_long(m, r, 0x00012788u); sGl_001E64(m, r);      /* 0x012782 */

        r->a[0] = 0x0061C042u;                               /* 0x012788 */
        push_long(m, r, 0x00012794u); sGl_001D58(m, r);      /* 0x01278E */
        r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x472Cu));  /* 0x01279C */
        push_long(m, r, 0x000127A6u); sGl_001DE4(m, r);      /* 0x0127A0 */
        push_long(m, r, 0x000127ACu); sGl_001D58(m, r);      /* 0x0127A6 (inline ",\0") */
        r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x472Au));  /* 0x0127AE */
        push_long(m, r, 0x000127B8u); sGl_001E64(m, r);      /* 0x0127B2 */

        r->a[0] = 0x0061C040u;                               /* 0x0127B8 */
        push_long(m, r, 0x000127C4u); sGl_001D58(m, r);      /* 0x0127BE */
        r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x5CF0u));  /* 0x0127CC */
        push_long(m, r, 0x000127D6u); sGl_001E64(m, r);      /* 0x0127D0 */

        r->a[0] = 0x0061C03Eu;                               /* 0x0127D6 */
        push_long(m, r, 0x000127E2u); sGl_001D58(m, r);      /* 0x0127DC */
        r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x473Au));  /* 0x0127EA */
        push_long(m, r, 0x000127F4u); sGl_001E64(m, r);      /* 0x0127EE */
        push_long(m, r, 0x000127FAu); sGl_001D58(m, r);      /* 0x0127F4 (inline ",\0") */
        r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x4736u));  /* 0x0127FC */
        push_long(m, r, 0x00012806u); sGl_001E64(m, r);      /* 0x012800 */
        push_long(m, r, 0x0001280Cu); sGl_001D58(m, r);      /* 0x012806 (inline ",\0") */
        r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x4734u));  /* 0x01280E */
        push_long(m, r, 0x00012818u); sGl_001E64(m, r);      /* 0x012812 */
    }

    push_word(m, r, 1u);                                     /* 0x012818 move.w #$1, -(a7) */
    push_long(m, r, 0x00012822u);                            /* 0x01281C jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x00012822u)
        return 0;

    /* 0x012822.. (no capture reaches past yield, not counted) */
    return -1;
}
