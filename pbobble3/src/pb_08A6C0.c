/* ROM 0x08A6C0: run up to 8 active coroutine/task slots in A5-0x3D6 using 64-byte register contexts at A5-0x3B6. */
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
        uint32_t a2 = rd32(m, a0);
        uint16_t d0 = rd16(m, a1);
        uint32_t a3 = rd32(m, a2);
        uint32_t a4 = rd32(m, a2 + 4u);
        uint8_t d1 = rd8(m, a4);
        a0 += 4u;
        a2 += 8u;
        if (d1 != 0u) {
            if (d1 == rd8(m, a2 + (uint32_t)(int32_t)(int16_t)d0)) {
                d0++;
                if (rd8(m, a2 + (uint32_t)(int32_t)(int16_t)d0) == 0u) {
                    wr8(m, a3, rd8(m, a3) == 0u ? 0xFFu : 0x00u);
                    d0 = 0u;
                }
            } else {
                d0 = 0u;
            }
        }
        wr16(m, a1, d0);
        a1 += 2u;
        d2++;
    } while ((int16_t)d2 < 1);

    r->d[0] = rd32(m, r->a[7] + 0u);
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
    uint32_t a0 = (rd16(m, 0x001FFFFEu) == 1u) ? 0x00021438u : 0x0002160Eu;
    uint16_t d0 = rd16(m, r->a[4] + 0x0Cu);
    uint16_t d1 = (uint16_t)(d0 + 8u);

    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);

    push_word(m, r, 0u);
    push_word(m, r, 0x01B0u);
    push_word(m, r, d1);
    push_word(m, r, 0x0030u);
    push_word(m, r, 0u);
    push_long(m, r, a0);
    push_long(m, r, 0x0008E9B4u);
    Pb_002A70(m, r);
    r->a[7] += 0x0Eu;

    d1 = (uint16_t)(d0 + 0x18u);
    r->d[1] = set_word(r->d[1], d1);

    push_word(m, r, 0u);
    push_word(m, r, 0x01B1u);
    push_word(m, r, d1);
    push_word(m, r, 0x00B0u);
    push_word(m, r, 0u);
    push_long(m, r, 0x00021372u);
    push_long(m, r, 0x0008E9DCu);
    Pb_002A70(m, r);
    r->a[7] += 0x0Eu;

    push_word(m, r, 0u);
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
    push_long(m, r, 0x0008E950u);
    sub_08E274(m, r);
    push_long(m, r, 0x0008E954u);
    sub_08E97A(m, r);

    push_word(m, r, 0u);
    push_word(m, r, 0x01B2u);
    push_word(m, r, 0x00A8u);
    push_word(m, r, 0x0068u);
    push_word(m, r, 0u);
    push_long(m, r, 0x00017E24u);
    push_long(m, r, 0x0008E974u);
    Pb_002A70(m, r);
    r->a[7] += 0x0Eu;

    wr32(m, r->a[6], 0x0008E94Au);
    r->a[7] += 4u;
    return 0;
}

/* partial 0x08EA20: draw title character 1 sprite. */
static int sub_08EA20(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 0u);
    push_word(m, r, 0x01A7u);
    push_word(m, r, 0x00A0u);
    push_word(m, r, 0x0060u);
    push_word(m, r, 0u);
    push_long(m, r, 0x0001BAF0u);
    push_long(m, r, 0x0008EA40u);
    Pb_002A70(m, r);
    r->a[7] += 0x0Eu;
    r->a[7] += 4u;
    return 0;
}

/* partial 0x08EA62: draw title character 2 sprite. */
static int sub_08EA62(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 1u);
    push_word(m, r, 0x01A8u);
    push_word(m, r, 0x00A0u);
    push_word(m, r, 0x00A0u);
    push_word(m, r, 0u);
    push_long(m, r, 0x0001BAF0u);
    push_long(m, r, 0x0008EA82u);
    Pb_002A70(m, r);
    r->a[7] += 0x0Eu;
    r->a[7] += 4u;
    return 0;
}

