/* ROM 0x048018: emit the A4+0x40 sprite records of an object's radial arm.
 * The chain starts at the sprite list base A5+0x6204 + (count << 4) and walks
 * A0 downwards, 0x08 bytes per record.  A4+0x78/0x7C are seeded once from the
 * 16.16 position A4+0x08/0x0C divided by A4+0x60; each record then steps the
 * accumulator by 14*sin/14*cos of the 10-bit angle A4+0x72 (0x00A3F6 /
 * 0x00A454), centres it, clips to the 0xF0 x 0x150 viewport and takes the
 * sprite word from the descriptor table at 0x48190.  A4+0x72 advances by
 * A4+0x70 per record. */
#include "gl_auto.h"

int Gl_048018(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0, d1, d2, d3, d7;
    uint32_t a0, a1, a2;
    uint16_t dv;
    int32_t q;

    /* 0x048018 move.w $40(a4), d0 ; 0x04801C move.w d0, d7 ; 0x04801E subq.w #1, d7 */
    d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[4] + 0x40u);
    d7 = (r->d[7] & 0xFFFF0000u) | (uint16_t)d0;
    d7 = (d7 & 0xFFFF0000u) | (uint16_t)((uint16_t)d7 - 1u);

    /* 0x048020 lsl.w #4, d0 ; 0x048022 movea.l $6204(a5), a1 ; 0x048026 lea (a1,d0.w), a1 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 << 4);
    a1 = rd32(m, r->a[5] + 0x6204u);
    a1 += (uint32_t)(int32_t)(int16_t)d0;

    /* 0x04802A move.w $6e(a4), d0 ; 0x04802E add.w $6c(a4), d0 ;
     * 0x048032 andi.w #$3fff, d0 ; 0x048036 move.w d0, $72(a4) */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[4] + 0x6Eu) + rd16(m, r->a[4] + 0x6Cu));
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 & 0x3FFFu);
    wr16(m, r->a[4] + 0x72u, (uint16_t)d0);

    /* 0x04803A movem.l $8(a4), d0-d1 ; 0x048040 move.w $60(a4), d2 ;
     * 0x048044 sub.l -$2968(a5), d0 */
    d0 = rd32(m, r->a[4] + 0x08u);
    d1 = rd32(m, r->a[4] + 0x0Cu);
    d2 = (r->d[2] & 0xFFFF0000u) | rd16(m, r->a[4] + 0x60u);
    d3 = r->d[3];
    d0 -= rd32(m, r->a[5] - 0x2968u);

    /* 0x048048 divs.w d2, d0 ; 0x04804C swap d0 ; 0x048050 clr.w d0
     * 0x04804A divs.w d2, d1 ; 0x04804E swap d1 ; 0x048052 clr.w d1 */
    dv = (uint16_t)d2;
    if (dv != 0u) {
        q = (int32_t)d0 / (int32_t)(int16_t)dv;
        d0 = (q >= -32768 && q <= 32767) ? ((uint32_t)(uint16_t)q << 16)
                                         : ((uint32_t)(uint16_t)d0 << 16);
        q = (int32_t)d1 / (int32_t)(int16_t)dv;
        d1 = (q >= -32768 && q <= 32767) ? ((uint32_t)(uint16_t)q << 16)
                                         : ((uint32_t)(uint16_t)d1 << 16);
    }

    /* 0x048054 movem.l d0-d1, $78(a4) */
    wr32(m, r->a[4] + 0x78u, d0);
    wr32(m, r->a[4] + 0x7Cu, d1);

    a0 = r->a[0];
    a2 = r->a[2];
    for (;;) {                                        /* 0x04805A loop top */
        /* 0x04805A move.w $72(a4), d0 ; 0x04805E addi.w #$8, d0 ;
         * 0x048062 andi.l #$3fff, d0 ; 0x048068 lsr.w #4, d0 */
        d0 = (d0 & 0xFFFF0000u) | rd16(m, r->a[4] + 0x72u);
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + 8u);
        d0 &= 0x00003FFFu;
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 >> 4);

        a2 = a0;                                               /* 0x04806A movea.l a0, a2 */
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)d0;                /* 0x04806C move.w d0, d2 */

        r->d[0] = d0;
        r->d[2] = d2;
        r->a[2] = a2;
        push_long(m, r, 0x048074u);                            /* 0x04806E jsr $a3f6.l (sin) */
        Gl_00A3F6(m, r);
        d0 = r->d[0];
        a0 = r->a[0];

        /* 0x048074 asl.l #2, d0 ; 0x048076 move.l d0, d1 ; 0x048078 asl.l #4, d1 ;
         * 0x04807A add.l d0, d0 ; 0x04807C sub.l d0, d1   (d1 = 56 * sin) */
        d0 <<= 2;
        d1 = d0;
        d1 <<= 4;
        d0 += d0;
        d1 -= d0;

        d0 = (d0 & 0xFFFF0000u) | (uint16_t)d2;                /* 0x04807E move.w d2, d0 */
        r->d[0] = d0;
        push_long(m, r, 0x048086u);                            /* 0x048080 jsr $a454.l (cos) */
        Gl_00A454(m, r);
        d0 = r->d[0];
        a0 = r->a[0];

        /* 0x048086 asl.l #2, d0 ; 0x048088 move.l d0, d2 ; 0x04808A asl.l #4, d0 ;
         * 0x04808C add.l d2, d2 ; 0x04808E sub.l d2, d0   (d0 = 56 * cos) */
        d0 <<= 2;
        d2 = d0;
        d0 <<= 4;
        d2 += d2;
        d0 -= d2;

        a0 = a2;                                               /* 0x048090 movea.l a2, a0 */
        d2 = rd32(m, r->a[4] + 0x78u);                          /* 0x048092 movem.l $78(a4), d2-d3 */
        d3 = rd32(m, r->a[4] + 0x7Cu);

        /* 0x048098 add.l d0, $78(a4) ; 0x04809C add.l d1, $7c(a4) */
        wr32(m, r->a[4] + 0x78u, rd32(m, r->a[4] + 0x78u) + d0);
        wr32(m, r->a[4] + 0x7Cu, rd32(m, r->a[4] + 0x7Cu) + d1);

        /* 0x0480A0 asr.l #1, d0 ; 0x0480A2 asr.l #1, d1 ;
         * 0x0480A4 add.l d2, d0 ; 0x0480A6 add.l d3, d1 ; 0x0480A8 swap d0 ; 0x0480AA swap d1 */
        d0 = (uint32_t)((int32_t)d0 >> 1) + d2;
        d1 = (uint32_t)((int32_t)d1 >> 1) + d3;
        d0 = (d0 << 16) | (d0 >> 16);
        d1 = (d1 << 16) | (d1 >> 16);

        /* 0x0480AC move.w d0, d2 ; 0x0480AE addi.w #$78, d2 ; 0x0480B2 cmpi.w #$f0, d2 ; 0x0480B6 bhi */
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + 0x0078u);
        if ((uint16_t)d2 <= 0x00F0u) {
            /* 0x0480B8 move.w d1, d2 ; 0x0480BA addi.w #$a8, d2 ; 0x0480BE cmpi.w #$150, d2 ; 0x0480C2 bhi */
            d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 + 0x00A8u);
            if ((uint16_t)d2 <= 0x0150u) {
                /* 0x0480C4 cmpa.l a1, a0 ; 0x0480C6 bls $48116 */
                if (a0 > a1) {
                    /* 0x0480C8 move.w $72(a4), d2 ; 0x0480CC addi.w #$100, d2 ;
                     * 0x0480D0 andi.l #$3fff, d2 ; 0x0480D6 lsl.l #7, d2 ;
                     * 0x0480D8 swap d2 ; 0x0480DA add.w d2, d2 */
                    d2 = (d2 & 0xFFFF0000u) | rd16(m, r->a[4] + 0x72u);
                    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 + 0x0100u);
                    d2 &= 0x00003FFFu;
                    d2 <<= 7;
                    d2 = (d2 << 16) | (d2 >> 16);
                    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 + (uint16_t)d2);

                    /* 0x0480DC lea $b2(a16,d2.w*4), a2 : A16 = 0x048190 */
                    a2 = 0x00048190u + (uint32_t)((int32_t)(int16_t)d2 * 4);
                    a0 -= 8u;                                   /* 0x0480E2 subq.l #8, a0 */

                    d2 = rd32(m, a2);                           /* 0x0480E4 move.l (a2)+, d2 */
                    a2 += 4u;
                    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 | 0x0034u); /* 0x0480E6 ori.w #$34 */
                    wr16(m, a0, (uint16_t)d2);                  /* 0x0480EA move.w d2, (a0) */

                    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 8u); /* 0x0480EC subq.w #8, d0 */
                    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 & 0x0FFFu); /* 0x0480EE andi.w #$fff */
                    a0 -= 2u;                                   /* 0x0480F2 */
                    wr16(m, a0, (uint16_t)d0);

                    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 - 8u); /* 0x0480F4 subq.w #8, d1 */
                    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 & 0x0FFFu); /* 0x0480F6 */
                    a0 -= 2u;                                   /* 0x0480FA */
                    wr16(m, a0, (uint16_t)d1);

                    a0 -= 2u;                                   /* 0x0480FC clr.w -(a0) */
                    wr16(m, a0, 0u);

                    /* 0x0480FE move.w ([a2]), -(a0) : indirect through the long at (a2) */
                    a0 -= 2u;
                    wr16(m, a0, rd16(m, rd32(m, a2)));
                }
            }
        }

        /* 0x048102 move.w $70(a4), d0 ; 0x048106 add.w $72(a4), d0 ;
         * 0x04810A andi.w #$3fff, d0 ; 0x04810E move.w d0, $72(a4) */
        d0 = (d0 & 0xFFFF0000u) | rd16(m, r->a[4] + 0x70u);
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + rd16(m, r->a[4] + 0x72u));
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 & 0x3FFFu);
        wr16(m, r->a[4] + 0x72u, (uint16_t)d0);

        d7 = (d7 & 0xFFFF0000u) | (uint16_t)((uint16_t)d7 - 1u);   /* 0x048112 dbra d7 */
        if ((uint16_t)d7 == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[7] = d7;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[7] += 4u;                                  /* 0x048116 rts */
    return 0;
}
