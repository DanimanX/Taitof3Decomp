/* ROM 0x045CF8: frame body of the second shadow object; integrates A4+0x118..0x120
 * into the position A4+0x100..0x108, runs the hit checks +0xF2/+0xF8 (0x0307F8
 * masks, 0x25676), draws through 0x029BD8 / 0x02DB44 and hands the sprite setup
 * to 0x030446 (A4+0x108 set) or 0x0306E6. */
#include "gl_auto.h"

int Gl_045CF8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d2;
    uint16_t w;

    if (rd8(m, a4 + 0x12Cu) == 0u) {                                  /* 0x045CF8 tst.b $12c(a4) ; 0x045CFC bne */
        /* 0x045CFE movem.l $8(a4),d0-d2 ; 0x045D04..0x045D0C add.l $118/$11c/$120 */
        r->d[0] = rd32(m, a4 + 0x08u) + rd32(m, a4 + 0x118u);
        r->d[1] = rd32(m, a4 + 0x0Cu) + rd32(m, a4 + 0x11Cu);
        r->d[2] = rd32(m, a4 + 0x10u) + rd32(m, a4 + 0x120u);
        wr32(m, a4 + 0x100u, r->d[0]);                                /* 0x045D10 movem.l d0-d2,$100(a4) */
        wr32(m, a4 + 0x104u, r->d[1]);
        wr32(m, a4 + 0x108u, r->d[2]);
    } else {
        /* 0x045D18..0x045D2C: damp the A4+0x10C..0x114 velocity and keep what is left. */
        r->d[0] = (uint32_t)((int32_t)rd32(m, a4 + 0x10Cu) >> 4);
        r->d[1] = (uint32_t)((int32_t)rd32(m, a4 + 0x110u) >> 4);
        r->d[2] = (uint32_t)((int32_t)rd32(m, a4 + 0x114u) >> 4);
        wr32(m, a4 + 0x10Cu, rd32(m, a4 + 0x10Cu) - r->d[0]);
        wr32(m, a4 + 0x110u, rd32(m, a4 + 0x110u) - r->d[1]);
        wr32(m, a4 + 0x114u, rd32(m, a4 + 0x114u) - r->d[2]);
        /* 0x045D30 movem.l $10c(a4),d0-d2 ; 0x045D36..0x045D3E add.l d0-d2,$100..$108 */
        r->d[0] = rd32(m, a4 + 0x10Cu);
        r->d[1] = rd32(m, a4 + 0x110u);
        r->d[2] = rd32(m, a4 + 0x114u);
        wr32(m, a4 + 0x100u, rd32(m, a4 + 0x100u) + r->d[0]);
        wr32(m, a4 + 0x104u, rd32(m, a4 + 0x104u) + r->d[1]);
        wr32(m, a4 + 0x108u, rd32(m, a4 + 0x108u) + r->d[2]);
    }

    if ((int16_t)rd16(m, a4 + 0x00F2u) < 0) {                         /* 0x045D42 tst.w $f2(a4) ; 0x045D46 bmi.w $45e3a */
        goto e3a;
    }
    if (rd32(m, a4 + 0x0108u) != 0u) {                                /* 0x045D4A tst.l $108(a4) ; 0x045D4E bne.w $45e0e */
        goto e0e;
    }
    if (rd8(m, a4 + 0x00FAu) != 0u) {                                 /* 0x045D52 tst.b $fa(a4) ; 0x045D56 bne */
        goto db0;
    }
    /* 0x045D58..0x045D76: first hit box, then 0x025676. */
    r->d[2] = rd32(m, a4 + 0x100u);
    r->d[4] = rd32(m, a4 + 0x104u);
    r->d[3] = r->d[2];
    r->d[5] = r->d[4];
    r->d[2] -= 0x00000800u;
    r->d[3] += 0x00001200u;
    r->d[4] -= 0x00002800u;
    r->d[5] -= 0x00001000u;
    push_long(m, r, 0x045D82u);                                       /* 0x045D7C jsr $25676.l */
    push_long(m, r, 0x02567Au);                                       /* 0x025676 jsr $256aa(pc) */
    if (Gl_0256AA(m, r) < 0)
        return -1;
    if (Gl_025930(m, r) < 0)                                          /* 0x02567A bra.w $25930 (rts pops 0x45D82) */
        return -1;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu);          /* 0x045D82 move.w d1,d0 */
    if ((r->d[1] & 0xFFFFu) == 0u) {                                  /* 0x045D84 beq.b $45db0 */
        goto db0;
    }
    if (rd8(m, a4 + 0x006Fu) == 0u) {                                 /* 0x045D86 tst.b $6f(a4) ; 0x045D8A bne */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] & 0x3FFFu); /* 0x045D8C andi.w #$3fff,d0 */
        w = (uint16_t)(rd16(m, a4 + 0x00F2u) - (uint16_t)(r->d[0] & 0xFFFFu));
        wr16(m, a4 + 0x00F2u, w);                                     /* 0x045D90 sub.w d0,$f2(a4) */
        if ((w & 0x8000u) != 0u) {
            return -1;                                                /* 0x045D94 bmi.w $45eea (0x045EEA path) */
        }
        if ((int16_t)rd16(m, a4 + 0x00F2u) <= 0x27) {
            return -1;                                                /* 0x045DA0 jsr $45ec2(pc) (0x45EC2 path) */
        }
    }
    /* 0x045DA4 */
    if ((int16_t)rd16(m, a4 + 0x00F8u) >= 0) {                        /* 0x045DA4 tst.w $f8(a4) ; 0x045DA8 bpl.b $45db0 */
        goto db0;
    }
    wr16(m, a4 + 0x00F8u, 0x0001u);                                   /* 0x045DAA move.w #$1,$f8(a4) */

