/* ROM 0x068182: initialize and tick multi-part cluster enemy (6 sub-slots at A4+0x80) */
#include "gl_auto.h"

/* ROM 0x009E4E: sine table lookup (angle byte D0 -> signed 32-bit in D0, A0 = 0x009EF6) */
static void sub_009E4E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx;
    int16_t val;

    r->a[0] = 0x00009EF6u;                         /* 0x009E4E lea.l $9ef6(pc),a0 */
    idx = (uint16_t)(r->d[0] & 0x00FFu);           /* 0x009E52 andi.w #$ff,d0 */
    val = (int16_t)rd16(m, r->a[0] + ((uint32_t)idx << 1)); /* 0x009E56 move.w (a0,d0.w*2),d0 */
    r->d[0] = (uint32_t)(int32_t)val;              /* 0x009E5A ext.l d0 */
    r->a[7] += 4u;                                 /* 0x009E5C rts */
}

/* ROM 0x009E5E: cosine table lookup (angle byte D0 -> signed 32-bit in D0, A0 = 0x009F76) */
static void sub_009E5E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx;
    int16_t val;

    r->a[0] = 0x00009F76u;                         /* 0x009E5E lea.l $9f76(pc),a0 */
    idx = (uint16_t)(r->d[0] & 0x00FFu);           /* 0x009E62 andi.w #$ff,d0 */
    val = (int16_t)rd16(m, r->a[0] + ((uint32_t)idx << 1)); /* 0x009E66 move.w (a0,d0.w*2),d0 */
    r->d[0] = (uint32_t)(int32_t)val;              /* 0x009E6A ext.l d0 */
    r->a[7] += 4u;                                 /* 0x009E6C rts */
}

/* ROM 0x029E7E: queue unsorted 3D sprite/effect entry (0x03247C) into -$2918/-$2914(A5) */
static void sub_029E7E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d6w = rd16(m, a5 - 0x291Au);         /* 0x029E7E move.w -$291a(a5),d6 */
    int16_t d2w;
    uint32_t a1;

    r->d[6] = set_word(r->d[6], d6w);
    if ((int16_t)d6w >= 0x7F) {                    /* 0x029E82 cmpi.w #$7f,d6 ; bge $29ece */
        goto L_029ECE;
    }
    r->d[2] = (uint32_t)((int32_t)r->d[2] >> 8);   /* 0x029E8A asr.l #$8,d2 */
    d2w = (int16_t)((uint16_t)r->d[2] + 0x0100u);  /* 0x029E8C addi.w #$100,d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)d2w);
    if (d2w <= 0) {                                /* 0x029E90 bmi $29ece ; 0x029E92 beq $29ece */
        goto L_029ECE;
    }

    r->d[0] -= rd32(m, a5 - 0x2968u);              /* 0x029E94 sub.l -$2968(a5),d0 */
    {
        int32_t num = (int32_t)r->d[0];
        int32_t q = num / (int32_t)d2w;
        int32_t rem = num % (int32_t)d2w;
        if (q >= -32768 && q <= 32767) {           /* 0x029E98 divs.w d2,d0 */
            r->d[0] = (((uint32_t)(uint16_t)rem) << 16) | (uint16_t)q;
        }
    }
    {
        int32_t num = (int32_t)r->d[1];
        int32_t q = num / (int32_t)d2w;
        int32_t rem = num % (int32_t)d2w;
        if (q >= -32768 && q <= 32767) {           /* 0x029E9A divs.w d2,d1 */
            r->d[1] = (((uint32_t)(uint16_t)rem) << 16) | (uint16_t)q;
        }
    }

    d6w = (uint16_t)(d6w + 1u);                    /* 0x029E9C addq.w #$1,d6 */
    r->d[6] = set_word(r->d[6], d6w);
    wr16(m, a5 - 0x291Au, d6w);                    /* 0x029E9E move.w d6,-$291a(a5) */

    a1 = rd32(m, a5 - 0x2918u);                    /* 0x029EA2 movea.l -$2918(a5),a1 */
    wr16(m, a1, d6w);                              /* 0x029EA6 move.w d6,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)d2w);                    /* 0x029EA8 move.w d2,(a1)+ */
    a1 += 2u;
    wr32(m, a5 - 0x2918u, a1);                     /* 0x029EAA move.l a1,-$2918(a5) */

    a1 = rd32(m, a5 - 0x2914u);                    /* 0x029EAE movea.l -$2914(a5),a1 */
    wr16(m, a1, 0u);                               /* 0x029EB2 clr.w (a1)+ */
    a1 += 2u;
    r->d[4] = 0u;                                  /* 0x029EB4 moveq #$0,d4 */
    wr16(m, a1, 0u);                               /* 0x029EB6 move.w d4,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]);                /* 0x029EB8 move.w d3,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);                /* 0x029EBA move.w d0,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[1]);                /* 0x029EBC move.w d1,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                /* 0x029EBE move.w d5,(a1)+ */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                          /* 0x029EC0 move.l a0,(a1)+ */
    a1 += 4u;
    wr32(m, a1, 0x0003247Cu);                      /* 0x029EC2 move.l #$3247c,(a1)+ */
    a1 += 4u;
    r->a[1] = a1;
    wr32(m, a5 - 0x2914u, a1);                     /* 0x029EC8 move.l a1,-$2914(a5) */
    r->a[7] += 4u;                                 /* 0x029ECC rts */
    return;

