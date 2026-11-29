/* ROM 0x0C9A9A: stage-2 intro wipe. Past script position 0x900 it first fills
 * the 0x63F000 word ring with 0xE7..0 and clears a playfield block through
 * 0x0C6712, then blits six tile rows (0x0C66BC) from the ROM bitmaps at
 * 0xA0D4A / 0x73AB6 / 0xA0D82; on later frames it shuffles four entries of
 * the ring into the 0x62A600 tilemap and ticks A5+0x1C54 down to -1. */
#include "ea_auto.h"

/* bfins <val>,Dn{offset:width}: offset counted from bit 31 (MSB). */
static uint32_t ea_bfins(uint32_t reg, uint32_t val, unsigned offset, unsigned width)
{
    unsigned shift = 32u - offset - width;
    uint32_t mask = ((1u << width) - 1u) << shift;

    return (reg & ~mask) | ((val << shift) & mask);
}

/* dbra on the low word of a data register; 1 when the branch is taken. */
static int ea_dbra(uint32_t *reg)
{
    uint16_t w = (uint16_t)(*reg & 0xFFFFu);

    if (w == 0u) {
        *reg = (*reg & 0xFFFF0000u) | 0xFFFFu;
        return 0;
    }
    *reg = (*reg & 0xFFFF0000u) | (uint16_t)(w - 1u);
    return 1;
}

/* 0x0C6712: clear the rectangle at A0 (arg0) whose 22x15 tile extent comes
 * from the word pair at arg3/arg4, stepping a 6+5 bit tile index built from
 * arg1 (x) and arg2 (y) with a 0x20000000/0x40000000 pair of field inserts. */
static void s_C6712(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_d2 = r->d[2];
    uint32_t sv_d3 = r->d[3], sv_d4 = r->d[4], sv_a0 = r->a[0];
    uint32_t a0 = rd32(m, sp + 0x04u);            /* 0x0C6716 $1c(a7) */
    uint16_t d1 = rd16(m, sp + 0x0Au);            /* 0x0C671A $22(a7) */
    uint16_t d3;                                  /* 0x0C671E $26(a7) */
    uint32_t d2;                                  /* 0x0C6722 $24(a7) */
    uint32_t d0, d4;

    /* 0x0C6712 movem.l d0-d4/a0,-(a7) */
    r->a[7] = sp - 24u;
    wr32(m, sp - 24u, sv_d0);
    wr32(m, sp - 20u, sv_d1);
    wr32(m, sp - 16u, sv_d2);
    wr32(m, sp - 12u, sv_d3);
    wr32(m, sp - 8u, sv_d4);
    wr32(m, sp - 4u, sv_a0);

    /* 0x0C671E move.w $26(a7),d3 ; 0x0C6722 move.l $24(a7),d2 ;
     * 0x0C6726 move.w $24(a7),d2 ; 0x0C672A subi.l #$10001,d2 ;
     * 0x0C6730 subq.w #$1,d3 */
    d3 = (uint16_t)(rd16(m, sp + 0x0Eu) - 1u);
    d2 = (rd32(m, sp + 0x0Cu) & 0xFFFF0000u) | rd16(m, sp + 0x0Cu);
    d2 -= 0x00010001u;

    for (;;) {
        /* 0x0C6732 move.w $20(a7),d0 ; 0x0C6736 moveq #0,d4 ;
         * 0x0C6738 bfins d1,d4{19:5} */
        d0 = rd16(m, sp + 0x08u);
        d4 = 0u;
        d4 = ea_bfins(d4, d1, 19u, 5u);

        for (;;) {
            /* 0x0C673C bfins d0,d4{24:6} ; 0x0C6740 clr.l (a0,d4.w) ;
             * 0x0C6744 addq.w #$1,d0 ; 0x0C6746 dbra d2,$c673c */
            d4 = ea_bfins(d4, d0, 24u, 6u);
            wr32(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d4, 0u);
            d0 = (uint16_t)(d0 + 1u);
            if (!ea_dbra(&d2))
                break;
        }

        /* 0x0C674A move.l d2,d0 ; 0x0C674C swap d0 ; 0x0C674E move.w d0,d2 */
        d0 = (d2 << 16) | (d2 >> 16);
        d2 = (d2 & 0xFFFF0000u) | (d0 & 0xFFFFu);

        /* 0x0C6750 addq.w #$1,d1 ; 0x0C6752 dbra d3,$c6732 */
        d1 = (uint16_t)(d1 + 1u);
        {
            uint32_t d3r = (sv_d3 & 0xFFFF0000u) | d3;
            if (!ea_dbra(&d3r))
                break;
            d3 = (uint16_t)(d3r & 0xFFFFu);
        }
    }

    /* 0x0C6756 movem.l (a7)+,d0-d4/a0 ; 0x0C675A rts */
    r->d[0] = sv_d0;
    r->d[1] = sv_d1;
    r->d[2] = sv_d2;
    r->d[3] = sv_d3;
    r->d[4] = sv_d4;
    r->a[0] = sv_a0;
    r->a[7] = sp + 4u;
}

