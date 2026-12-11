/* ROM 0x0A6266: clear two rectangular tilemap regions in GFX RAM (0x61C8A8 6x1 and 0x61C10E 24x4) via 0x002922. */
#include "gl_auto.h"

/* ROM 0x002922: clear D0.w rows of D1.w words ending at A0 (stride 0x80 bytes per row). */
static void s002922(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];

    push_word(m, r, (uint16_t)r->d[7]);         /* 0x002922 move.w d7, -(a7) */
    r->d[7] = set_word(r->d[7], 0u);            /* 0x002924 clr.w d7 */
    d1w = (uint16_t)(d1w - 1u);                 /* 0x002926 subq.w #$1, d1 */
    d0w = (uint16_t)(d0w - 1u);                 /* 0x002928 subq.w #$1, d0 */
    a0 += 2u;                                   /* 0x00292A addq.l #$2, a0 */

    for (;;) {
        push_long(m, r, a0);                    /* 0x00292C move.l a0, -(a7) */
        push_word(m, r, d1w);                   /* 0x00292E move.w d1, -(a7) */
        for (;;) {
            a0 -= 2u;                           /* 0x002930 move.w d7, -(a0) */
            wr16(m, a0, 0u);
            if (d1w-- == 0u)                    /* 0x002932 dbra d1, $2930 */
                break;
        }
        d1w = rd16(m, r->a[7]);                 /* 0x002936 move.w (a7)+, d1 */
        r->a[7] += 2u;
        a0 = rd32(m, r->a[7]);                  /* 0x002938 movea.l (a7)+, a0 */
        r->a[7] += 4u;
        a0 += 0x80u;                            /* 0x00293A lea.l $80(a0), a0 */
        if (d0w-- == 0u)                        /* 0x00293E dbra d0, $292c */
            break;
    }

    r->d[0] = set_word(r->d[0], 0xFFFFu);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = a0;
    r->d[7] = set_word(r->d[7], rd16(m, r->a[7])); /* 0x002942 move.w (a7)+, d7 */
    r->a[7] += 2u;
    r->a[7] += 4u;                              /* 0x002944 rts */
}

int Gl_0A6266(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0A6266..0x0A6270: clear 6x1 words at 0x61C8A8 */
    r->a[0] = 0x0061C8A8u;                      /* 0x0A6266 lea.l $61c8a8.l, a0 */
    r->d[0] = 6u;                               /* 0x0A626C moveq #$6, d0 */
    r->d[1] = 1u;                               /* 0x0A626E moveq #$1, d1 */
    push_long(m, r, 0x0A6276u);                 /* 0x0A6270 jsr $2922.l */
    s002922(m, r);

    /* 0x0A6276..0x0A6280: clear 24x4 words at 0x61C10E */
    r->a[0] = 0x0061C10Eu;                      /* 0x0A6276 lea.l $61c10e.l, a0 */
    r->d[0] = 0x18u;                            /* 0x0A627C moveq #$18, d0 */
    r->d[1] = 4u;                               /* 0x0A627E moveq #$4, d1 */
    push_long(m, r, 0x0A6286u);                 /* 0x0A6280 jsr $2922.l */
    s002922(m, r);

    r->a[7] += 4u;                              /* 0x0A6286 rts */
    return 0;
}
