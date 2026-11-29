/* ROM 0x0032CA: if the object id from arg1 word has a live entry in the
 * A5-0x7EAC byte table, latch its pitch byte into the two stack-arg flag
 * bytes (when their sign bit is set), run the 0x3706 pitch helper for each,
 * queue a 0x789 record at A5-0x7E2C and emit it with 0x2E8C, then double the
 * DPRAM word at 0xC00480:
 *
 *   0032CA  movem.l d0-d1/a0-a2,-(sp)
 *   0032CE  d0 = arg1 ; a0 = long[A5-0x7EB4] ; a0 = long[a0 + d0.w*4] + 1
 *   0032DE  d0 = byte[a0] & 0x7F ; a1 = A5-0x7EAC
 *   0032EA  skip everything if byte[a1 + d0.w] == 0
 *   0032F0  d1 = w[0xC00480] >> 1
 *   0032FC  two flag bytes at SP+0x1D / SP+0x1F: if bit7 set, copy byte[a0+1]
 *   003314  seed A5-0x7E1C/0x7E1A, A5-0x7E19 from SP+0x1D ; bsr 0x3706 ;
 *           latch A5-0x7E18 back into SP+0x1D ; same for SP+0x1F
 *   003344  build the 5-byte record at A5-0x7E2C ; bsr 0x2E8C (emit) ;
 *           w[0xC00480] = d1 * 2
 *   003368  movem.l (sp)+,d0-d1/a0-a2 ; rts
 */
#include "ea_auto.h"

/* ROM 0x003706: slope-corrected pitch byte from A5-0x7F2A, stored at
 * A5-0x7E18. D0 is preserved by the ROM (movem.l d0,-(a7)); the branch on
 * A5-0x7E1C picks the sign of the correction. */
static int s_3706(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = (r->d[0] & 0xFFFF0000u) | (uint32_t)rd16(m, a5 - 0x7F2Au);
    int16_t v;

    /* 0x003710 tst.w -$7e1c(a5) ; 0x003714 beq.b $3728 */
    if (rd16(m, a5 - 0x7E1Cu) != 0u) {
        v = (int16_t)(uint16_t)(d0 - 0x20u);              /* 0x003716 */
        if (v >= 0) {                                     /* 0x00371A bge */
            v = (int16_t)rd16(m, a5 - 0x7E1Au);           /* 0x00373C */
        } else {
            int32_t p = (int32_t)v * (int16_t)rd16(m, a5 - 0x7E1Au);
            v = (int16_t)(uint16_t)(p >> 8);              /* 0x00371C/0x003720 */
            v = (int16_t)(uint16_t)(v + rd16(m, a5 - 0x7E1Au)); /* 0x003722 */
        }
    } else {
        v = (int16_t)(uint16_t)(d0 - 0x20u);              /* 0x003728 */
        if (v > 0) {                                      /* 0x00372C ble */
            int32_t p = (int32_t)v * (int16_t)rd16(m, a5 - 0x7E1Au);
            v = (int16_t)(uint16_t)(p >> 8);              /* 0x00372E/0x003732 */
            v = (int16_t)(uint16_t)(0u - (uint16_t)v);    /* 0x003734 neg.w */
            v = (int16_t)(uint16_t)(v + rd16(m, a5 - 0x7E1Au)); /* 0x003736 */
        } else {
            v = (int16_t)rd16(m, a5 - 0x7E1Au);           /* 0x00373C */
        }
    }
    /* 0x003740 andi.b #$7f,d0 ; 0x003744 move.b d0,-$7e18(a5) */
    wr8(m, a5 - 0x7E18u, (uint8_t)((uint8_t)v & 0x7Fu));
    r->a[7] += 4u;
    return 0;
}

