/* ROM 0x0C98CC: stage-based one-shot spawner. Once the stage clock at
 * A5+0x1BAC passes 0x900, take the first free slot out of the 16-entry table
 * at A5+0x1B1C (0x0C76EA), arm it with 0x1CD / 0xFF88 and queue the sprite
 * packet for record 0x1CD (0x380C then 0x32CA). Bump the A5+0x1C6C counter,
 * set the two "busy" bytes when it reaches 0x78, and clear A5+0x9E8 once the
 * clock passes 0x9A0. */
#include "ea_auto.h"

/* 0x003706: fold the byte at A5-0x7E19 towards the 0x20 reference using the
 * scale at A5-0x7E1A and store the 7-bit result at A5-0x7E18. D0 is saved. */
static void s_3706(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = 0u;

    d0 = set_word(d0, rd16(m, a5 - 0x7F2Au));      /* 0x00370A moveq #$0,d0 ; move.w -$7f2a(a5),d0 */
    if (rd16(m, a5 - 0x7E1Cu) != 0u) {             /* 0x003710 tst.w -$7e1c(a5) ; beq.b $3728 */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 0x20u)); /* 0x003716 subi.w #$20,d0 */
        if ((int16_t)(uint16_t)d0 >= 0) {          /* 0x00371A bge.b $373c */
            d0 = set_word(d0, rd16(m, a5 - 0x7E1Au)); /* 0x00373C move.w -$7e1a(a5),d0 */
        } else {
            /* 0x00371C muls.w -$7e1a(a5),d0 : 16x16 -> 32-bit signed */
            d0 = (uint32_t)((int32_t)(int16_t)(uint16_t)d0 *
                            (int32_t)(int16_t)rd16(m, a5 - 0x7E1Au));
            d0 = set_word(d0, (uint16_t)((int16_t)(uint16_t)d0 >> 8)); /* 0x003720 asr.w #$8,d0 */
            d0 = set_word(d0, (uint16_t)((uint16_t)d0 +
                                         rd16(m, a5 - 0x7E1Au)));      /* 0x003722 */
        }
    } else {
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 0x20u)); /* 0x003728 subi.w #$20,d0 */
        if ((int16_t)(uint16_t)d0 <= 0) {          /* 0x00372C ble.b $373c */
            d0 = set_word(d0, rd16(m, a5 - 0x7E1Au)); /* 0x00373C */
        } else {
            /* 0x00372E muls.w -$7e1a(a5),d0 */
            d0 = (uint32_t)((int32_t)(int16_t)(uint16_t)d0 *
                            (int32_t)(int16_t)rd16(m, a5 - 0x7E1Au));
            d0 = set_word(d0, (uint16_t)((int16_t)(uint16_t)d0 >> 8)); /* 0x003732 asr.w #$8,d0 */
            d0 = set_word(d0, (uint16_t)(-(uint16_t)d0));              /* 0x003734 neg.w d0 */
            d0 = set_word(d0, (uint16_t)((uint16_t)d0 +
                                         rd16(m, a5 - 0x7E1Au)));      /* 0x003736 */
        }
    }
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 & 0x007Fu)); /* 0x003740 andi.b #$7f,d0 */
    wr8(m, a5 - 0x7E18u, (uint8_t)d0);             /* 0x003744 move.b d0,-$7e18(a5) */
    /* 0x003748 movem.l (a7)+,d0 : D0 restored */
}

/* 0x0032CA: build the 6-byte record 0x789 in the A5-0x7E2C staging block for
 * object (18,SP) and hand it to 0x002E8C. Byte (1d,SP) and byte (1f,SP) are the
 * two angles: a negative byte is replaced by the object byte at +1, folded by
 * 0x003706 and written back; byte (1b,SP) is copied verbatim. */
