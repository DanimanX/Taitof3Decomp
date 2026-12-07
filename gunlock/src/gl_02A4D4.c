/* ROM 0x02A4D4: offset (D0,D1) by screen origin and queue 0x32446 entry */
#include "gl_auto.h"

int Gl_02A4D4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = rd32(m, a5 + 0x36B8u);                /* 0x02A4D4 movea.l $36b8(a5), a1 */
    uint16_t d0w, d1w;

    r->a[1] = a1;
    if (a1 >= 0x0040BBBEu) {                            /* 0x02A4D8 cmpa.l #$40bbbe, a1 ; bcc.b $2a506 */
        r->d[0] = set_word(r->d[0], 0x07FFu);           /* 0x02A506 move.w #$7ff, d0 */
        r->d[1] = set_word(r->d[1], 0x07FFu);           /* 0x02A50A move.w #$7ff, d1 */
        r->d[2] = set_word(r->d[2], 0xFFFFu);           /* 0x02A50E move.w #$ffff, d2 */
        r->a[7] += 4u;                                  /* 0x02A512 rts */
        return 0;
    }

    wr16(m, a5 + 0x36BCu,
         (uint16_t)(rd16(m, a5 + 0x36BCu) + 1u));       /* 0x02A4E0 addq.w #$1, $36bc(a5) */
    d0w = (uint16_t)((uint16_t)r->d[0] + rd16(m, a5 - 0x4104u)); /* 0x02A4E4 add.w -$4104(a5), d0 */
    d1w = (uint16_t)((uint16_t)r->d[1] + rd16(m, a5 - 0x4102u)); /* 0x02A4E8 add.w -$4102(a5), d1 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);

    wr16(m, a1, 0u);                                    /* 0x02A4EC clr.w (a1)+ */
    a1 += 2u;
    wr16(m, a1, 0u);                                    /* 0x02A4EE clr.w (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]);                     /* 0x02A4F0 move.w d3, (a1)+ */
    a1 += 2u;
    wr16(m, a1, d0w);                                   /* 0x02A4F2 move.w d0, (a1)+ */
    a1 += 2u;
    wr16(m, a1, d1w);                                   /* 0x02A4F4 move.w d1, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                     /* 0x02A4F6 move.w d5, (a1)+ */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                               /* 0x02A4F8 move.l a0, (a1)+ */
    a1 += 4u;
    wr32(m, a1, 0x00032446u);                           /* 0x02A4FA move.l #$32446, (a1)+ */
    a1 += 4u;
    r->a[1] = a1;
    wr32(m, a5 + 0x36B8u, a1);                          /* 0x02A500 move.l a1, $36b8(a5) */
    r->a[7] += 4u;                                      /* 0x02A504 rts */
    return 0;
}
