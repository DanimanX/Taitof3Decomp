/* ROM 0x08A4E2: run all active object handlers in A5+0xA10 (128 slots, 0x30-byte data at A5+0xC10) and count them in A5+0x2416. */
#include "pb_auto.h"

/* ROM 0x08A8A8: draw a NUL-terminated ASCII string at A0 with 8px advance via Pb_002A70. */
static int sub_08A8A8(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 28u;                                 /* 0x08A8A8 movem.l d0-d4/a0-a1, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->a[0]);
    wr32(m, r->a[7] + 24u, r->a[1]);

    r->a[1] = 0x0008A98Cu;                          /* 0x08A8AC */
    r->d[3] = set_word(r->d[3], 0u);                /* 0x08A8B2 */

    for (;;) {
        uint8_t ch = rd8(m, r->a[0]);               /* 0x08A8B4 */
        r->a[0] += 1u;
        r->d[3] = (r->d[3] & 0xFFFFFF00u) | ch;
        if (ch == 0u) {                             /* 0x08A8B6 */
            break;
        }
        ch = (uint8_t)(ch - 0x20u);                 /* 0x08A8B8 */
        r->d[3] = (r->d[3] & 0xFFFFFF00u) | ch;
        r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] << 2)); /* 0x08A8BC */
        r->d[4] = rd32(m, r->a[1] + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[3]); /* 0x08A8BE */
        if (r->d[4] != 0u) {                        /* 0x08A8C2 */
            push_long(m, r, r->d[0]);               /* 0x08A8C4 */
            if (r->d[4] == 0x000152F0u) {           /* 0x08A8C8..0x08A8CE */
                r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 4u)); /* 0x08A8D0 */
            }
            push_word(m, r, 0u);                    /* 0x08A8D2 */
            push_word(m, r, (uint16_t)r->d[2]);     /* 0x08A8D6 */
            push_word(m, r, (uint16_t)r->d[1]);     /* 0x08A8D8 */
            push_word(m, r, (uint16_t)r->d[0]);     /* 0x08A8DA */
            push_word(m, r, 0u);                    /* 0x08A8DC */
            push_long(m, r, r->d[4]);               /* 0x08A8E0 */
            push_long(m, r, 0x0008A8E8u);           /* 0x08A8E2 */
            Pb_002A70(m, r);
            r->a[7] += 0x0Eu;                       /* 0x08A8E8 */
            r->d[0] = rd32(m, r->a[7]);             /* 0x08A8EC */
            r->a[7] += 4u;
        }
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 8u)); /* 0x08A8F0 */
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x08A8F4 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->a[0] = rd32(m, r->a[7] + 20u);
    r->a[1] = rd32(m, r->a[7] + 24u);
    r->a[7] += 28u;
    r->a[7] += 4u;                                  /* 0x08A8F8 */
    return 0;
}

/* ROM 0x08E1FC: wait for flag A5+0x2FD0 != 0 then advance state to 0x08E210. */
static int sub_08E1FC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    if (rd8(m, a5 + 0x2FD0u) == 0u) {               /* 0x08E1FC..0x08E200 */
        wr32(m, r->a[6], 0x0008E1FCu);              /* 0x08E1F4 */
        r->a[7] += 4u;                              /* 0x08E1FA rts */
        return 0;
    }
    wr16(m, r->a[4] + 0x28u, 0u);                   /* 0x08E202 */
    wr32(m, r->a[6], 0x0008E210u);                  /* 0x08E208 */
    r->a[7] += 4u;                                  /* 0x08E20E rts */
    return 0;
}

