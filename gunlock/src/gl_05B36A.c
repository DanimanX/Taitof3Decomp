/* ROM 0x05B36A: on-screen test. D0=0 when the object's projected position
 * (A4+0x24 / A4+0x26) is inside the screen box, otherwise the sight byte
 * returned by 0xAFA4 for (A4+0x08, A4+0x0C) against the camera at
 * A5-0x2968 is compared with A4+0x7E: within 0x20 -> 0, else 1.
 *
 *   05B36A  D0 = [A4+0x24]+0x60 ; D1 = [A4+0x26]+0x88
 *   05B37A  D0 > 0xC0  or  D1 > 0x110  -> fall through to the sight test
 *   05B398  jsr 0xAFA4 (x,y,camera,0)
 *   05B3AC  moveq #0,d0 ; rts   /   05B3B0 moveq #1,d0 ; rts
 */
#include "gl_auto.h"

/* ROM 0x00AFA4: sight/angle byte in the low byte of D0. A0 ends at the slope
 * table 0xB9E0. Four quadrant families (0xAFDC, 0xB1B6, 0xB3CC, 0xB5CA) pick a
 * refinement level from max(|dx|,|dy|) and index the table; the level also
 * leaves 0x10/0x20/0x40 in D1. Over 0x2000 -> D0 = D1 = -1. */
static void sGl_0AFA4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t tbl = 0x000B9E0u;
    uint32_t d2 = r->d[2], d3 = r->d[3];
    int32_t sd2, sd3;
    uint16_t w2, w3, mag, idx, add;
    unsigned fam, i, k;
    uint8_t b;

    r->a[0] = tbl;                                   /* 0x00AFA4 lea */

    sd3 = (int32_t)(d3 - r->d[1]) >> 8;              /* 0x00AFA8 sub.l/asr.l */
    sd2 = (int32_t)(d2 - r->d[0]) >> 8;              /* 0x00AFAE sub.l/asr.l */

    d3 = (uint32_t)sd3;
    d2 = (uint32_t)sd2;
    if (sd3 >= 0) {                                  /* 0x00AFAC bmi not taken */
        w3 = (uint16_t)d3;
        w2 = (uint16_t)d2;
        if (sd2 < 0) {                               /* 0x00AFB2 bmi 0xB1B6 */
            fam = 1;
            w2 = (uint16_t)-w2;                      /* 0x00B1B6 neg.w d2 */
            d2 = (d2 & 0xFFFF0000u) | w2;
        } else {
            fam = 0;                                 /* 0x00AFB6 bra 0xAFDC */
        }
    } else {
        w3 = (uint16_t)-((uint16_t)d3);              /* 0x00AFB8 neg.w d3 */
        d3 = (d3 & 0xFFFF0000u) | w3;
        w2 = (uint16_t)d2;
        if (sd2 < 0) {                               /* 0x00AFBE bpl not taken */
            fam = 2;                                 /* 0x00AFC2 bra 0xB3CC */
            w2 = (uint16_t)-w2;                      /* 0x00B3CC neg.w d2 */
            d2 = (d2 & 0xFFFF0000u) | w2;
        } else {
            fam = 3;                                 /* 0x00AFBE bpl 0xB5CA */
        }
    }
    r->d[2] = d2;                                    /* D2/D3 are worked in place */
    r->d[3] = d3;

    mag = (w3 >= w2) ? w3 : w2;                      /* 0x00AFDC cmp.w d2,d3 */
    mag = (uint16_t)(mag + 0x40u);                   /* 0x00AFE6 addi.w */
    if (mag >= 0x2000u) {                            /* 0x00AFEA bcc 0xAFC6 */
        r->d[0] = 0xFFFFFFFFu;                       /* 0x00AFC6 moveq #$ff */
        r->d[1] = 0xFFFFFFFFu;                       /* 0x00AFC8 moveq #$ff */
        r->a[7] += 4u;                               /* 0x00AFCA rts */
        return;
    }
    i = (unsigned)(mag >> 6);                        /* 0x00AFF0 lsr.w #6 */
    k = 0;                                           /* level = bit length */
    while ((1u << k) <= i && k < 8u)
        k++;
    /* the level also selects the handler-displacement table entry
     * (0x0100,0x010C,0x0122,...,0x01A0 = 0xAFFE+k*slot) */

    if (k == 0) {                                    /* 0xB0FE / 0xB2DC / ... */
        w3 = (uint16_t)(w3 << 6);                    /* lsl.w #6,d3 */
        d3 = (d3 & 0xFFFF0000u) | w3;
        w2 = (uint16_t)(w2 + w3);                    /* add.w d3,d2 */
        w2 = (uint16_t)(w2 + w2);                    /* add.w d2,d2 */
        d2 = (d2 & 0xFFFF0000u) | w2;
        idx = w2;
    } else {
        add = (uint16_t)(1u << (k - 1u));            /* rounding constant */
        if (k >= 5u)                                 /* moveq #0x10/0x20/0x40 */
            r->d[1] = 1u << (k - 1u);
        w2 = (uint16_t)(w2 + add);                   /* add.w d1,d2 */
        w3 = (uint16_t)(w3 + add);                   /* add.w d1,d3 */
        d2 = (d2 & 0xFFFF0000u) | w2;
        d3 = (d3 & 0xFFFF0000u) | w3;
        w3 = (uint16_t)((uint16_t)(w3 << (7u - k)) & 0xFF80u);
        w2 = (uint16_t)((uint16_t)(w2 >> (k - 1u)) & 0xFFFEu);
        idx = (uint16_t)(w3 + w2);                   /* add.w d3,d2 */
        d2 = (d2 & 0xFFFF0000u) | idx;
        d3 = (d3 & 0xFFFF0000u) | w3;
    }

    r->d[2] = d2;                                    /* add.w d3,d2 */
    r->d[3] = d3;

    b = rd8(m, tbl + idx);                           /* move.b (a0,d2.w),d0 */
    switch (fam) {
    case 1: b = (uint8_t)((0u - b) + 0x80u); break;  /* neg.b d0 ; addi.b #$80 */
    case 2: b = (uint8_t)(b + 0x80u); break;         /* addi.b #$80 */
    case 3: b = (uint8_t)(0u - b); break;            /* neg.b d0 */
    default: break;
    }

    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0100u | b;
    r->a[7] += 4u;                                   /* rts */
}

