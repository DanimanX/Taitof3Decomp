/* ROM 0x0CAE3E: stage-cue dispatcher. Once the script position A5+0x1BAC has
 * passed 0x2F0 (and again 0x7B8) it latches the A5+0x1C56 bits and queues the
 * 0x1D3/0x1D2/0x1C1 cues through the 0x380C selector lookup, the 0x342E /
 * 0x32CA record builders and the 0xC76EA ring-slot allocator. */
#include "ea_auto.h"

/* 0x003706: slope-corrected pitch byte from A5-0x7F2A, stored at
 * A5-0x7E18. D0 is preserved by the ROM (movem.l d0,-(a7)). */
static void s_3706(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = rd16(m, a5 - 0x7F2Au);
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
    r->a[7] += 4u;                                        /* 0x00374C rts */
}

/* 0x0032CA: build one 0x789 sound-DPRAM record for the record pointer
 * long[A5-0x7EB4][arg0] + 1 when the A5-0x7EAC gate byte for its id (byte 0
 * of the record, & 0x7F) is non-zero; arg2/arg3 are pitch bytes (a negative
 * one is replaced by the record's byte 2), arg1 is stored as the last
 * payload byte. D0/D1/A0-A2 come back from the movem save. */
static void s_32CA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1];
    uint32_t sv_a0 = r->a[0], sv_a1 = r->a[1], sv_a2 = r->a[2];
    uint32_t a0, a1, a2, d0;
    uint16_t d1;

    /* 0x0032CA movem.l d0-d1/a0-a2,-(a7) */
    r->a[7] = sp - 20u;
    wr32(m, sp - 20u, sv_d0);
    wr32(m, sp - 16u, sv_d1);
    wr32(m, sp - 12u, sv_a0);
    wr32(m, sp - 8u, sv_a1);
    wr32(m, sp - 4u, sv_a2);

    /* 0x0032CE move.w $18(a7),d0 ; 0x0032D2 movea.l -$7eb4(a5),a0 ;
     * 0x0032D6 movea.l (a0,d0.w*4),a0 ; 0x0032DA adda.w #$1,a0 */
    d0 = rd16(m, sp + 0x04u);
    a0 = rd32(m, rd32(m, a5 - 0x7EB4u)
                 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 4u) + 1u;

    /* 0x0032DE moveq #$0,d0 ; 0x0032E0 move.b (a0),d0 ; 0x0032E2 andi.w #$7f,d0 */
    d0 = (uint32_t)(rd8(m, a0) & 0x7Fu);

    /* 0x0032E6 lea.l -$7eac(a5),a1 ; 0x0032EA tst.b (a1,d0.w) ;
     * 0x0032EE beq.b $3368 */
    a1 = a5 - 0x7EACu;
    if (rd8(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0) != 0u) {
        /* 0x0032F0 lea.l $c00000.l,a1 ; 0x0032F6 move.w $480(a1),d1 ;
         * 0x0032FA lsr.w #$1,d1 */
        a1 = 0x00C00000u;
        d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);

        /* 0x0032FC tst.b $1d(a7) ; 0x003300 bpl.b $3308 ;
         * 0x003302 move.b $1(a0),$1d(a7) */
        if ((rd8(m, sp + 0x09u) & 0x80u) != 0u)
            wr8(m, sp + 0x09u, rd8(m, a0 + 1u));
        /* 0x003308 tst.b $1f(a7) ; 0x00330C bpl.b $3314 ;
         * 0x00330E move.b $1(a0),$1f(a7) */
        if ((rd8(m, sp + 0x0Bu) & 0x80u) != 0u)
            wr8(m, sp + 0x0Bu, rd8(m, a0 + 1u));

        /* 0x003314 clr.w -$7e1c(a5) ; 0x003318 clr.w -$7e1a(a5) ;
         * 0x00331C move.b $1d(a7),-$7e19(a5) ; 0x003322 bsr.w $3706 */
        wr16(m, a5 - 0x7E1Cu, 0u);
        wr16(m, a5 - 0x7E1Au, 0u);
        wr8(m, a5 - 0x7E19u, rd8(m, sp + 0x09u));
        push_long(m, r, 0x003326u);
        s_3706(m, r);
        /* 0x003326 move.b -$7e18(a5),$1d(a7) */
        wr8(m, sp + 0x09u, rd8(m, a5 - 0x7E18u));

        /* 0x00332C clr.w -$7e1c(a5) ; 0x003330 clr.w -$7e1a(a5) ;
         * 0x003334 move.b $1f(a7),-$7e19(a5) ; 0x00333A bsr.w $3706 */
        wr16(m, a5 - 0x7E1Cu, 0u);
        wr16(m, a5 - 0x7E1Au, 0u);
        wr8(m, a5 - 0x7E19u, rd8(m, sp + 0x0Bu));
        push_long(m, r, 0x00333Eu);
        s_3706(m, r);
        /* 0x00333E move.b -$7e18(a5),$1f(a7) */
        wr8(m, sp + 0x0Bu, rd8(m, a5 - 0x7E18u));

        /* 0x003344 lea.l -$7e2c(a5),a2 ; 0x003348..0x00335A build the record */
        a2 = a5 - 0x7E2Cu;
        wr16(m, a2, 0x0789u);
        a2 += 2u;
        wr8(m, a2, rd8(m, a0));
        a2 += 1u;
        wr8(m, a2, rd8(m, sp + 0x09u));
        a2 += 1u;
        wr8(m, a2, rd8(m, sp + 0x0Bu));
        a2 += 1u;
        wr8(m, a2, rd8(m, sp + 0x07u));
        a2 += 1u;
        wr8(m, a2, 0u);
        a2 += 1u;

        /* 0x00335E bsr.w $2e8c */
        r->d[1] = (sv_d1 & 0xFFFF0000u) | d1;
        r->a[1] = a1;
        r->a[2] = a2;
        push_long(m, r, 0x003362u);
        Ea_002E8C(m, r);

        /* 0x003362 add.w d1,d1 ; 0x003364 move.w d1,$480(a1) */
        d1 = (uint16_t)((r->d[1] & 0xFFFFu) * 2u);
        wr16(m, 0x00C00480u, d1);
    }

    /* 0x003368 movem.l (a7)+,d0-d1/a0-a2 ; 0x00336C rts */
    r->d[0] = sv_d0;
    r->d[1] = sv_d1;
    r->a[0] = sv_a0;
    r->a[1] = sv_a1;
    r->a[2] = sv_a2;
    r->a[7] = sp + 4u;
}

