/* ROM 0x068760: emit up to six 0x10-byte sprite records (stride 0x20) for the
 * active sub-objects at A4+0x80.. while the sprite list pointer A0 stays above
 * the slot limit at 0x6204(A5); A4+0x74 cycles the tile base. */
#include "gl_auto.h"

int Gl_068760(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t a1 = rd32(m, a5 + 0x6204u);               /* 0x068760 movea.l $6204(a5),a1 */
    uint32_t a3 = r->a[3];
    uint32_t d2 = r->d[2], d3 = r->d[3];
    uint16_t d0 = 0u, d1 = 0u;
    int ran = 0;

    if ((int32_t)a0 > (int32_t)a1) {                   /* 0x068764 cmpa.l a1,a0 ; 0x068766 ble.w */
        ran = 1;
        a3 = a4 + 0x80u;                               /* 0x06876A lea.l $80(a4),a3 */
        d0 = 0x0005u;                                  /* 0x06876E move.w #$5,d0 */
        d1 = 0x0020u;                                  /* 0x068772 move.w #$20,d1 */

        for (;;) {
            if (rd16(m, a3) != 0u) {                   /* 0x068776 tst.w (a3) */
                a0 -= 8u;                              /* 0x06877C subq.w #$8,a0 (An keeps its high word) */
                wr16(m, a0, rd16(m, a4 + 0x46u));      /* 0x06877E move.w $46(a4),(a0) */
                d2 = rd32(m, a3 + 0x0Cu);              /* 0x068782 move.l $c(a3),d2 */
                d3 = rd32(m, a3 + 0x10u);              /* 0x068786 move.l $10(a3),d3 */
                d2 -= rd32(m, a5 - 0x2968u);           /* 0x06878A sub.l -$2968(a5),d2 */
                d2 = (uint32_t)((int32_t)d2 >> 8);     /* 0x06878E asr.l #$8,d2 */
                d3 = (uint32_t)((int32_t)d3 >> 8);     /* 0x068790 asr.l #$8,d3 */
                d2 -= 8u;                              /* 0x068792 subq.l #$8,d2 */
                d3 -= 8u;                              /* 0x068794 subq.l #$8,d3 */
                r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)d2; /* 0x068796 move.w d2,d5 */
                r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)d3; /* 0x068798 move.w d3,d6 */
                d2 = (d2 & 0xFFFF0000u) | ((uint16_t)d2 & 0x0FFFu); /* 0x06879A andi.w #$fff,d2 */
                d3 = (d3 & 0xFFFF0000u) | ((uint16_t)d3 & 0x0FFFu); /* 0x06879E andi.w #$fff,d3 */

                a0 -= 2u;                              /* 0x0687A2 move.w d2,-(a0) */
                wr16(m, a0, (uint16_t)d2);
                a0 -= 2u;                              /* 0x0687A4 move.w d3,-(a0) */
                wr16(m, a0, (uint16_t)d3);
                a0 -= 2u;                              /* 0x0687A6 move.w #$0,-(a0) */
                wr16(m, a0, 0u);

                d2 = (d2 & 0xFFFF0000u) | (uint16_t)d0; /* 0x0687AA move.w d0,d2 */
                {
                    uint16_t v = (uint16_t)((uint16_t)d2 & 1u); /* 0x0687AC andi.w #$1,d2 */
                    v = (uint16_t)(v + v);             /* 0x0687B0 add.w d2,d2 */
                    v = (uint16_t)(v + v);             /* 0x0687B2 add.w d2,d2 */
                    v = (uint16_t)(v + rd16(m, a4 + 0x74u)); /* 0x0687B4 add.w $74(a4),d2 */
                    d2 = (d2 & 0xFFFF0000u) | (uint16_t)(v & 0x000Cu); /* 0x0687B8 andi.w #$c,d2 */
                }
                r->a[2] = 0x000C799Au;                 /* 0x0687BC lea.l $c799a.l,a2 */
                a0 -= 2u;                              /* 0x0687C2 move.w $2(a2,d2.w),-(a0) */
                wr16(m, a0, rd16(m, 0x000C799Au + 2u + (uint32_t)(uint16_t)d2));

                {
                    uint16_t w5 = (uint16_t)((uint16_t)r->d[5] + 0x0078u); /* 0x0687C6 addi.w #$78,d5 */
                    r->d[5] = (r->d[5] & 0xFFFF0000u) | w5;
                    if (w5 > 0x00F0u) {                /* 0x0687CA ; 0x0687CE bhi */
                        wr16(m, a3, 0u);               /* 0x0687DA (no capture reaches it yet, not counted) */
                    } else {
                        uint16_t w6 = (uint16_t)((uint16_t)r->d[6] + 0x00A8u); /* 0x0687D0 */
                        r->d[6] = (r->d[6] & 0xFFFF0000u) | w6;
                        if (w6 > 0x0150u) {            /* 0x0687D4 ; 0x0687D8 bls */
                            wr16(m, a3, 0u);           /* 0x0687DA clr.w (a3) */
                        }
                    }
                }
                if ((int32_t)a0 <= (int32_t)a1) {      /* 0x0687DC cmpa.l a1,a0 ; 0x0687DE ble */
                    break;
                }
            }
            a3 += (uint32_t)(int32_t)(int16_t)d1;      /* 0x0687E0 adda.w d1,a3 */
            if (--d0 == 0xFFFFu) {                     /* 0x0687E2 dbra d0,$68776 */
                break;
            }
        }
    }

    {
        uint16_t cyc = (uint16_t)(rd16(m, a4 + 0x74u) + 1u); /* 0x0687E6 addq.w #$1,$74(a4) */
        wr16(m, a4 + 0x74u, (uint16_t)(cyc & 0x000Fu));  /* 0x0687EA andi.w #$f,$74(a4) */
    }
    if (ran) {
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        r->d[2] = d2;
        r->d[3] = d3;
        r->a[3] = a3;
    }
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                     /* 0x0687F0 rts */
    return 0;
}
