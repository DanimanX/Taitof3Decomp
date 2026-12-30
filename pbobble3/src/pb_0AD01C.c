/* ROM 0x0AD01C: draw the wheel/crank helper sprite next to the launcher based on character and aim angle. */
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

int Pb_0AD01C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a2 = 0x000AD0BAu;                          /* 0x0AD01C lea $ad0ba,a2 */
    uint16_t mode = rd16(m, 0x0041F76Cu);
    uint16_t d0w, d3w;
    uint8_t d3b;

    if (mode == 2u || mode == 3u) {                     /* 0x0AD022..0x0AD034 */
        d0w = rd16(m, 0x0041F77Cu);                     /* 0x0AD03E */
    } else {
        d0w = rd16(m, 0x0041F782u);                     /* 0x0AD036 */
    }
    d0w = (uint16_t)(d0w << 3);                         /* 0x0AD044 lsl.w #3,d0 */
    a2 += (uint32_t)(int32_t)(int16_t)d0w;              /* 0x0AD046 adda.w d0,a2 */
    r->a[2] = a2;

    d3b = (uint8_t)(rd8(m, a0 + 0x10u) + 0x40u);        /* 0x0AD048..0x0AD04C */
    while (d3b >= 9u) {                                 /* 0x0AD050..0x0AD05A */
        d3b = (uint8_t)(d3b - 9u);
    }
    d3w = (uint16_t)(int16_t)(int8_t)d3b;               /* 0x0AD05C ext.w d3 */
    r->d[3] = set_word(r->d[3], d3w);

    if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {          /* 0x0AD05E..0x0AD066 btst #7,$41f83e */
        r->d[2] = set_word(r->d[2], rd16(m, a2 + 6u));  /* 0x0AD068 */
        push_long(m, r, 0x000AD072u);                   /* 0x0AD06C jsr $ae092 */
        sub_0AE092(m, r);
        d0w = rd16(m, a2);                              /* 0x0AD072 */
        if (rd16(m, 0x0041F76Eu) == 1u)                 /* 0x0AD074..0x0AD07C */
            d0w = (uint16_t)(d0w + 0x0048u);            /* 0x0AD07E */
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], rd16(m, a2 + 4u));  /* 0x0AD082 */
        push_long(m, r, 0x000AD08Cu);                   /* 0x0AD086 jsr $adfe2 */
        if (sub_0ADFE2_flip(m, r, 0u, 0x000ADFEAu) < 0)
            return -1;
    } else { /* 0x0AD08E (no capture reaches it yet, not counted) */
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

    r->a[7] += 4u;                                      /* 0x0AD0B8 rts */
    return 0;
}
