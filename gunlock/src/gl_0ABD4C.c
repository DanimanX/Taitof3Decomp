/* ROM 0x0ABD4C: Clear 28x4 tilemap region starting at 0x61C00A via 0x002922. */
#include "gl_auto.h"

/* ROM 0x002922: Clear D0.w columns by D1.w rows of tilemap words at A0 (column stride 0x80). */
static int sGl_002922(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d0 = (uint16_t)r->d[0];
    uint16_t d1 = (uint16_t)r->d[1];

    push_word(m, r, (uint16_t)r->d[7]);             /* 0x002922 move.w d7, -(a7) */
    r->d[7] &= 0xFFFF0000u;                         /* 0x002924 clr.w d7 */
    d1 = (uint16_t)(d1 - 1u);                       /* 0x002926 subq.w #1, d1 */
    d0 = (uint16_t)(d0 - 1u);                       /* 0x002928 subq.w #1, d0 */
    a0 += 2u;                                       /* 0x00292A addq.l #2, a0 */

    do {                                            /* 0x00292C..0x00293E */
        uint32_t col_a0;
        uint16_t row_d1;

        push_long(m, r, a0);                        /* 0x00292C move.l a0, -(a7) */
        push_word(m, r, d1);                        /* 0x00292E move.w d1, -(a7) */
        col_a0 = a0;
        row_d1 = d1;
        do {
            col_a0 -= 2u;                           /* 0x002930 move.w d7, -(a0) */
            wr16(m, col_a0, 0u);
            row_d1 = (uint16_t)(row_d1 - 1u);       /* 0x002932 dbra d1, $2930 */
        } while (row_d1 != 0xFFFFu);

        d1 = rd16(m, r->a[7]);                      /* 0x002936 move.w (a7)+, d1 */
        r->a[7] += 2u;
        a0 = rd32(m, r->a[7]);                      /* 0x002938 movea.l (a7)+, a0 */
        r->a[7] += 4u;
        a0 += 0x80u;                                /* 0x00293A lea.l $80(a0), a0 */
        d0 = (uint16_t)(d0 - 1u);                   /* 0x00293E dbra d0, $292c */
    } while (d0 != 0xFFFFu);

    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);
    r->a[0] = a0;
    r->d[7] = set_word(r->d[7], rd16(m, r->a[7]));  /* 0x002942 move.w (a7)+, d7 */
    r->a[7] += 2u;
    r->a[7] += 4u;                                  /* 0x002944 rts */
    return 0;
}

int Gl_0ABD4C(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x0061C00Au;                          /* 0x0ABD4C lea.l $61c00a.l, a0 */
    r->d[0] = 0x1Cu;                                /* 0x0ABD52 moveq #$1c, d0 */
    r->d[1] = 0x4u;                                 /* 0x0ABD54 moveq #$4, d1 */
    push_long(m, r, 0x000ABD5Cu);                   /* 0x0ABD56 jsr $2922.l */
    sGl_002922(m, r);

    r->a[7] += 4u;                                  /* 0x0ABD5C rts */
    return 0;
}
