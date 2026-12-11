/* ROM 0x065A50: initialize and tick scripted ground/air enemy (table 0x065AF2 + 0x04B736) */
#include "gl_auto.h"

static uint32_t divs_w_02A118(uint32_t dividend, int16_t divisor)
{
    int32_t num = (int32_t)dividend;
    int32_t q, rem;

    if (divisor == 0 || (num == (-0x7FFFFFFF - 1) && divisor == -1)) {
        return dividend;
    }
    q = num / (int32_t)divisor;
    if (q < -32768 || q > 32767) {
        return dividend;
    }
    rem = num % (int32_t)divisor;
    return (((uint32_t)(uint16_t)(int16_t)rem) << 16) | (uint16_t)(int16_t)q;
}

/* ROM 0x02A118: project (D0, D1) through layer-0 camera at A5-0x4300 -> screen (D0.w, D1.w) and depth D4.b */
static void sub_02A118(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int16_t d2w = (int16_t)rd16(m, a5 - 0x42FCu);  /* 0x02A118 move.w -$42fc(a5),d2 */

    r->d[2] = set_word(r->d[2], (uint16_t)d2w);
    r->d[0] = divs_w_02A118(r->d[0], d2w);         /* 0x02A11C divs.w d2,d0 */
    r->d[1] -= rd32(m, a5 - 0x4300u);              /* 0x02A11E sub.l -$4300(a5),d1 */
    r->d[1] = divs_w_02A118(r->d[1], d2w);         /* 0x02A122 divs.w d2,d1 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u)
            | rd8(m, 0x0002EE74u + (uint32_t)(int32_t)d2w); /* 0x02A124 move.b $4d4e(pc,d2.w),d4 */
    r->a[7] += 4u;                                 /* 0x02A12A rts */
}

/* ROM 0x04B736: step script pointer A4+$14C and dispatch command word (0=Gl_04B766, 1=rts, 2=despawn, 3=jump) */
static int sub_04B736(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = rd32(m, a4 + 0x14Cu);            /* 0x04B736 movea.l $14c(a4),a0 */
    uint16_t d0w;

    for (;;) {
        d0w = rd16(m, a0);                         /* 0x04B73A move.w (a0)+,d0 */
        a0 += 2u;
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, a4 + 0x142u, d0w);                 /* 0x04B73C move.w d0,$142(a4) */
        r->a[0] = a0;

        switch (d0w) {                             /* 0x04B740 jmp ([$4b746,pc,d0.w*4]) */
        case 0:
            return Gl_04B766(m, r);                /* 0x04B766 (pops return addr at its rts) */
        case 1:
            r->a[7] += 4u;                         /* 0x04B764 rts */
            return 0;
        case 2:
            r->a[0] = a4 + 0x3Cu;                  /* 0x04B75A jsr $30880.l (no capture reaches it yet, not counted) */
            push_long(m, r, 0x0004B760u);
            Gl_030884(m, r);
            wr16(m, a4, 0u);                       /* 0x04B760 clr.w (a4) */
            r->a[7] += 8u;                         /* 0x04B762 addq.w #$4,a7 ; 0x04B764 rts */
            return 1;
        case 3:
            a0 = rd32(m, a0);                      /* 0x04B756 movea.l (a0),a0 ; bra $4b73a */
            break;
        default:
            return -1;
        }
    }
}

