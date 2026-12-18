/* ROM 0x0267B2: fill 208 perspective depth/priority words at 0x41A3AC and 0x41A1E8 using step D5. */
#include "kk_auto.h"

int Kk_0267B2(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d4w = 0x00CFu;                                        /* 0x0267B2 move.w #$cf,d4 */
    uint32_t d3 = 0x00010000u;                                     /* 0x0267B6 move.l #$10000,d3 */
    uint32_t a0 = 0x0041A38Cu + 0x20u;                             /* 0x0267BC..0x0267CC */
    uint32_t a1 = 0x0041A1C8u + 0x20u;                             /* 0x0267C2..0x0267CE */
    uint32_t d5 = r->d[5];
    uint32_t d0 = set_word(r->d[0], 0x0020u);
    uint32_t d1 = r->d[1];

    for (;;) {
        uint16_t div;
        uint16_t d1w;
        uint16_t d0w;

        d0 = d3 >> 8;                                              /* 0x0267D0..0x0267D2 */
        d1 = 0x00010000u;                                          /* 0x0267D4 move.l #$10000,d1 */
        div = (uint16_t)(d0 & 0xFFFFu);                            /* 0x0267DA divu.w d0,d1 */
        if (div != 0u && (d1 / div) <= 0xFFFFu) {
            uint16_t q = (uint16_t)(d1 / div);
            uint16_t rem = (uint16_t)(d1 % div);
            d1 = ((uint32_t)rem << 16) | q;
        }

        d1w = (uint16_t)(0u - (uint16_t)(d1 & 0xFFFFu));           /* 0x0267DC neg.w d1 */
        d1w = (uint16_t)(d1w + 0x0100u);                           /* 0x0267DE addi.w #$100,d1 */
        d0w = (uint16_t)((d1w << 8) | 0x80u);                      /* 0x0267E2..0x0267E6 */
        d0 = set_word(d0, d0w);
        wr16(m, a0, d0w);                                          /* 0x0267EA move.w d0,(a0)+ */
        a0 += 2u;

        d1 = (uint32_t)d1w * 0x00ABu;                              /* 0x0267EC mulu.w #$ab,d1 */
        d1 = (d1 & 0xFFFFFF00u) | ((uint32_t)(~(uint8_t)d1) & 0xFFu); /* 0x0267F0 not.b d1 */
        d1 = set_word(d1, (uint16_t)((d1 & 0xFFFFu) >> 2));        /* 0x0267F2 lsr.w #$2,d1 */
        wr16(m, a1, (uint16_t)(d1 & 0xFFFFu));                     /* 0x0267F4 move.w d1,(a1)+ */
        a1 += 2u;

        d3 += d5;                                                  /* 0x0267F6 add.l d5,d3 */
        if (d3 >= 0x00100000u) {                                   /* 0x0267F8..0x0267FE cmpi.l #$100000,d3 ; bcc.b */
            d4w = (uint16_t)(d4w - 1u);                            /* 0x026806 subq.w #$1,d4 */
            if ((int16_t)d4w >= 0) {                               /* 0x026808 bpl.b $2680c */
                do {
                    wr16(m, a0, 0xFF80u);                          /* 0x02680C move.w #$ff80,(a0)+ */
                    a0 += 2u;
                    wr16(m, a1, 0u);                               /* 0x026810 clr.w (a1)+ */
                    a1 += 2u;
                    d4w = (uint16_t)(d4w - 1u);                    /* 0x026812 dbra d4,$2680c */
                } while (d4w != 0xFFFFu);
            }
            break;
        }
        d4w = (uint16_t)(d4w - 1u);                                /* 0x026800 dbra d4,$267d0 */
        if (d4w == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[3] = d3;
    r->d[4] = set_word(r->d[4], d4w);
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                                 /* 0x026804 / 0x02680A / 0x026816 rts */
    return 0;
}
