/* ROM 0x0AD240: select and draw character HUD/stock sprite at fixed screen position. */
#include "pb_auto.h"

/* ROM 0x0AE0BE: look up sprite tile/palette entry D2.w -> A1, fallback D2.w from A0+2 if 0xFFFF. */
static int sub_0AE0BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = 0x000C80DCu;                          /* 0x0AE0BE */
    int16_t d2s = (int16_t)(uint16_t)r->d[2];
    uint16_t d2w;

    a1 = rd32(m, a1 + (uint32_t)(d2s * 4));             /* 0x0AE0C4 */
    d2w = rd16(m, a1);                                  /* 0x0AE0C8 */
    if (d2w == 0xFFFFu) {                               /* 0x0AE0CA..0x0AE0CE */
        /* 0x0AE0D0 (no capture reaches it yet, not counted) */
        d2w = (uint16_t)((uint16_t)rd8(m, r->a[0] + 2u) - 1u + 0x0108u);
        r->d[2] = (uint32_t)d2w;
    } else {
        r->d[2] = set_word(r->d[2], d2w);
    }
    a1 += 4u;                                           /* 0x0AE0DE */
    r->a[1] = rd32(m, a1);                              /* 0x0AE0E4 */
    r->a[7] += 4u;                                      /* 0x0AE0E6 */
    return 0;
}

/* ROM 0x0AE008: draw sprite A1 at (D0.w, D1.w) + playfield screen offsets with attr D2.w / D3.w. */
static int sub_0AE008(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0, d1;

    r->a[7] -= 16u;                                     /* 0x0AE008 movem.l d0-d3,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);

    d0 = (uint16_t)(r->d[0] + rd16(m, 0x0041F784u));    /* 0x0AE00C */
    d1 = (uint16_t)(r->d[1] + rd16(m, 0x0041F786u));    /* 0x0AE012 */
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);

    push_word(m, r, (uint16_t)r->d[3]);                 /* 0x0AE018 */
    push_word(m, r, (uint16_t)r->d[2]);                 /* 0x0AE01A */
    push_word(m, r, d1);                                /* 0x0AE01C */
    push_word(m, r, d0);                                /* 0x0AE01E */
    push_word(m, r, 0u);                                /* 0x0AE020 */
    push_long(m, r, r->a[1]);                           /* 0x0AE024 */
    push_long(m, r, 0x000AE02Cu);                       /* 0x0AE026 jsr $2a70 */
    if (Pb_002A70(m, r) < 0)
        return -1;
    r->a[7] += 14u;                                     /* 0x0AE02C */

    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x0AE030 movem.l (a7)+,d0-d3 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] += 4u;                                      /* 0x0AE034 rts */
    return 0;
}

/* ROM 0x0ADFE2: draw sprite via sub_0AE008 with D3.b = 0. */
static int sub_0ADFE2(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[3]);                           /* 0x0ADFE2 movem.l d3,-(a7) */
    r->d[3] &= 0xFFFFFF00u;                             /* 0x0ADFE6 clr.b d3 */
    push_long(m, r, 0x000ADFEAu);                       /* 0x0ADFE8 bsr.b $ae008 */
    if (sub_0AE008(m, r) < 0)
        return -1;
    r->d[3] = rd32(m, r->a[7]);                         /* 0x0ADFEA movem.l (a7)+,d3 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                      /* 0x0ADFEE rts */
    return 0;
}

int Pb_0AD240(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = 0x000AD2C6u;                          /* 0x0AD240 */
    uint16_t m0 = rd16(m, 0x0041F76Cu);                 /* 0x0AD246..0x0AD250 */
    uint16_t d0w, d2w;

    if (m0 == 2u || m0 == 3u) {
        /* 0x0AD262 (no capture reaches it yet, not counted) */
        d0w = rd16(m, 0x0041F77Cu);
    } else {
        d0w = rd16(m, 0x0041F782u);                     /* 0x0AD25A */
    }
    d0w <<= 1;                                          /* 0x0AD268 */
    a2 = (uint32_t)((int32_t)a2 + (int32_t)(int16_t)d0w); /* 0x0AD26A */
    r->a[2] = a2;

    if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {          /* 0x0AD26C..0x0AD274 */
        d0w = 0x0058u;                                  /* 0x0AD276 */
        if (rd16(m, 0x0041F76Eu) == 1u) {               /* 0x0AD27A..0x0AD282 */
            /* 0x0AD284 (no capture reaches it yet, not counted) */
            d0w = (uint16_t)(d0w + 0x0048u);
        }
        d2w = rd16(m, a2);                              /* 0x0AD28C */
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], 0x00C6u);           /* 0x0AD288 */
        r->d[2] = set_word(r->d[2], d2w);
        push_long(m, r, 0x000AD294u);                   /* 0x0AD28E jsr $ae0be */
        sub_0AE0BE(m, r);
        push_long(m, r, 0x000AD29Au);                   /* 0x0AD294 jsr $adfe2 */
        if (sub_0ADFE2(m, r) < 0)
            return -1;
    } else {
        /* 0x0AD29C (no capture reaches it yet, not counted) */
        d0w = 0x0018u;
        if (rd16(m, 0x0041F76Eu) == 1u)
            d0w = (uint16_t)(d0w + 0x0048u);
        d2w = (uint16_t)(rd16(m, a2) + 1u);
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], 0x00C6u);
        r->d[2] = set_word(r->d[2], d2w);
        push_long(m, r, 0x000AD2BEu);
        sub_0AE0BE(m, r);
        push_long(m, r, 0x000AD2C4u);
        if (sub_0ADFE2(m, r) < 0)
            return -1;
    }

    r->a[7] += 4u;                                      /* 0x0AD2C4 rts */
    return 0;
}
