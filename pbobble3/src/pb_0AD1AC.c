/* ROM 0x0AD1AC: draw the player character idle sprite at the playfield base position. */
#include "pb_auto.h"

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

/* ROM 0x0ADFE2: draw sprite via Pb_002A70 with playfield screen offsets and D3.b=0. */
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

int Pb_0AD1AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = 0x000AD232u;                          /* 0x0AD1AC lea $ad232,a2 */
    uint16_t mode = rd16(m, 0x0041F76Cu);
    uint16_t d0w, d2w;

    if (mode == 2u || mode == 3u) {                     /* 0x0AD1B2..0x0AD1C4 */
        d0w = rd16(m, 0x0041F77Cu);                     /* 0x0AD1CE */
    } else {
        d0w = rd16(m, 0x0041F782u);                     /* 0x0AD1C6 */
    }
    d0w = (uint16_t)(d0w << 1);                         /* 0x0AD1D4 lsl.w #1,d0 */
    a2 += (uint32_t)(int32_t)(int16_t)d0w;              /* 0x0AD1D6 adda.w d0,a2 */
    r->a[2] = a2;

    if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {          /* 0x0AD1D8..0x0AD1E0 btst #7,$41f83e */
        d0w = 0x005Cu;                                  /* 0x0AD1E2 */
        if (rd16(m, 0x0041F76Eu) == 1u)                 /* 0x0AD1E6..0x0AD1EE */
            d0w = (uint16_t)(d0w + 0x0048u);            /* 0x0AD1F0 */
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], 0x00AEu);           /* 0x0AD1F4 */
        r->d[2] = set_word(r->d[2], rd16(m, a2));       /* 0x0AD1F8 */
        push_long(m, r, 0x000AD200u);                   /* 0x0AD1FA jsr $ae0be */
        sub_0AE0BE(m, r);
        push_long(m, r, 0x000AD206u);                   /* 0x0AD200 jsr $adfe2 */
        if (sub_0ADFE2(m, r) < 0)
            return -1;
    } else { /* 0x0AD208 (no capture reaches it yet, not counted) */
        d0w = 0x0014u;
        if (rd16(m, 0x0041F76Eu) == 1u)
            d0w = (uint16_t)(d0w + 0x0048u);
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], 0x00AEu);
        d2w = (uint16_t)(rd16(m, a2) + 1u);
        r->d[2] = set_word(r->d[2], d2w);
        push_long(m, r, 0x000AD22Au);
        sub_0AE0BE(m, r);
        push_long(m, r, 0x000AD230u);
        if (sub_0ADFE2(m, r) < 0)
            return -1;
    }

    r->a[7] += 4u;                                      /* 0x0AD230 rts */
    return 0;
}