/* partial 0x08EB1C: draw 3 left-side title character sprites at X = $8(A4) + offset. */
static int sub_08EB1C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0 = rd16(m, r->a[4] + 0x08u);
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
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x08EB9A: draw 4 right-side title character sprites at X = $8(A4) + offset. */
static int sub_08EB9A(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0 = rd16(m, r->a[4] + 0x08u);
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
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x08EB14: call draw helper $1C(A4) and keep handler at 0x08EB14. */
static int sub_08EB14(const f3mem_t *m, f3regs_t *r)
{
    uint32_t target = rd32(m, r->a[4] + 0x1Cu);
    r->a[0] = target;
    push_long(m, r, 0x0008EB1Au);
    switch (target) {
    case 0x0008EA20u: sub_08EA20(m, r); break;
    case 0x0008EA62u: sub_08EA62(m, r); break;
    case 0x0008EB1Cu: sub_08EB1C(m, r); break;
    case 0x0008EB9Au: sub_08EB9A(m, r); break;
    default: return -1;
    }
    wr32(m, r->a[6], 0x0008EB14u);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x08F152: wait for A5-0x3F6 >= 0xB, then arm 30-frame prompt blink at 0x08F168. */
static int sub_08F152(const f3mem_t *m, f3regs_t *r)
{
    if ((int16_t)rd16(m, r->a[5] - 0x03F6u) < 0x000B) {
        wr32(m, r->a[6], 0x0008F152u);
        r->a[7] += 4u;
        return 0;
    }
    wr16(m, r->a[4] + 0x28u, 0x001Du);
    wr32(m, r->a[6], 0x0008F168u);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x08F168: draw "PUSH 1P OR 2P START" / coin prompt for 30 frames then switch to 0x08F1A4. */
static int sub_08F168(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t cnt;

    if (rd8(m, a5 + 0x2FD4u) != 0u) {
        /* 0x08F1D8 (no capture reaches it yet, not counted) */
        wr32(m, r->a[6], 0u);
        r->a[7] += 4u;
        return 0;
    }
    r->a[0] = (rd8(m, a5 - 0x0690u) == 0u) ? 0x0008F1DCu : 0x0008F1F7u;
    r->d[0] = set_word(r->d[0], 0x0070u);
    r->d[1] = set_word(r->d[1], 0x0098u);
    r->d[2] = set_word(r->d[2], 0x0127u);
    push_long(m, r, 0x0008F190u);
    sub_08A8A8(m, r);

    cnt = (uint16_t)(rd16(m, r->a[4] + 0x28u) - 1u);
    wr16(m, r->a[4] + 0x28u, cnt);
    if ((int16_t)cnt >= 0) {
        wr32(m, r->a[6], 0x0008F168u);
        r->a[7] += 4u;
        return 0;
    }
    wr16(m, r->a[4] + 0x28u, 0x001Du);
    wr32(m, r->a[6], 0x0008F1A4u);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x08F1A4: draw alternate prompt string for 30 frames then reset to 0x08F152. */
static int sub_08F1A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t cnt;

    if (rd8(m, a5 + 0x2FD4u) != 0u) {
        /* 0x08F1D8 (no capture reaches it yet, not counted) */
        wr32(m, r->a[6], 0u);
        r->a[7] += 4u;
        return 0;
    }
    r->a[0] = (rd8(m, a5 - 0x0690u) == 0u) ? 0x0008F1EBu : 0x0008F206u;
    r->d[0] = set_word(r->d[0], 0x0070u);
    r->d[1] = set_word(r->d[1], 0x0098u);
    r->d[2] = set_word(r->d[2], 0x0127u);
    push_long(m, r, 0x0008F1CEu);
    sub_08A8A8(m, r);

    cnt = (uint16_t)(rd16(m, r->a[4] + 0x28u) - 1u);
    wr16(m, r->a[4] + 0x28u, cnt);
    if ((int16_t)cnt >= 0) {
        wr32(m, r->a[6], 0x0008F1A4u);
        r->a[7] += 4u;
        return 0;
    }
    wr32(m, r->a[6], 0x0008F152u);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x08A4E2: run all active object handlers in A5+0xA10 (128 slots). */
static int sub_08A4E2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[7] -= 8u;                                  /* 0x08A4E2 movem.l a4/a6, -(a7) */
    wr32(m, r->a[7] + 0u, r->a[4]);
    wr32(m, r->a[7] + 4u, r->a[6]);

    r->a[4] = a5 + 0x0C10u;                         /* 0x08A4E6 */
    r->a[6] = a5 + 0x0A10u;                         /* 0x08A4EA */
    wr16(m, a5 + 0x2414u, 0u);                      /* 0x08A4EE */

    while ((int16_t)rd16(m, a5 + 0x2414u) < 0x0080) {
        uint32_t fn = rd32(m, r->a[6]);
        if (fn != 0u) {
            push_long(m, r, 0x0008A4FAu);
            switch (fn) {
            case 0x0008E1FCu: sub_08E1FC(m, r); break;
            case 0x0008E94Au: sub_08E94A(m, r); break;
            case 0x0008EB14u: if (sub_08EB14(m, r) < 0) return -1; break;
            case 0x0008F152u: sub_08F152(m, r); break;
            case 0x0008F168u: sub_08F168(m, r); break;
            case 0x0008F1A4u: sub_08F1A4(m, r); break;
            default: return -1;
            }
            wr16(m, a5 + 0x2416u, (uint16_t)(rd16(m, a5 + 0x2416u) + 1u));
        }
        r->a[6] += 4u;
        r->a[4] += 0x30u;
        wr16(m, a5 + 0x2414u, (uint16_t)(rd16(m, a5 + 0x2414u) + 1u));
    }

    r->a[4] = rd32(m, r->a[7] + 0u);
    r->a[6] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;
    return 0;
}

/* partial 0x08E628: decrement D7.w delay counter and re-arm 0x08E628 while >= 0. */
static int sub_08E628(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d7 = (uint16_t)((uint16_t)r->d[7] - 1u); /* 0x08E628 dbra d7, $8e61e */
    r->d[7] = set_word(r->d[7], d7);
    if (d7 != 0xFFFFu) {
        wr32(m, r->a[5] - 0x03DAu, 0x0008E628u);    /* 0x08E61E */
        r->a[7] += 4u;                              /* 0x08E626 rts */
        return 0;
    }
    /* 0x08E62C (no capture reaches it yet, not counted) */
    return -1;
}

/* ROM 0x08E6DC: tick title object runner 0x08A4E2 and re-arm 0x08E6DC. */
static int sub_08E6DC(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0008E6E2u);                   /* 0x08E6DC jsr $8a4e2.l */
    if (sub_08A4E2(m, r) < 0) {
        return -1;
    }
    wr32(m, r->a[5] - 0x03DAu, 0x0008E6DCu);        /* 0x08E6E2->0x08E6D2 */
    r->a[7] += 4u;                                  /* 0x08E6DA rts */
    return 0;
}

int Pb_08A6C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d6;
    uint16_t d7;

    r->a[7] -= 20u;                                 /* 0x08A6C0 movem.l d0/d6-d7/a0-a1, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[6]);
    wr32(m, r->a[7] + 8u, r->d[7]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);

    r->a[0] = a5 - 0x03D6u;                         /* 0x08A6C4 lea.l -$3d6(a5), a0 */
    r->a[1] = a5 - 0x03B6u;                         /* 0x08A6C8 lea.l -$3b6(a5), a1 */
    d6 = rd32(m, a5 - 0x03EAu);                     /* 0x08A6CC move.l -$3ea(a5), d6 */
    r->d[6] = d6;
    r->d[7] = 0u;                                   /* 0x08A6D0 moveq #$0, d7 */

    for (;;) {
        d7 = (uint16_t)r->d[7];
        wr16(m, a5 - 0x03E6u, d7);                  /* 0x08A6D2 move.w d7, -$3e6(a5) */
        if ((d6 >> (r->d[7] & 31u)) & 1u) {         /* 0x08A6D6..0x08A6D8 btst.l d7, d6 ; beq.b */
            uint32_t fn = rd32(m, r->a[0] + (uint32_t)(int32_t)(int16_t)d7 * 4u); /* 0x08A6DA */
            r->d[0] = fn;
            if (fn != 0u) {                         /* 0x08A6DE beq.b $8a712 */
                uint32_t ctx;
                int rc;
                int i;

                wr32(m, a5 - 0x03E2u, fn);          /* 0x08A6E0 move.l d0, -$3e2(a5) */
                ctx = r->a[1] + (r->d[7] << 6);     /* 0x08A6E4..0x08A6E8 */
                r->d[0] = ctx;
                wr32(m, a5 - 0x03DEu, ctx);         /* 0x08A6EA move.l d0, -$3de(a5) */

                r->a[7] -= 16u;                     /* 0x08A6EE movem.l d6-d7/a0-a1, -(a7) */
                wr32(m, r->a[7] + 0u, r->d[6]);
                wr32(m, r->a[7] + 4u, r->d[7]);
                wr32(m, r->a[7] + 8u, r->a[0]);
                wr32(m, r->a[7] + 12u, r->a[1]);

                ctx = rd32(m, a5 - 0x03DEu);        /* 0x08A6F2 movem.l ([$fc22, a5]), d0-d7/a0-a4/a6 */
                for (i = 0; i < 8; i++) r->d[i] = rd32(m, ctx + (uint32_t)i * 4u);
                for (i = 0; i < 5; i++) r->a[i] = rd32(m, ctx + 32u + (uint32_t)i * 4u);
                r->a[6] = rd32(m, ctx + 52u);

                push_long(m, r, 0x0008A700u);       /* 0x08A6FA jsr ([$fc1e, a5]) */
                switch (rd32(m, a5 - 0x03E2u)) {
                case 0x0008E628u: rc = sub_08E628(m, r); break;
                case 0x0008E6DCu: rc = sub_08E6DC(m, r); break;
                default: return -1;
                }
                if (rc < 0) {
                    return -1;
                }

                ctx = rd32(m, a5 - 0x03DEu);        /* 0x08A700 movem.l d0-d7/a0-a4/a6, ([$fc22, a5]) */
                for (i = 0; i < 8; i++) wr32(m, ctx + (uint32_t)i * 4u, r->d[i]);
                for (i = 0; i < 5; i++) wr32(m, ctx + 32u + (uint32_t)i * 4u, r->a[i]);
                wr32(m, ctx + 52u, r->a[6]);

                r->d[6] = rd32(m, r->a[7] + 0u);    /* 0x08A708 movem.l (a7)+, d6-d7/a0-a1 */
                r->d[7] = rd32(m, r->a[7] + 4u);
                r->a[0] = rd32(m, r->a[7] + 8u);
                r->a[1] = rd32(m, r->a[7] + 12u);
                r->a[7] += 16u;

                d6 = r->d[6];
                d7 = (uint16_t)r->d[7];
                wr32(m, r->a[0] + (uint32_t)(int32_t)(int16_t)d7 * 4u, rd32(m, a5 - 0x03DAu)); /* 0x08A70C */
            }
        }
        d7 = (uint16_t)((uint16_t)r->d[7] + 1u);    /* 0x08A712 addq.w #$1, d7 */
        r->d[7] = set_word(r->d[7], d7);
        if ((int16_t)d7 >= 8) {                     /* 0x08A714..0x08A718 cmpi.w #$8, d7 ; blt.b */
            break;
        }
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x08A71A movem.l (a7)+, d0/d6-d7/a0-a1 */
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->a[7] += 4u;                                  /* 0x08A71E rts */
    return 0;
}