L_029ECE:
    r->d[0] = set_word(r->d[0], 0x07FFu);          /* 0x029ECE move.w #$7ff,d0 */
    r->d[1] = set_word(r->d[1], 0x07FFu);          /* 0x029ED2 move.w #$7ff,d1 */
    r->d[2] = set_word(r->d[2], 0xFFFFu);          /* 0x029ED6 move.w #$ffff,d2 */
    r->a[7] += 4u;                                 /* 0x029EDA rts */
}

/* ROM 0x06866A: spawn 3D sprite entry from A4+0x68..0x70 and decrement A4+0x66 */
static void sub_06866A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t cnt = rd16(m, a4 + 0x66u);

    if ((int16_t)cnt >= 0) {                       /* 0x06866A tst.w $66(a4) ; 0x06866E bmi */
        r->d[0] = rd32(m, a4 + 0x68u);             /* 0x068670 move.l $68(a4),d0 */
        r->d[1] = rd32(m, a4 + 0x6Cu);             /* 0x068674 move.l $6c(a4),d1 */
        r->d[2] = rd32(m, a4 + 0x70u) - 0x100u;    /* 0x068678..0x06867C */
        r->d[3] = set_word(r->d[3], 0x000Cu);      /* 0x068682 move.w #$c,d3 */
        r->d[5] = set_word(r->d[5], cnt);          /* 0x068686 move.w $66(a4),d5 */
        r->d[5] = set_word(r->d[5], rd16(m, 0x000686A2u + (uint32_t)((int32_t)(int16_t)cnt * 2))); /* 0x06868A */
        r->a[0] = 0x000C05AEu;                     /* 0x068690 lea.l $c05ae.l,a0 */
        push_long(m, r, 0x0006869Cu);              /* 0x068696 jsr $29e7e.l */
        sub_029E7E(m, r);
        wr16(m, a4 + 0x66u, (uint16_t)(rd16(m, a4 + 0x66u) - 1u)); /* 0x06869C subq.w #$1,$66(a4) */
    }
    r->a[7] += 4u;                                 /* 0x0686A0 rts */
}

/* ROM 0x068624: activate all 6 sub-slots at A4+0x80 (stride 0x20, flag = 1) */
static void sub_068624(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[4] + 0x80u;                 /* 0x068624 lea.l $80(a4),a3 */
    uint16_t d0 = 5u;                              /* 0x068628 move.w #$5,d0 */
    uint32_t d1 = 1u;                              /* 0x06862C moveq #$1,d1 */

    do {
        wr16(m, a3, (uint16_t)d1);                 /* 0x06862E move.w d1,(a3) */
        a3 += 0x20u;                               /* 0x068630 adda.w #$20,a3 */
        d0 = (uint16_t)(d0 - 1u);                  /* 0x068634 dbra d0,$6862e */
    } while (d0 != 0xFFFFu);

    r->a[3] = a3;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)d0;
    r->d[1] = d1;
    r->a[7] += 4u;                                 /* 0x068638 rts */
}

