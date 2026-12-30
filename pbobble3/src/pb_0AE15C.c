/* ROM 0x0AE15C: trigger character voice/SFX via Pb_003C72 when character state A0+0x56 changes. */
#include "pb_auto.h"

int Pb_0AE15C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t st = rd16(m, 0x0041F772u);
    uint16_t d0w, d1w;
    uint8_t cnt, state56;
    uint32_t a1;

    push_long(m, r, r->a[1]);                           /* 0x0AE15C movem.l a1,-(a7) */

    if (st == 0x001Au || st == 0x0010u || st == 0x0011u) { /* 0x0AE160..0x0AE180 */
        r->a[1] = rd32(m, r->a[7]);
        r->a[7] += 4u;
        r->a[7] += 4u;
        return 0;
    }

    d1w = 0u;                                           /* 0x0AE184 clr.w d1 */
    cnt = rd8(m, a0 + 0x3Fu);                           /* 0x0AE186..0x0AE188 */
    d0w = cnt;
    if (cnt != 0u) {                                    /* 0x0AE18C beq.b $ae19a */
        d0w = (uint16_t)(d0w - 1u);                     /* 0x0AE18E */
        do {
            d1w = (uint16_t)(d1w + 0x0014u);            /* 0x0AE192 */
            d0w = (uint16_t)(d0w - 1u);                 /* 0x0AE196 dbra d0,$ae192 */
        } while (d0w != 0xFFFFu);
    }

    state56 = rd8(m, a0 + 0x56u);                       /* 0x0AE19A..0x0AE19C */
    d0w = state56;
    if (state56 == 5u && rd16(m, a0 + 0xCCu) < 7u) {    /* 0x0AE1A0..0x0AE1AC */
        r->d[0] = (uint32_t)d0w;
        r->d[1] = set_word(r->d[1], d1w);
        r->a[1] = rd32(m, r->a[7]);
        r->a[7] += 4u;
        r->a[7] += 4u;
        return 0;
    }

    d0w = (uint16_t)((d0w << 1) + d1w);                 /* 0x0AE1B0..0x0AE1B2 */
    if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {          /* 0x0AE1B4..0x0AE1BC */
        a1 = 0x000AE23Au;                               /* 0x0AE202 */
    } else if (rd16(m, 0x0041F76Cu) != 3u) {            /* 0x0AE1BE..0x0AE1C6 */
        a1 = 0x000AE302u;                               /* 0x0AE1C8 */
    } else if (st == 0x001Au || st == 0x000Au) {        /* 0x0AE1D0..0x0AE1E2 */
        a1 = (rd8(m, 0x0041F87Cu) == 1u) ? 0x000AE3CAu : 0x000AE302u; /* 0x0AE1E4..0x0AE1FA */
    } else {
        a1 = (rd8(m, 0x0041F85Eu) == 1u) ? 0x000AE3CAu : 0x000AE302u; /* 0x0AE1F0..0x0AE1FA */
    }

    d0w = rd16(m, a1 + (uint32_t)(int32_t)(int16_t)d0w); /* 0x0AE208 */
    wr16(m, a0 + 0x8Au, d0w);                           /* 0x0AE20C */
    if (d0w != 0xFFFFu) {                               /* 0x0AE210..0x0AE214 */
        d0w = rd16(m, a0 + 0x8Au);                      /* 0x0AE216 */
        if (d0w == rd16(m, a0 + 0x8Cu)) {               /* 0x0AE21A..0x0AE21E */
            r->d[0] = (uint32_t)d0w;
            r->d[1] = set_word(r->d[1], d1w);
            r->a[1] = rd32(m, r->a[7]);
            r->a[7] += 4u;
            r->a[7] += 4u;
            return 0;
        }
        r->d[0] = (uint32_t)d0w;
        r->d[1] = set_word(r->d[1], d1w);
        r->a[1] = a1;
        push_word(m, r, d0w);                           /* 0x0AE220 */
        push_long(m, r, 0x000AE228u);                   /* 0x0AE222 jsr $3c72 */
        if (Pb_003C72(m, r) < 0)
            return -1;
        r->a[7] += 2u;                                  /* 0x0AE228 */
    }

    d0w = rd16(m, a0 + 0x8Au);                          /* 0x0AE22C */
    wr16(m, a0 + 0x8Cu, d0w);                           /* 0x0AE230 */
    r->d[0] = (uint32_t)d0w;
    r->d[1] = set_word(r->d[1], d1w);
    r->a[1] = rd32(m, r->a[7]);                         /* 0x0AE234 movem.l (a7)+,a1 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                      /* 0x0AE238 rts */
    return 0;
}
