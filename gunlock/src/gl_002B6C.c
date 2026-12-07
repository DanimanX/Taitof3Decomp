/* ROM 0x002B6C: Execute palette fade-down command then drain remaining queue at 0x40159C */
#include "gl_auto.h"

/* 0x002B6C: Fade palette entries down by step toward black */
static void pal_fade_down(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d7 = rd16(m, a0);                   /* 0x002B6C move.w (a0)+, d7 */
    uint32_t a1;
    uint32_t d2, d3, d4, d0, d1, d6;

    a0 += 2u;
    a1 = 0x440000u + (uint32_t)(int32_t)(int16_t)rd16(m, a0); /* 0x002B6E..0x002B74 */
    a0 += 2u;
    d2 = rd16(m, a0);                            /* 0x002B76..0x002B78 */
    a0 += 2u;
    d3 = d2;                                     /* 0x002B7A move.l d2, d3 */
    d4 = d2;                                     /* 0x002B7C move.l d2, d4 */
    d2 = (d2 >> 16) | (d2 << 16);                /* 0x002B7E swap d2 */
    d3 = (d3 & 0xFFFF0000u) | ((d3 << 8) & 0xFFFFu); /* 0x002B80 lsl.w #$8, d3 */

    do {                                         /* 0x002B82..0x002BAE */
        d6 = rd32(m, a1);                        /* 0x002B82 move.l (a1), d6 */
        d1 = (d6 & 0x00FF0000u) - d2;            /* 0x002B84..0x002B8C */
        if ((int32_t)d1 < 0) {                   /* 0x002B8E bpl.b $2b92 */
            d1 = 0u;                             /* 0x002B90 moveq #0, d1 */
        }
        d0 = (d6 & 0x0000FF00u) - d3;            /* 0x002B92..0x002B9A */
        if ((int32_t)d0 >= 0) {                  /* 0x002B9C bmi.b $2ba0 */
            d1 += d0;                            /* 0x002B9E add.l d0, d1 */
        }
        d6 = (d6 & 0x000000FFu) - d4;            /* 0x002BA0..0x002BA6 */
        if ((int32_t)d6 >= 0) {                  /* 0x002BA8 bmi.b $2bac */
            d1 += d6;                            /* 0x002BAA add.l d6, d1 */
        }
        wr32(m, a1, d1);                         /* 0x002BAC move.l d1, (a1)+ */
        a1 += 4u;
    } while (d7-- != 0u);                        /* 0x002BAE dbra d7, $2b82 */

    r->a[0] = a0;
    r->a[1] = a1;
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[6] = d6;
    r->d[7] = set_word(r->d[7], 0xFFFFu);
}

/* 0x002BB4 (no capture reaches it yet, not counted) */
static void pal_fade_to(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1;
    uint32_t d0 = r->d[0], d1 = r->d[1], d2, d3, d4, d5, d6, d7;

    push_word(m, r, rd16(m, a0));                /* 0x002BB4 move.w (a0)+, -(a7) */
    a0 += 2u;
    a1 = 0x440000u + (uint32_t)(int32_t)(int16_t)rd16(m, a0); /* 0x002BB6..0x002BBC */
    a0 += 2u;
    d4 = rd16(m, a0);                            /* 0x002BBE..0x002BC0 */
    a0 += 2u;
    d5 = d4;
    d6 = d4;
    d4 = (d4 >> 16) | (d4 << 16);
    d5 = (d5 & 0xFFFF0000u) | ((d5 << 8) & 0xFFFFu);

    for (;;) {
        uint16_t rem;

        d2 = rd32(m, a0);
        a0 += 4u;
        d3 = rd32(m, a1);

        d0 = d2 & 0x00FF0000u;
        d7 = d3 & 0x00FF0000u;
        if (d0 >= d7) {
            d7 += d4;
            if (d7 > d0) {
                d7 = d0;
            }
        } else {
            d7 -= d4;
            if ((int32_t)d7 < (int32_t)d0) {
                d7 = d0;
            }
        }

        d0 = d2 & 0x0000FF00u;
        d1 = d3 & 0x0000FF00u;
        if (d0 >= d1) {
            d1 += d5;
            d7 += (d1 > d0) ? d0 : d1;
        } else {
            d1 -= d5;
            d7 += ((int32_t)d1 < (int32_t)d0) ? d0 : d1;
        }

        d2 &= 0x000000FFu;
        d3 &= 0x000000FFu;
        if (d2 >= d3) {
            d3 += d6;
            d7 += (d3 > d2) ? d2 : d3;
        } else {
            d3 -= d6;
            d7 += ((int32_t)d3 < (int32_t)d2) ? d2 : d3;
        }

        wr32(m, a1, d7);
        a1 += 4u;
        rem = (uint16_t)(rd16(m, r->a[7]) - 1u);
        wr16(m, r->a[7], rem);
        if ((int16_t)rem < 0) {
            break;
        }
    }

    r->a[7] += 2u;
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = d6;
    r->d[7] = d7;
}

int Gl_002B6C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    pal_fade_down(m, r);                         /* 0x002B6C..0x002BB2 bra.b $2b3e */

    while (r->a[0] < rd32(m, a5 - 0x5DA4u)) {    /* 0x002B3E..0x002B42 */
        uint16_t cmd = rd16(m, r->a[0]);         /* 0x002B44 move.w (a0)+, d0 */

        r->a[0] += 2u;
        r->d[0] = set_word(r->d[0], cmd);
        if (cmd == 0u) {                         /* 0x002B58 */
            uint16_t d7 = rd16(m, r->a[0]);
            uint32_t a1;

            r->a[0] += 2u;
            a1 = 0x440000u + (uint32_t)(int32_t)(int16_t)rd16(m, r->a[0]);
            r->a[0] += 4u;
            do {
                wr32(m, a1, rd32(m, r->a[0]));
                r->a[0] += 4u;
                a1 += 4u;
            } while (d7-- != 0u);
            r->a[1] = a1;
            r->d[7] = set_word(r->d[7], 0xFFFFu);
        } else if (cmd == 1u) {
            pal_fade_to(m, r);
        } else if (cmd == 2u) {
            pal_fade_down(m, r);
        } else {
            break;
        }
    }

    wr32(m, a5 - 0x5DA4u, 0x0040159Cu);          /* 0x002B28 */
    r->a[7] += 4u;                               /* 0x002B30 rts */
    return 0;
}
