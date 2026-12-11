/* ROM 0x004A1C: draw the credit count, restore saved registers, and yield via Gl_0014F2. */
#include "gl_auto.h"

/* ROM 0x001E50: draw the two hexadecimal digits in D0.b. */
static void draw_credit_digits(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, (uint16_t)r->d[2]);                 /* 0x001E50 */
    push_word(m, r, 1u);                                /* 0x001E52 */
    r->d[0] = (r->d[0] >> 8) | (r->d[0] << 24);         /* 0x001E56, 0x001E58 */
    uint16_t remaining;
    do {
        r->d[0] = (r->d[0] << 4) | (r->d[0] >> 28);     /* 0x001E74 */
        uint16_t digit = r->d[0] & 0xFu;                /* 0x001E76, 0x001E78 */
        r->d[2] = set_word(r->d[2], digit);
        r->d[1] = (r->d[1] & ~0xFFu) | rd8(m, 0x001E90u + digit); /* 0x001E7C */
        wr16(m, r->a[0], (uint16_t)r->d[1]);            /* 0x001E80 */
        r->a[0] += 0x80u;                               /* 0x001E82 */
        remaining = (uint16_t)(rd16(m, r->a[7]) - 1u);   /* 0x001E86 */
        wr16(m, r->a[7], remaining);
    } while ((int16_t)remaining >= 0);                  /* 0x001E88 */
    r->a[7] += 2u;                                      /* 0x001E8A */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[7]));      /* 0x001E8C */
    r->a[7] += 2u;
    r->a[7] += 4u;                                      /* 0x001E8E */
}

int Gl_004A1C(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = set_word(r->d[1], 0x4600u);              /* 0x004A1C */
    r->a[0] = 0x0061C680u;                              /* 0x004A20 */
    r->d[0] = (r->d[0] & ~0xFFu) | rd8(m, r->a[5] - 0x5D9Bu); /* 0x004A26 */
    push_long(m, r, 0x00004A30u);                       /* 0x004A2A */
    draw_credit_digits(m, r);

    r->d[0] = rd32(m, r->a[7]);                         /* 0x004A30 movem.l (a7)+, d0-d1/a0-a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;

    push_word(m, r, 1u);                                /* 0x004A34 */
    push_long(m, r, 0x00004A3Eu);                       /* 0x004A38 */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x00004A3Eu)
        return 0;

    /* 0x004A3E.. (no capture reaches past yield yet, not counted) */
    return -1;
}