int Gl_068182(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0, d1, d2, d6;
    uint16_t d7;

    r->d[0] = set_word(r->d[0], 0x002Au);          /* 0x068182 move.w #$2a,d0 */
    if (rd8(m, a4 + 0x40u) != 0u) {                /* 0x068186 tst.b $40(a4) ; beq $68190 */
        r->d[0] = set_word(r->d[0], 0x0030u);      /* 0x06818C move.w #$30,d0 */
    }
    wr16(m, a4 + 0x46u, (uint16_t)r->d[0]);        /* 0x068190 move.w d0,$46(a4) */

    r->d[0] = 0x00000400u;                         /* 0x068194 move.l #$400,d0 */
    wr32(m, a4 + 0x28u, r->d[0]);                  /* 0x06819A move.l d0,$28(a4) */
    wr32(m, a4 + 0x2Cu, r->d[0]);                  /* 0x06819E move.l d0,$2c(a4) */

    d1 = (r->d[1] & 0xFFFFFF00u) | rd8(m, a4 + 0x41u); /* 0x0681A2 move.b $41(a4),d1 */
    r->d[1] = d1;
    wr8(m, a4 + 0x38u, (uint8_t)d1);               /* 0x0681A6 move.b d1,$38(a4) */
    wr8(m, a4 + 0x39u, 0u);                        /* 0x0681AA move.b #$0,$39(a4) */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (d1 & 0xFFu); /* 0x0681B0 move.b d1,d0 */
    push_long(m, r, 0x000681B8u);                  /* 0x0681B2 jsr $9e5e.l */
    sub_009E5E(m, r);
    d0 = (uint32_t)((int32_t)r->d[0] >> 4);        /* 0x0681B8 asr.l #$4,d0 */
    d2 = (uint32_t)((int32_t)d0 >> 1);             /* 0x0681BA move.l d0,d2 ; 0x0681BC asr.l #$1,d2 */
    d0 = (uint32_t)((int32_t)d0 - (int32_t)d2);    /* 0x0681BE sub.l d2,d0 */
    r->d[0] = d0;
    r->d[2] = d2;
    wr32(m, a4 + 0x18u, d0);                       /* 0x0681C0 move.l d0,$18(a4) */

    r->d[0] = (d0 & 0xFFFFFF00u) | (r->d[1] & 0xFFu); /* 0x0681C4 move.b d1,d0 */
    push_long(m, r, 0x000681CCu);                  /* 0x0681C6 jsr $9e4e.l */
    sub_009E4E(m, r);
    d0 = (uint32_t)((int32_t)r->d[0] >> 4);        /* 0x0681CC asr.l #$4,d0 */
    d2 = (uint32_t)((int32_t)d0 >> 1);             /* 0x0681CE move.l d0,d2 ; 0x0681D0 asr.l #$1,d2 */
    d0 = (uint32_t)((int32_t)d0 - (int32_t)d2);    /* 0x0681D2 sub.l d2,d0 */
    r->d[0] = d0;
    r->d[2] = d2;
    wr32(m, a4 + 0x1Cu, d0);                       /* 0x0681D4 move.l d0,$1c(a4) */

    wr32(m, a4 + 0x68u, rd32(m, a4 + 0x08u));      /* 0x0681D8 move.l $8(a4),$68(a4) */
    wr32(m, a4 + 0x6Cu, rd32(m, a4 + 0x0Cu));      /* 0x0681DE move.l $c(a4),$6c(a4) */
    wr32(m, a4 + 0x70u, rd32(m, a4 + 0x10u));      /* 0x0681E4 move.l $10(a4),$70(a4) */
    wr16(m, a4 + 0x74u, 0u);                       /* 0x0681EA clr.w $74(a4) */

    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x02u) << 7)); /* 0x0681EE..0x0681F2 */
    wr16(m, a4 + 0x62u, (uint16_t)r->d[0]);        /* 0x0681F4 move.w d0,$62(a4) */

    push_long(m, r, 0x000681FCu);                  /* 0x0681F8 jsr $68624(pc) */
    sub_068624(m, r);

    if (rd8(m, a4 + 0x40u) != 0u) {                /* 0x0681FC tst.b $40(a4) ; bne.w $6847a */
        wr16(m, a4 + 0x60u, 0u);                   /* 0x06847A clr.w $60(a4) */
        wr16(m, a4 + 0x66u, 6u);                   /* 0x06847E move.w #$6,$66(a4) */
        wr32(m, a4 + 0x20u, 0xFFFFFE00u);          /* 0x068484 move.l #$fffffe00,$20(a4) */
        wr32(m, a4 + 0x04u, 0x00068494u);          /* 0x06848C move.l #$68494,$4(a4) */

        /* 0x068494 */
        if ((int16_t)rd16(m, a5 - 0x5CE4u) != 0) { /* 0x068494 tst.w -$5ce4(a5) ; bne $682b8 */
            goto L_0682B8;
        }
        if ((int16_t)rd16(m, a4 + 0x60u) != 0) {   /* 0x06849C tst.w $60(a4) ; bne $682bc */
            goto L_0682BC;
        }
        d0 = (uint32_t)((int32_t)rd32(m, a4 + 0x18u) >> 5); /* 0x0684A4..0x0684A8 */
        d1 = (uint32_t)((int32_t)d0 >> 1);         /* 0x0684AA..0x0684AC */
        d0 = (uint32_t)((int32_t)d0 - (int32_t)d1); /* 0x0684AE sub.l d1,d0 */
        wr32(m, a4 + 0x18u, (uint32_t)((int32_t)rd32(m, a4 + 0x18u) - (int32_t)d0)); /* 0x0684B0 */

        d0 = 0xFFFFFFA0u;                          /* 0x0684B4 moveq #$a0,d0 (sign-extended -96) */
        d0 = (uint32_t)((int32_t)d0 - (int32_t)rd32(m, a4 + 0x1Cu)); /* 0x0684B6 sub.l $1c(a4),d0 */
        d0 = (uint32_t)((int32_t)d0 >> 5);         /* 0x0684BA asr.l #$5,d0 */
        wr32(m, a4 + 0x1Cu, (uint32_t)((int32_t)rd32(m, a4 + 0x1Cu) + (int32_t)d0)); /* 0x0684BC */

        d0 = rd32(m, a4 + 0x18u);                  /* 0x0684C0 movem.l $18(a4),d0-d2 */
        d1 = rd32(m, a4 + 0x1Cu);
        d2 = rd32(m, a4 + 0x20u);
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;
        wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d0); /* 0x0684C6 add.l d0,$8(a4) */
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d1); /* 0x0684CA add.l d1,$c(a4) */
        {
            int32_t z = (int32_t)(rd32(m, a4 + 0x10u) + d2); /* 0x0684CE add.l d2,$10(a4) */
            wr32(m, a4 + 0x10u, (uint32_t)z);
            if (z > 0) {                           /* 0x0684D2 tst.l $10(a4) ; bgt $68508 */
                r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x11u) + 0x0100u)); /* 0x068508..0x06850C */
                r->a[0] = 0x000687F2u;             /* 0x068510 lea.l $687f2(pc),a0 */
                push_long(m, r, 0x0006851Au);      /* 0x068514 jsr $2941e.l */
                Gl_02941E(m, r);
                push_long(m, r, 0x0006851Eu);      /* 0x06851A jsr $6866a(pc) */
                sub_06866A(m, r);
                wr16(m, a4 + 0x62u, (uint16_t)(rd16(m, a4 + 0x62u) + 0x0400u)); /* 0x06851E */
                r->a[7] += 4u;                     /* 0x068524 rts */
                return 0;
            }
        }
        wr32(m, a4 + 0x10u, 0u);                   /* 0x0684D8 clr.l $10(a4) */
        d0 = rd32(m, a4 + 0x08u) - rd32(m, a5 - 0x2968u) + 0x7800u; /* 0x0684DC..0x0684E4 */
        r->d[0] = d0;
        if (d0 > 0x0000F000u) {                    /* 0x0684EA cmpi.l #$f000,d0 ; bhi $68504 */
            goto L_068504;
        }
        d0 = rd32(m, a4 + 0x0Cu) + 0xA800u;        /* 0x0684F2..0x0684F6 */
        r->d[0] = d0;
        if (d0 > 0x00015000u) {                    /* 0x0684FC cmpi.l #$15000,d0 ; bls $68526 */
            goto L_068504;
        }
        goto L_068526;

