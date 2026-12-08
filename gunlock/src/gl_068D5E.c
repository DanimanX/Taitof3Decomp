/* ROM 0x068D5E: emit one 0x10-byte sprite record for the player shot/bullet
 * (A4+0x8/A4+0xC projected, tile from the 0xC7B9A long table indexed by the
 * A4+0x66 angle byte); clears the type word A4+0 if it leaves the screen. */
#include "gl_auto.h"

int Gl_068D5E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t a1 = rd32(m, a5 + 0x6204u);               /* 0x068D5E movea.l $6204(a5),a1 */
    uint32_t d2, d3;

    if ((int32_t)a0 <= (int32_t)a1) {                  /* 0x068D62 cmpa.l a1,a0 ; 0x068D64 ble.b */
        r->a[1] = a1;
        r->a[7] += 4u;                                 /* 0x068DCA rts */
        return 0;
    }
    a0 -= 8u;                                          /* 0x068D66 subq.w #$8,a0 */

    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u); /* 0x068D68 move.w $46(a4),d3 */
    {
        uint16_t t = rd16(m, a4 + 0x3Au);              /* 0x068D6C tst.w $3a(a4) */
        int over = 0;
        if ((int16_t)t < 0) {                          /* 0x068D70 bmi.b $68d7a */
            over = 1;
        } else {
            t = (uint16_t)(t - 1u);                    /* 0x068D72 subq.w #$1,$3a(a4) */
            wr16(m, a4 + 0x3Au, t);
            if ((int16_t)t < 0) {                      /* 0x068D76 bmi.b $68d7a */
                over = 1;
            }
        }
        if (!over) {
            r->d[3] = 2u;                              /* 0x068D78 (no capture reaches it yet, not counted) */
        }
    }
    wr16(m, a0, (uint16_t)r->d[3]);                    /* 0x068D7A move.w d3,(a0) */

    d2 = rd32(m, a4 + 0x08u);                          /* 0x068D7C move.l $8(a4),d2 */
    d3 = rd32(m, a4 + 0x0Cu);                          /* 0x068D80 move.l $c(a4),d3 */
    d2 -= rd32(m, a5 - 0x2968u);                       /* 0x068D84 sub.l -$2968(a5),d2 */
    d2 = (uint32_t)((int32_t)d2 >> 8);                 /* 0x068D88 asr.l #$8,d2 */
    d3 = (uint32_t)((int32_t)d3 >> 8);                 /* 0x068D8A asr.l #$8,d3 */
    d2 -= 8u;                                          /* 0x068D8C subq.l #$8,d2 */
    d3 -= 8u;                                          /* 0x068D8E subq.l #$8,d3 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)d2;  /* 0x068D90 move.w d2,d5 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)d3;  /* 0x068D92 move.w d3,d6 */
    d2 = (d2 & 0xFFFF0000u) | ((uint16_t)d2 & 0x0FFFu); /* 0x068D94 andi.w #$fff,d2 */
    d3 = (d3 & 0xFFFF0000u) | ((uint16_t)d3 & 0x0FFFu); /* 0x068D98 andi.w #$fff,d3 */

    a0 -= 2u;                                          /* 0x068D9C move.w d2,-(a0) */
    wr16(m, a0, (uint16_t)d2);
    a0 -= 2u;                                          /* 0x068D9E move.w d3,-(a0) */
    wr16(m, a0, (uint16_t)d3);
    a0 -= 2u;                                          /* 0x068DA0 move.w #$0,-(a0) */
    wr16(m, a0, 0u);

    r->a[2] = 0x000C7B9Au;                             /* 0x068DA4 lea.l $c7b9a.l,a2 */
    r->d[0] = rd8(m, a4 + 0x66u);                      /* 0x068DAA moveq #0,d0 ; 0x068DAC move.b $66(a4),d0 */
    a0 -= 2u;                                          /* 0x068DB0 move.w $2(a2,d0.w*4),-(a0) */
    wr16(m, a0, rd16(m, 0x000C7B9Au + 2u + (uint32_t)(uint16_t)r->d[0] * 4u));

    {
        uint16_t w5 = (uint16_t)((uint16_t)r->d[5] + 0x0078u); /* 0x068DB4 addi.w #$78,d5 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | w5;
        if (w5 > 0x00F0u) {                            /* 0x068DB8 cmpi.w #$f0,d5 ; 0x068DBC bhi */
            wr16(m, a4, 0u);                           /* 0x068DC8 (no capture reaches it yet, not counted) */
        } else {
            uint16_t w6 = (uint16_t)((uint16_t)r->d[6] + 0x00A8u); /* 0x068DBE addi.w #$a8,d6 */
            r->d[6] = (r->d[6] & 0xFFFF0000u) | w6;
            if (w6 > 0x0150u) {                        /* 0x068DC2 cmpi.w #$150,d6 ; 0x068DC6 bls */
                wr16(m, a4, 0u);                       /* 0x068DC8 (no capture reaches it yet, not counted) */
            }
        }
    }

    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                     /* 0x068DCA rts */
    return 0;
}