db0:
    /* 0x045DB0..0x045DD4 (second hit box). */
    r->d[2] = rd32(m, a4 + 0x100u);
    r->d[4] = rd32(m, a4 + 0x104u);
    r->d[3] = r->d[2];
    r->d[5] = r->d[4];
    r->d[2] -= 0x00001000u;
    r->d[3] += 0x00001000u;
    r->d[4] -= 0x00001000u;
    r->d[5] += 0x00002600u;
    push_long(m, r, 0x045E0Eu);                                       /* 0x045DD4 jsr $25676.l */
    push_long(m, r, 0x02567Au);                                       /* 0x025676 jsr $256aa(pc) */
    if (Gl_0256AA(m, r) < 0)
        return -1;
    if (Gl_025930(m, r) < 0)                                          /* 0x02567A bra.w $25930 (rts pops 0x45E0E) */
        return -1;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu);          /* 0x045DDA move.w d1,d0 */
    if ((r->d[1] & 0xFFFFu) == 0u) {                                  /* 0x045DDC beq.b $45e0e */
        goto e0e;
    }
    if (rd8(m, a4 + 0x006Fu) == 0u) {                                 /* 0x045DDE tst.b $6f(a4) ; 0x045DE2 bne */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] & 0x3FFFu); /* 0x045DE4 andi.w #$3fff,d0 */
        w = (uint16_t)(rd16(m, a4 + 0x00F2u) - (uint16_t)(r->d[0] & 0xFFFFu));
        wr16(m, a4 + 0x00F2u, w);                                     /* 0x045DE8 sub.w d0,$f2(a4) */
        if ((w & 0x8000u) != 0u) {
            return -1;                                                /* 0x045DEC bmi.w $45eea (0x045EEA path) */
        }
        if (rd8(m, a4 + 0x00FAu) == 0u && (int16_t)rd16(m, a4 + 0x00F2u) <= 0x27) {
            return -1;                                                /* 0x045DFE jsr $45ec2(pc) (0x45EC2 path) */
        }
    }
    if ((int16_t)rd16(m, a4 + 0x00F8u) >= 0) {                        /* 0x045E02 tst.w $f8(a4) ; 0x045E06 bpl.b $45e0e */
        goto e0e;
    }
    wr16(m, a4 + 0x00F8u, 0x0001u);                                   /* 0x045E08 move.w #$1,$f8(a4) */

e0e:
    r->a[0] = a4 + 0x0124u;                                           /* 0x045E0E lea.l $124(a4),a0 */
    push_long(m, r, 0x045E18u);                                       /* 0x045E12 jsr $307f8.l */
    if (Gl_0307F8(m, r) < 0)
        return -1;
    if ((r->d[1] & 0xFFFFu) == 0u) {                                  /* 0x045E18 beq.b $45e3a */
        goto e3a;
    }
    if (rd8(m, a4 + 0x006Fu) == 0u) {                                 /* 0x045E1A tst.b $6f(a4) ; 0x045E1E bne */
        d0 = r->d[1] & 0x3FFFu;                                       /* 0x045E20 move.w d1,d0 ; 0x045E22 andi.w #$3fff */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)d0;
        w = (uint16_t)(rd16(m, a4 + 0x00F2u) - (uint16_t)d0);          /* 0x045E26 sub.w d0,$f2(a4) */
        wr16(m, a4 + 0x00F2u, w);
        if ((w & 0x8000u) != 0u) {
            return -1;                                                /* 0x045E2A bmi.w $45eea (0x045EEA path) */
        }
    }
    /* 0x045E2E */
    if ((int16_t)rd16(m, a4 + 0x00F8u) >= 0) {                        /* 0x045E2E tst.w $f8(a4) ; 0x045E32 bpl.b $45e3a */
        goto e3a;
    }
    wr16(m, a4 + 0x00F8u, 0x0001u);                                   /* 0x045E34 move.w #$1,$f8(a4) */