static void s_32ca(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t s = r->a[7];                          /* SP on entry (return address) */
    uint32_t a0, a2;
    uint16_t d1;
    uint8_t b1b, b1d, b1f;
    /* 0x0032CA movem.l d0-d1/a0-a2,-(sp) : all of them come back */
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1];
    uint32_t sv_a0 = r->a[0], sv_a1 = r->a[1], sv_a2 = r->a[2];

    /* 0x0032CE move.w $18(a7),d0 ; 0x0032D2 movea.l -$7eb4(a5),a0 ;
     * 0x0032D6 movea.l (a0,d0.w*4),a0 ; 0x0032DA adda.w #$1,a0 */
    a0 = rd32(m, a5 - 0x7EB4u);
    a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)rd16(m, s + 4u) * 4u);
    a0 += 1u;
    /* 0x0032DE moveq #$0,d0 ; 0x0032E0 move.b (a0),d0 ; 0x0032E2 andi.w #$7f,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(rd8(m, a0) & 0x7Fu));
    /* 0x0032E6 lea.l -$7eac(a5),a1 ; 0x0032EA tst.b (a1,d0.w) ; beq.b $3368 */
    if (rd8(m, a5 - 0x7EACu + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]) == 0u)
        goto done;

    /* 0x0032F0 lea.l $c00000.l,a1 ; 0x0032F6 move.w $480(a1),d1 ; lsr.w #$1,d1 */
    r->a[1] = 0x00C00000u;
    d1 = (uint16_t)(rd16(m, 0x00C00480u) >> 1);
    r->d[1] = set_word(r->d[1], d1);

    b1d = rd8(m, s + 9u);                          /* 0x0032FC tst.b $1d(a7) */
    if ((int8_t)b1d < 0)                           /* 0x003300 bpl.b $3308 */
        b1d = rd8(m, a0 + 1u);                     /* 0x003302 move.b $1(a0),$1d(a7) */
    b1f = rd8(m, s + 11u);                         /* 0x003308 tst.b $1f(a7) */
    if ((int8_t)b1f < 0)                           /* 0x00330C bpl.b $3314 */
        b1f = rd8(m, a0 + 1u);                     /* 0x00330E move.b $1(a0),$1f(a7) */
    b1b = rd8(m, s + 7u);                          /* 0x003356 move.b $1b(a7),(a2)+ */

    wr16(m, a5 - 0x7E1Cu, 0u);                     /* 0x003314 clr.w -$7e1c(a5) */
    wr16(m, a5 - 0x7E1Au, 0u);                     /* 0x003318 clr.w -$7e1a(a5) */
    wr8(m, a5 - 0x7E19u, b1d);                     /* 0x00331C */
    s_3706(m, r);                                  /* 0x003322 bsr.w $3706 */
    b1d = rd8(m, a5 - 0x7E18u);                    /* 0x003326 */
    wr16(m, a5 - 0x7E1Cu, 0u);                     /* 0x00332C */
    wr16(m, a5 - 0x7E1Au, 0u);                     /* 0x003330 */
    wr8(m, a5 - 0x7E19u, b1f);                     /* 0x003334 */
    s_3706(m, r);                                  /* 0x00333A bsr.w $3706 */
    b1f = rd8(m, a5 - 0x7E18u);                    /* 0x00333E */

    a2 = a5 - 0x7E2Cu;                             /* 0x003344 lea.l -$7e2c(a5),a2 */
    wr16(m, a2, 0x0789u); a2 += 2u;                /* 0x003348 move.w #$789,(a2)+ */
    wr8(m, a2, rd8(m, a0)); a2 += 1u;              /* 0x00334C move.b (a0),(a2)+ */
    wr8(m, a2, b1d); a2 += 1u;                     /* 0x00334E */
    wr8(m, a2, b1f); a2 += 1u;                     /* 0x003352 */
    wr8(m, a2, b1b); a2 += 1u;                     /* 0x003356 */
    wr8(m, a2, 0x00u); a2 += 1u;                   /* 0x00335A move.b #$0,(a2)+ */
    r->a[2] = a2;
    push_long(m, r, 0x003362u);                    /* 0x00335E bsr.w $2e8c */
    (void)Ea_002E8C(m, r);
    d1 = (uint16_t)((uint16_t)d1 + (uint16_t)d1); /* 0x003362 add.w d1,d1 */
    r->d[1] = set_word(r->d[1], d1);
    wr16(m, 0x00C00480u, d1);                      /* 0x003364 move.w d1,$480(a1) */