/* 0x00380C: A0 = 1 + long[0x7BC0][arg-1] (ROM record pointer, one past the
 * count byte) when arg-1 is below the word count at 0x8334, else A0 = 0.
 * D0 survives (move.l d0,-(a7) / move.l (a7)+,d0). */
static void s_380C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t idx = (uint16_t)(rd16(m, sp + 0x04u) - 1u);

    /* 0x003818 subq.w #$1,d0 ; 0x00381A cmp.w $8334.l,d0 ; 0x003820 bcc */
    if (idx < rd16(m, 0x8334u))
        r->a[0] = rd32(m, 0x7BC0u + (uint32_t)(int32_t)(int16_t)idx * 4u) + 1u;
    else
        r->a[0] = 0u;

    r->a[7] = sp + 4u;                                    /* 0x003832 rts */
}

/* 0x0C76EA: claim the next free word slot of the A5+0x1B1C ring (16 probes,
 * stride 4, mask 0x3C from A5+0x1CAC) and publish it at A5+0x1ADC[n] with
 * n = ++A5+0x1CAE. A0 is the slot (the ring base on failure); D0/D1/A1 are
 * restored by the movem, and the failure path then zeroes D0. Returns 1 when
 * the claim succeeded (the caller's beq tests the Z flag set by the final
 * move.l, which is set only by the failure path's moveq #0). */