/* 0x0C66BC: copy the tile block A0 (arg0) to the playfield at A1 (arg1), one
 * long per 6+5-bit tile index built from arg2 (x) and arg3 (y), XORed with
 * the masked arg4 bit-plane selector. */
static void s_C66BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_d2 = r->d[2], sv_d3 = r->d[3];
    uint32_t sv_d4 = r->d[4], sv_d5 = r->d[5], sv_d6 = r->d[6];
    uint32_t sv_a0 = r->a[0], sv_a1 = r->a[1];
    uint32_t a0 = rd32(m, sp + 0x04u);            /* 0x0C66C0 $28(a7) */
    uint32_t a1 = rd32(m, sp + 0x08u);            /* 0x0C66C4 $2c(a7) */
    uint16_t d1 = rd16(m, sp + 0x0Eu);            /* 0x0C66C8 $32(a7) */
    uint32_t d6 = rd32(m, sp + 0x10u) & 0x03FF0000u; /* 0x0C66CC/0x0C66D0 */
    uint16_t d3;
    uint32_t d2, d0, d4, d5;

    /* 0x0C66BC movem.l d0-d6/a0-a1,-(a7) */
    r->a[7] = sp - 36u;
    wr32(m, sp - 36u, sv_d0);
    wr32(m, sp - 32u, sv_d1);
    wr32(m, sp - 28u, sv_d2);
    wr32(m, sp - 24u, sv_d3);
    wr32(m, sp - 20u, sv_d4);
    wr32(m, sp - 16u, sv_d5);
    wr32(m, sp - 12u, sv_d6);
    wr32(m, sp - 8u, sv_a0);
    wr32(m, sp - 4u, sv_a1);

    /* 0x0C66D6 move.w (a0)+,d3 ; 0x0C66D8 move.l (a0),d2 ;
     * 0x0C66DA move.w (a0)+,d2 ; 0x0C66DC subi.l #$10001,d2 ;
     * 0x0C66E2 subq.w #$1,d3 */
    d3 = (uint16_t)(rd16(m, a0) - 1u);
    a0 += 2u;
    d2 = (uint32_t)rd16(m, a0) << 16 | rd16(m, a0);
    a0 += 2u;
    d2 -= 0x00010001u;

    for (;;) {
        /* 0x0C66E4 move.w $30(a7),d0 ; 0x0C66E8 moveq #0,d4 ;
         * 0x0C66EA bfins d1,d4{19:5} */
        d0 = rd16(m, sp + 0x0Cu);
        d4 = 0u;
        d4 = ea_bfins(d4, d1, 19u, 5u);

        for (;;) {
            /* 0x0C66EE bfins d0,d4{24:6} ; 0x0C66F2 move.l (a0)+,d5 ;
             * 0x0C66F4 eor.l d6,d5 ; 0x0C66F6 move.l d5,(a1,d4.w) ;
             * 0x0C66FA addq.w #$1,d0 ; 0x0C66FC dbra d2,$c66ee */
            d4 = ea_bfins(d4, d0, 24u, 6u);
            d5 = rd32(m, a0);
            a0 += 4u;
            d5 ^= d6;
            wr32(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d4, d5);
            d0 = (uint16_t)(d0 + 1u);
            if (!ea_dbra(&d2))
                break;
        }

        /* 0x0C6700 move.l d2,d0 ; 0x0C6702 swap d0 ; 0x0C6704 move.w d0,d2 */
        d0 = (d2 << 16) | (d2 >> 16);
        d2 = (d2 & 0xFFFF0000u) | (d0 & 0xFFFFu);

        /* 0x0C6706 addq.w #$1,d1 ; 0x0C6708 dbra d3,$c66e4 */
        d1 = (uint16_t)(d1 + 1u);
        {
            uint32_t d3r = (sv_d3 & 0xFFFF0000u) | d3;
            if (!ea_dbra(&d3r))
                break;
            d3 = (uint16_t)(d3r & 0xFFFFu);
        }
    }

    /* 0x0C670C movem.l (a7)+,d0-d6/a0-a1 ; 0x0C6710 rts */
    r->d[0] = sv_d0;
    r->d[1] = sv_d1;
    r->d[2] = sv_d2;
    r->d[3] = sv_d3;
    r->d[4] = sv_d4;
    r->d[5] = sv_d5;
    r->d[6] = sv_d6;
    r->a[0] = sv_a0;
    r->a[1] = sv_a1;
    r->a[7] = sp + 4u;
}