int Gl_065A50(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t d0w;
    uint8_t b;
    uint32_t a0;

    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x065A50 movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = rd32(m, a4 + 0x40u);                 /* 0x065A56 move.l $40(a4),d3 */
    wr32(m, a4 + 0x70u, r->d[0]);                  /* 0x065A5A movem.l d0-d3,$70(a4) */
    wr32(m, a4 + 0x74u, r->d[1]);
    wr32(m, a4 + 0x78u, r->d[2]);
    wr32(m, a4 + 0x7Cu, r->d[3]);

    b = rd8(m, a4 + 0x41u);                        /* 0x065A60 move.b $41(a4),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    b &= 0xF0u;                                    /* 0x065A64 andi.b #$f0,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    if (b != 0u) {                                 /* 0x065A68 beq $65a78 */
        uint8_t rng = rd8(m, a5 - 0x7F0Au) & 7u;   /* 0x065A6A..0x065A6E */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rng;
        if (rng != 0u) {                           /* 0x065A72 beq $65a78 */
            wr8(m, a4 + 0x40u, 0u);                /* 0x065A74 clr.b $40(a4) */
        }
    }

    wr16(m, a4 + 0x46u, 0x0020u);                  /* 0x065A78 move.w #$20,$46(a4) */
    if (rd8(m, a4 + 0x40u) != 0u) {                /* 0x065A7E tst.b $40(a4) ; beq $65a8a */
        wr16(m, a4 + 0x46u, 0x003Eu);              /* 0x065A84 move.w #$3e,$46(a4) */
    }
    wr16(m, a4 + 0x36u, 0x00DFu);                  /* 0x065A8A move.w #$df,$36(a4) */
    wr16(m, a4 + 0x3Au, 0xFFFFu);                  /* 0x065A90 move.w #$ffff,$3a(a4) */

    r->d[0] = rd32(m, a4 + 0x0Cu);                 /* 0x065A96 move.l $c(a4),d0 */
    wr32(m, a4 + 0x14u, r->d[0]);                  /* 0x065A9A move.l d0,$14(a4) */
    r->d[0] -= rd32(m, a5 - 0x2964u);              /* 0x065A9E sub.l -$2964(a5),d0 */
    wr32(m, a4 + 0x0Cu, r->d[0]);                  /* 0x065AA2 move.l d0,$c(a4) */

    d0w = rd16(m, a4 + 0x42u) & 0xFF00u;           /* 0x065AA6..0x065AAA */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a4 + 0x38u, d0w);                      /* 0x065AAE move.w d0,$38(a4) */

    r->d[0] = (uint32_t)rd8(m, a4 + 0x43u);        /* 0x065AB2 moveq #$0,d0 ; 0x065AB4 move.b $43(a4),d0 */
    wr32(m, a4 + 0x14Cu, rd32(m, 0x00065AF2u + ((uint32_t)(int16_t)(uint16_t)r->d[0] << 2))); /* 0x065AB8 */
    wr16(m, a4 + 0x144u, 0u);                      /* 0x065AC0 clr.w $144(a4) */
    wr16(m, a4 + 0x148u, 0u);                      /* 0x065AC4 clr.w $148(a4) */

    b = rd8(m, a4 + 0x41u);                        /* 0x065AC8 move.b $41(a4),d0 */
    b &= 0x0Fu;                                    /* 0x065ACC andi.b #$f,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    wr8(m, a4 + 0x41u, rd8(m, a4 + 0x41u) & 0xF0u); /* 0x065AD0 andi.b #$f0,$41(a4) */
    a0 = rd32(m, 0x00065AE2u + ((uint32_t)(int16_t)(uint16_t)r->d[0] << 2)); /* 0x065AD6 */
    r->a[0] = a0;
    wr32(m, a4 + 0x04u, a0);                       /* 0x065ADC move.l a0,$4(a4) */

    /* 0x065AE0 jmp (a0) */
    switch (a0) {
    case 0x00065B3Eu:
L_065B3E:
        wr32(m, a4 + 0x04u, 0x00065B64u);          /* 0x065B3E move.l #$65b64,$4(a4) */
        d0w = (uint16_t)(((rd16(m, a5 - 0x5CF0u) + 2u) >> 3) + 2u); /* 0x065B46..0x065B4E */
        wr16(m, a4 + 0x62u, d0w);                  /* 0x065B50 move.w d0,$62(a4) */
        d0w = (uint16_t)((-(int16_t)(rd16(m, a5 - 0x5CF0u) >> 1)) + 0x44); /* 0x065B54..0x065B5C */
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, a4 + 0x60u, d0w);                  /* 0x065B60 move.w d0,$60(a4) */
        /* 0x065B64 */
        {
            int16_t c60 = (int16_t)(rd16(m, a4 + 0x60u) - 1u); /* 0x065B64 subq.w #$1,$60(a4) */
            wr16(m, a4 + 0x60u, (uint16_t)c60);
            if (c60 < 0) {                         /* 0x065B68 bpl $65d28 */
                int16_t c62 = (int16_t)(rd16(m, a4 + 0x62u) - 1u); /* 0x065B6C subq.w #$1,$62(a4) */
                wr16(m, a4 + 0x62u, (uint16_t)c62);
                if (c62 < 0) {                     /* 0x065B70 bmi $65b3e */
                    goto L_065B3E;
                }
                d0w = (uint16_t)((-(int16_t)((uint16_t)(rd16(m, a5 - 0x5CF0u) + 2u) >> 2)) + 8);
                r->d[0] = set_word(r->d[0], d0w);
                wr16(m, a4 + 0x60u, d0w);          /* 0x065B80 move.w d0,$60(a4) */
                goto L_065CAE;                     /* 0x065B84 bra $65cae */
            }
        }
        break;

    case 0x00065B88u:
L_065B88:
        {
            int rc;
            push_long(m, r, 0x00065B8Eu);          /* 0x065B88 jsr $4b736.l */
            rc = sub_04B736(m, r);
            if (rc < 0) {
                return -1;
            }
            if (rc > 0) {
                return 0;
            }
        }
        if (rd16(m, a4 + 0x142u) != 0u) {          /* 0x065B8E tst.w $142(a4) ; bne $65b3e */
            goto L_065B3E;
        }
        wr32(m, a4 + 0x04u, 0x00065BBAu);          /* 0x065B94 move.l #$65bba,$4(a4) */
        d0w = (uint16_t)(((rd16(m, a5 - 0x5CF0u) + 2u) >> 3) + 1u); /* 0x065B9C..0x065BA4 */
        wr16(m, a4 + 0x62u, d0w);                  /* 0x065BA6 move.w d0,$62(a4) */
        d0w = (uint16_t)((-(int16_t)((uint16_t)(rd16(m, a5 - 0x5CF0u) + 2u) >> 2)) + 5);
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, a4 + 0x60u, d0w);                  /* 0x065BB6 move.w d0,$60(a4) */

        /* 0x065BBA */
        b = rd8(m, a4 + 0x158u);                   /* 0x065BBA move.b $158(a4),d2 */
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | b;
        if (b != rd8(m, a4 + 0x38u)) {             /* 0x065BBE cmp.b $38(a4),d2 ; beq $65bd8 */
            r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x38u)); /* 0x065BC4 */
            r->d[1] = set_word(r->d[1], 0x0400u);  /* 0x065BC8 */
            push_long(m, r, 0x00065BD2u);          /* 0x065BCC jsr $3a982.l */
            Gl_03A982(m, r);
            wr16(m, a4 + 0x38u, (uint16_t)r->d[0]); /* 0x065BD2 move.w d0,$38(a4) */
        } else {
            wr32(m, a4 + 0x04u, 0x00065BE0u);      /* 0x065BD8 move.l #$65be0,$4(a4) */
            if (rd16(m, a4 + 0x140u) == 0u) {      /* 0x065BE0 tst.w $140(a4) ; beq $65b88 */
                goto L_065B88;
            }
            push_long(m, r, 0x00065BECu);          /* 0x065BE6 jsr $4b8b2.l */
            Gl_04B8B2(m, r);
        }
        /* 0x065BEC */
        if ((int16_t)rd16(m, a4 + 0x62u) >= 0) {   /* 0x065BEC tst.w $62(a4) ; bmi $65d28 */
            int16_t c60 = (int16_t)(rd16(m, a4 + 0x60u) - 1u); /* 0x065BF4 */
            wr16(m, a4 + 0x60u, (uint16_t)c60);
            if (c60 < 0) {                         /* 0x065BF8 bpl $65d28 */
                int16_t c62 = (int16_t)(rd16(m, a4 + 0x62u) - 1u); /* 0x065BFC */
                wr16(m, a4 + 0x62u, (uint16_t)c62);
                if (c62 >= 0) {                    /* 0x065C00 bmi $65d28 */
                    d0w = (uint16_t)((-(int16_t)((uint16_t)(rd16(m, a5 - 0x5CF0u) + 2u) >> 2)) + 7);
                    r->d[0] = set_word(r->d[0], d0w);
                    wr16(m, a4 + 0x60u, d0w);      /* 0x065C12 move.w d0,$60(a4) */
                    goto L_065CAE;                 /* 0x065C16 bra $65cae */
                }
            }
        }
        break;

    case 0x00065C1Au:
L_065C1A:
        wr16(m, a4 + 0x60u, 0u);                   /* 0x065C1A clr.w $60(a4) */
        wr16(m, a4 + 0x62u, 0u);                   /* 0x065C1E clr.w $62(a4) */
        {
            int rc;
            push_long(m, r, 0x00065C28u);          /* 0x065C22 jsr $4b736.l */
            rc = sub_04B736(m, r);
            if (rc < 0) {
                return -1;
            }
            if (rc > 0) {
                return 0;
            }
        }
        if (rd16(m, a4 + 0x142u) != 0u) {          /* 0x065C28 tst.w $142(a4) ; bne $65b3e */
            goto L_065B3E;
        }
        wr32(m, a4 + 0x04u, 0x00065C38u);          /* 0x065C30 move.l #$65c38,$4(a4) */
        /* 0x065C38 */
        b = rd8(m, a4 + 0x158u);                   /* 0x065C38 move.b $158(a4),d2 */
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | b;
        if (b != rd8(m, a4 + 0x38u)) {             /* 0x065C3C cmp.b $38(a4),d2 ; beq $65c56 */
            r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x38u)); /* 0x065C42 */
            r->d[1] = set_word(r->d[1], 0x0300u);  /* 0x065C46 */
            push_long(m, r, 0x00065C50u);          /* 0x065C4A jsr $3a982.l */
            Gl_03A982(m, r);
            wr16(m, a4 + 0x38u, (uint16_t)r->d[0]); /* 0x065C50 move.w d0,$38(a4) */
        } else {
            wr32(m, a4 + 0x04u, 0x00065C5Eu);      /* 0x065C56 move.l #$65c5e,$4(a4) */
            if (rd16(m, a4 + 0x140u) == 0u) {      /* 0x065C5E tst.w $140(a4) ; beq $65c1a */
                goto L_065C1A;
            }
            push_long(m, r, 0x00065C6Au);          /* 0x065C64 jsr $4b8b2.l */
            Gl_04B8B2(m, r);
        }
        /* 0x065C6A */
        {
            int16_t c60 = (int16_t)(rd16(m, a4 + 0x60u) - 1u); /* 0x065C6A */
            wr16(m, a4 + 0x60u, (uint16_t)c60);
            if (c60 < 0) {                         /* 0x065C6E bpl $65d28 */
                int16_t c62 = (int16_t)(rd16(m, a4 + 0x62u) - 1u); /* 0x065C72 */
                wr16(m, a4 + 0x62u, (uint16_t)c62);
                if (c62 >= 0) {                    /* 0x065C76 bmi $65c8c */
                    d0w = (uint16_t)((-(int16_t)((uint16_t)(rd16(m, a5 - 0x5CF0u) + 2u) >> 2)) + 8);
                    r->d[0] = set_word(r->d[0], d0w);
                    wr16(m, a4 + 0x60u, d0w);      /* 0x065C86 move.w d0,$60(a4) */
                    goto L_065CAE;                 /* 0x065C8A bra $65cae */
                }
                d0w = (uint16_t)((rd16(m, a5 - 0x5CF0u) >> 3) + 2u); /* 0x065C8C..0x065C92 */
                wr16(m, a4 + 0x62u, d0w);          /* 0x065C94 move.w d0,$62(a4) */
                d0w = (uint16_t)((-(int16_t)((uint16_t)(rd16(m, a5 - 0x5CF0u) + 2u) >> 1)) + 0x3C);
                r->d[0] = set_word(r->d[0], d0w);
                wr16(m, a4 + 0x60u, d0w);          /* 0x065CA6 move.w d0,$60(a4) */
            }
        }
        break;

    default:
        return -1;
    }

    if (0) {
L_065CAE:
        if (rd16(m, a4 + 0x34u) == 0u && rd32(m, a4 + 0x10u) == 0x00008000u) {
            r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x24u)); /* 0x065CC2 movem.w $24(a4),d0-d1 */
            r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x26u));
            /* Note: movem.w sign-extends into 32-bit registers */
            r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];
            r->d[1] = (uint32_t)(int32_t)(int16_t)r->d[1];
            push_long(m, r, 0x00065CCEu);          /* 0x065CC8 jsr $4b4f6.l */
            Gl_04B4F6(m, r);
            if (rd8(m, a4 + 0x3Cu) == 0u && rd8(m, a4 + 0x3Eu) == 0u &&
                (uint16_t)r->d[1] > 0x0060u) {
                uint16_t uy = (uint16_t)(rd16(m, a4 + 0x26u) + 0x0024u);
                r->d[1] = set_word(r->d[1], uy);
                if (uy <= 0x00BCu) {
                    uint16_t ux = (uint16_t)(rd16(m, a4 + 0x24u) + 0x0072u);
                    r->d[1] = set_word(r->d[1], ux);
                    if (ux <= 0x00E4u) {
                        int8_t off = (int8_t)rd8(m, a5 - 0x7F0Au) >> 4;
                        r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] + (uint8_t)off);
                        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x24u);
                        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x26u);
                        r->d[2] = rd32(m, a4 + 0x10u);
                        r->d[4] = 0x00010001u;
                        r->a[0] = a4 + 0x24u;
                        push_long(m, r, 0x00065D1Eu); /* 0x065D18 jsr $48bf0.l */
                        Gl_048BF0(m, r);
                        if ((uint8_t)r->d[0] != 0u) {
                            goto L_065D28;
                        }
                    }
                }
            }
        }
        wr16(m, a4 + 0x60u, (uint16_t)(rd16(m, a4 + 0x60u) + 1u)); /* 0x065D20 */
        wr16(m, a4 + 0x62u, (uint16_t)(rd16(m, a4 + 0x62u) + 1u)); /* 0x065D24 */
    }