static int s_C76EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t base = a5 + 0x1B1Cu;
    uint16_t d1 = rd16(m, a5 + 0x1CACu);
    unsigned n;

    for (n = 0u; n <= 0x0Fu; ++n) {                       /* 0x0C76EE moveq #$f,d0 */
        d1 = (uint16_t)((uint16_t)(d1 + 4u) & 0x003Cu);
        if (rd16(m, base + (uint32_t)(int32_t)(int16_t)d1) == 0u) {
            uint16_t cnt;

            wr16(m, a5 + 0x1CACu, d1);                    /* 0x0C7710 */
            wr16(m, a5 + 0x1CAEu, (uint16_t)(rd16(m, a5 + 0x1CAEu) + 1u));
            cnt = rd16(m, a5 + 0x1CAEu);
            r->a[0] = base + (uint32_t)(int32_t)(int16_t)d1;
            wr32(m, a5 + 0x1ADCu + (uint32_t)(int32_t)(int16_t)cnt * 4u, r->a[0]);
            r->a[7] = sp + 4u;                            /* 0x0C772C rts */
            return 1;
        }
        /* 0x0C7704 dbra d0,$c76f8 */
    }

    r->a[0] = base;                                       /* 0x0C76F0 lea */
    r->d[0] = 0u;                                         /* 0x0C770C moveq #$0,d0 */
    r->a[7] = sp + 4u;
    return 0;
}

/* move.b $1(a0),d7 ; ext.w d7 */
static uint32_t s_id_word(uint32_t d7, uint8_t b)
{
    return (d7 & 0xFFFF0000u) | (uint32_t)(uint16_t)(int16_t)(int8_t)b;
}

