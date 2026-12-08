/* ROM 0x05C0D2: append the object's 0x24 tile slots to the sprite list built
 * downwards from A0. Each non-empty slot (an 8-byte record at $60(a4)) is
 * translated into eight sprite words: the size/priority preset 0x7400, 0xCC00,
 * 0x7C00 and 0x0800 with D5 = 0xF6 OR-ed in, the tile index from the
 * 0x5C1C8 step table plus the 0xCC878 base, and the two rotated coordinates
 * from the 0x2EE74 depth table and the 0x35050 scaling table. A slot whose
 * step-table entry is negative is dropped (its flag byte cleared) and skipped.
 * Slots already above A1 (= 0x900 past the object table at $6204(a5)) are
 * left alone. A3 walks the slots, A0 the sprite output. */
#include "gl_auto.h"

/* divs.w D2,D0: 32-bit D0 / 16-bit D2 -> quotient in D0.w, remainder in the
 * high word; the register is left alone on overflow or a zero divisor. */
static uint32_t divs_w(uint32_t dividend, uint16_t divisor)
{
    int32_t num = (int32_t)dividend;
    int32_t den = (int32_t)(int16_t)divisor;
    int32_t q;

    if (den == 0 || (num == (-0x7FFFFFFF - 1) && den == -1))
        return dividend;
    q = num / den;
    if (q < -32768 || q > 32767)
        return dividend;
    return ((uint32_t)(uint16_t)(int16_t)(num % den) << 16) | (uint16_t)(int16_t)q;
}