L_065D28:
    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x065D28 move.l $8(a4),d0 */
    r->d[1] = rd32(m, a4 + 0x14u);                 /* 0x065D2C move.l $14(a4),d1 */
    push_long(m, r, 0x00065D36u);                  /* 0x065D30 jsr $2a118.l */
    sub_02A118(m, r);
    wr16(m, a4 + 0x48u, (uint16_t)r->d[0]);        /* 0x065D36 movem.w d0-d1,$48(a4) */
    wr16(m, a4 + 0x4Au, (uint16_t)r->d[1]);

    {
        int8_t d4b = (int8_t)((uint8_t)r->d[4] - 0x55u); /* 0x065D3C subi.b #$55,d4 */
        if (d4b < 0) {                             /* 0x065D40 bpl $65d44 */
            d4b = 0;                               /* 0x065D42 clr.b d4 */
        }
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)d4b;
        wr8(m, a4 + 0x44u, (uint8_t)d4b);          /* 0x065D44 move.b d4,$44(a4) */
    }

    if (rd8(m, a4 + 0x41u) != 0u) {                /* 0x065D48 tst.b $41(a4) ; beq $65d5c */
        uint32_t dz = rd32(m, a5 - 0x3CFCu);       /* 0x065D4E move.l -$3cfc(a5),d0 */
        r->d[0] = dz;
        if (dz != 0u) {                            /* 0x065D52 beq $65d5c */
            wr32(m, a4 + 0x20u, dz);               /* 0x065D54 move.l d0,$20(a4) */
            wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + dz); /* 0x065D58 add.l d0,$10(a4) */
        }
    }

    push_long(m, r, 0x00065D62u);                  /* 0x065D5C jsr $30798.l */
    Gl_030798(m, r);
    if ((uint16_t)r->d[1] != 0u) {                 /* 0x065D62 beq $65d7c */
        int16_t hp;
        wr16(m, a4 + 0x34u, (uint16_t)r->d[1]);    /* 0x065D64 move.w d1,$34(a4) */
        hp = (int16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[1]); /* 0x065D68 sub.w d1,$36(a4) */
        wr16(m, a4 + 0x36u, (uint16_t)hp);
        if (hp < 0) {                              /* 0x065D6C bmi $65de0 */
            return -1;                             /* 0x065DE0 (no capture reaches it yet, not counted) */
        }
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0) {    /* 0x065D70..0x065D74 */
            wr16(m, a4 + 0x3Au, 1u);               /* 0x065D76 move.w #$1,$3a(a4) */
        }
    }

    r->d[0] = rd32(m, a4 + 0x14u) - rd32(m, a5 - 0x2964u); /* 0x065D7C..0x065D80 */
    wr32(m, a4 + 0x0Cu, r->d[0]);                  /* 0x065D84 move.l d0,$c(a4) */

    {
        uint16_t d3w = rd16(m, a4 + 0x46u);        /* 0x065D88 move.w $46(a4),d3 */
        int16_t flash = (int16_t)rd16(m, a4 + 0x3Au); /* 0x065D8C tst.w $3a(a4) */
        if (flash >= 0) {                          /* 0x065D90 bmi $65d9a */
            flash = (int16_t)(flash - 1);          /* 0x065D92 subq.w #$1,$3a(a4) */
            wr16(m, a4 + 0x3Au, (uint16_t)flash);
            if (flash >= 0) {                      /* 0x065D96 bmi $65d9a */
                r->d[3] = 2u;                      /* 0x065D98 moveq #$2,d3 */
                d3w = 2u;
            }
        }
        if (d3w != 2u) {
            r->d[3] = set_word(r->d[3], d3w);
        }
    }

    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u); /* 0x065D9A movem.w $48(a4),d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x44u); /* 0x065DA0 move.b $44(a4),d4 */
    r->d[5] = (uint16_t)((uint8_t)(rd8(m, a4 + 0x38u) + 4u)) >> 3; /* 0x065DA4..0x065DAC */
    r->a[0] = 0x000C33CAu;                         /* 0x065DAE lea.l $c33ca.l,a0 */
    push_long(m, r, 0x00065DBAu);                  /* 0x065DB4 jsr $2a914.l */
    Gl_02A914(m, r);
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);        /* 0x065DBA movem.w d0-d1,$24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);

    if ((int16_t)rd16(m, a4 + 0x26u) < (int16_t)0xFF48u) { /* 0x065DC0 cmpi.w #$ff48,$26(a4) ; bge $65dd2 */
        r->a[0] = a4 + 0x3Cu;                      /* 0x065DC8 jsr $30880.l (lea $3c(a4),a0 + Gl_030884) */
        push_long(m, r, 0x00065DCEu);
        Gl_030884(m, r);
        wr16(m, a4, 0u);                           /* 0x065DCE clr.w (a4) */
        r->a[7] += 4u;                             /* 0x065DD0 rts */
        return 0;
    }

    r->d[2] = set_word(r->d[2], 0x0004u);          /* 0x065DD2 move.w #$4,d2 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x44u); /* 0x065DD6 move.b $44(a4),d4 */
    return Gl_03058A(m, r);                        /* 0x065DDA jmp $3058a.l */
}