e3a:
    r->a[0] = 0x000C143Eu;                                            /* 0x045E3A lea.l $c143e.l,a0 */
    r->d[3] = 0x0000002Au;                                            /* 0x045E40 moveq #$2a,d3 */
    if (rd32(m, a4 + 0x0108u) != 0u) {                                /* 0x045E42 tst.l $108(a4) ; 0x045E46 beq */
        r->d[3] = 0x00000030u;                                        /* 0x045E48 moveq #$30,d3 */
    }
    w = rd16(m, a4 + 0x00F8u);                                        /* 0x045E4A tst.w $f8(a4) ; 0x045E4E bmi.b $45e58 */
    if ((w & 0x8000u) == 0u) {
        w = (uint16_t)(w - 1u);
        wr16(m, a4 + 0x00F8u, w);                                     /* 0x045E50 subq.w #$1,$f8(a4) */
        if ((w & 0x8000u) == 0u) {
            r->d[3] = 0x00000002u;                                    /* 0x045E56 moveq #$2,d3 */
        }
    }

    r->d[5] = 0x00000000u;                                            /* 0x045E58 moveq #$0,d5 */
    if (rd8(m, a4 + 0x00FAu) != 0u) {                                 /* 0x045E5A tst.b $fa(a4) ; 0x045E5E beq */
        r->d[5] = 0x00000001u;                                        /* 0x045E60 moveq #$1,d5 */
    }
    d2 = rd32(m, a4 + 0x0108u);                                       /* 0x045E62 move.l $108(a4),d2 */
    r->d[2] = d2;
    r->d[0] = rd32(m, a4 + 0x100u);                                   /* 0x045E68/0x045E76 movem.l $100(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x104u);
    if (d2 == 0u) {
        push_long(m, r, 0x045E74u);                                   /* 0x045E6E jsr $2db44.l */
        if (Gl_02DB44(m, r) < 0)
            return -1;
    } else {
        push_long(m, r, 0x045E82u);                                   /* 0x045E7C jsr $29bd8.l */
        if (Gl_029BD8(m, r) < 0)
            return -1;
    }

    wr16(m, a4 + 0x00FCu, (uint16_t)r->d[0]);                         /* 0x045E82 movem.w d0-d1,$fc(a4) */
    wr16(m, a4 + 0x00FEu, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x00FBu, (uint8_t)r->d[4]);                           /* 0x045E88 move.b d4,$fb(a4) */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, a4 + 0x00F2u);        /* 0x045E8C move.w $f2(a4),d2 */
    if ((r->d[2] & 0x8000u) != 0u) {                                  /* 0x045E90 bmi.b $45ec0 */
        r->a[7] += 4u;                                                /* 0x045EC0 rts */
        return 0;
    }

    r->a[0] = a4 + 0x0124u;                                           /* 0x045E92 lea.l $124(a4),a0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x00FCu);     /* 0x045E96 movem.w $fc(a4),d0-d1 (sign-extended) */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x00FEu);
    r->d[5] = rd32(m, a4 + 0x100u);                                   /* 0x045E9C movem.l $100(a4),d5-d7 */
    r->d[6] = rd32(m, a4 + 0x104u);
    r->d[7] = rd32(m, a4 + 0x108u);
    if (r->d[7] == 0u) {                                              /* 0x045EA2 tst.l d7 ; 0x045EA4 bne */
        return Gl_0306E6(m, r);                                       /* 0x045EA6 jmp $306e6.l (tail, pops our PC) */
    }

    /* 0x045EAC swap d2 ; 0x045EAE move.w #$2,d2 ; 0x045EB2 move.w #$6,d3 */
    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0002u;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0006u;
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x00FBu);         /* 0x045EB6 move.b $fb(a4),d4 */
    return Gl_030446(m, r);                                           /* 0x045EBA jmp $30446.l (tail, pops our PC) */
}
