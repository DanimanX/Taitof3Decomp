/* ROM 0x0AEC7C: update ending/credits palette fades via 0x002CCA, check timer (A4+0x14)+0x68, trigger sound 0x6D or clear text layer and deactivate. */
#include "gl_auto.h"

/* ROM 0x002922: zero D0 rows x D1 columns of words in tilemap A0 (stride 0x80). */
static void sGl_002922(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d0 = (uint16_t)r->d[0];
    uint16_t d1 = (uint16_t)r->d[1];
    uint16_t d7 = 0u;

    push_word(m, r, (uint16_t)r->d[7]);                 /* 0x002922 move.w d7, -(a7) */
    d1 = (uint16_t)(d1 - 1u);                           /* 0x002926 subq.w #$1, d1 */
    d0 = (uint16_t)(d0 - 1u);                           /* 0x002928 subq.w #$1, d0 */
    a0 += 2u;                                           /* 0x00292A addq.l #$2, a0 */

    for (;;) {
        uint16_t inner = d1;
        push_long(m, r, a0);                            /* 0x00292C move.l a0, -(a7) */
        push_word(m, r, d1);                            /* 0x00292E move.w d1, -(a7) */
        for (;;) {
            a0 -= 2u;
            wr16(m, a0, d7);                            /* 0x002930 move.w d7, -(a0) */
            if (inner-- == 0u) break;                   /* 0x002932 dbra d1, $2930 */
        }
        d1 = rd16(m, r->a[7]); r->a[7] += 2u;           /* 0x002936 move.w (a7)+, d1 */
        a0 = rd32(m, r->a[7]); r->a[7] += 4u;           /* 0x002938 movea.l (a7)+, a0 */
        a0 += 0x80u;                                    /* 0x00293A lea.l $80(a0), a0 */
        if (d0-- == 0u) break;                          /* 0x00293E dbra d0, $292c */
    }

    r->d[0] = set_word(r->d[0], 0xFFFFu);
    r->d[1] = set_word(r->d[1], d1);
    r->d[7] = set_word(r->d[7], rd16(m, r->a[7]));      /* 0x002942 move.w (a7)+, d7 */
    r->a[7] += 2u;
    r->a[0] = a0;
    r->a[7] += 4u;                                      /* 0x002944 rts */
}

int Gl_0AEC7C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t timer;

    r->d[0] = set_word(r->d[0], 0x2784u);                /* 0x0AEC7C move.w #$2784, d0 */
    r->d[1] = 0x1Eu;                                     /* 0x0AEC80 moveq #$1e, d1 */
    r->d[2] = 3u;                                        /* 0x0AEC82 moveq #$3, d2 */
    r->a[0] = 0x000B1C72u;                               /* 0x0AEC84 lea.l $b1c72.l, a0 */
    push_long(m, r, 0x000AEC90u);                        /* 0x0AEC8A jsr $2cca.l */
    if (Gl_002CCA(m, r) < 0)
        return -1;

    r->d[0] = set_word(r->d[0], 0x04C4u);                /* 0x0AEC90 move.w #$4c4, d0 */
    r->d[1] = 0x0Eu;                                     /* 0x0AEC94 moveq #$e, d1 */
    r->d[2] = 3u;                                        /* 0x0AEC96 moveq #$3, d2 */
    r->a[0] = 0x000B1EBCu;                               /* 0x0AEC98 lea.l $b1ebc.l, a0 */
    push_long(m, r, 0x000AECA4u);                        /* 0x0AEC9E jsr $2cca.l */
    if (Gl_002CCA(m, r) < 0)
        return -1;

    timer = rd32(m, rd32(m, a4 + 0x14u) + 0x68u);        /* 0x0AECA4 cmpi.l #$1b10, ([$14, a4], $68) */
    if (timer <= 0x1B10u) {                              /* 0x0AECB0 bhi.b $aecb4 */
        r->a[7] += 4u;                                   /* 0x0AECB2 rts */
        return 0;
    }

    wr32(m, a4 + 4u, 0x000AECBCu);                       /* 0x0AECB4 move.l #$aecbc, $4(a4) */
    r->d[0] = set_word(r->d[0], 0x2784u);                /* 0x0AECBC move.w #$2784, d0 */
    r->d[1] = 0x1Eu;                                     /* 0x0AECC0 moveq #$1e, d1 */
    r->d[2] = 4u;                                        /* 0x0AECC2 moveq #$4, d2 */
    r->a[0] = 0x000B1D6Au;                               /* 0x0AECC4 lea.l $b1d6a.l, a0 */
    push_long(m, r, 0x000AECD0u);                        /* 0x0AECCA jsr $2cca.l */
    if (Gl_002CCA(m, r) < 0)
        return -1;

    r->d[0] = set_word(r->d[0], 0x04C4u);                /* 0x0AECD0 move.w #$4c4, d0 */
    r->d[1] = 0x0Eu;                                     /* 0x0AECD4 moveq #$e, d1 */
    r->d[2] = 4u;                                        /* 0x0AECD6 moveq #$4, d2 */
    r->a[0] = 0x000B1D6Au;                               /* 0x0AECD8 lea.l $b1d6a.l, a0 */
    push_long(m, r, 0x000AECE4u);                        /* 0x0AECDE jsr $2cca.l */
    if (Gl_002CCA(m, r) < 0)
        return -1;

    timer = rd32(m, rd32(m, a4 + 0x14u) + 0x68u);        /* 0x0AECE4 cmpi.l #$1b50, ([$14, a4], $68) */
    if (timer > 0x1B50u) {                               /* 0x0AECF0 bhi.b $aed10 */
        wr16(m, r->a[5] - 0x7F1Eu, 0xB00Bu);             /* 0x0AED10 move.w #$b00b, -$7f1e(a5) */
        r->a[0] = 0x0061C01Eu;                           /* 0x0AED16 lea.l $61c01e.l, a0 */
        r->d[0] = 0x1Cu;                                 /* 0x0AED1C moveq #$1c, d0 */
        r->d[1] = 4u;                                    /* 0x0AED1E moveq #$4, d1 */
        push_long(m, r, 0x000AED26u);                    /* 0x0AED20 jsr $2922.l */
        sGl_002922(m, r);
        wr16(m, a4, 0u);                                 /* 0x0AED26 clr.w (a4) */
        r->a[7] += 4u;                                   /* 0x0AED28 rts */
        return 0;
    }

    if (timer == 0x1B30u) {                              /* 0x0AECF2..0x0AECFE */
        push_word(m, r, 0x006Du);                        /* 0x0AED02 move.w #$6d, -(a7) */
        push_long(m, r, 0x000AED0Cu);                    /* 0x0AED06 jsr $b57d2.l */
        if (Gl_0B57D2(m, r) < 0)
            return -1;
        r->a[7] += 2u;                                   /* 0x0AED0C addq.l #$2, a7 */
    }
    r->a[7] += 4u;                                       /* 0x0AED00/0x0AED0E rts */
    return 0;
}
