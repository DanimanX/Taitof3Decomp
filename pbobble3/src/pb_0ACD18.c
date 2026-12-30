/* partial 0x0ACD18: update and draw all active playfield bubble/effect objects in list A3. */
#include "pb_auto.h"

/* 0x0AE092 (no capture reaches it yet, not counted): fetch frame pointer A1 (for frame D3.w) and base ID D2.w for animation index D2.w. */
static int sub_0AE092(const f3mem_t *m, f3regs_t *r)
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
    r->a[1] = rd32(m, a1 + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[3] * 4));
    r->a[7] += 4u;
    return 0;
}

/* 0x0ADFE2 (no capture reaches it yet, not counted): draw sprite via Pb_002A70 with playfield screen offsets and D3.b=0. */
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

/* 0x0ACEB6 (no capture reaches it yet, not counted): animate and draw popping/burst bubble effect layer D2.w on object A0. */
static int sub_0ACEB6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t mode = (uint16_t)r->d[2];
    uint16_t d3w;

    if (mode == 1u) {
        r->d[2] = set_word(r->d[2], 0x0083u);
        d3w = rd8(m, a0 + 6u);
        if (d3w < 0x0Bu) {
            d3w = 0u;
        } else if (d3w >= 0x15u) {
            r->d[3] = (uint32_t)d3w;
            wr8(m, a0 + 0u, 0u);
            wr8(m, a0 + 1u, 0u);
            wr8(m, a0 + 2u, 0u);
            r->a[7] += 4u;
            return 0;
        } else {
            d3w = (uint16_t)(d3w - 0x0Bu);
        }
        r->d[3] = (uint32_t)d3w;

        push_long(m, r, r->a[1]);
        for (;;) {
            uint8_t cnt = (uint8_t)(rd8(m, a0 + 0xAu) + 1u);
            uint32_t d4;
            uint32_t tbl;
            uint16_t d4w;

            wr8(m, a0 + 0xAu, cnt);
            d4 = (uint32_t)cnt;
            d4 = set_word(d4, (uint16_t)((uint16_t)d4 >> 1));
            tbl = (rd8(m, a0 + 5u) != 0u) ? 0x000AC1CAu : 0x000AC1ECu;
            d4w = rd16(m, tbl + (uint32_t)((int32_t)(int16_t)(uint16_t)d4 * 2));
            d4 = set_word(d4, d4w);
            if ((int16_t)d4w >= 0) {
                r->d[4] = d4;
                break;
            }
            wr8(m, a0 + 0xAu, 0u);
        }
        r->a[1] = rd32(m, r->a[7]);
        r->a[7] += 4u;

        push_long(m, r, r->d[4]);
        push_long(m, r, 0x000ACF64u);
        sub_0AE092(m, r);
        r->d[2] = rd32(m, r->a[7]);
        r->a[7] += 4u;
        r->d[0] = set_word(r->d[0], 0u);
        r->d[1] = set_word(r->d[1], 0xFFF8u);
    } else if (mode == 2u) {
        r->d[2] = set_word(r->d[2], 0x0084u);
        d3w = rd8(m, a0 + 6u);
        if (d3w < 0x10u) {
            d3w = 0u;
        } else if (d3w >= 0x18u) {
            r->d[3] = (uint32_t)d3w;
            wr8(m, a0 + 0u, 0u);
            wr8(m, a0 + 1u, 0u);
            wr8(m, a0 + 2u, 0u);
            r->a[7] += 4u;
            return 0;
        } else {
            d3w = (uint16_t)(d3w - 0x10u);
        }
        r->d[3] = (uint32_t)d3w;
        push_long(m, r, 0x000ACF94u);
        sub_0AE092(m, r);
        r->d[0] = set_word(r->d[0], 0xFFF8u);
        r->d[1] = set_word(r->d[1], 0xFFF8u);
    } else {
        uint8_t t7 = (uint8_t)(rd8(m, a0 + 7u) + 1u);
        uint8_t t6;

        wr8(m, a0 + 7u, t7);
        if (t7 >= 2u) {
            wr8(m, a0 + 7u, 0u);
            wr8(m, a0 + 6u, (uint8_t)(rd8(m, a0 + 6u) + 1u));
        }
        t6 = rd8(m, a0 + 6u);
        if (t6 >= 0x0Cu || (t6 & 0x02u) != 0u) {
            r->a[7] += 4u;
            return 0;
        }
        r->a[1] = 0x0001F6A6u;
        r->d[2] = set_word(r->d[2], 0x0180u);
        r->d[0] = set_word(r->d[0], 0u);
        r->d[1] = set_word(r->d[1], 0xFFF8u);
    }

    push_long(m, r, 0x000ACFA0u);
    if (Pb_0AC19E(m, r) < 0)
        return -1;
    push_long(m, r, 0x000ACFA6u);
    if (sub_0ADFE2(m, r) < 0)
        return -1;

    r->a[7] += 4u;
    return 0;
}