/* ROM 0x08E274: check secret input sequence table at 0x08E2B4 and toggle flag. */
static int sub_08E274(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x0008E2B4u;
    uint32_t a1 = a5 + 0x2FCEu;
    uint16_t d2 = 0u;

    r->a[7] -= 32u;                                 /* 0x08E274 movem.l d0-d2/a0-a4, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);
    wr32(m, r->a[7] + 20u, r->a[2]);
    wr32(m, r->a[7] + 24u, r->a[3]);
    wr32(m, r->a[7] + 28u, r->a[4]);

    do {                                            /* 0x08E282..0x08E2AC */
        uint32_t a2 = rd32(m, a0);                  /* 0x08E282 */
        uint16_t d0 = rd16(m, a1);                  /* 0x08E284 */
        uint32_t a3 = rd32(m, a2);                  /* 0x08E286 */
        uint32_t a4 = rd32(m, a2 + 4u);             /* 0x08E288 */
        uint8_t d1 = rd8(m, a4);                    /* 0x08E28A */
        a0 += 4u;
        a2 += 8u;
        if (d1 != 0u) {                             /* 0x08E28C beq.b $8e2a4 */
            if (d1 == rd8(m, a2 + (uint32_t)(int32_t)(int16_t)d0)) { /* 0x08E28E..0x08E292 */
                d0++;                               /* 0x08E294 */
                if (rd8(m, a2 + (uint32_t)(int32_t)(int16_t)d0) == 0u) { /* 0x08E296..0x08E29A */
                    wr8(m, a3, rd8(m, a3) == 0u ? 0xFFu : 0x00u); /* 0x08E29C..0x08E2A0 */
                    d0 = 0u;                        /* 0x08E2A2 */
                }
            } else {
                d0 = 0u;                            /* 0x08E2A2 */
            }
        }
        wr16(m, a1, d0);                            /* 0x08E2A4 */
        a1 += 2u;
        d2++;                                       /* 0x08E2A6 */
    } while ((int16_t)d2 < 1);                      /* 0x08E2A8..0x08E2AC */

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x08E2AE movem.l (a7)+, d0-d2/a0-a4 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[3] = rd32(m, r->a[7] + 24u);
    r->a[4] = rd32(m, r->a[7] + 28u);
    r->a[7] += 32u;
    r->a[7] += 4u;                                  /* 0x08E2B2 rts */
    return 0;
}

/* ROM 0x08E97A: draw 3 banner/logo sprite pieces via Pb_002A70. */
static int sub_08E97A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = (rd16(m, 0x001FFFFEu) == 1u) ? 0x00021438u : 0x0002160Eu; /* 0x08E97A..0x08E98C */
    uint16_t d0 = rd16(m, r->a[4] + 0x0Cu);         /* 0x08E992 */
    uint16_t d1 = (uint16_t)(d0 + 8u);              /* 0x08E996..0x08E998 */

    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);

    push_word(m, r, 0u);                            /* 0x08E99A */
    push_word(m, r, 0x01B0u);
    push_word(m, r, d1);
    push_word(m, r, 0x0030u);
    push_word(m, r, 0u);
    push_long(m, r, a0);
    push_long(m, r, 0x0008E9B4u);
    Pb_002A70(m, r);
    r->a[7] += 0x0Eu;

    d1 = (uint16_t)(d0 + 0x18u);                    /* 0x08E9B8..0x08E9BA */
    r->d[1] = set_word(r->d[1], d1);

    push_word(m, r, 0u);                            /* 0x08E9BE */
    push_word(m, r, 0x01B1u);
    push_word(m, r, d1);
    push_word(m, r, 0x00B0u);
    push_word(m, r, 0u);
    push_long(m, r, 0x00021372u);
    push_long(m, r, 0x0008E9DCu);
    Pb_002A70(m, r);
    r->a[7] += 0x0Eu;

    push_word(m, r, 0u);                            /* 0x08E9E0 */
    push_word(m, r, 0x01B1u);
    push_word(m, r, d1);
    push_word(m, r, 0x0030u);
    push_word(m, r, 0u);
    push_long(m, r, 0x00021274u);
    push_long(m, r, 0x0008E9FEu);
    Pb_002A70(m, r);
    r->a[7] += 0x0Eu;

    r->a[7] += 4u;                                  /* 0x08EA02 rts */
    return 0;
}

