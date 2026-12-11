/* ROM 0x00948E: clear 15 rows x 6 columns of tile RAM at 0x61C614 via 0x002922. */
#include "gl_auto.h"

/* ROM 0x002922: zero D0 rows x D1 columns of words in tilemap A0 (stride 0x80). */
static int sGl_002922(const f3mem_t *m, f3regs_t *r)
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
    return 0;
}

int Gl_00948E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x0061C614u;                              /* 0x00948E lea.l $61c614.l, a0 */
    r->d[0] = 0x0Fu;                                    /* 0x009494 moveq #$f, d0 */
    r->d[1] = 0x06u;                                    /* 0x009496 moveq #$6, d1 */
    return sGl_002922(m, r);                            /* 0x009498 jmp $2922.w */
}