done:
    r->d[0] = sv_d0;                               /* 0x003368 movem.l (sp)+ */
    r->d[1] = sv_d1;
    r->a[0] = sv_a0;
    r->a[1] = sv_a1;
    r->a[2] = sv_a2;
    r->a[7] = s + 4u;                              /* 0x00336C rts */
}

/* 0x00380C: A0 = one past the ROM record pointer for id (SP+4). */
static void s_380c(const f3mem_t *m, f3regs_t *r)
{
    uint32_t s = r->a[7];
    uint32_t sv_d0 = r->d[0];
    uint16_t d0 = (uint16_t)(rd16(m, s + 4u) - 1u); /* 0x003814 move.w $8(a7),d0 ; 0x003818 subq.w #$1,d0 */

    if ((uint16_t)d0 >= rd16(m, 0x00008334u))       /* 0x00381A cmp.w $8334.l,d0 ; bcc.b $382a */
        r->a[0] = 0u;                               /* 0x00382A movea.l #$0,a0 */
    else
        r->a[0] = rd32(m, 0x00007BC0u +
                       (uint32_t)(int32_t)(int16_t)d0 * 4u) + 1u; /* 0x003822/0x003826 */
    r->d[0] = sv_d0;                                /* 0x003830 move.l (a7)+,d0 */
    r->a[7] = s + 4u;                               /* 0x003832 rts */
}

/* 0x0C76EA: take the next free word slot of the 16-entry table at A5+0x1B1C
 * (stride 4, wrapping through A5+0x1CAC), record it at A5+0x1ADC[counter++].
 * A0 = the slot, D0 = 0 when the table is full. Z is left for the caller:
 * set on the full path and when the counter wraps to 0. */
static int s_c76ea(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 + 0x1B1Cu;                    /* 0x0C76F0 lea.l $1b1c(a5),a0 */
    uint16_t d1 = 0u;
    int i, zf;
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_a1 = r->a[1]; /* movem.l d0-d1/a1 */

    for (i = 0x0F; i >= 0; --i) {                  /* 0x0C76EE moveq #$f,d0 ; dbra d0 */
        d1 = (uint16_t)(rd16(m, a5 + 0x1CACu) + 4u); /* 0x0C76F4/0x0C76F8 */
        d1 = (uint16_t)(d1 & 0x003Cu);             /* 0x0C76FA andi.w #$3c,d1 */
        if (rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d1) == 0u) /* 0x0C76FE tst.w (a0,d1.w) */
            break;
    }
    if (i < 0) {                                   /* 0x0C7708 fallthrough: table full */
        r->d[0] = sv_d0;                           /* 0x0C7708 movem.l (a7)+,d0-d1/a1 */
        r->d[1] = sv_d1;
        r->a[1] = sv_a1;
        r->d[0] = 0u;                              /* 0x0C770C moveq #$0,d0 (Z set) */
        return 1;
    }
    wr16(m, a5 + 0x1CACu, d1);                     /* 0x0C7710 move.w d1,$1cac(a5) */
    r->a[0] = a0 + (uint32_t)(int32_t)(int16_t)d1;  /* 0x0C7714 lea.l (a0,d1.w),a0 */
    wr16(m, a5 + 0x1CAEu, (uint16_t)(rd16(m, a5 + 0x1CAEu) + 1u)); /* 0x0C7718 */
    {
        uint16_t c = rd16(m, a5 + 0x1CAEu);
        r->d[0] = set_word(r->d[0], c);            /* 0x0C771C move.w $1cae(a5),d0 */
        wr32(m, a5 + 0x1ADCu +
             (uint32_t)(int32_t)(int16_t)c * 4u, r->a[0]); /* 0x0C7724 */
        zf = (c == 0u);
    }
    r->d[0] = sv_d0;                               /* 0x0C7728 movem.l (a7)+,d0-d1/a1 */
    r->d[1] = sv_d1;
    r->a[1] = sv_a1;
    return zf;
}