/* ROM 0x08E94A: tick title logo, run secret input check and draw title sprites. */
static int sub_08E94A(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0008E950u);                   /* 0x08E94A jsr $8e274.l */
    sub_08E274(m, r);
    push_long(m, r, 0x0008E954u);                   /* 0x08E950 bsr.w $8e97a */
    sub_08E97A(m, r);

    push_word(m, r, 0u);                            /* 0x08E954..0x08E96E */
    push_word(m, r, 0x01B2u);
    push_word(m, r, 0x00A8u);
    push_word(m, r, 0x0068u);
    push_word(m, r, 0u);
    push_long(m, r, 0x00017E24u);
    push_long(m, r, 0x0008E974u);
    Pb_002A70(m, r);
    r->a[7] += 0x0Eu;                               /* 0x08E974 */

    wr32(m, r->a[6], 0x0008E94Au);                  /* 0x08E978->0x08E942 */
    r->a[7] += 4u;                                  /* 0x08E948 rts */
    return 0;
}

/* partial 0x08EA20: draw title character 1 sprite. */
static int sub_08EA20(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 0u);                            /* 0x08EA20 */
    push_word(m, r, 0x01A7u);
    push_word(m, r, 0x00A0u);
    push_word(m, r, 0x0060u);
    push_word(m, r, 0u);
    push_long(m, r, 0x0001BAF0u);
    push_long(m, r, 0x0008EA40u);
    Pb_002A70(m, r);
    r->a[7] += 0x0Eu;                               /* 0x08EA40 */
    r->a[7] += 4u;                                  /* 0x08EA44 rts */
    return 0;
}

/* partial 0x08EA62: draw title character 2 sprite. */
static int sub_08EA62(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 1u);                            /* 0x08EA62 */
    push_word(m, r, 0x01A8u);
    push_word(m, r, 0x00A0u);
    push_word(m, r, 0x00A0u);
    push_word(m, r, 0u);
    push_long(m, r, 0x0001BAF0u);
    push_long(m, r, 0x0008EA82u);
    Pb_002A70(m, r);
    r->a[7] += 0x0Eu;                               /* 0x08EA82 */
    r->a[7] += 4u;                                  /* 0x08EA86 rts */
    return 0;
}

/* partial 0x08EB1C: draw 3 left-side title character sprites at X = $8(A4) + offset. */
static int sub_08EB1C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0 = rd16(m, r->a[4] + 0x08u);         /* 0x08EB1C */
    uint16_t d1;
    static const struct { uint16_t off, pal, y; uint32_t spr, ret; } parts[3] = {
        { 0xFFE8u, 0x01ADu, 0x0050u, 0x0001805Eu, 0x0008EB44u },
        { 0x0090u, 0x01AFu, 0x0050u, 0x000182C8u, 0x0008EB6Cu },
        { 0x0060u, 0x01ACu, 0x0050u, 0x00018138u, 0x0008EB94u },
    };
    int i;

    r->d[0] = set_word(r->d[0], d0);
    for (i = 0; i < 3; i++) {
        d1 = (uint16_t)(d0 + parts[i].off);
        r->d[1] = set_word(r->d[1], d1);
        push_word(m, r, 0u);
        push_word(m, r, parts[i].pal);
        push_word(m, r, parts[i].y);
        push_word(m, r, d1);
        push_word(m, r, 0u);
        push_long(m, r, parts[i].spr);
        push_long(m, r, parts[i].ret);
        Pb_002A70(m, r);
        r->a[7] += 0x0Eu;
    }
    r->a[7] += 4u;                                  /* 0x08EB98 rts */
    return 0;
}

/* ROM 0x08EB9A: draw 4 right-side title character sprites at X = $8(A4) + offset. */
static int sub_08EB9A(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0 = rd16(m, r->a[4] + 0x08u);         /* 0x08EB9A */
    uint16_t d1;
    static const struct { uint16_t off, pal, y; uint32_t spr, ret; } parts[4] = {
        { 0x0028u, 0x01AAu, 0x0060u, 0x00017F1Au, 0x0008EBC2u },
        { 0x0040u, 0x01A9u, 0x0080u, 0x00017EA0u, 0x0008EBEAu },
        { 0x00C0u, 0x01AEu, 0x0050u, 0x000181EEu, 0x0008EC12u },
        { 0x00F8u, 0x01ABu, 0x0060u, 0x00017FBCu, 0x0008EC3Au },
    };
    int i;

    r->d[0] = set_word(r->d[0], d0);
    for (i = 0; i < 4; i++) {
        d1 = (uint16_t)(d0 + parts[i].off);
        r->d[1] = set_word(r->d[1], d1);
        push_word(m, r, 0u);
        push_word(m, r, parts[i].pal);
        push_word(m, r, parts[i].y);
        push_word(m, r, d1);
        push_word(m, r, 0u);
        push_long(m, r, parts[i].spr);
        push_long(m, r, parts[i].ret);
        Pb_002A70(m, r);
        r->a[7] += 0x0Eu;
    }
    r->a[7] += 4u;                                  /* 0x08EC3E rts */
    return 0;
}

