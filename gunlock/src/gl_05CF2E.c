/* ROM 0x05CF2E: sprite pass over the 18 16-byte effect records at A4+0x60.
 * Walks the records while the descending sprite buffer pointer A0 is still above
 * the buffer end A1 = [A5+0x6204]+0x480: for every record in use (byte 0 != 0)
 * it builds the 7 sprite words at A0 and integrates the record's position at
 * +4/+8 by the velocities at +0xC/+0xE. */
#include "gl_auto.h"

/* 68k divs.w: 32-bit D0 / 16-bit divisor -> quotient in the low word, remainder
 * in the high word; on overflow D0 is unchanged. */
static uint32_t divs_w(uint32_t d0, uint16_t d2)
{
    int32_t q, r;

    if (d2 == 0u)
        return d0;
    q = (int32_t)d0 / (int32_t)(int16_t)d2;
    r = (int32_t)d0 % (int32_t)(int16_t)d2;
    if (q < -32768 || q > 32767)
        return d0;
    return ((uint32_t)(uint16_t)r << 16) | (uint16_t)q;
}

int Gl_05CF2E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t a1 = rd32(m, a5 + 0x6204u) + 0x480u;   /* 0x05CF2E movea.l $6204(a5),a1 ; 0x05CF32 lea.l $480(a1),a1 */
    uint32_t a3 = a4 + 0x60u;                       /* 0x05CF3E lea.l $60(a4), a3 */
    uint32_t d6 = rd32(m, a5 - 0x2968u);            /* 0x05CF3A move.l -$2968(a5), d6 */
    uint16_t d7 = 0x0011u;                          /* 0x05CF42 moveq #$11, d7 */
    uint16_t d2 = (uint16_t)r->d[2], d3 = 0u, d4 = 0u, scale;
    int ran = 0;

    r->d[5] = (r->d[5] & 0xFFFF0000u) | 0x0036u;    /* 0x05CF36 move.w #$36, d5 */
    r->d[6] = d6;
    r->a[1] = a1;

    for (;;) {                                      /* 0x05CF44 */
        if (rd8(m, a3) != 0u && a0 > a1) {          /* 0x05CF44 tst.b (a3) ; 0x05CF52 cmpa.l a1,a0 ; bls */
            ran = 1;
            wr8(m, a3 + 1u, (uint8_t)(rd8(m, a3 + 1u) + 1u)); /* 0x05CF56 addq.b #$1, $1(a3) */
            d4 = (uint16_t)(rd16(m, a3) & 0x00FFu); /* 0x05CF5A move.w (a3)+,d4 ; 0x05CF5C andi.w #$ff,d4 */
            a3 += 2u;
            d4 = rd16(m, 0x0005D024u + (uint32_t)d4 * 2u); /* 0x05CF60 move.w $c2(pc,d4.w*2),d4 */
            if ((d4 & 0x8000u) != 0u) {             /* 0x05CF66 bpl.b $5cf72 */
                wr8(m, a3 - 2u, 0u);                /* 0x05CF68 clr.b -$2(a3) */
                a3 += 0x0Eu;                        /* 0x05CF6C adda.w #$e, a3 */
                goto next;                          /* 0x05CF70 bra.b $5cf4c */
            }
            d4 = (uint16_t)(d4 + rd16(m, 0x000C7F6Cu)); /* 0x05CF72 add.w $c7f6c.l, d4 */
            d2 = (uint16_t)(rd16(m, a3) + 0x0100u); /* 0x05CF78 move.w (a3)+,d2 ; 0x05CF7A addi.w #$100,d2 */
            a3 += 2u;
            r->a[2] = 0x0002EE74u;                  /* 0x05CF7E lea.l $2ee74.l, a2 */
            d3 = rd8(m, 0x0002EE74u + (uint32_t)d2); /* 0x05CF84 moveq #$0,d3 ; 0x05CF86 move.b (a2,d2.w),d3 */
            d3 = (uint16_t)(d3 - (uint16_t)(d3 >> 2)); /* 0x05CF8A move.w d3,d0 ; 0x05CF8C lsr.w #$2,d0 ; 0x05CF8E sub.w d0,d3 */
            d3 = (uint16_t)(d3 + 0x0042u);          /* 0x05CF90 addi.w #$42, d3 */
            if (d3 > 0x00FFu)                        /* 0x05CF94 cmpi.w #$ff, d3 ; bls */
                d3 = 0x00FFu;                        /* 0x05CF9A move.w #$ff, d3 */

            a0 -= 8u;                                /* 0x05CF9E subq.l #$8, a0 */
            wr16(m, a0, (uint16_t)(0x7400u | (r->d[5] & 0xFFu))); /* 0x05CFA0 move.w #$7400,d0 ; 0x05CFA4 move.b d5,d0 */
            a0 -= 8u;                                /* 0x05CFA8 */
            d4 = (uint16_t)(d4 + 3u);                /* 0x05CFAA addq.w #$3, d4 */
            wr16(m, a0, d4);                         /* 0x05CFAC */
            a0 -= 8u;                                /* 0x05CFAE */
            wr16(m, a0, (uint16_t)(0xCC00u | (r->d[5] & 0xFFu))); /* 0x05CFB0/0x05CFB4 */
            a0 -= 8u;                                /* 0x05CFB8 */
            d4 = (uint16_t)(d4 - 1u);                /* 0x05CFBA subq.w #$1, d4 */
            wr16(m, a0, d4);                         /* 0x05CFBC */
            a0 -= 8u;                                /* 0x05CFBE */
            wr16(m, a0, (uint16_t)(0x7C00u | (r->d[5] & 0xFFu))); /* 0x05CFC0/0x05CFC4 */
            a0 -= 8u;                                /* 0x05CFC8 */
            d4 = (uint16_t)(d4 - 1u);                /* 0x05CFCA */
            wr16(m, a0, d4);                         /* 0x05CFCC */
            a0 -= 8u;                                /* 0x05CFCE */
            wr16(m, a0, (uint16_t)(0x0800u | (r->d[5] & 0xFFu))); /* 0x05CFD0/0x05CFD4 */

            /* 0x05CFD8 move.w d3,d1 ; 0x05CFDA lsl.w #$6,d1 ;
             * 0x05CFDC lea.l $35050.l,a2 ; 0x05CFE2 move.w $4(a2,d1.w),d1 */
            scale = rd16(m, 0x00035050u + 4u + (uint32_t)(uint16_t)(d3 << 6));
            r->a[2] = 0x00035050u;                  /* 0x05CFDC lea.l $35050.l, a2 */

            r->d[0] = rd32(m, a3) - d6;              /* 0x05CFE6 move.l (a3)+,d0 ; 0x05CFE8 sub.l d6,d0 */
            a3 += 4u;
            r->d[0] = divs_w(r->d[0], d2);           /* 0x05CFEA divs.w d2, d0 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] - scale); /* 0x05CFEC sub.w d1,d0 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | ((uint16_t)r->d[0] & 0x0FFFu);         /* 0x05CFEE andi.w #$fff,d0 */
            a0 -= 2u;                                /* 0x05CFF2 move.w d0, -(a0) */
            wr16(m, a0, (uint16_t)r->d[0]);

            r->d[0] = rd32(m, a3);                   /* 0x05CFF4 move.l (a3)+, d0 */
            a3 += 4u;
            r->d[0] = divs_w(r->d[0], d2);           /* 0x05CFF6 divs.w d2, d0 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] - scale); /* 0x05CFF8 sub.w d1,d0 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | ((uint16_t)r->d[0] & 0x0FFFu);         /* 0x05CFFA andi.w #$fff,d0 */
            a0 -= 2u;                                /* 0x05CFFE move.w d0, -(a0) */
            wr16(m, a0, (uint16_t)r->d[0]);

            r->d[0] = (r->d[0] & 0xFFFF0000u)
                    | (uint16_t)(((uint32_t)d3 << 8) | d3); /* 0x05D000 move.b d3,d0 ; 0x05D002 lsl.w #$8,d0 ; 0x05D004 move.b d3,d0 */
            a0 -= 2u;                                /* 0x05D006 */
            wr16(m, a0, (uint16_t)r->d[0]);
            d4 = (uint16_t)(d4 - 1u);                /* 0x05D008 subq.w #$1, d4 */
            a0 -= 2u;                                /* 0x05D00A */
            wr16(m, a0, d4);

            /* 0x05D00C..0x05D01C integrate the record position */
            r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a3); /* 0x05D00C move.w (a3)+,d0 ; 0x05D010 ext.l d0 */
            a3 += 2u;
            r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a3); /* 0x05D00E move.w (a3)+,d1 ; 0x05D012 ext.l d1 */
            a3 += 2u;
            r->d[1] = r->d[1] + rd32(m, a5 - 0x294Cu);             /* 0x05D014 add.l -$294c(a5), d1 */
            wr32(m, a3 - 0x0Cu, rd32(m, a3 - 0x0Cu) + r->d[0]);    /* 0x05D018 add.l d0, -$c(a3) */
            wr32(m, a3 - 0x08u, rd32(m, a3 - 0x08u) + r->d[1]);    /* 0x05D01C add.l d1, -$8(a3) */
            /* 0x05D020 bra.w $5cf4c (falls into the dbra) */
        } else {
            a3 += 0x10u;                            /* 0x05CF48 lea.l $10(a3), a3 */
        }
next:
        if (--d7 == 0xFFFFu)                        /* 0x05CF4C dbra d7, $5cf44 */
            break;
    }

    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    if (ran) {
        r->d[3] = d3;
        r->d[4] = (r->d[4] & 0xFFFF0000u) | d4;
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
    } else {
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
    }
    r->a[0] = a0;
    r->a[3] = a3;
    r->a[7] += 4u;                                  /* 0x05CF50 rts */
    return 0;
}