int Ea_0CAE3E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d7 = r->d[7];
    uint32_t a0;

    /* 0x0CAE3E tst.w $1c56(a5) ; 0x0CAE42 bmi.w $caefe */
    if ((int16_t)rd16(m, a5 + 0x1C56u) < 0)
        goto done;
    /* 0x0CAE46 cmpi.w #$2f0,$1bac(a5) ; 0x0CAE4C blt.w $caefe */
    if ((int16_t)rd16(m, a5 + 0x1BACu) < 0x02F0)
        goto done;

    /* 0x0CAE50 bset.b #$7,$1c56(a5) */
    wr8(m, a5 + 0x1C56u, (uint8_t)(rd8(m, a5 + 0x1C56u) | 0x80u));

    /* 0x0CAE56 move.w #$1d3,-(a7) ; 0x0CAE5A jsr $380c ; 0x0CAE60 addq.w #$2,a7 */
    push_word(m, r, 0x01D3u);
    push_long(m, r, 0x0CAE60u);
    s_380C(m, r);
    r->a[7] += 2u;

    /* 0x0CAE62 move.b $1(a0),d7 ; 0x0CAE66 ext.w d7 */
    d7 = s_id_word(d7, rd8(m, r->a[0] + 1u));
    r->d[7] = d7;

    /* 0x0CAE68 move.w d7,-(a7) ; 0x0CAE6A move.w #$1d3,-(a7) ;
     * 0x0CAE6E jsr $342e ; 0x0CAE74 addq.l #$4,a7 */
    push_word(m, r, (uint16_t)d7);
    push_word(m, r, 0x01D3u);
    push_long(m, r, 0x0CAE74u);
    Ea_00342E(m, r);
    r->a[7] += 4u;

    /* 0x0CAE76 bsr.w $c76ea ; 0x0CAE7A beq.b $cae86 */
    push_long(m, r, 0x0CAE7Au);                          /* 0x0CAE76 bsr.w $c76ea */
    if (s_C76EA(m, r)) {
        a0 = r->a[0];
        wr16(m, a0 + 2u, 0x01D3u);                        /* 0x0CAE7C */
        wr16(m, a0, 0x0078u);                             /* 0x0CAE82 */
    }

    /* 0x0CAE86 tst.w $1c38(a5) ; 0x0CAE8A bne.b $caec6 */
    if (rd16(m, a5 + 0x1C38u) == 0u) {
        /* 0x0CAE8C move.w #$1d2,-(a7) ; jsr $380c ; addq.w #$2,a7 */
        push_word(m, r, 0x01D2u);
        push_long(m, r, 0x0CAE96u);
        s_380C(m, r);
        r->a[7] += 2u;

        d7 = s_id_word(d7, rd8(m, r->a[0] + 1u));         /* 0x0CAE98/0x0CAE9C */
        r->d[7] = d7;

        /* 0x0CAE9E push #0 ; 0x0CAEA2 push d7 ; 0x0CAEA4 push #$35 ;
         * 0x0CAEA8 push #$1d2 ; 0x0CAEAC jsr $32ca ; 0x0CAEB2 addq.l #$8,a7 */
        push_word(m, r, 0x0000u);
        push_word(m, r, (uint16_t)d7);
        push_word(m, r, 0x0035u);
        push_word(m, r, 0x01D2u);
        push_long(m, r, 0x0CAEB2u);
        s_32CA(m, r);
        r->a[7] += 8u;

        push_long(m, r, 0x0CAEB8u);                          /* 0x0CAEB4 bsr.w $c76ea */
    if (s_C76EA(m, r)) {                             /* 0x0CAEB4 beq */
            a0 = r->a[0];
            wr16(m, a0 + 2u, 0x01D2u);                    /* 0x0CAEBA */
            wr16(m, a0, 0xFF4Cu);                         /* 0x0CAEC0 */
        }
    } else {
        /* 0x0CAEC6 move.w #$1c1,-(a7) ; jsr $380c ; addq.w #$2,a7 */
        push_word(m, r, 0x01C1u);
        push_long(m, r, 0x0CAED0u);
        s_380C(m, r);
        r->a[7] += 2u;

        d7 = s_id_word(d7, rd8(m, r->a[0] + 1u));         /* 0x0CAED2/0x0CAED6 */
        r->d[7] = d7;

        /* 0x0CAED8 push #0 ; push d7 ; push #$35 ; push #$1c1 ;
         * 0x0CAEE6 jsr $32ca ; 0x0CAEEC addq.l #$8,a7 */
        push_word(m, r, 0x0000u);
        push_word(m, r, (uint16_t)d7);
        push_word(m, r, 0x0035u);
        push_word(m, r, 0x01C1u);
        push_long(m, r, 0x0CAEECu);
        s_32CA(m, r);
        r->a[7] += 8u;

        push_long(m, r, 0x0CAEF2u);                          /* 0x0CAEEE bsr.w $c76ea */
    if (s_C76EA(m, r)) {                             /* 0x0CAEEE beq */
            a0 = r->a[0];
            wr16(m, a0 + 2u, 0x01C1u);                    /* 0x0CAEF4 */
            wr16(m, a0, 0xFF4Cu);                         /* 0x0CAEFA */
        }
    }

    /* 0x0CAEFE btst.b #$6,$1c56(a5) ; 0x0CAF04 bne.w $cafb0 */
    if ((rd8(m, a5 + 0x1C56u) & 0x40u) != 0u)
        goto done;
    /* 0x0CAF08 cmpi.w #$7b8,$1bac(a5) ; 0x0CAF0E blt.w $cafb0 */
    if ((int16_t)rd16(m, a5 + 0x1BACu) < 0x07B8)
        goto done;

    /* 0x0CAF12 bset.b #$6,$1c56(a5) */
    wr8(m, a5 + 0x1C56u, (uint8_t)(rd8(m, a5 + 0x1C56u) | 0x40u));

    /* 0x0CAF18 move.w #$1d3,-(a7) ; jsr $380c ; addq.w #$2,a7 */
    push_word(m, r, 0x01D3u);
    push_long(m, r, 0x0CAF22u);
    s_380C(m, r);
    r->a[7] += 2u;

    d7 = s_id_word(d7, rd8(m, r->a[0] + 1u));             /* 0x0CAF24/0x0CAF28 */
    r->d[7] = d7;

    /* 0x0CAF2A push #0 ; push d7 ; push #$35 ; push #$1d3 ;
     * 0x0CAF38 jsr $32ca ; 0x0CAF3E addq.l #$8,a7 */
    push_word(m, r, 0x0000u);
    push_word(m, r, (uint16_t)d7);
    push_word(m, r, 0x0035u);
    push_word(m, r, 0x01D3u);
    push_long(m, r, 0x0CAF3Eu);
    s_32CA(m, r);
    r->a[7] += 8u;

    push_long(m, r, 0x0CAF44u);                          /* 0x0CAF40 bsr.w $c76ea */
    if (s_C76EA(m, r)) {                                 /* 0x0CAF40 beq */
        a0 = r->a[0];
        wr16(m, a0 + 2u, 0x01D3u);                        /* 0x0CAF46 */
        wr16(m, a0, 0xFF4Cu);                             /* 0x0CAF4C */
    }

    /* 0x0CAF50 move.w #$1d2,-(a7) ; jsr $380c ; addq.w #$2,a7 */
    push_word(m, r, 0x01D2u);
    push_long(m, r, 0x0CAF5Au);
    s_380C(m, r);
    r->a[7] += 2u;

    d7 = s_id_word(d7, rd8(m, r->a[0] + 1u));             /* 0x0CAF5C/0x0CAF60 */
    r->d[7] = d7;

    /* 0x0CAF62 move.w d7,-(a7) ; 0x0CAF64 move.w #$1d2,-(a7) ;
     * 0x0CAF68 jsr $342e ; 0x0CAF6E addq.l #$4,a7 */
    push_word(m, r, (uint16_t)d7);
    push_word(m, r, 0x01D2u);
    push_long(m, r, 0x0CAF6Eu);
    Ea_00342E(m, r);
    r->a[7] += 4u;

    push_long(m, r, 0x0CAF74u);                          /* 0x0CAF70 bsr.w $c76ea */
    if (s_C76EA(m, r)) {                                 /* 0x0CAF70 beq */
        a0 = r->a[0];
        wr16(m, a0 + 2u, 0x01D2u);                        /* 0x0CAF76 */
        wr16(m, a0, 0x012Cu);                             /* 0x0CAF7C */
    }

    push_long(m, r, 0x0CAF84u);                          /* 0x0CAF80 bsr.w $c76ea */
    if (s_C76EA(m, r)) {                                 /* 0x0CAF80 beq */
        a0 = r->a[0];
        wr16(m, a0 + 2u, 0x0063u);                        /* 0x0CAF86 */
        wr16(m, a0, 0x01C2u);                             /* 0x0CAF8C */
    }

    push_long(m, r, 0x0CAF94u);                          /* 0x0CAF90 bsr.w $c76ea */
    if (s_C76EA(m, r)) {                                 /* 0x0CAF90 beq */
        a0 = r->a[0];
        wr16(m, a0 + 2u, 0x00A1u);                        /* 0x0CAF96 */
        wr16(m, a0, 0x01E0u);                             /* 0x0CAF9C */
    }

    push_long(m, r, 0x0CAFA0u);                          /* 0x0CAFA0 bsr.w $c76ea */
    if (s_C76EA(m, r)) {                                 /* 0x0CAFA0 beq */
        a0 = r->a[0];
        wr16(m, a0 + 2u, 0x0064u);                        /* 0x0CAFA6 */
        wr16(m, a0, 0x024Cu);                             /* 0x0CAFAC */
    }

done:
    r->a[7] += 4u;                                        /* 0x0CAFB0 rts */
    return 0;
}