int Gl_05B36A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0, d1;
    uint32_t a5 = r->a[5];

    d0 = (uint16_t)(rd16(m, a4 + 0x24u) + 0x60u);   /* 0x05B36A..0x05B372 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    d1 = (uint16_t)(rd16(m, a4 + 0x26u) + 0x88u);   /* 0x05B36E..0x05B37E */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;

    if (!(d0 > 0xC0u) && !(d1 > 0x110u)) {          /* 0x05B37A / 0x05B386 */
        r->d[0] = 0u;                               /* 0x05B3AC moveq #0 */
        r->a[7] += 4u;                              /* 0x05B3AE rts */
        return 0;
    }

    r->d[0] = rd32(m, a4 + 0x08u);                  /* 0x05B38A */
    r->d[1] = rd32(m, a4 + 0x0Cu);                  /* 0x05B38E */
    r->d[2] = rd32(m, a5 - 0x2968u);                /* 0x05B392 */
    r->d[3] = 0u;                                   /* 0x05B396 moveq #0 */
    push_long(m, r, 0x0005B39Eu);                   /* 0x05B398 jsr 0xAFA4 */
    sGl_0AFA4(m, r);

    d0 = (uint16_t)(((uint16_t)r->d[0]) - rd8(m, a4 + 0x7Eu)); /* 0x05B39E */
    if ((int8_t)d0 < 0)                             /* 0x05B3A2 bpl not taken */
        d0 = (uint16_t)(0u - (uint8_t)d0);          /* 0x05B3A4 neg.b */
    r->d[0] = (uint16_t)d0;                         /* 0x05B3A6 cmpi.b #$20 */
    if ((uint8_t)d0 > 0x20u) {
        r->d[0] = 1u;                               /* 0x05B3B0 moveq #1 */
    } else {
        r->d[0] = 0u;                               /* 0x05B3AC moveq #0 */
    }
    r->a[7] += 4u;                                  /* 0x05B3AE / 0x05B3B2 rts */
    return 0;
}
