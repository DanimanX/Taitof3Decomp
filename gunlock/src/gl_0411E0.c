/* ROM 0x0411E0: falling missile remnant - refreshes the sprite word $46(A4),
 * counts $80(A4) down and, while it lasts, drops $1C(A4) by 0xC per frame,
 * drifts $8(A4) by +$C0 / -$C0 depending on the $72(A4) direction flag and
 * draws the fading sprite via 0x029E20. */
#include "gl_auto.h"

int Gl_0411E0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    /* 0x0411E0 move.w #$19,$46(a4) ; 0x0411E6 subq.w #$1,$80(a4) ;
     * 0x0411EA bhi.w $411fe */
    wr16(m, a4 + 0x46u, 0x0019u);
    w = rd16(m, a4 + 0x80u);
    wr16(m, a4 + 0x80u, (uint16_t)(w - 1u));
    if (w < 2u) {
        /* 0x0411EE clr.w (a4) ; 0x0411F0 rts */
        wr16(m, a4, 0u);
        r->a[7] += 4u;
        return 0;
    }

    /* 0x0411FE move.l $1c(a4),d0 ; 0x041202 subi.l #$c,d0 ;
     * 0x041208 move.l d0,$1c(a4) ; 0x04120C add.l d0,$c(a4) */
    r->d[0] = rd32(m, a4 + 0x1Cu) - 0x0000000Cu;
    wr32(m, a4 + 0x1Cu, r->d[0]);
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]);
    /* 0x041210 move.l #$c0,d0 ; 0x041216 tst.b $72(a4) ; 0x04121A beq.b $41222 ;
     * 0x04121C move.l #$ffffff40,d0 ; 0x041222 add.l d0,$8(a4) */
    r->d[0] = 0x000000C0u;
    if (rd8(m, a4 + 0x72u) != 0u) {
        r->d[0] = 0xFFFFFF40u;
    }
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]);
    /* 0x041226 move.l $8(a4),d0 ; 0x04122A move.l $c(a4),d1 ;
     * 0x04122E move.l $10(a4),d2 ; 0x041232 move.w $46(a4),d3 ;
     * 0x041236 moveq #$0,d4 ; 0x041238 moveq #$0,d5 */
    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint32_t)rd16(m, a4 + 0x46u);
    r->d[4] = 0u;
    r->d[5] = 0u;
    /* 0x04123A tst.b $64(a4) ; 0x04123E bne.b $4124e */
    if (rd8(m, a4 + 0x64u) != 0u) {
        /* 0x04124E lea.l $c0dee.l,a0 ; 0x041254 jsr $29e20.l ; 0x04125A rts */
        r->a[0] = 0x000C0DEEu;
        push_long(m, r, 0x0004125Au);
        Gl_029E20(m, r);
        r->a[7] += 4u;
        return 0;
    }
    /* 0x041240 lea.l $c0dd2.l,a0 ; 0x041246 jsr $29e20.l ; 0x04124C rts */
    r->a[0] = 0x000C0DD2u;
    push_long(m, r, 0x0004124Cu);
    Gl_029E20(m, r);
    r->a[7] += 4u;
    return 0;
}