int Ea_0C98CC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t v;

    v = rd16(m, a5 + 0x1BACu);                     /* 0x0C98CC cmpi.w #$900,$1bac(a5) */
    if ((int16_t)v <= (int16_t)0x0900) {           /* 0x0C98D2 ble.w $c9938 */
        r->a[7] = sp + 4u;
        return 0;
    }

    if (rd16(m, a5 + 0x1C6Cu) == 0u) {             /* 0x0C98D6 tst.w $1c6c(a5) ; bne.b $c9914 */
        if (s_c76ea(m, r) == 0) {                  /* 0x0C98DC bsr.w $c76ea ; beq.b $c98ec */
            wr16(m, r->a[0] + 2u, 0x01CDu);        /* 0x0C98E2 move.w #$1cd,$2(a0) */
            wr16(m, r->a[0], 0xFF88u);             /* 0x0C98E8 move.w #$ff88,(a0) */
        }
        push_word(m, r, 0x01CDu);                  /* 0x0C98EC move.w #$1cd,-(a7) */
        push_long(m, r, 0x0C98F6u);                /* 0x0C98F0 jsr $380c.l */
        s_380c(m, r);
        r->a[7] += 2u;                             /* 0x0C98F6 addq.w #$2,a7 */
        r->d[7] = set_word(r->d[7], (uint16_t)(int16_t)(int8_t)rd8(m, r->a[0] + 1u)); /* 0x0C98F8 move.b $1(a0),d7 ; ext.w d7 */

        push_word(m, r, 0x0000u);                  /* 0x0C98FE move.w #$0,-(a7) */
        push_word(m, r, (uint16_t)r->d[7]);        /* 0x0C9902 move.w d7,-(a7) */
        push_word(m, r, 0x0035u);                  /* 0x0C9904 move.w #$35,-(a7) */
        push_word(m, r, 0x01CDu);                  /* 0x0C9908 move.w #$1cd,-(a7) */
        push_long(m, r, 0x0C9912u);                /* 0x0C990C jsr $32ca.l */
        s_32ca(m, r);
        r->a[7] += 8u;                             /* 0x0C9912 addq.l #$8,a7 */
    }

    wr16(m, a5 + 0x1C6Cu, (uint16_t)(rd16(m, a5 + 0x1C6Cu) + 1u)); /* 0x0C9914 */
    if (rd16(m, a5 + 0x1C6Cu) == 0x0078u)          /* 0x0C9918 cmpi.w #$78 ; bne.b $c9924 */
        wr8(m, a5 + 0x34FAu, 0xFFu);               /* 0x0C9920 st.b $34fa(a5) */
    wr8(m, a5 + 0x0008u, 0xFFu);                   /* 0x0C9924 st.b $8(a5) */
    wr8(m, a5 + 0x08E4u, 0xFFu);                   /* 0x0C9928 st.b $8e4(a5) */
    if ((int16_t)rd16(m, a5 + 0x1BACu) >= (int16_t)0x09A0) /* 0x0C992C cmpi.w #$9a0 ; blt.b */
        wr16(m, a5 + 0x09E8u, 0u);                 /* 0x0C9934 clr.w $9e8(a5) */

    r->a[7] = sp + 4u;                             /* 0x0C9938 rts */
    return 0;
}