int Ea_0032CA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1];
    uint32_t sv_a0 = r->a[0], sv_a1 = r->a[1], sv_a2 = r->a[2];
    uint32_t a0, a1, a2, d0, d1;

    /* 0x0032CA movem.l d0-d1/a0-a2,-(a7) */
    r->a[7] = sp - 20u;
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_d1);
    wr32(m, r->a[7] + 8u, sv_a0);
    wr32(m, r->a[7] + 12u, sv_a1);
    wr32(m, r->a[7] + 16u, sv_a2);

    /* 0x0032CE move.w $18(a7),d0 ; 0x0032D2 movea.l -$7eb4(a5),a0 ;
     * 0x0032D6 movea.l (a0,d0.w*4),a0 ; 0x0032DA adda.w #$1,a0 */
    d0 = (uint32_t)rd16(m, r->a[7] + 0x18u);
    a0 = rd32(m, a5 - 0x7EB4u);
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 4));
    a0 = a0 + 1u;

    /* 0x0032DE moveq #$0,d0 ; 0x0032E0 move.b (a0),d0 ; 0x0032E2 andi.w #$7f,d0 */
    d0 = (uint32_t)rd8(m, a0);
    d0 &= 0x7Fu;

    /* 0x0032E6 lea.l -$7eac(a5),a1 ; 0x0032EA tst.b (a1,d0.w) */
    a1 = a5 - 0x7EACu;
    if (rd8(m, a1 + d0) == 0u) {                        /* 0x0032EE beq.b $3368 */
        r->d[0] = sv_d0;
        r->d[1] = sv_d1;
        r->a[0] = sv_a0;
        r->a[1] = sv_a1;
        r->a[2] = sv_a2;
        r->a[7] = sp + 4u;                              /* 0x003368/0x00336C */
        return 0;
    }

    /* 0x0032F0 lea.l $c00000.l,a1 ; 0x0032F6 move.w $480(a1),d1 ;
     * 0x0032FA lsr.w #$1,d1 */
    a1 = 0xC00000u;
    r->a[1] = a1;                                       /* the 0x2E8C emit reads A1 */
    d1 = (uint32_t)(rd16(m, a1 + 0x0480u) >> 1);

    /* 0x0032FC tst.b $1d(a7) ; 0x003300 bpl.b $3308 ; 0x003302 move.b $1(a0),$1d(a7) */
    if ((int8_t)rd8(m, r->a[7] + 0x1Du) < 0)
        wr8(m, r->a[7] + 0x1Du, rd8(m, a0 + 1u));

    /* 0x003308 tst.b $1f(a7) ; 0x00330C bpl.b $3314 ; 0x00330E move.b $1(a0),$1f(a7) */
    if ((int8_t)rd8(m, r->a[7] + 0x1Fu) < 0)
        wr8(m, r->a[7] + 0x1Fu, rd8(m, a0 + 1u));

    /* 0x003314 clr.w -$7e1c(a5) ; 0x003318 clr.w -$7e1a(a5) ;
     * 0x00331C move.b $1d(a7),-$7e19(a5) */
    wr16(m, a5 - 0x7E1Cu, 0u);
    wr16(m, a5 - 0x7E1Au, 0u);
    wr8(m, a5 - 0x7E19u, rd8(m, r->a[7] + 0x1Du));

    push_long(m, r, 0x003326u);                         /* 0x003322 bsr.w $3706 */
    s_3706(m, r);

    /* 0x003326 move.b -$7e18(a5),$1d(a7) */
    wr8(m, r->a[7] + 0x1Du, rd8(m, a5 - 0x7E18u));

    /* 0x00332C clr.w -$7e1c(a5) ; 0x003330 clr.w -$7e1a(a5) ;
     * 0x003334 move.b $1f(a7),-$7e19(a5) */
    wr16(m, a5 - 0x7E1Cu, 0u);
    wr16(m, a5 - 0x7E1Au, 0u);
    wr8(m, a5 - 0x7E19u, rd8(m, r->a[7] + 0x1Fu));

    push_long(m, r, 0x00333Eu);                         /* 0x00333A bsr.w $3706 */
    s_3706(m, r);

    /* 0x00333E move.b -$7e18(a5),$1f(a7) */
    wr8(m, r->a[7] + 0x1Fu, rd8(m, a5 - 0x7E18u));

    /* 0x003344 lea.l -$7e2c(a5),a2 ; 0x003348 move.w #$789,(a2)+ ;
     * 0x00334C..0x00335A the four bytes + terminator */
    a2 = a5 - 0x7E2Cu;
    wr16(m, a2, 0x0789u);
    a2 += 2u;
    wr8(m, a2, rd8(m, a0));
    a2 += 1u;
    wr8(m, a2, rd8(m, r->a[7] + 0x1Du));
    a2 += 1u;
    wr8(m, a2, rd8(m, r->a[7] + 0x1Fu));
    a2 += 1u;
    wr8(m, a2, rd8(m, r->a[7] + 0x1Bu));
    a2 += 1u;
    wr8(m, a2, 0u);
    a2 += 1u;

    r->d[1] = (r->d[1] & 0xFFFF0000u) | (d1 & 0xFFFFu);  /* 0x003322 args of 0x2E8C */
    push_long(m, r, 0x003362u);                         /* 0x00335E bsr.w $2e8c */
    Ea_002E8C(m, r);

    /* 0x003362 add.w d1,d1 ; 0x003364 move.w d1,$480(a1) */
    d1 = (r->d[1] + r->d[1]) & 0xFFFFu;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    wr16(m, a1 + 0x0480u, (uint16_t)d1);

    /* 0x003368 movem.l (a7)+,d0-d1/a0-a2 ; 0x00336C rts */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[2] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp + 4u;
    return 0;
}