/* ROM 0x08EB14: call draw helper $1C(A4) and keep handler at 0x08EB14. */
static int sub_08EB14(const f3mem_t *m, f3regs_t *r)
{
    uint32_t target = rd32(m, r->a[4] + 0x1Cu);     /* 0x08EB14 movea.l $1c(a4), a0 */
    r->a[0] = target;
    push_long(m, r, 0x0008EB1Au);                   /* 0x08EB18 jsr (a0) */
    switch (target) {
    case 0x0008EA20u: sub_08EA20(m, r); break;
    case 0x0008EA62u: sub_08EA62(m, r); break;
    case 0x0008EB1Cu: sub_08EB1C(m, r); break;
    case 0x0008EB9Au: sub_08EB9A(m, r); break;
    default: return -1;
    }
    wr32(m, r->a[6], 0x0008EB14u);                  /* 0x08EB1A->0x08EB0C */
    r->a[7] += 4u;                                  /* 0x08EB12 rts */
    return 0;
}

/* ROM 0x08F152: wait for A5-0x3F6 >= 0xB, then arm 30-frame prompt blink at 0x08F168. */
static int sub_08F152(const f3mem_t *m, f3regs_t *r)
{
    if ((int16_t)rd16(m, r->a[5] - 0x03F6u) < 0x000B) { /* 0x08F152..0x08F158 */
        wr32(m, r->a[6], 0x0008F152u);              /* 0x08F14A */
        r->a[7] += 4u;                              /* 0x08F150 rts */
        return 0;
    }
    wr16(m, r->a[4] + 0x28u, 0x001Du);              /* 0x08F15A */
    wr32(m, r->a[6], 0x0008F168u);                  /* 0x08F160 */
    r->a[7] += 4u;                                  /* 0x08F166 rts */
    return 0;
}

/* ROM 0x08F168: draw "PUSH 1P OR 2P START" / coin prompt for 30 frames then switch to 0x08F1A4. */
static int sub_08F168(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t cnt;

    if (rd8(m, a5 + 0x2FD4u) != 0u) {               /* 0x08F168..0x08F16C */
        /* 0x08F1D8 (no capture reaches it yet, not counted) */
        wr32(m, r->a[6], 0u);
        r->a[7] += 4u;
        return 0;
    }
    r->a[0] = (rd8(m, a5 - 0x0690u) == 0u) ? 0x0008F1DCu : 0x0008F1F7u; /* 0x08F170..0x08F17A */
    r->d[0] = set_word(r->d[0], 0x0070u);           /* 0x08F17E */
    r->d[1] = set_word(r->d[1], 0x0098u);           /* 0x08F182 */
    r->d[2] = set_word(r->d[2], 0x0127u);           /* 0x08F186 */
    push_long(m, r, 0x0008F190u);                   /* 0x08F18A jsr $8a8a8.l */
    sub_08A8A8(m, r);

    cnt = (uint16_t)(rd16(m, r->a[4] + 0x28u) - 1u); /* 0x08F190 */
    wr16(m, r->a[4] + 0x28u, cnt);
    if ((int16_t)cnt >= 0) {                        /* 0x08F194 bpl.b $8f160 */
        wr32(m, r->a[6], 0x0008F168u);              /* 0x08F160 */
        r->a[7] += 4u;                              /* 0x08F166 rts */
        return 0;
    }
    wr16(m, r->a[4] + 0x28u, 0x001Du);              /* 0x08F196 */
    wr32(m, r->a[6], 0x0008F1A4u);                  /* 0x08F19C */
    r->a[7] += 4u;                                  /* 0x08F1A2 rts */
    return 0;
}

