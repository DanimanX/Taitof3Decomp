/* ROM 0x15D93A: resolve the floor height under an object and store it as the
 * object's +0x74/+0x7E "ground offset":
 *
 *   15D93A  d1 = word($4a(a4)) ; d0 = word($46(a4))     object x/y
 *   15D942  jsr $bd642.l                                column lookup
 *   15D948  d0.w -= word($4a(a4))                       height - y
 *   15D94C  word($74(a4)) = d0.w ; word($7e(a4)) = d0.w
 *   15D954  rts
 *
 * 0x0BD642 maps D0/D1 to a height: the column is (D0 - word[A5+0x998]) >> 2,
 * the row (D1 - word[A5+0x99A]) >> 1; out of the [A5+0x99C) x [A5+0x99E)
 * bounds it returns 0x7FFF / A0 = 0x0BD5AE. Otherwise it picks the column
 * offset from the word table at long[A5+0x988], walks the 4-byte (limit,
 * payload) entries while D1 is greater than the limit, and returns the first
 * limit that is >= D1, leaving A0 past the entry header. */
#include "ea_auto.h"

/* 0x0BD642: D0.w/D1.w -> floor height. D2 is saved and restored, A0 is left
 * at the entry's payload (or 0x0BD5AE on the out-of-range path). */
static void s_0bd642(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0;
    uint16_t d0w, d1w, d2w;

    wr16(m, sp - 2u, (uint16_t)r->d[2]);           /* 0x0BD642 move.w d2,-(a7) */
    r->a[7] = sp - 2u;

    d0w = (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x0998u)); /* 0x0BD644 */
    d0w = (uint16_t)((int16_t)d0w >> 2);           /* 0x0BD648 asr.w #2 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    if (d0w >= rd16(m, a5 + 0x099Cu)) {            /* 0x0BD64A cmp.w / bcc */
        d0w = 0x7FFFu;                             /* 0x0BD67C move.w #$7fff */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
        r->a[0] = 0x000BD5AEu;                     /* 0x0BD680 movea.l #$bd5ae */
        goto pop;
    }

    d1w = (uint16_t)r->d[1];
    d2w = (uint16_t)(d1w - rd16(m, a5 + 0x099Au)); /* 0x0BD650/0x0BD652 */
    d2w = (uint16_t)((int16_t)d2w >> 1);           /* 0x0BD656 asr.w #1 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;
    if (d2w >= rd16(m, a5 + 0x099Eu)) {            /* 0x0BD658 cmp.w / bcc */
        d0w = 0x7FFFu;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
        r->a[0] = 0x000BD5AEu;
        goto pop;
    }

    a0 = rd32(m, a5 + 0x0988u);                    /* 0x0BD65E movea.l $988(a5),a0 */
    d0w = rd16(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 2)); /* 0x0BD662 */
    d0w = (uint16_t)(0u - d0w);                    /* 0x0BD666 neg.w d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    /* 0x0BD668 adda.w -$2(a0,d0.w*2),a0: full-format indexed, scale 2. The
     * summand is read at (a0 + d0.w*2 - 2) and added to the untouched a0. */
    {
        uint32_t ea = a0 + (uint32_t)((int32_t)(int16_t)d0w * 2) - 2u;
        uint16_t add = rd16(m, ea);

        a0 = a0 + (uint32_t)(int32_t)(int16_t)add;
    }
    a0 += 4u;                                      /* 0x0BD66C subq.w #4 */
    a0 -= 4u;                                      /* 0x0BD66E addq.w #4 */

    while ((int16_t)rd16(m, a0) < (int16_t)d1w)    /* 0x0BD670 cmp / 0x0BD672 bgt */
        a0 += 4u;

    d0w = rd16(m, a0);                             /* 0x0BD674 move.w (a0)+,d0 */
    a0 += 2u;
    a0 = a0 + (uint32_t)(int32_t)(int16_t)rd16(m, a0); /* 0x0BD676 adda.w (a0),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    r->a[0] = a0;

pop:
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, r->a[7]); /* 0x0BD678 movem */
    r->a[7] += 2u;
    r->a[7] += 4u;                                 /* 0x0BD67A/0x0BD688 rts */
}

int Ea_15D93A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x4Au); /* 0x15D93A */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x46u); /* 0x15D93E */

    push_long(m, r, 0x0015D948u);                  /* 0x15D942 jsr $bd642.l */
    s_0bd642(m, r);

    r->d[0] = (r->d[0] & 0xFFFF0000u)
              | (uint16_t)((uint16_t)r->d[0] - rd16(m, a4 + 0x4Au)); /* 0x15D948 */
    wr16(m, a4 + 0x74u, (uint16_t)r->d[0]);         /* 0x15D94C */
    wr16(m, a4 + 0x7Eu, (uint16_t)r->d[0]);         /* 0x15D950 */

    r->a[7] += 4u;                                 /* 0x15D954 rts */
    return 0;
}