int Ea_0C9A9A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0, a0;

    /* 0x0C9A9A cmpi.w #$900,$1bac(a5) ; 0x0C9AA0 ble.w $c9bfa */
    if ((int16_t)rd16(m, a5 + 0x1BACu) <= 0x0900)
        goto done;

    /* 0x0C9AA4 tst.w $1c52(a5) ; 0x0C9AA8 bne.w $c9ba4 */
    if (rd16(m, a5 + 0x1C52u) != 0u) {
        /* ---- 0x0C9BA4: shuffle four ring entries into the 0x62A600 tilemap ---- */
        if ((int16_t)rd16(m, a5 + 0x1C52u) > 0)
            goto done;                                /* 0x0C9BA8 bgt.b $c9bfa */

        r->d[7] = (r->d[7] & 0xFFFF0000u) | 3u;       /* 0x0C9BAA moveq #$3,d7 */
        for (;;) {
            /* 0x0C9BAC move.w -$785e(a5),d0 ; 0x0C9BB0 add.w d0,d0 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)rd16(m, a5 - 0x785Eu);
            r->d[0] = (r->d[0] & 0xFFFF0000u)
                    | (uint32_t)(uint16_t)(r->d[0] & 0xFFFFu) << 0;
            r->d[0] = (r->d[0] & 0xFFFF0000u)
                    | (uint32_t)(uint16_t)(((r->d[0] & 0xFFFFu) * 2u) & 0xFFFFu);
            /* 0x0C9BB2 move.w $1c54(a5),d1 ; 0x0C9BB6 addq.w #$1,d1 */
            r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint32_t)rd16(m, a5 + 0x1C54u);
            r->d[1] = (r->d[1] & 0xFFFF0000u)
                    | (uint32_t)(uint16_t)(((r->d[1] & 0xFFFFu) + 1u) & 0xFFFFu);
            /* 0x0C9BB8 mulu.w d1,d0 ; 0x0C9BBA subq.w #$1,d1 ; 0x0C9BBC swap d0 */
            {
                uint32_t p = (uint32_t)(r->d[0] & 0xFFFFu) * (uint32_t)(r->d[1] & 0xFFFFu);

                r->d[1] = (r->d[1] & 0xFFFF0000u)
                        | (uint32_t)(uint16_t)(((r->d[1] & 0xFFFFu) - 1u) & 0xFFFFu);
                r->d[0] = (p << 16) | (p >> 16);
            }
            /* 0x0C9BBE movea.l #$63f000,a0 ; 0x0C9BC4 move.w (a0,d0.w*2),d2 ;
             * 0x0C9BC8 move.w (a0,d1.w*2),(a0,d0.w*2) ; 0x0C9BCE andi.w #$ff,d2 */
            a0 = 0x0063F000u;
            {
                uint32_t off0 = (uint32_t)(int32_t)(int16_t)(uint16_t)(r->d[0] & 0xFFFFu) * 2u;
                uint32_t off1 = (uint32_t)(int32_t)(int16_t)(uint16_t)(r->d[1] & 0xFFFFu) * 2u;
                uint16_t w = rd16(m, a0 + off1);

                r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint32_t)rd16(m, a0 + off0);
                wr16(m, a0 + off0, w);
                r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint32_t)(r->d[2] & 0xFFu);
            }
            /* 0x0C9BD2 movea.l #$62a600,a0 ;
             * 0x0C9BD8 tst.w -$7ec2(a5) ; 0x0C9BDC bne ; 0x0C9BDE adda.w #$30,a0 */
            a0 = 0x0062A600u;
            if (rd16(m, a5 - 0x7EC2u) == 0u)
                a0 += 0x30u;
            r->a[0] = a0;
            /* 0x0C9BE2 move.w #$803f,(a0,d2.w*2) */
            wr16(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)(r->d[2] & 0xFFFFu) * 2u, 0x803Fu);
            /* 0x0C9BE8 subq.w #$1,$1c54(a5) ; 0x0C9BEC bmi.b $c9bf4 */
            {
                uint16_t v = (uint16_t)(rd16(m, a5 + 0x1C54u) - 1u);

                wr16(m, a5 + 0x1C54u, v);
                if ((int16_t)v < 0) {
                    wr16(m, a5 + 0x1C52u, 0x0001u);   /* 0x0C9BF4 */
                    goto done;
                }
            }
            /* 0x0C9BEE dbra d7,$c9bac */
            if (!ea_dbra(&r->d[7]))
                break;
        }
        goto done;
    }

    /* ---- 0x0C9AAC: first frame ---- */
    /* 0x0C9AAC st.b $1c52(a5) */
    wr8(m, a5 + 0x1C52u, 0xFFu);

    /* 0x0C9AB0 move.w #$e7,d0 ; 0x0C9AB4 move.w d0,$1c54(a5) ;
     * 0x0C9AB8 movea.l #$63f000,a0 ; 0x0C9ABE move.w d0,(a0)+ ;
     * 0x0C9AC0 dbra d0,$c9abe */
    d0 = (r->d[0] & 0xFFFF0000u) | 0x00E7u;
    wr16(m, a5 + 0x1C54u, (uint16_t)d0);
    a0 = 0x0063F000u;
    for (;;) {
        wr16(m, a0, (uint16_t)d0);
        a0 += 2u;
        if (!ea_dbra(&d0))
            break;
    }
    r->a[0] = a0;
    r->d[0] = d0;                                    /* dbra leaves $ffff in D0.w */

    /* 0x0C9AC4..0x0C9ADA: 0x0C6712(0x616000, 0xffab, 0xffe2, 0x16, 0xf) */
    push_word(m, r, 0x000Fu);
    push_word(m, r, 0x0016u);
    push_word(m, r, 0xFFE2u);
    push_word(m, r, 0xFFABu);
    push_long(m, r, 0x00616000u);
    push_long(m, r, 0x0C9ADAu);
    s_C6712(m, r);
    r->a[7] += 12u;                                   /* 0x0C9ADE lea.l $c(a7),a7 */

    /* 0x0C9AE2..0x0C9AFA: 0x0C66BC(0xA0D4A, 0x616000, 0xffab, 0xfff4, 0x7e) */
    push_word(m, r, 0x007Eu);
    push_word(m, r, 0xFFF4u);
    push_word(m, r, 0xFFABu);
    push_long(m, r, 0x00616000u);
    push_long(m, r, 0x000A0D4Au);
    push_long(m, r, 0x0C9AFAu);
    s_C66BC(m, r);
    r->a[7] += 14u;                                   /* 0x0C9AFE lea.l $e(a7),a7 */

    /* 0x0C9B02..0x0C9B1A: 0x0C66BC(0xA0D4A, 0x616000, 0xffab, 0xfff1, 0x7e) */
    push_word(m, r, 0x007Eu);
    push_word(m, r, 0xFFF1u);
    push_word(m, r, 0xFFABu);
    push_long(m, r, 0x00616000u);
    push_long(m, r, 0x000A0D4Au);
    push_long(m, r, 0x0C9B1Au);
    s_C66BC(m, r);
    r->a[7] += 14u;

    /* 0x0C9B22..0x0C9B3A: 0x0C66BC(0x73AB6, 0x616000, 0xffac, 0xfff4, 0x7e) */
    push_word(m, r, 0x007Eu);
    push_word(m, r, 0xFFF4u);
    push_word(m, r, 0xFFACu);
    push_long(m, r, 0x00616000u);
    push_long(m, r, 0x00073AB6u);
    push_long(m, r, 0x0C9B3Au);
    s_C66BC(m, r);
    r->a[7] += 14u;

    /* 0x0C9B42..0x0C9B5A: 0x0C66BC(0x73AB6, 0x616000, 0xffac, 0xfff1, 0x7e) */
    push_word(m, r, 0x007Eu);
    push_word(m, r, 0xFFF1u);
    push_word(m, r, 0xFFACu);
    push_long(m, r, 0x00616000u);
    push_long(m, r, 0x00073AB6u);
    push_long(m, r, 0x0C9B5Au);
    s_C66BC(m, r);
    r->a[7] += 14u;

    /* 0x0C9B62..0x0C9B7A: 0x0C66BC(0xA0D82, 0x616000, 0xffc0, 0xfff4, 0x7e) */
    push_word(m, r, 0x007Eu);
    push_word(m, r, 0xFFF4u);
    push_word(m, r, 0xFFC0u);
    push_long(m, r, 0x00616000u);
    push_long(m, r, 0x000A0D82u);
    push_long(m, r, 0x0C9B7Au);
    s_C66BC(m, r);
    r->a[7] += 14u;

    /* 0x0C9B82..0x0C9B9A: 0x0C66BC(0xA0D82, 0x616000, 0xffc0, 0xfff1, 0x7e) */
    push_word(m, r, 0x007Eu);
    push_word(m, r, 0xFFF1u);
    push_word(m, r, 0xFFC0u);
    push_long(m, r, 0x00616000u);
    push_long(m, r, 0x000A0D82u);
    push_long(m, r, 0x0C9B9Au);
    s_C66BC(m, r);
    r->a[7] += 14u;

    r->a[0] = a0;

done:
    r->a[7] += 4u;                                    /* 0x0C9BA2 / 0x0C9BFA rts */
    return 0;
}
