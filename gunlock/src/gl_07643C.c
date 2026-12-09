/* ROM 0x07643C: per-frame body tick of the A4 object (variant with a second
 * hit-flag $3B): bump the animation word $60(A4), apply the 0x30798 layer
 * damage and the 0x25632 damage (both to the hit points $36(A4)), latch $3A
 * from $3B, project the position with 0x2DB44, cull outside the 0x190/0x1F0
 * window, run 0x30738, credit the parent counters and rotate A5-0x7F0A by
 * $2(A4)&0x1F into $78(A4). */
#include "gl_auto.h"

int Gl_07643C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t p, d0;
    uint16_t w;
    uint32_t n;

    /* 0x07643C addq.w #$1,$60(a4) ; 0x076440 sf.b $3b(a4) */
    wr16(m, a4 + 0x60u, (uint16_t)(rd16(m, a4 + 0x60u) + 1u));
    wr8(m, a4 + 0x3Bu, 0u);

    /* 0x076444 jsr $30798.l ; 0x07644A beq.b $76458 */
    push_long(m, r, 0x0007644Au);
    Gl_030798(m, r);
    if ((uint16_t)r->d[1] != 0u) {
        w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[1]);
        wr16(m, a4 + 0x36u, w);                        /* 0x07644C sub.w d1,$36(a4) */
        if ((w & 0x8000u) != 0u) {
            return -1;             /* 0x076450 bmi.w $764fc (0x308B8; no capture reaches it yet, not counted) */
        }
        wr8(m, a4 + 0x3Bu, 0xFFu);                     /* 0x076454 st.b $3b(a4) */
    }

    /* 0x076458 jsr $25632.l ; 0x07645E move.w d1,d0 ; 0x076460 beq.b $76472 */
    push_long(m, r, 0x0007645Eu);
    Gl_025632(m, r);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)r->d[1];
    if ((uint16_t)r->d[1] != 0u) {
        r->d[0] = (r->d[0] & 0xFFFF0000u)
                | (uint16_t)((uint16_t)r->d[0] & 0x3FFFu);   /* 0x076462 andi.w #$3fff,d0 */
        w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[0]);
        wr16(m, a4 + 0x36u, w);                        /* 0x076466 sub.w d0,$36(a4) */
        if ((w & 0x8000u) != 0u) {
            return -1;             /* 0x07646A bmi.w $76570 (0x30880; no capture reaches it yet, not counted) */
        }
        wr8(m, a4 + 0x3Bu, 0xFFu);                     /* 0x07646E st.b $3b(a4) */
    }

    /* 0x076472 tst.b $3a(a4) ; 0x076476 bne.b $76488 ; 0x076478 tst.b $3b(a4) ;
     * 0x07647C beq.b $76488 */
    if (rd8(m, a4 + 0x3Au) == 0u && rd8(m, a4 + 0x3Bu) != 0u) {
        /* 0x07647E st.b $3a(a4) ; 0x076482 move.w #$2,d3 ; 0x076486 bra.b $76490 */
        wr8(m, a4 + 0x3Au, 0xFFu);
        r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0002u;
    } else {
        /* 0x076488 sf.b $3a(a4) ; 0x07648C move.w $46(a4),d3 */
        wr8(m, a4 + 0x3Au, 0u);
        r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);
    }

    /* 0x076490 movem.l $8(a4),d0-d1 ; 0x076496 move.w $64(a4),d5 ; 0x07649A andi.w #$f,d5 ;
     * 0x07649E lea.l $c2842.l,a0 ; 0x0764A4 jsr $2db44.l */
    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(rd16(m, a4 + 0x64u) & 0x000Fu);
    r->a[0] = 0x000C2842u;
    push_long(m, r, 0x000764AAu);
    Gl_02DB44(m, r);

    /* 0x0764AA movem.w d0-d1,$24(a4) ; 0x0764B0 clr.w $44(a4) ; 0x0764B4 addi.w #$c8,d0 ;
     * 0x0764B8 cmpi.w #$190,d0 ; 0x0764BC bhi.w $76588 */
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    wr16(m, a4 + 0x44u, 0u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + 0x00C8u);
    if ((uint16_t)r->d[0] > 0x0190u) {
        return -1;                 /* 0x0764BC bhi.w $76588 (0x30880; no capture reaches it yet, not counted) */
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] + 0x00F8u); /* 0x0764C0 */
    if ((uint16_t)r->d[1] > 0x01F0u) {                 /* 0x0764C4 cmpi.w #$1f0 ; 0x0764C8 bhi */
        return -1;
    }

    /* 0x0764CC jsr $30738.l ; 0x0764D2 tst.b $43(a4) ; 0x0764D6 bmi.b $764e8 */
    push_long(m, r, 0x000764D2u);
    Gl_030738(m, r);
    if ((int8_t)rd8(m, a4 + 0x43u) >= 0) {
        p = rd32(m, a4 + 0x30u);
        /* 0x0764D8 addq.w #$1,([$30,a4],$62) (memory-indirect full-format EA) */
        wr16(m, p + 0x62u, (uint16_t)(rd16(m, p + 0x62u) + 1u));
        /* 0x0764E0 addq.w #$1,([$30,a4],$64) */
        wr16(m, p + 0x64u, (uint16_t)(rd16(m, p + 0x64u) + 1u));
    }

    /* 0x0764E8 move.l -$7f0a(a5),d0 ; 0x0764EC move.w $2(a4),d1 ; 0x0764F0 andi.w #$1f,d1 ;
     * 0x0764F4 ror.l d1,d0 ; 0x0764F6 move.l d0,$78(a4) ; 0x0764FA rts */
    d0 = rd32(m, a5 - 0x7F0Au);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(rd16(m, a4 + 0x02u) & 0x001Fu);
    n = r->d[1] & 0x3Fu;
    if (n != 0u) {
        d0 = (d0 >> n) | (d0 << (32u - n));
    }
    r->d[0] = d0;
    wr32(m, a4 + 0x78u, d0);

    r->a[7] = sp + 4u;
    return 0;
}