/* ROM 0x08F1A4: draw alternate prompt string for 30 frames then reset to 0x08F152. */
static int sub_08F1A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t cnt;

    if (rd8(m, a5 + 0x2FD4u) != 0u) {               /* 0x08F1A4..0x08F1A8 */
        /* 0x08F1D8 (no capture reaches it yet, not counted) */
        wr32(m, r->a[6], 0u);
        r->a[7] += 4u;
        return 0;
    }
    r->a[0] = (rd8(m, a5 - 0x0690u) == 0u) ? 0x0008F1EBu : 0x0008F206u; /* 0x08F1AC..0x08F1B8 */
    r->d[0] = set_word(r->d[0], 0x0070u);           /* 0x08F1BC */
    r->d[1] = set_word(r->d[1], 0x0098u);           /* 0x08F1C0 */
    r->d[2] = set_word(r->d[2], 0x0127u);           /* 0x08F1C4 */
    push_long(m, r, 0x0008F1CEu);                   /* 0x08F1C8 jsr $8a8a8.l */
    sub_08A8A8(m, r);

    cnt = (uint16_t)(rd16(m, r->a[4] + 0x28u) - 1u); /* 0x08F1CE */
    wr16(m, r->a[4] + 0x28u, cnt);
    if ((int16_t)cnt >= 0) {                        /* 0x08F1D2 bpl.b $8f19c */
        wr32(m, r->a[6], 0x0008F1A4u);              /* 0x08F19C */
        r->a[7] += 4u;                              /* 0x08F1A2 rts */
        return 0;
    }
    wr32(m, r->a[6], 0x0008F152u);                  /* 0x08F1D4->0x08F14A */
    r->a[7] += 4u;                                  /* 0x08F150 rts */
    return 0;
}

int Pb_08A4E2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[7] -= 8u;                                  /* 0x08A4E2 movem.l a4/a6, -(a7) */
    wr32(m, r->a[7] + 0u, r->a[4]);
    wr32(m, r->a[7] + 4u, r->a[6]);

    r->a[4] = a5 + 0x0C10u;                         /* 0x08A4E6 lea.l $c10(a5), a4 */
    r->a[6] = a5 + 0x0A10u;                         /* 0x08A4EA lea.l $a10(a5), a6 */
    wr16(m, a5 + 0x2414u, 0u);                      /* 0x08A4EE clr.w $2414(a5) */

    while ((int16_t)rd16(m, a5 + 0x2414u) < 0x0080) { /* 0x08A4F2..0x08A50E */
        uint32_t fn = rd32(m, r->a[6]);             /* 0x08A4F2 */
        if (fn != 0u) {                             /* 0x08A4F4 beq.b $8a4fe */
            push_long(m, r, 0x0008A4FAu);           /* 0x08A4F6 jsr ([a6]) */
            switch (fn) {
            case 0x0008E1FCu: sub_08E1FC(m, r); break;
            case 0x0008E94Au: sub_08E94A(m, r); break;
            case 0x0008EB14u: if (sub_08EB14(m, r) < 0) return -1; break;
            case 0x0008F152u: sub_08F152(m, r); break;
            case 0x0008F168u: sub_08F168(m, r); break;
            case 0x0008F1A4u: sub_08F1A4(m, r); break;
            default: return -1;
            }
            wr16(m, a5 + 0x2416u, (uint16_t)(rd16(m, a5 + 0x2416u) + 1u)); /* 0x08A4FA addq.w #$1, $2416(a5) */
        }
        r->a[6] += 4u;                              /* 0x08A4FE addq.w #$4, a6 */
        r->a[4] += 0x30u;                           /* 0x08A500 lea.l $30(a4), a4 */
        wr16(m, a5 + 0x2414u, (uint16_t)(rd16(m, a5 + 0x2414u) + 1u)); /* 0x08A504 */
    }

    r->a[4] = rd32(m, r->a[7] + 0u);                /* 0x08A510 movem.l (a7)+, a4/a6 */
    r->a[6] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                  /* 0x08A514 rts */
    return 0;
}