L_068504:
        wr16(m, a4, 0u);                           /* 0x068504 clr.w (a4) */
        r->a[7] += 4u;                             /* 0x068506 rts */
        return 0;
    }

    wr16(m, a4 + 0x60u, 0u);                       /* 0x068204 clr.w $60(a4) */
    wr32(m, a4 + 0x20u, 0u);                       /* 0x068208 clr.l $20(a4) */
    wr16(m, a4 + 0x64u, 1u);                       /* 0x06820C move.w #$1,$64(a4) */
    wr16(m, a4 + 0x66u, 6u);                       /* 0x068212 move.w #$6,$66(a4) */
    wr32(m, a4 + 0x04u, 0x00068220u);              /* 0x068218 move.l #$68220,$4(a4) */

    /* 0x068220 */
    if ((int16_t)rd16(m, a5 - 0x5CE4u) != 0) {     /* 0x068220 tst.w -$5ce4(a5) ; bne $682b8 */
        goto L_0682B8;
    }
    if ((int16_t)rd16(m, a4 + 0x60u) != 0) {       /* 0x068228 tst.w $60(a4) ; bne $682bc */
        goto L_0682BC;
    }
    d0 = (uint32_t)((int32_t)rd32(m, a4 + 0x18u) >> 5); /* 0x068230..0x068234 */
    d1 = (uint32_t)((int32_t)d0 >> 1);             /* 0x068236..0x068238 */
    d0 = (uint32_t)((int32_t)d0 - (int32_t)d1);    /* 0x06823A sub.l d1,d0 */
    wr32(m, a4 + 0x18u, (uint32_t)((int32_t)rd32(m, a4 + 0x18u) - (int32_t)d0)); /* 0x06823C */

    d0 = (uint32_t)((int32_t)rd32(m, a5 - 0x294Cu) - 0x60 - (int32_t)rd32(m, a4 + 0x1Cu)); /* 0x068240..0x06824A */
    d0 = (uint32_t)((int32_t)d0 >> 5);             /* 0x06824E asr.l #$5,d0 */
    wr32(m, a4 + 0x1Cu, (uint32_t)((int32_t)rd32(m, a4 + 0x1Cu) + (int32_t)d0)); /* 0x068250 */

    d0 = rd32(m, a4 + 0x18u);                      /* 0x068254 move.l $18(a4),d0 */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d0); /* 0x068258 add.l d0,$8(a4) */
    d0 = rd32(m, a4 + 0x1Cu);                      /* 0x06825C move.l $1c(a4),d0 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0); /* 0x068260 add.l d0,$c(a4) */

    d0 = rd32(m, a4 + 0x08u) - rd32(m, a5 - 0x2968u) + 0x7800u; /* 0x068264..0x06826C */
    r->d[0] = d0;
    if (d0 > 0x0000F000u) {                        /* 0x068272 cmpi.l #$f000,d0 ; bhi $682b8 */
        goto L_0682B8;
    }
    d0 = rd32(m, a4 + 0x0Cu) + 0xA800u;            /* 0x06827A..0x06827E */
    r->d[0] = d0;
    r->d[1] = d1;
    if (d0 > 0x00015000u) {                        /* 0x068284 cmpi.l #$15000,d0 ; bhi $682b8 */
        goto L_0682B8;
    }
    if ((int16_t)rd16(m, a4 + 0x64u) == 0) {       /* 0x06828C tst.w $64(a4) ; bne $6829e */
        push_long(m, r, 0x00068298u);              /* 0x068292 jsr $25632.l */
        Gl_025632(m, r);
        if ((int16_t)r->d[1] != 0) {               /* 0x068298 tst.w d1 ; bne $68526 */
            goto L_068526;
        }
    }
    r->a[0] = 0x000686B0u;                         /* 0x06829E lea.l $686b0(pc),a0 */
    push_long(m, r, 0x000682A8u);                  /* 0x0682A2 jsr $2947a.l */
    Gl_02947A(m, r);
    push_long(m, r, 0x000682ACu);                  /* 0x0682A8 jsr $6863a(pc) */
    Gl_06863A(m, r);
    wr16(m, a4 + 0x62u, (uint16_t)(rd16(m, a4 + 0x62u) + 0x0400u)); /* 0x0682AC */
    wr16(m, a4 + 0x64u, 0u);                       /* 0x0682B2 clr.w $64(a4) */
    r->a[7] += 4u;                                 /* 0x0682B6 rts */
    return 0;