int Pb_0ACD18(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;

    r->a[7] -= 20u;                                     /* 0x0ACD18 movem.l a0-a4,-(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    wr32(m, r->a[7] + 16u, r->a[4]);

    wr16(m, 0x0041F7B4u, rd16(m, r->a[0] + 0x1Au));     /* 0x0ACD1C */
    r->a[0] = r->a[3];                                  /* 0x0ACD24 */
    d0w = rd16(m, 0x0041F7B2u);                         /* 0x0ACD26 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w != 0u) {                                    /* 0x0ACD2C beq.w $acdc0 */
        d0w = (uint16_t)(d0w - 1u);                     /* 0x0ACD30 */
        r->d[0] = set_word(r->d[0], d0w);
        do {
            r->a[7] -= 8u;                              /* 0x0ACD34 movem.l d0/a0,-(a7) */
            wr32(m, r->a[7] + 0u, r->d[0]);
            wr32(m, r->a[7] + 4u, r->a[0]);

            if ((rd8(m, r->a[0]) & 0x80u) != 0u) {      /* 0x0ACD38..0x0ACD3C */
                if (rd8(m, r->a[0] + 2u) != 0x20u) {    /* 0x0ACD40..0x0ACD46 */
                    push_long(m, r, 0x000ACDB2u);       /* 0x0ACDAE bsr.w $ac7ec */
                    if (Pb_0AC7EC(m, r) < 0)
                        return -1;
                } else { /* 0x0ACD48 (no capture reaches it yet, not counted) */
                    uint16_t gm = rd16(m, 0x0041F76Eu);
                    int do_draw = 0;

                    if (gm == 0u || gm == 1u) {
                        do_draw = 1;
                    } else {
                        uint16_t d1w = (uint16_t)((uint16_t)rd8(m, 0x0041F829u) - 6u);
                        r->d[1] = (uint32_t)d1w;
                        if (d1w > rd16(m, 0x0041F7E0u) && (rd8(m, 0x0041F844u) & 0x02u) != 0u) {
                            do_draw = 1;
                        } else if (rd8(m, r->a[0] + 5u) != 0u) {
                            do_draw = 1;
                        } else {
                            wr8(m, r->a[0] + 0u, 0u);
                            wr8(m, r->a[0] + 1u, 0u);
                            wr8(m, r->a[0] + 2u, 0u);
                            wr8(m, r->a[0] + 6u, 0u);
                            wr8(m, r->a[0] + 7u, 0u);
                        }
                    }
                    if (do_draw) {
                        r->d[2] = set_word(r->d[2], 1u);
                        push_long(m, r, 0x000ACDA4u);
                        if (sub_0ACEB6(m, r) < 0)
                            return -1;
                        r->d[2] = set_word(r->d[2], 0u);
                        push_long(m, r, 0x000ACDACu);
                        if (sub_0ACEB6(m, r) < 0)
                            return -1;
                    }
                }
            }

            r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x0ACDB2 movem.l (a7)+,d0/a0 */
            r->a[0] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;
            r->a[0] += 0x10u;                           /* 0x0ACDB6 */
            d0w = (uint16_t)(r->d[0] - 1u);             /* 0x0ACDBC dbra d0 */
            r->d[0] = set_word(r->d[0], d0w);
        } while (d0w != 0xFFFFu);
    }

    r->a[0] = rd32(m, r->a[7] + 0u);                    /* 0x0ACDC0 movem.l (a7)+,a0-a4 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->a[7] += 4u;                                      /* 0x0ACDC4 rts */
    return 0;
}
