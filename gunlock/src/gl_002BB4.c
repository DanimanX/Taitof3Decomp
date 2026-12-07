/* ROM 0x002BB4: Step palette entries toward targets then drain remaining queue at 0x40159C */
#include "gl_auto.h"

/* 0x002B6C (no capture reaches it yet, not counted) */
static void pal_fade_down(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d7 = rd16(m, a0);
    uint32_t a1;
    uint32_t d2, d3, d4, d0, d1, d6;

    a0 += 2u;
    a1 = 0x440000u + (uint32_t)(int32_t)(int16_t)rd16(m, a0);
    a0 += 2u;
    d2 = rd16(m, a0);
    a0 += 2u;
    d3 = d2;
    d4 = d2;
    d2 = (d2 >> 16) | (d2 << 16);
    d3 = (d3 & 0xFFFF0000u) | ((d3 << 8) & 0xFFFFu);

    do {
        d6 = rd32(m, a1);
        d1 = (d6 & 0x00FF0000u) - d2;
        if ((int32_t)d1 < 0) {
            d1 = 0u;
        }
        d0 = (d6 & 0x0000FF00u) - d3;
        if ((int32_t)d0 >= 0) {
            d1 += d0;
        }
        d6 = (d6 & 0x000000FFu) - d4;
        if ((int32_t)d6 >= 0) {
            d1 += d6;
        }
        wr32(m, a1, d1);
        a1 += 4u;
    } while (d7-- != 0u);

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

/* 0x002BB4: Step palette entries toward per-entry target colors */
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
    d5 = d4;                                     /* 0x002BC2 move.l d4, d5 */
    d6 = d4;                                     /* 0x002BC4 move.l d4, d6 */
    d4 = (d4 >> 16) | (d4 << 16);                /* 0x002BC6 swap d4 */
    d5 = (d5 & 0xFFFF0000u) | ((d5 << 8) & 0xFFFFu); /* 0x002BC8 lsl.w #$8, d5 */

    for (;;) {                                   /* 0x002BCA..0x002C48 */
        uint16_t rem;

        d2 = rd32(m, a0);                        /* 0x002BCA move.l (a0)+, d2 */
        a0 += 4u;
        d3 = rd32(m, a1);                        /* 0x002BCC move.l (a1), d3 */

        d0 = d2 & 0x00FF0000u;                   /* 0x002BCE..0x002BD2 */
        d7 = d3 & 0x00FF0000u;                   /* 0x002BD0..0x002BD8 */
        if (d0 >= d7) {                          /* 0x002BDE..0x002BE0 */
            d7 += d4;                            /* 0x002BE2 */
            if (d7 > d0) {                       /* 0x002BE4..0x002BE6 */
                d7 = d0;                         /* 0x002BE8 */
            }
        } else {
            d7 -= d4;                            /* 0x002BEC */
            if ((int32_t)d7 < (int32_t)d0) {     /* 0x002BEE..0x002BF0 */
                d7 = d0;                         /* 0x002BF2 */
            }
        }

        d0 = d2 & 0x0000FF00u;                   /* 0x002BF4..0x002BF8 */
        d1 = d3 & 0x0000FF00u;                   /* 0x002BF6..0x002BFE */
        if (d0 >= d1) {                          /* 0x002C04..0x002C06 */
            d1 += d5;                            /* 0x002C08 */
            d7 += (d1 > d0) ? d0 : d1;           /* 0x002C0A..0x002C1C */
        } else {
            d1 -= d5;                            /* 0x002C12 */
            d7 += ((int32_t)d1 < (int32_t)d0) ? d0 : d1; /* 0x002C14..0x002C1C */
        }

        d2 &= 0x000000FFu;                       /* 0x002C1E */
        d3 &= 0x000000FFu;                       /* 0x002C24 */
        if (d2 >= d3) {                          /* 0x002C2A..0x002C2C */
            d3 += d6;                            /* 0x002C2E */
            d7 += (d3 > d2) ? d2 : d3;           /* 0x002C30..0x002C42 */
        } else {
            d3 -= d6;                            /* 0x002C38 */
            d7 += ((int32_t)d3 < (int32_t)d2) ? d2 : d3; /* 0x002C3A..0x002C42 */
        }

        wr32(m, a1, d7);                         /* 0x002C44 move.l d7, (a1)+ */
        a1 += 4u;
        rem = (uint16_t)(rd16(m, r->a[7]) - 1u); /* 0x002C46 subq.w #1, (a7) */
        wr16(m, r->a[7], rem);
        if ((int16_t)rem < 0) {                  /* 0x002C48 bpl.b $2bca */
            break;
        }
    }

    r->a[7] += 2u;                               /* 0x002C4A addq.l #2, a7 */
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

int Gl_002BB4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    pal_fade_to(m, r);                           /* 0x002BB4..0x002C4C bra.w $2b3e */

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