L_0682B8:
    wr16(m, a4, 0u);                               /* 0x0682B8 clr.w (a4) */
    r->a[7] += 4u;                                 /* 0x0682BA rts */
    return 0;

L_0682BC:
    wr16(m, a4 + 0x64u, 0x001Eu);                  /* 0x0682BC move.w #$1e,$64(a4) */
    wr32(m, a4 + 0x04u, 0x000682CAu);              /* 0x0682C2 move.l #$682ca,$4(a4) */
    /* 0x0682CA */
    if ((int16_t)rd16(m, a5 - 0x5CE4u) != 0) {     /* 0x0682CA tst.w -$5ce4(a5) ; bne $682b8 */
        goto L_0682B8;
    }
    if ((int16_t)rd16(m, a4 + 0x64u) != 0) {       /* 0x0682D2 tst.w $64(a4) ; beq $68372 */
        push_long(m, r, 0x000682DEu);              /* 0x0682DA jsr $685be(pc) */
        Gl_0685BE(m, r);
        if ((uint16_t)r->d[1] == 6u) {             /* 0x0682DE beq.b $682b8 (cmpi.w #6,d1 at end of Gl_0685BE) */
            goto L_0682B8;
        }
        r->a[3] = a4 + 0x80u;                      /* 0x0682E0 lea.l $80(a4),a3 */
        d7 = 5u;                                   /* 0x0682E4 move.w #$5,d7 */
        do {
            uint32_t a3 = r->a[3];
            if ((int16_t)rd16(m, a3) != 0) {       /* 0x0682E8 tst.w (a3) ; beq $6835a */
                d0 = (uint32_t)((int32_t)rd32(m, a3 + 0x14u) >> 6); /* 0x0682EC..0x0682F0 */
                {
                    uint32_t vx = rd32(m, a3 + 0x14u) - d0; /* 0x0682F2 sub.l d0,$14(a3) */
                    if (vx == 0xFFFFFFFFu) {       /* 0x0682F6 cmpi.l #$ffffffff,$14(a3) ; bne $68308 */
                        vx = 0u;                   /* 0x068300 clr.l $14(a3) */
                    }
                    wr32(m, a3 + 0x14u, vx);
                }
                d0 = (uint32_t)((int32_t)rd32(m, a3 + 0x18u) >> 6); /* 0x068308..0x06830C */
                wr32(m, a3 + 0x18u, rd32(m, a3 + 0x18u) - d0); /* 0x06830E sub.l d0,$18(a3) */
                d0 = rd32(m, a3 + 0x14u);          /* 0x068312 */
                wr32(m, a3 + 0x0Cu, rd32(m, a3 + 0x0Cu) + d0); /* 0x068316 */
                d0 = rd32(m, a3 + 0x18u);          /* 0x06831A */
                wr32(m, a3 + 0x10u, rd32(m, a3 + 0x10u) + d0); /* 0x06831E */
                r->d[0] = rd32(m, a3 + 0x0Cu);     /* 0x068322 */
                r->d[1] = rd32(m, a3 + 0x10u);     /* 0x068326 */
                push_long(m, r, 0x00068330u);      /* 0x06832A jsr $258d8.l */
                Gl_0258D8(m, r);
                d0 = rd32(m, a3 + 0x0Cu) - rd32(m, a5 - 0x2968u) + 0x7800u; /* 0x068330..0x068338 */
                r->d[0] = d0;
                if (d0 > 0x0000F000u) {            /* 0x06833E cmpi.l #$f000,d0 ; bhi $68358 */
                    wr16(m, a3, 0u);               /* 0x068358 clr.w (a3) */
                } else {
                    d0 = rd32(m, a3 + 0x10u) + 0xA800u; /* 0x068346..0x06834A */
                    r->d[0] = d0;
                    if (d0 > 0x00015000u) {        /* 0x068350 cmpi.l #$15000,d0 ; bls $6835a */
                        wr16(m, a3, 0u);           /* 0x068358 clr.w (a3) */
                    }
                }
            }
            r->a[3] += 0x20u;                      /* 0x06835A adda.w #$20,a3 */
            d7 = (uint16_t)(d7 - 1u);              /* 0x06835E dbra d7,$682e8 */
        } while (d7 != 0xFFFFu);
        r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint32_t)d7;
        r->a[0] = 0x00068760u;                     /* 0x068362 lea.l $68760(pc),a0 */
        push_long(m, r, 0x0006836Cu);              /* 0x068366 jsr $2947a.l */
        Gl_02947A(m, r);
        wr16(m, a4 + 0x64u, (uint16_t)(rd16(m, a4 + 0x64u) - 1u)); /* 0x06836C subq.w #$1,$64(a4) */
        r->a[7] += 4u;                             /* 0x068370 rts */
        return 0;
    }

    /* 0x068372 */
    push_long(m, r, 0x00068376u);                  /* 0x068372 jsr $685dc(pc) */
    Gl_0685DC(m, r);
    wr16(m, a4 + 0x64u, 0x003Cu);                  /* 0x068376 move.w #$3c,$64(a4) */
    wr32(m, a4 + 0x04u, 0x00068384u);              /* 0x06837C move.l #$68384,$4(a4) */
    /* 0x068384 */
    if ((int16_t)rd16(m, a5 - 0x5CE4u) != 0) {     /* 0x068384 tst.w -$5ce4(a5) ; bne $682b8 */
        goto L_0682B8;
    }
    push_long(m, r, 0x00068390u);                  /* 0x06838C jsr $685be(pc) */
    Gl_0685BE(m, r);
    if ((uint16_t)r->d[1] == 6u) {                 /* 0x068390 beq.w $682b8 */
        goto L_0682B8;
    }
    r->a[3] = a4 + 0x80u;                          /* 0x068394 lea.l $80(a4),a3 */
    d7 = 5u;                                       /* 0x068398 move.w #$5,d7 */
    do {
        uint32_t a3 = r->a[3];
        if ((int16_t)rd16(m, a3) != 0) {           /* 0x06839C tst.w (a3) ; beq $68462 */
            if ((int16_t)rd16(m, a4 + 0x64u) >= 0) { /* 0x0683A2 tst.w $64(a4) ; bmi $683ee */
                if ((int16_t)rd16(m, a3 + 0x04u) == 0) { /* 0x0683A8 tst.w $4(a3) ; bne $683d4 */
                    uint32_t a0;
                    wr16(m, a3 + 0x04u, 4u);       /* 0x0683AE move.w #$4,$4(a3) */
                    a0 = rd32(m, a3 + 0x08u);      /* 0x0683B4 movea.l $8(a3),a0 */
                    r->a[0] = a0;
                    r->d[0] = rd32(m, a3 + 0x0Cu); /* 0x0683B8 */
                    r->d[1] = rd32(m, a3 + 0x10u); /* 0x0683BC */
                    r->d[2] = rd32(m, a0 + 0x08u); /* 0x0683C0 */
                    r->d[3] = rd32(m, a0 + 0x0Cu); /* 0x0683C4 */
                    push_long(m, r, 0x000683CEu);  /* 0x0683C8 jsr $afa4.l */
                    Gl_00AFA4(m, r);
                    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] << 8)); /* 0x0683CE lsl.w #$8,d0 */
                    wr16(m, a3 + 0x06u, (uint16_t)r->d[0]); /* 0x0683D0 move.w d0,$6(a3) */
                }
                wr16(m, a3 + 0x04u, (uint16_t)(rd16(m, a3 + 0x04u) - 1u)); /* 0x0683D4 */
                r->d[0] = set_word(r->d[0], rd16(m, a3 + 0x02u)); /* 0x0683D8 */
                r->d[1] = set_word(r->d[1], 0x0400u);       /* 0x0683DC */
                r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a3 + 0x06u); /* 0x0683E0 */
                push_long(m, r, 0x000683EAu);      /* 0x0683E4 jsr $3a982.l */
                Gl_03A982(m, r);
                wr16(m, a3 + 0x02u, (uint16_t)r->d[0]); /* 0x0683EA */
            }
            d1 = (r->d[1] & 0xFFFFFF00u) | rd8(m, a3 + 0x02u); /* 0x0683EE move.b $2(a3),d1 */
            r->d[1] = d1;
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | (d1 & 0xFFu); /* 0x0683F2 move.b d1,d0 */
            push_long(m, r, 0x000683FAu);          /* 0x0683F4 jsr $9e5e.l */
            sub_009E5E(m, r);
            d0 = (uint32_t)((int32_t)r->d[0] >> 4); /* 0x0683FA asr.l #$4,d0 */
            d0 = (uint32_t)((int32_t)d0 - (int32_t)rd32(m, a3 + 0x14u)); /* 0x0683FC */
            d0 = (uint32_t)((int32_t)d0 >> 6);     /* 0x068400 asr.l #$6,d0 */
            wr32(m, a3 + 0x14u, rd32(m, a3 + 0x14u) + d0); /* 0x068402 */

            r->d[0] = (d0 & 0xFFFFFF00u) | (r->d[1] & 0xFFu); /* 0x068406 move.b d1,d0 */
            push_long(m, r, 0x0006840Eu);          /* 0x068408 jsr $9e4e.l */
            sub_009E4E(m, r);
            d0 = (uint32_t)((int32_t)r->d[0] >> 4); /* 0x06840E asr.l #$4,d0 */
            d0 = (uint32_t)((int32_t)d0 - (int32_t)rd32(m, a3 + 0x18u)); /* 0x068410 */
            d0 = (uint32_t)((int32_t)d0 >> 6);     /* 0x068414 asr.l #$6,d0 */
            wr32(m, a3 + 0x18u, rd32(m, a3 + 0x18u) + d0); /* 0x068416 */

            d0 = rd32(m, a3 + 0x14u);              /* 0x06841A */
            wr32(m, a3 + 0x0Cu, rd32(m, a3 + 0x0Cu) + d0); /* 0x06841E */
            d0 = rd32(m, a3 + 0x18u);              /* 0x068422 */
            wr32(m, a3 + 0x10u, rd32(m, a3 + 0x10u) + d0); /* 0x068426 */
            r->d[0] = rd32(m, a3 + 0x0Cu);         /* 0x06842A */
            r->d[1] = rd32(m, a3 + 0x10u);         /* 0x06842E */
            push_long(m, r, 0x00068438u);          /* 0x068432 jsr $258d8.l */
            Gl_0258D8(m, r);
            d0 = rd32(m, a3 + 0x0Cu) - rd32(m, a5 - 0x2968u) + 0x7800u; /* 0x068438..0x068440 */
            r->d[0] = d0;
            if (d0 > 0x0000F000u) {                /* 0x068446 cmpi.l #$f000,d0 ; bhi $68460 */
                wr16(m, a3, 0u);                   /* 0x068460 clr.w (a3) */
            } else {
                d0 = rd32(m, a3 + 0x10u) + 0xA800u; /* 0x06844E..0x068452 */
                r->d[0] = d0;
                if (d0 > 0x00015000u) {            /* 0x068458 cmpi.l #$15000,d0 ; bls $68462 */
                    wr16(m, a3, 0u);               /* 0x068460 clr.w (a3) */
                }
            }
        }
        r->a[3] += 0x20u;                          /* 0x068462 adda.w #$20,a3 */
        d7 = (uint16_t)(d7 - 1u);                  /* 0x068466 dbra d7,$6839c */
    } while (d7 != 0xFFFFu);
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint32_t)d7;
    r->a[0] = 0x00068760u;                         /* 0x06846A lea.l $68760(pc),a0 */
    push_long(m, r, 0x00068474u);                  /* 0x06846E jsr $2947a.l */
    Gl_02947A(m, r);
    wr16(m, a4 + 0x64u, (uint16_t)(rd16(m, a4 + 0x64u) - 1u)); /* 0x068474 subq.w #$1,$64(a4) */
    r->a[7] += 4u;                                 /* 0x068478 rts */
    return 0;

