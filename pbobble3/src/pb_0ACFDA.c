/* ROM 0x0ACFDA: draw all four player HUD/playfield frame and character/launcher sprites for A0. */
#include "pb_auto.h"

/* ROM 0x0AE092: fetch frame pointer A1 (for frame D3.w) and base ID D2.w for animation index D2.w. */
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

/* ROM 0x0AE008: push playfield-offset coords and sprite params to Pb_002A70, preserving D0-D3. */
static int sub_0AE008(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0, d1;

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
    return 0;
}

/* ROM 0x0ADFE2 / 0x0ADFF4: draw sprite via Pb_002A70 with D3.b set to flip flag (0 or 1). */
static int sub_0ADFE2_flip(const f3mem_t *m, f3regs_t *r, uint8_t flip, uint32_t ret_addr)
{
    push_long(m, r, r->d[3]);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | flip;
    push_long(m, r, ret_addr);
    if (sub_0AE008(m, r) < 0)
        return -1;
    r->d[3] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0ACFF4: draw the player playfield frame sprite at (8, 157). */
static int sub_0ACFF4(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2w = 0x001Bu;

    r->d[0] = set_word(r->d[0], 0x0008u);
    r->d[1] = set_word(r->d[1], 0x009Du);
    if (rd16(m, 0x0041F76Eu) == 1u)
        d2w = 0x002Bu;
    r->d[2] = set_word(r->d[2], d2w);

    push_long(m, r, 0x000AD014u);
    sub_0AE0BE(m, r);

    push_long(m, r, 0x000AD01Au);
    if (sub_0ADFE2_flip(m, r, 0u, 0x000ADFEAu) < 0)
        return -1;

    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0AD01C: draw the wheel/crank helper sprite next to the launcher. */
static int sub_0AD01C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a2 = 0x000AD0BAu;
    uint16_t mode = rd16(m, 0x0041F76Cu);
    uint16_t d0w, d3w;
    uint8_t d3b;

    d0w = (mode == 2u || mode == 3u) ? rd16(m, 0x0041F77Cu) : rd16(m, 0x0041F782u);
    d0w = (uint16_t)(d0w << 3);
    a2 += (uint32_t)(int32_t)(int16_t)d0w;
    r->a[2] = a2;

    d3b = (uint8_t)(rd8(m, a0 + 0x10u) + 0x40u);
    while (d3b >= 9u) {
        d3b = (uint8_t)(d3b - 9u);
    }
    d3w = (uint16_t)(int16_t)(int8_t)d3b;
    r->d[3] = set_word(r->d[3], d3w);

    if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {
        r->d[2] = set_word(r->d[2], rd16(m, a2 + 6u));
        push_long(m, r, 0x000AD072u);
        sub_0AE092(m, r);
        d0w = rd16(m, a2);
        if (rd16(m, 0x0041F76Eu) == 1u)
            d0w = (uint16_t)(d0w + 0x0048u);
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], rd16(m, a2 + 4u));
        push_long(m, r, 0x000AD08Cu);
        if (sub_0ADFE2_flip(m, r, 0u, 0x000ADFEAu) < 0)
            return -1;
    } else {
        r->d[2] = set_word(r->d[2], (uint16_t)(rd16(m, a2 + 6u) + 1u));
        push_long(m, r, 0x000AD09Cu);
        sub_0AE092(m, r);
        d0w = rd16(m, a2 + 2u);
        if (rd16(m, 0x0041F76Eu) == 1u)
            d0w = (uint16_t)(d0w + 0x0048u);
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], rd16(m, a2 + 4u));
        push_long(m, r, 0x000AD0B8u);
        if (sub_0ADFE2_flip(m, r, 1u, 0x000ADFFEu) < 0)
            return -1;
    }

    r->a[7] += 4u;
    return 0;
}

/* Shared implementation for ROM 0x0AD1AC and ROM 0x0AD240. */
static int sub_draw_char_sprite(const f3mem_t *m, f3regs_t *r, uint32_t tbl,
                                uint16_t x_normal, uint16_t x_flip, uint16_t y,
                                uint32_t ret1, uint32_t ret2)
{
    uint32_t a2 = tbl;
    uint16_t mode = rd16(m, 0x0041F76Cu);
    uint16_t d0w, d2w;

    d0w = (mode == 2u || mode == 3u) ? rd16(m, 0x0041F77Cu) : rd16(m, 0x0041F782u);
    d0w = (uint16_t)(d0w << 1);
    a2 += (uint32_t)(int32_t)(int16_t)d0w;
    r->a[2] = a2;

    if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {
        d0w = x_normal;
        if (rd16(m, 0x0041F76Eu) == 1u)
            d0w = (uint16_t)(d0w + 0x0048u);
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], y);
        r->d[2] = set_word(r->d[2], rd16(m, a2));
        push_long(m, r, ret1);
        sub_0AE0BE(m, r);
        push_long(m, r, ret2);
        if (sub_0ADFE2_flip(m, r, 0u, 0x000ADFEAu) < 0)
            return -1;
    } else {
        d0w = x_flip;
        if (rd16(m, 0x0041F76Eu) == 1u)
            d0w = (uint16_t)(d0w + 0x0048u);
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], y);
        d2w = (uint16_t)(rd16(m, a2) + 1u);
        r->d[2] = set_word(r->d[2], d2w);
        push_long(m, r, (uint32_t)(ret1 + 0x2Au));
        sub_0AE0BE(m, r);
        push_long(m, r, (uint32_t)(ret2 + 0x2Au));
        if (sub_0ADFE2_flip(m, r, 0u, 0x000ADFEAu) < 0)
            return -1;
    }

    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0AD1AC: draw the player character idle sprite. */
static int sub_0AD1AC(const f3mem_t *m, f3regs_t *r)
{
    return sub_draw_char_sprite(m, r, 0x000AD232u, 0x005Cu, 0x0014u, 0x00AEu,
                                0x000AD200u, 0x000AD206u);
}

/* ROM 0x0AD240: draw the secondary character sprite at y=0xC6. */
static int sub_0AD240(const f3mem_t *m, f3regs_t *r)
{
    return sub_draw_char_sprite(m, r, 0x000AD2C6u, 0x0058u, 0x0018u, 0x00C6u,
                                0x000AD294u, 0x000AD29Au);
}

int Pb_0ACFDA(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 20u;                                     /* 0x0ACFDA movem.l a0-a4,-(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    wr32(m, r->a[7] + 16u, r->a[4]);

    push_long(m, r, 0x000ACFE2u);                       /* 0x0ACFDE bsr.w $acff4 */
    if (sub_0ACFF4(m, r) < 0)
        return -1;

    push_long(m, r, 0x000ACFE6u);                       /* 0x0ACFE2 bsr.w $ad01c */
    if (sub_0AD01C(m, r) < 0)
        return -1;

    push_long(m, r, 0x000ACFEAu);                       /* 0x0ACFE6 bsr.w $ad1ac */
    if (sub_0AD1AC(m, r) < 0)
        return -1;

    push_long(m, r, 0x000ACFEEu);                       /* 0x0ACFEA bsr.w $ad240 */
    if (sub_0AD240(m, r) < 0)
        return -1;

    r->a[0] = rd32(m, r->a[7] + 0u);                    /* 0x0ACFEE movem.l (a7)+,a0-a4 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->a[7] += 4u;                                      /* 0x0ACFF2 rts */
    return 0;
}
