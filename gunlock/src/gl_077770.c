/* ROM 0x077770: ease the y position $10(A4) toward the reference $84(A4).
 * While the reference is still further than the $90(A4) window the speed
 * $20(A4) is (ref-pos)>>5 (recomputed every frame); once it is inside, the
 * speed is eased by 1/16 per frame. When the eased speed crosses zero the
 * block snaps to the reference and $46(A4) selects the sprite frame (0x1A or
 * 0x24 from the sign). $90(A4) then keeps |ref-pos| rounded down to 0x800 and
 * the frame word $6C(A4) is refreshed through 0x28C52/0x28C36. */
#include "gl_auto.h"

int Gl_077770(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t d0, d1;

    /* 0x077770 move.l $94(a4),d0 ; 0x077774 cmp.l $90(a4),d0 ; 0x077778 bcs.b $7779c */
    d0 = rd32(m, a4 + 0x94u);
    if (d0 < rd32(m, a4 + 0x90u)) {
        /* 0x07779C move.l $78(a4),d0 ; 0x0777A0 move.l $20(a4),d1 ;
         * 0x0777A4 sub.l d1,d0 ; 0x0777A6 asr.l #$4,d0 ; 0x0777A8 add.l d0,d1 */
        d0 = rd32(m, a4 + 0x78u);
        d1 = rd32(m, a4 + 0x20u);
        d0 = (uint32_t)((int32_t)(d0 - d1) >> 4);
        d1 += d0;
        wr32(m, a4 + 0x20u, d1);                       /* 0x0777AA move.l d1,$20(a4) */
        wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + d1); /* 0x0777AE add.l d1,$10(a4) */
        if ((rd32(m, a4 + 0x10u) & 0x80000000u) != 0u) {
            goto snap;                                 /* 0x0777B2 bpl.b $777d2 (not taken) */
        }
        goto window;
    }

    /* 0x07777A move.l $84(a4),d0 ; 0x07777E move.l $10(a4),d1 ;
     * 0x077782 sub.l d1,d0 ; 0x077784 asr.l #$5,d0 ; 0x077786 add.l d0,d1 */
    d0 = rd32(m, a4 + 0x84u);
    d1 = rd32(m, a4 + 0x10u);
    d0 = (uint32_t)((int32_t)(d0 - d1) >> 5);
    d1 += d0;
    wr32(m, a4 + 0x20u, d0);                           /* 0x077788 move.l d0,$20(a4) */
    wr32(m, a4 + 0x10u, d1);                           /* 0x07778C move.l d1,$10(a4) */
    if ((d1 & 0x80000000u) != 0u)
        goto snap;                                     /* 0x077790 bmi.b $777b4 */
    d0 = (uint32_t)((int32_t)d0 >> 5);                 /* 0x077792 asr.l #$5,d0 */
    if (d0 == 0u)
        goto snap;                                     /* 0x077794 beq.b $777b4 */
    d0 = ~d0;                                          /* 0x077796 not.l d0 */
    if (d0 == 0u)
        goto snap;                                     /* 0x077798 beq.b $777b4 */
    goto window;                                       /* 0x07779A bra.b $777d2 */

snap:
    /* 0x0777B4 move.l #$0,$20(a4) ; 0x0777BC move.l $84(a4),$10(a4) ; 0x0777C2 bpl.b $777cc */
    wr32(m, a4 + 0x20u, 0u);
    d0 = rd32(m, a4 + 0x84u);
    wr32(m, a4 + 0x10u, d0);
    if ((d0 & 0x80000000u) != 0u) {
        wr16(m, a4 + 0x46u, 0x001Au);                  /* 0x0777C4 move.w #$1a,$46(a4) */
    } else {
        wr16(m, a4 + 0x46u, 0x0024u);                  /* 0x0777CC move.w #$24,$46(a4) */
    }

window:
    /* 0x0777D2 move.l $84(a4),d0 ; 0x0777D6 sub.l $10(a4),d0 ; 0x0777DA bpl.b $777de ;
     * 0x0777DC neg.l d0 ; 0x0777DE andi.l #$fffff800,d0 ; 0x0777E4 move.l d0,$90(a4) */
    d0 = rd32(m, a4 + 0x84u) - rd32(m, a4 + 0x10u);
    if ((d0 & 0x80000000u) != 0u)
        d0 = 0u - d0;
    d0 &= 0xFFFFF800u;
    wr32(m, a4 + 0x90u, d0);

    /* 0x0777E8 jsr $28c52.l ; 0x0777EE move.l $10(a4),d2 ; 0x0777F2 jsr $28c36.l ;
     * 0x0777F8 addq.w #$2,d3 ; 0x0777FA move.w d3,$6c(a4) ; 0x0777FE rts */
    push_long(m, r, 0x000777EEu);
    Gl_028C52(m, r);
    r->d[2] = rd32(m, a4 + 0x10u);
    push_long(m, r, 0x000777F8u);
    Gl_028C36(m, r);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[3] + 2u);
    wr16(m, a4 + 0x6Cu, (uint16_t)r->d[3]);

    r->a[7] = sp + 4u;
    return 0;
}
