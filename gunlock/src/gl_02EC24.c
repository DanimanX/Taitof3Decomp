/* ROM 0x02EC24: enqueue a Z-sorted sprite entry at A5-0x2918 / A5-0x2914 (or return off-screen sentinel) */
#include "gl_auto.h"

int Gl_02EC24(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d6w;
    uint16_t d2w = (uint16_t)r->d[2];
    uint32_t a1;

    push_long(m, r, r->d[6]);                           /* 0x02EC24 move.l d6, -(a7) */
    d6w = rd16(m, a5 - 0x291Au);                        /* 0x02EC26 move.w -$291a(a5), d6 */

    if ((int16_t)d6w >= 0x007F ||                       /* 0x02EC2A..0x02EC2E cmpi.w #$7f, d6 ; bge.b $2ec68 */
        (int16_t)d2w <= 0) {                            /* 0x02EC30..0x02EC34 tst.w d2 ; beq/bmi $2ec68 */
        r->a[7] += 4u;                                  /* 0x02EC68 move.l (a7)+, d6 */
        r->d[0] = set_word(r->d[0], 0x07FFu);           /* 0x02EC6A move.w #$7ff, d0 */
        r->d[1] = set_word(r->d[1], 0x07FFu);           /* 0x02EC6E move.w #$7ff, d1 */
        r->d[2] = set_word(r->d[2], 0xFFFFu);           /* 0x02EC72 move.w #$ffff, d2 */
        r->a[7] += 4u;                                  /* 0x02EC76 rts */
        return 0;
    }

    d6w = (uint16_t)(d6w + 1u);                         /* 0x02EC36 addq.w #$1, d6 */
    wr16(m, a5 - 0x291Au, d6w);                         /* 0x02EC38 move.w d6, -$291a(a5) */

    a1 = rd32(m, a5 - 0x2918u);                         /* 0x02EC3C movea.l -$2918(a5), a1 */
    wr16(m, a1, d6w); a1 += 2u;                         /* 0x02EC40 move.w d6, (a1)+ */
    wr16(m, a1, d2w); a1 += 2u;                         /* 0x02EC42 move.w d2, (a1)+ */
    wr32(m, a5 - 0x2918u, a1);                          /* 0x02EC44 move.l a1, -$2918(a5) */

    a1 = rd32(m, a5 - 0x2914u);                         /* 0x02EC48 movea.l -$2914(a5), a1 */
    wr16(m, a1, 0u); a1 += 2u;                          /* 0x02EC4C clr.w (a1)+ */
    wr16(m, a1, (uint16_t)r->d[4]); a1 += 2u;           /* 0x02EC4E move.w d4, (a1)+ */
    wr16(m, a1, (uint16_t)r->d[3]); a1 += 2u;           /* 0x02EC50 move.w d3, (a1)+ */
    wr16(m, a1, (uint16_t)r->d[0]); a1 += 2u;           /* 0x02EC52 move.w d0, (a1)+ */
    wr16(m, a1, (uint16_t)r->d[1]); a1 += 2u;           /* 0x02EC54 move.w d1, (a1)+ */
    wr16(m, a1, (uint16_t)r->d[5]); a1 += 2u;           /* 0x02EC56 move.w d5, (a1)+ */
    wr32(m, a1, r->a[0]); a1 += 4u;                     /* 0x02EC58 move.l a0, (a1)+ */
    wr32(m, a1, 0x00032422u); a1 += 4u;                 /* 0x02EC5A move.l #$32422, (a1)+ */
    r->a[1] = a1;
    wr32(m, a5 - 0x2914u, a1);                          /* 0x02EC60 move.l a1, -$2914(a5) */

    r->a[7] += 4u;                                      /* 0x02EC64 move.l (a7)+, d6 */
    r->a[7] += 4u;                                      /* 0x02EC66 rts */
    return 0;
}