int Gl_05C0D2(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t a0 = r->a[0];
    const uint32_t a1 = rd32(m, 0x408000u + 0x6204u) + 0x900u;
    uint32_t a2, a3, d0, d1, d6;
    uint16_t d2, d4, d7;

    r->a[1] = a1;                                          /* 0x05C0D2 movea.l $6204(a5),a1 ; 0x05C0D6 lea */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | 0x00F6u;           /* 0x05C0DA move.w #$f6,d5 */
    d6 = (uint32_t)((int32_t)rd32(m, 0x408000u - 0x2968u) >> 8); /* 0x05C0DE ; 0x05C0E2 asr.l */
    r->d[6] = d6;
    a3 = a4 + 0x60u;                                       /* 0x05C0E4 lea.l $60(a4),a3 */
    r->a[3] = a3;
    d7 = 0x0023u;                                          /* 0x05C0E8 moveq #$23,d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;

    for (;;) {
        if (rd8(m, a3) != 0u && a0 > a1) {                 /* 0x05C0EA bne ; 0x05C0F8 cmpa ; 0x05C0FA bls */
            uint16_t d3;
            uint8_t d5 = (uint8_t)r->d[5], b;

            /* 0x05C0FC addq.b #$1,$1(a3) */
            b = (uint8_t)(rd8(m, a3 + 1u) + 1u);
            wr8(m, a3 + 1u, b);
            if (rd8(m, a4 + 0x36u) != 0u)                  /* 0x05C100 ; 0x05C104 beq */
                wr8(m, a3 + 1u, (uint8_t)(b + 2u));        /* 0x05C106 addq.b #$2,$1(a3) */
            d4 = rd16(m, a3);                              /* 0x05C10A move.w (a3)+,d4 */
            a3 += 2u;
            r->a[3] = a3;
            d4 = (uint16_t)(d4 & 0x00FFu);                 /* 0x05C10C andi.w #$ff,d4 */
            r->d[4] = (r->d[4] & 0xFFFF0000u) | d4;
            d4 = rd16(m, 0x05C1C8u                         /* 0x05C110 move.w $b6(pc,d4.w*2),d4 */
                    + (uint32_t)((uint16_t)d4 * 2u));
            r->d[4] = (r->d[4] & 0xFFFF0000u) | d4;
            if ((d4 & 0x8000u) != 0u) {                    /* 0x05C116 bpl.b $5c122 */
                wr8(m, a3 - 2u, 0u);                       /* 0x05C118 clr.b -$2(a3) */
                a3 += 6u;                                  /* 0x05C11C adda.w #$6,a3 */
                r->a[3] = a3;
                goto L_5C0F2;                              /* 0x05C120 bra.b $5c0f2 */
            }
            d4 = (uint16_t)(d4 + rd16(m, 0x000CC878u));    /* 0x05C122 add.w $cc878.l,d4 */
            r->d[4] = (r->d[4] & 0xFFFF0000u) | d4;
            d2 = rd16(m, a3);                              /* 0x05C128 move.w (a3)+,d2 */
            a3 += 2u;
            r->a[3] = a3;
            d2 = (uint16_t)(d2 + 0x0100u);                 /* 0x05C12A addi.w #$100,d2 */
            r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
            a2 = 0x0002EE74u;                              /* 0x05C12E lea.l $2ee74.l,a2 */
            r->a[2] = a2;
            d3 = (uint16_t)rd8(m, a2 + (uint32_t)d2);      /* 0x05C134 moveq #0,d3 ; 0x05C136 move.b */
            r->d[3] = (uint32_t)d3;                        /* moveq zeroed the whole register */
            d0 = (uint16_t)(d3 >> 2);                      /* 0x05C13A ; 0x05C13C lsr.w #$2,d0 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
            d3 = (uint16_t)(d3 - (uint16_t)d0);            /* 0x05C13E sub.w d0,d3 */
            d3 = (uint16_t)(d3 + 0x0042u);                 /* 0x05C140 addi.w #$42,d3 */
            if (d3 > 0x00FFu) d3 = 0xFFu;                  /* 0x05C144 ; 0x05C148 bls ; 0x05C14A */
            r->d[3] = (uint32_t)d3;

            a0 -= 8u;                                      /* 0x05C14E subq.l #$8,a0 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x7400u;   /* 0x05C150 move.w #$7400,d0 */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | d5;        /* 0x05C154 move.b d5,d0 */
            wr16(m, a0, (uint16_t)r->d[0]);                /* 0x05C156 move.w d0,(a0) */
            r->a[0] = a0;
            a0 -= 8u;                                      /* 0x05C158 subq.l #$8,a0 */
            d4 = (uint16_t)(d4 + 3u);                      /* 0x05C15A addq.w #$3,d4 */
            r->d[4] = (r->d[4] & 0xFFFF0000u) | d4;
            wr16(m, a0, d4);                               /* 0x05C15C move.w d4,(a0) */
            r->a[0] = a0;
            a0 -= 8u;                                      /* 0x05C15E subq.l #$8,a0 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xCC00u;   /* 0x05C160 move.w #$cc00,d0 */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | d5;        /* 0x05C164 move.b d5,d0 */
            wr16(m, a0, (uint16_t)r->d[0]);                /* 0x05C166 move.w d0,(a0) */
            r->a[0] = a0;
            a0 -= 8u;                                      /* 0x05C168 subq.l #$8,a0 */
            d4 = (uint16_t)(d4 - 1u);                      /* 0x05C16A subq.w #$1,d4 */
            r->d[4] = (r->d[4] & 0xFFFF0000u) | d4;
            wr16(m, a0, d4);                               /* 0x05C16C move.w d4,(a0) */
            r->a[0] = a0;
            a0 -= 8u;                                      /* 0x05C16E subq.l #$8,a0 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x7C00u;   /* 0x05C170 move.w #$7c00,d0 */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | d5;        /* 0x05C174 move.b d5,d0 */
            wr16(m, a0, (uint16_t)r->d[0]);                /* 0x05C176 move.w d0,(a0) */
            r->a[0] = a0;
            a0 -= 8u;                                      /* 0x05C178 subq.l #$8,a0 */
            d4 = (uint16_t)(d4 - 1u);                      /* 0x05C17A subq.w #$1,d4 */
            r->d[4] = (r->d[4] & 0xFFFF0000u) | d4;
            wr16(m, a0, d4);                               /* 0x05C17C move.w d4,(a0) */
            r->a[0] = a0;
            a0 -= 8u;                                      /* 0x05C17E subq.l #$8,a0 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0800u;   /* 0x05C180 move.w #$800,d0 */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | d5;        /* 0x05C184 move.b d5,d0 */
            wr16(m, a0, (uint16_t)r->d[0]);                /* 0x05C186 move.w d0,(a0) */
            r->a[0] = a0;

            r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint32_t)d3; /* 0x05C188 move.w d3,d1 */
            d1 = (uint16_t)((uint16_t)r->d[1] << 6);       /* 0x05C18A lsl.w #$6,d1 */
            r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
            a2 = 0x00035050u;                              /* 0x05C18C lea.l $35050.l,a2 */
            r->a[2] = a2;
            d1 = rd16(m, a2 + 4u + (uint32_t)d1);          /* 0x05C192 move.w $4(a2,d1.w),d1 */
            r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;

            d0 = (uint16_t)(rd16(m, a3) - (uint16_t)d6);   /* 0x05C196 move.w (a3)+,d0 ; 0x05C198 sub.w d6 */
            a3 += 2u;
            a0 -= 2u;                                      /* 0x05C1A6 move.w d0,-(a0) */
            r->a[3] = a3;
            r->d[0] = divs_w((uint32_t)(int32_t)(int16_t)d0 << 8, d2);
                    /* 0x05C19A ext.l ; 0x05C19C asl.l #8 ; 0x05C19E divs.w d2,d0 */
            r->d[0] = (r->d[0] & 0xFFFF0000u)
                    | (uint32_t)(uint16_t)((uint16_t)r->d[0] - d1); /* 0x05C1A0 sub.w d1,d0 */
            r->d[0] = (r->d[0] & 0xFFFF0000u)
                    | (uint32_t)((uint16_t)r->d[0] & 0x0FFFu); /* 0x05C1A2 andi.w #$fff,d0 */
            wr16(m, a0, (uint16_t)r->d[0]);
            r->a[0] = a0;

            d0 = (uint16_t)rd16(m, a3);                    /* 0x05C1A8 move.w (a3)+,d0 */
            a3 += 2u;
            a0 -= 2u;                                      /* 0x05C1B6 move.w d0,-(a0) */
            r->a[3] = a3;
            r->d[0] = divs_w((uint32_t)(int32_t)(int16_t)d0 << 8, d2);
                    /* 0x05C1AA ext.l ; 0x05C1AC asl.l #8 ; 0x05C1AE divs.w d2,d0 */
            r->d[0] = (r->d[0] & 0xFFFF0000u)
                    | (uint32_t)(uint16_t)((uint16_t)r->d[0] - d1); /* 0x05C1B0 */
            r->d[0] = (r->d[0] & 0xFFFF0000u)
                    | (uint32_t)((uint16_t)r->d[0] & 0x0FFFu); /* 0x05C1B2 */
            wr16(m, a0, (uint16_t)r->d[0]);
            r->a[0] = a0;

            r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint32_t)d3; /* 0x05C1B8 move.b d3,d0 */
            r->d[0] = (r->d[0] & 0xFFFF0000u)
                    | (uint32_t)(uint16_t)(((uint16_t)r->d[0] & 0xFFu) << 8); /* 0x05C1BA lsl.w */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint32_t)d3; /* 0x05C1BC move.b d3,d0 */
            a0 -= 2u;                                      /* 0x05C1BE move.w d0,-(a0) */
            wr16(m, a0, (uint16_t)r->d[0]);
            r->a[0] = a0;
            d4 = (uint16_t)(d4 - 1u);                      /* 0x05C1C0 subq.w #$1,d4 */
            r->d[4] = (r->d[4] & 0xFFFF0000u) | d4;
            a0 -= 2u;                                      /* 0x05C1C2 move.w d4,-(a0) */
            wr16(m, a0, d4);
            r->a[0] = a0;                                  /* 0x05C1C4 bra.w $5c0f2 */
        } else {
            a3 += 8u;                                      /* 0x05C0EE lea.l $8(a3),a3 */
            r->a[3] = a3;
        }
      L_5C0F2:
        d7 = (uint16_t)(d7 - 1u);                          /* 0x05C0F2 dbra d7,$5c0ea */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
        if (d7 == 0xFFFFu) break;
    }
    r->a[7] += 4u;                                         /* 0x05C0F6 rts */
    return 0;
}
