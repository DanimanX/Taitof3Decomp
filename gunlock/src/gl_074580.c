/* ROM 0x074580: emit the live pieces of the 22-slot list at A4+0x70 as five-word
 * sprite records written downwards from A0 (the caller's render buffer cursor).
 * Each piece becomes [d3+d4 angle word][0][y&0xFFF][x&0xFFF][table d2 + D5.b],
 * with the direction pair taken from the 4-byte-entry table at 0x07461C indexed
 * by ((byte A3+2)+4)>>3. A piece is dropped (clr.w (a3)) when its x is above
 * 0x20000, or when y+0xB0 exceeds 0x160, and the whole loop stops writing once
 * A0 reaches the buffer limit (A5+0x6204 record + 0x160). D5 grows by 2 for the
 * last 16 slots. */
#include "gl_auto.h"

int Gl_074580(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0];
    uint32_t a1, a3, a2, d0, d1, d6;
    uint16_t d2w, d3w, d5w, d7;

    /* 0x074580 movea.l $6204(a5),a1 ; 0x074584 lea.l $160(a1),a1 */
    a1 = rd32(m, a5 + 0x6204u) + 0x0160u;
    r->a[1] = a1;
    /* 0x074588 move.w $cd35e.l,d4 ; 0x07458E move.w #$e0,d5 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | rd16(m, 0x0CD35Eu);
    d5w = 0x00E0u;
    r->d[5] = (r->d[5] & 0xFFFF0000u) | d5w;
    /* 0x074592 move.l -$2968(a5),d6 */
    d6 = rd32(m, a5 - 0x2968u);
    r->d[6] = d6;
    /* 0x074596 lea.l $70(a4),a3 ; 0x07459A moveq #$15,d7 */
    a3 = a4 + 0x0070u;
    d7 = 0x0015u;

    for (;;) {                                     /* 0x07459C */
        /* 0x07459C tst.w (a3) ; 0x07459E beq.w $7460a */
        if (rd16(m, a3) == 0u)
            goto L7460A;
        /* 0x0745A2 cmpa.l a1,a0 ; 0x0745A4 bls.w $7460a */
        if (a0 <= a1)
            goto L7460A;
        /* 0x0745A8 moveq #$0,d0 ; 0x0745AA move.b $2(a3),d0 ;
         * 0x0745AE addi.b #$4,d0 ; 0x0745B2 lsr.b #$3,d0 */
        r->d[0] = rd8(m, a3 + 2u);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) |
                  (uint8_t)((uint8_t)((uint8_t)r->d[0] + 4u) >> 3);
        /* 0x0745B4 lea.l $7461c(pc,d0.w*4),a2 ; 0x0745B8 nop */
        a2 = 0x07461Cu + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0] * 4u;
        /* 0x0745BA move.w (a2)+,d3 ; 0x0745BC move.w (a2),d2 */
        d3w = rd16(m, a2);
        a2 += 2u;
        d2w = rd16(m, a2);
        r->a[2] = a2;
        /* 0x0745BE subq.l #$8,a0 ; 0x0745C0 add.b d5,d2 ; 0x0745C2 move.w d2,(a0) */
        a0 -= 8u;
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;
        r->d[2] = (r->d[2] & 0xFFFFFF00u) |
                  (uint8_t)((uint8_t)r->d[2] + (uint8_t)d5w);
        wr16(m, a0, (uint16_t)r->d[2]);
        r->a[0] = a0;
        r->d[3] = (r->d[3] & 0xFFFF0000u) | d3w;

        /* 0x0745C4 move.l $4(a3),d0 ; 0x0745C8 move.l d0,d1 ;
         * 0x0745CA addi.l #$10000,d1 ; 0x0745D0 cmpi.l #$20000,d1 ;
         * 0x0745D6 bls.b $745da ; 0x0745D8 clr.w (a3) */
        d0 = rd32(m, a3 + 4u);
        d1 = d0 + 0x00010000u;
        if (d1 > 0x00020000u)
            wr16(m, a3, 0u);
        /* 0x0745DA sub.l d6,d0 ; 0x0745DC asr.l #$8,d0 ; 0x0745DE subq.w #$8,d0 ;
         * 0x0745E0 andi.w #$fff,d0 ; 0x0745E4 move.w d0,-(a0) */
        d0 = (uint32_t)((int32_t)(d0 - d6) >> 8);
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 8u);
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 & 0x0FFFu);
        a0 -= 2u;
        wr16(m, a0, (uint16_t)d0);
        r->a[0] = a0;
        r->d[0] = d0;

        /* 0x0745E6 move.l $8(a3),d0 ; 0x0745EA asr.l #$8,d0 ; 0x0745EC subq.w #$8,d0 */
        d0 = (uint32_t)((int32_t)rd32(m, a3 + 8u) >> 8);
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 8u);
        /* 0x0745EE move.w d0,d1 ; 0x0745F0 addi.w #$b0,d1 ;
         * 0x0745F4 cmpi.w #$160,d1 ; 0x0745F8 bls.b $745fc ; 0x0745FA clr.w (a3) */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)d0;
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 + 0x00B0u);
        if ((uint16_t)d1 > 0x0160u)
            wr16(m, a3, 0u);
        /* 0x0745FC andi.w #$fff,d0 ; 0x074600 move.w d0,-(a0) */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 & 0x0FFFu);
        a0 -= 2u;
        wr16(m, a0, (uint16_t)d0);
        r->a[0] = a0;
        r->d[0] = d0;
        r->d[1] = d1;
        /* 0x074602 moveq #$0,d0 ; 0x074604 move.w d0,-(a0) */
        r->d[0] = 0u;
        a0 -= 2u;
        wr16(m, a0, 0u);
        r->a[0] = a0;
        /* 0x074606 add.w d4,d3 ; 0x074608 move.w d3,-(a0) */
        r->d[3] = (r->d[3] & 0xFFFF0000u) |
                  (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[4]);
        a0 -= 2u;
        wr16(m, a0, (uint16_t)r->d[3]);
        r->a[0] = a0;

L7460A:
        /* 0x07460A cmpi.w #$f,d7 ; 0x07460E bhi.b $74612 ; 0x074610 addq.w #$2,d5 */
        if (d7 <= 0x000Fu) {
            d5w = (uint16_t)(d5w + 2u);
            r->d[5] = (r->d[5] & 0xFFFF0000u) | d5w;
        }
        /* 0x074612 lea.l $c(a3),a3 ; 0x074616 dbra d7,$7459c */
        a3 += 0x0Cu;
        d7 = (uint16_t)(d7 - 1u);
        if (d7 == 0xFFFFu)
            break;
    }
    r->a[3] = a3;
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
    r->a[7] = sp + 4u;                             /* 0x07461A rts */
    return 0;
}
