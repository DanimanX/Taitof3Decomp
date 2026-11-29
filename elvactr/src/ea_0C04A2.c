/* ROM 0x0C04A2: recompute the two span endpoints at A4+0x8E..0x94 from the
 * object pointer at A4+0x9C (clamped to the limits at A4+0xE6..0xF0), or take
 * the short script-pair path when the flag at [A4+0x72]+0xC is clear.
 *
 * 0x0C04CA `movea.l ([$9c,a4]),a0` is a memory-indirect DOUBLE load:
 * A0 = rd32(rd32(A4+0x9C)), not the frame pointer at A4+0x9C itself. */
#include "ea_auto.h"

int Ea_0C04A2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t d3 = r->d[3], d4 = r->d[4];
    uint32_t p;
    uint16_t w;

    /* 0x0C04A2 tst.w ([$72,A4],$C) ; 0x0C04AA beq -> 0x0C04F0 */
    p = rd32(m, a4 + 0x72u);
    if (rd16(m, p + 0x0Cu) != 0) {
        /* ---- 0x0C04AC..0x0C04EE: two signed bytes and a word from the
         * object body, averaged into the span start/end. ---- */
        a0 = rd32(m, a4 + 0x9Cu) + 0x1Cu;             /* 0x0C04AC */
        d0 = (d0 & 0xFFFF0000u) | rd8(m, a0);         /* 0x0C04B4 move.b (a0)+ */
        a0 += 1u;
        d1 = (d1 & 0xFFFF0000u) | rd8(m, a0);         /* 0x0C04B6 */
        a0 += 1u;
        d2 = (d2 & 0xFFFF0000u) | rd16(m, a0);        /* 0x0C04B8 move.w (a0)+ */
        a0 += 2u;
        d0 = (d0 & 0xFFFF0000u)
           | (uint16_t)(int16_t)(int8_t)(d0 & 0xFFu); /* 0x0C04BA ext.w */
        d1 = (d1 & 0xFFFF0000u)
           | (uint16_t)(int16_t)(int8_t)(d1 & 0xFFu); /* 0x0C04BC ext.w */
        d2 = (d2 & 0xFFFF0000u)
           | (uint16_t)(int16_t)(int8_t)(d2 & 0xFFu); /* 0x0C04BE ext.w */
        d0 = (d0 & 0xFFFF0000u) | ((d0 + d1) & 0xFFFFu); /* 0x0C04C0 add.w */
        d0 = (d0 & 0xFFFF0000u)
           | (uint16_t)((int16_t)(d0 & 0xFFFFu) >> 1);   /* 0x0C04C2 asr.w #1 */

        if (rd16(m, a4 + 0x6Au) != 0) {               /* 0x0C04C4/0x0C04C8 */
            a0 = rd32(m, rd32(m, a4 + 0x9Cu));        /* 0x0C04CA movea.l ([$9c,a4]),a0:
                                                       * memory indirect - A0 = the long
                                                       * AT the (long A4+0x9C) pointer */
            d1 = (d1 & 0xFFFF0000u) | rd16(m, a0 + 2u);   /* 0x0C04D0 */
            d1 = (d1 & 0xFFFF0000u) | ((d1 + 1u) & 0xFFFFu); /* 0x0C04D4 */
            d1 = (d1 & 0xFFFF0000u) | ((d1 << 4) & 0xFFFFu); /* 0x0C04D6 lsl.w #4 */
            d1 = (d1 & 0xFFFF0000u) | ((d1 - 1u) & 0xFFFFu); /* 0x0C04D8 */
            d0 = (d0 & 0xFFFF0000u)
               | (uint16_t)(0u - (d0 & 0xFFFFu));     /* 0x0C04DA neg.w */
            d0 = (d0 & 0xFFFF0000u) | ((d0 + d1) & 0xFFFFu); /* 0x0C04DC */
        }

        wr16(m, a4 + 0x8Eu, d0 & 0xFFFFu);            /* 0x0C04DE */
        wr16(m, a4 + 0x90u, d2 & 0xFFFFu);            /* 0x0C04E2 */
        wr16(m, a4 + 0x92u, d0 & 0xFFFFu);            /* 0x0C04E6 */
        wr16(m, a4 + 0x94u, d2 & 0xFFFFu);            /* 0x0C04EA */

        r->a[0] = a0;
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;
        r->a[7] = sp + 4u;                            /* 0x0C04EE rts */
        return 0;
    }

    /* ---- 0x0C04F0..0x0C0504: pick the pair index, mirroring it when the
     * flag at A4+0x6A is set and the index is in 0..3. ---- */
    p = rd32(m, a4 + 0x9Cu);                          /* 0x0C04F0 */
    d3 = (d3 & 0xFFFF0000u) | rd16(m, p + 8u);        /* 0x0C04F0 move.w */
    if ((uint16_t)d3 <= 3u && rd16(m, a4 + 0x6Au) != 0) /* 0x0C04F8/0x0C04FC/0x0C04FE */
        d3 = (d3 & 0xFFFF0000u) | ((d3 ^ 1u) & 0xFFFFu); /* 0x0C0504 eori.w */

    /* ---- 0x0C0508..0x0C051C: Ea_0BFA46(obj, d3, A4+0x6A) returns two words
     * in the two pushed word slots (the long slot is just skipped). ---- */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    push_word(m, r, rd16(m, a4 + 0x6Au));             /* 0x0C0508 */
    push_word(m, r, d3 & 0xFFFFu);                    /* 0x0C050C */
    push_long(m, r, rd32(m, a4 + 0x9Cu));             /* 0x0C050E */
    push_long(m, r, 0x0C0518u);                       /* 0x0C0512 jsr 0x0BFA46 */
    Ea_0BFA46(m, r);

    d0 = r->d[0];
    d1 = r->d[1];
    d2 = r->d[2];
    d3 = r->d[3];
    d4 = r->d[4];
    d0 = (d0 & 0xFFFF0000u) | rd16(m, r->a[7]);       /* 0x0C0518 move.w (a7)+,d0 */
    r->a[7] += 2u;
    d1 = (d1 & 0xFFFF0000u) | rd16(m, r->a[7]);       /* 0x0C051A move.w (a7)+,d1 */
    r->a[7] += 2u;
    r->a[7] += 4u;                                    /* 0x0C051C addq.w #4,a7 */

    /* ---- 0x0C051E..0x0C0544: clamp the first value into
     * [min($E6,$EE), max($E8,$F0)] (signed words). ---- */
    w = rd16(m, a4 + 0xE6u);
    d2 = (d2 & 0xFFFF0000u) | w;                      /* 0x0C051E */
    w = rd16(m, a4 + 0xEEu);                          /* 0x0C0522 */
    if ((int16_t)(d2 & 0xFFFFu) > (int16_t)w)         /* 0x0C0526 ble */
        d2 = (d2 & 0xFFFF0000u) | w;                  /* 0x0C0528 */
    if ((int16_t)(d0 & 0xFFFFu) < (int16_t)(d2 & 0xFFFFu)) /* 0x0C052C bge */
        d0 = (d0 & 0xFFFF0000u) | (d2 & 0xFFFFu);     /* 0x0C0530 */
    w = rd16(m, a4 + 0xE8u);
    d2 = (d2 & 0xFFFF0000u) | w;                      /* 0x0C0532 */
    w = rd16(m, a4 + 0xF0u);                          /* 0x0C0536 */
    if ((int16_t)(d2 & 0xFFFFu) < (int16_t)w)         /* 0x0C053A bge */
        d2 = (d2 & 0xFFFF0000u) | w;                  /* 0x0C053C */
    if ((int16_t)(d0 & 0xFFFFu) > (int16_t)(d2 & 0xFFFFu)) /* 0x0C0540 ble */
        d0 = (d0 & 0xFFFF0000u) | (d2 & 0xFFFFu);     /* 0x0C0544 */

    wr16(m, a4 + 0x8Eu, d0 & 0xFFFFu);                /* 0x0C0546 */
    wr16(m, a4 + 0x90u, d1 & 0xFFFFu);                /* 0x0C054A */

    /* ---- 0x0C054E..0x0C0596: same call for the second pair, skipped when
     * the index is 4..65535. ---- */
    if ((uint16_t)d4 <= 3u) {                         /* 0x0C054E bhi -> 0x0C0598 */
        d4 = (d4 & 0xFFFF0000u) | ((d4 ^ 1u) & 0xFFFFu); /* 0x0C0556 eori.w */
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;
        r->d[3] = d3;
        r->d[4] = d4;
        push_word(m, r, rd16(m, a4 + 0x6Au));         /* 0x0C055A */
        push_word(m, r, d4 & 0xFFFFu);                /* 0x0C055E */
        push_long(m, r, rd32(m, a4 + 0x9Cu));         /* 0x0C0560 */
        push_long(m, r, 0x0C056Au);                   /* 0x0C0564 jsr 0x0BFA46 */
        Ea_0BFA46(m, r);

        d0 = r->d[0];
        d1 = r->d[1];
        d2 = r->d[2];
        d3 = r->d[3];
        d4 = r->d[4];
        d0 = (d0 & 0xFFFF0000u) | rd16(m, r->a[7]);   /* 0x0C056A */
        r->a[7] += 2u;
        d1 = (d1 & 0xFFFF0000u) | rd16(m, r->a[7]);   /* 0x0C056C */
        r->a[7] += 2u;
        r->a[7] += 4u;                                /* 0x0C056E */

        /* 0x0C0570..0x0C0596: identical clamp for the second pair. */
        w = rd16(m, a4 + 0xE6u);
        d2 = (d2 & 0xFFFF0000u) | w;                  /* 0x0C0570 */
        w = rd16(m, a4 + 0xEEu);                      /* 0x0C0574 */
        if ((int16_t)(d2 & 0xFFFFu) > (int16_t)w)     /* 0x0C0578 ble */
            d2 = (d2 & 0xFFFF0000u) | w;              /* 0x0C057A */
        if ((int16_t)(d0 & 0xFFFFu) < (int16_t)(d2 & 0xFFFFu)) /* 0x0C057E bge */
            d0 = (d0 & 0xFFFF0000u) | (d2 & 0xFFFFu); /* 0x0C0582 */
        w = rd16(m, a4 + 0xE8u);
        d2 = (d2 & 0xFFFF0000u) | w;                  /* 0x0C0584 */
        w = rd16(m, a4 + 0xF0u);                      /* 0x0C0588 */
        if ((int16_t)(d2 & 0xFFFFu) < (int16_t)w)     /* 0x0C058C bge */
            d2 = (d2 & 0xFFFF0000u) | w;              /* 0x0C058E */
        if ((int16_t)(d0 & 0xFFFFu) > (int16_t)(d2 & 0xFFFFu)) /* 0x0C0592 ble */
            d0 = (d0 & 0xFFFF0000u) | (d2 & 0xFFFFu); /* 0x0C0596 */
    }

    wr16(m, a4 + 0x92u, d0 & 0xFFFFu);                /* 0x0C0598 */
    wr16(m, a4 + 0x94u, d1 & 0xFFFFu);                /* 0x0C059C */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[7] = sp + 4u;                                /* 0x0C05A0 rts */
    return 0;
}