L_068526:
    r->d[0] = 0x00000100u;                         /* 0x068526 move.l #$100,d0 */
    push_long(m, r, 0x00068532u);                  /* 0x06852C jsr $1f24.l */
    Gl_001F24(m, r);
    wr16(m, a4 + 0x60u, 1u);                       /* 0x068532 move.w #$1,$60(a4) */
    r->a[3] = a4 + 0x80u;                          /* 0x068538 lea.l $80(a4),a3 */
    d6 = rd32(m, a5 - 0x7F0Au);                    /* 0x06853C move.l -$7f0a(a5),d6 */
    d6 = (d6 & 0xFFFF0000u) | (uint16_t)(d6 + rd16(m, a4 + 0x02u)); /* 0x068540 add.w $2(a4),d6 */
    d7 = 5u;                                       /* 0x068544 move.w #$5,d7 */
    do {
        uint32_t a3 = r->a[3];
        uint16_t w = rd16(m, a3 + 0x02u);          /* 0x068548 move.w $2(a3),d1 */
        r->d[1] = set_word(r->d[1], w);
        if ((int16_t)w < 0) {                      /* 0x06854C bpl.b $68564 */
            if ((int16_t)w <= (int16_t)0xC000u) {  /* 0x06854E cmpi.w #$c000,d1 ; ble $6855a */
                w = (uint16_t)(w + 0x0300u);       /* 0x06855A addi.w #$300,d1 */
            } else {
                w = (uint16_t)(w - 0x0300u);       /* 0x068554 subi.w #$300,d1 */
            }
            w = (uint16_t)(-(int16_t)w);           /* 0x06855E neg.w d1 */
            r->d[1] = set_word(r->d[1], w);
            wr16(m, a3 + 0x02u, w);                /* 0x068560 move.w d1,$2(a3) */
        }
        d2 = (uint32_t)(int32_t)(int8_t)(d6 & 0xFFu); /* 0x068564 move.b d6,d2 ; 0x068566 extb.l d2 */
        d2 += 0x00000280u;                         /* 0x068568 addi.l #$280,d2 */
        r->d[2] = d2;
        w >>= 8;                                   /* 0x06856E lsr.w #$8,d1 */
        r->d[1] = set_word(r->d[1], w);

        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (w & 0xFFu); /* 0x068570 move.b d1,d0 */
        push_long(m, r, 0x00068578u);              /* 0x068572 jsr $9e5e.l */
        sub_009E5E(m, r);
        {
            int32_t prod = (int32_t)r->d[0] * (int32_t)d2; /* 0x068578 muls.l d2,d0 */
            d0 = (uint32_t)(prod >> 14);           /* 0x06857C asr.l #8,d0 ; 0x06857E asr.l #6,d0 */
            r->d[0] = d0;
            wr32(m, a3 + 0x14u, d0);               /* 0x068580 move.l d0,$14(a3) */
        }

        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[1] & 0xFFu); /* 0x068584 move.b d1,d0 */
        push_long(m, r, 0x0006858Cu);              /* 0x068586 jsr $9e4e.l */
        sub_009E4E(m, r);
        {
            int32_t prod = (int32_t)r->d[0] * (int32_t)d2; /* 0x06858C muls.l d2,d0 */
            d0 = (uint32_t)(prod >> 14);           /* 0x068590 asr.l #8,d0 ; 0x068592 asr.l #6,d0 */
            r->d[0] = d0;
            wr32(m, a3 + 0x18u, d0);               /* 0x068494 move.l d0,$18(a3) */
        }

        d6 = (d6 >> 3) | (d6 << 29);               /* 0x068598 ror.l #$3,d6 */
        r->a[3] += 0x20u;                          /* 0x06859A adda.w #$20,a3 */
        d7 = (uint16_t)(d7 - 1u);                  /* 0x06859E dbra d7,$68548 */
    } while (d7 != 0xFFFFu);
    r->d[6] = d6;
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint32_t)d7;

    r->a[0] = 0x000C374Au;                         /* 0x0685A2 lea.l $c374a.l,a0 */
    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x0685A8 move.l $8(a4),d0 */
    r->d[1] = rd32(m, a4 + 0x0Cu);                 /* 0x0685AC move.l $c(a4),d1 */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u)); /* 0x0685B0 move.w $46(a4),d3 */
    r->d[5] = 0u;                                  /* 0x0685B4 moveq #$0,d5 */
    push_long(m, r, 0x000685BCu);                  /* 0x0685B6 jsr $2d244.l */
    Gl_02D244(m, r);
    r->a[7] += 4u;                                 /* 0x0685BC rts */
    return 0;
}
