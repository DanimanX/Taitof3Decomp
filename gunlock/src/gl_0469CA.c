/* ROM 0x0469CA: one frame of the debris/bullet-hit object whose A4+0x184
 * callback is 0x469F2: it integrates the position at A4+0x190..0x198 (raw
 * velocity at +8 when +0x20F is clear, damped +0x19C otherwise), runs the two
 * 0x25676 hit boxes against the +0x182 hit points, the +0x1A8 0x307F8 scan,
 * then draws through 0x2D904/0x2DB44 and hands the sprite to 0x0306E6. */
#include "gl_auto.h"

int Gl_0469CA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0, d2;
    uint16_t w;

    if ((rd8(m, a4 + 0x6Cu) & 0x04u) != 0u) {            /* 0x0469CA btst.b #$2,$6c(a4) ; 0x0469D0 beq.w $46b56 */
        /* 0x0469D4 move.l #$469f2,$184(a4) ; 0x0469DC move.w #$5,$1ae(a4) */
        wr32(m, a4 + 0x184u, 0x000469F2u);
        wr16(m, a4 + 0x1AEu, 5u);
        /* 0x0469E2..0x0469EE: D0 = 0xC - ((A5-0x5CF0) >> 2) */
        w = (uint16_t)(rd16(m, a5 - 0x5CF0u) >> 2);      /* 0x0469E2 lsr.w #$2,d0 */
        w = (uint16_t)(0u - w);                          /* 0x0469E8 neg.w d0 */
        w = (uint16_t)(w + 0x0Cu);                       /* 0x0469EA addi.w #$c,d0 */
        r->d[0] = set_word(r->d[0], w);
        wr16(m, a4 + 0x1ACu, w);                         /* 0x0469EE move.w d0,$1ac(a4) */

        /* 0x0469F2 subq.w #$1,$1ac(a4) ; 0x0469F6 bpl.w $46b56 */
        w = (uint16_t)(rd16(m, a4 + 0x1ACu) - 1u);
        wr16(m, a4 + 0x1ACu, w);
        if ((int16_t)w < 0) {
            w = (uint16_t)(rd16(m, a4 + 0x1AEu) - 1u);   /* 0x0469FA subq.w #$1,$1ae(a4) */
            wr16(m, a4 + 0x1AEu, w);
            if ((int16_t)w < 0) {
                /* 0x046A48 move.l #$46b56,$184(a4) ; 0x046A50 bclr.b #$2,$6c(a4) ;
                   0x046A4C/0x046A56 (no capture reaches it yet, not counted) */
                return -1;
            }
            /* 0x046A00..0x046A44: redraw the debris via 0x3c830.
               0x046A3E jsr $3c830 (0x046A00 path; no capture reaches it yet, not counted) */
            return -1;
        }
    }

    /* 0x046B56 tst.b $20f(a4) ; 0x046B5A bne $46b92 */
    if (rd8(m, a4 + 0x20Fu) == 0u) {
        d0 = rd32(m, a4 + 8u) + 0xFFFFBC00u;             /* 0x046B5C..0x046B62 */
        r->d[1] = rd32(m, a4 + 12u) + rd32(m, a4 + 0x2D0u); /* 0x046B68 add.l $2d0(a4),d1 */
        d2 = rd32(m, a4 + 16u) + 0xFFFFE000u;            /* 0x046B6C */
        wr32(m, a4 + 0x190u, d0);                        /* 0x046B72 movem.l d0-d2,$190(a4) */
        wr32(m, a4 + 0x194u, r->d[1]);
        wr32(m, a4 + 0x198u, d2);
        /* 0x046B78 bra $46ba4 */
    } else {
        /* 0x046B92 movem.l $19c(a4),d0-d2 ; 0x046B98..0x046BA0 add.l d0-d2,$190..$198 */
        d0 = rd32(m, a4 + 0x19Cu);
        r->d[1] = rd32(m, a4 + 0x1A0u);
        d2 = rd32(m, a4 + 0x1A4u);
        wr32(m, a4 + 0x190u, rd32(m, a4 + 0x190u) + d0);
        wr32(m, a4 + 0x194u, rd32(m, a4 + 0x194u) + r->d[1]);
        wr32(m, a4 + 0x198u, rd32(m, a4 + 0x198u) + d2);
    }

    if ((int16_t)rd16(m, a4 + 0x182u) < 0)               /* 0x046BA4 tst.w $182(a4) ; 0x046BA8 bmi.w $46c9c */
        goto draw;
    if (rd32(m, a4 + 0x198u) != 0u)                      /* 0x046BAC tst.l $198(a4) ; 0x046BB0 bne.w $46c70 */
        goto scan;
    if (rd8(m, a4 + 0x18Au) != 0u)                       /* 0x046BB4 tst.b $18a(a4) ; 0x046BB8 bne.b $46c12 */
        goto box2;

    /* 0x046BBA first hit box, then 0x025676 */
    r->d[2] = rd32(m, a4 + 0x190u);
    r->d[4] = rd32(m, a4 + 0x194u);
    r->d[3] = r->d[2];
    r->d[5] = r->d[4];
    r->d[2] -= 0x00000800u;
    r->d[3] += 0x00000800u;
    r->d[4] -= 0x00004800u;
    r->d[5] -= 0x00002000u;
    push_long(m, r, 0x046BE4u);                          /* 0x046BDE jsr $25676.l */
    push_long(m, r, 0x02567Au);                          /* 0x025676 jsr $256aa(pc) */
    if (Gl_0256AA(m, r) < 0)
        return -1;
    if (Gl_025930(m, r) < 0)                             /* 0x02567A bra.w $25930 */
        return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[1] & 0xFFFFu)); /* 0x046BE4 move.w d1,d0 */
    if ((r->d[1] & 0xFFFFu) == 0u)                       /* 0x046BE6 beq.b $46c12 */
        goto box2;
    if (rd8(m, a4 + 0x6Fu) == 0u) {                      /* 0x046BE8 tst.b $6f(a4) ; 0x046BEC bne */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x3FFFu)); /* 0x046BEE andi.w #$3fff,d0 */
        w = (uint16_t)(rd16(m, a4 + 0x182u) - (uint16_t)(r->d[0] & 0xFFFFu));
        wr16(m, a4 + 0x182u, w);                         /* 0x046BF2 sub.w d0,$182(a4) */
        if ((int16_t)w < 0) {                            /* 0x046BF6 bmi.w $46d6c */
            /* 0x046D6C death path (no capture reaches it yet, not counted) */
            return -1;
        }
        if ((int16_t)rd16(m, a4 + 0x182u) > 0x23)        /* 0x046BFA cmpi.w #$23 ; 0x046C00 bgt */
            goto hit_timer;
        /* 0x046C02 jsr $46d44(pc) -> 0x046D44..0x046D68, which tail-jumps to 0x44baa
           with the 0x46C06 return address still on the stack. */
        r->d[0] = 0x00002000u;                           /* 0x046D44 move.l #$2000,d0 */
        push_long(m, r, 0x046D50u);                      /* 0x046D4A jsr $1f24.l */
        if (Gl_001F24(m, r) < 0)
            return -1;
        wr16(m, a5 - 0x4732u, (uint16_t)(rd16(m, a5 - 0x4732u) + 2u)); /* 0x046D50 addq.w #$2,-$4732(a5) */
        wr8(m, a4 + 0x18Au, 0xFFu);                      /* 0x046D54 st.b $18a(a4) */
        r->d[3] = set_word(r->d[3], (uint16_t)(rd16(m, a5 - 0x7F0Au) & 1u)); /* 0x046D58/0x046D5C */
        r->a[0] = 0x00044C0Au;                           /* 0x046D60 lea $44c0a(pc),a0 */
        r->a[2] = a4 + 0x190u;                           /* 0x046D64 lea $190(a4),a2 */
        push_long(m, r, 0x046C06u);                      /* the jsr 0x46d44 return address */
        if (Gl_044BAA(m, r) < 0)                         /* 0x046D68 jmp $44baa(pc) */
            return -1;
        goto hit_timer;
    }
hit_timer:
    if ((int16_t)rd16(m, a4 + 0x188u) >= 0)              /* 0x046C06 tst.w $188(a4) ; 0x046C0A bpl */
        goto box2;
    wr16(m, a4 + 0x188u, 1u);                            /* 0x046C0C move.w #$1,$188(a4) */

box2:
    /* 0x046C12 second hit box, then 0x025676 */
    r->d[2] = rd32(m, a4 + 0x190u);
    r->d[4] = rd32(m, a4 + 0x194u);
    r->d[3] = r->d[2];
    r->d[5] = r->d[4];
    r->d[2] -= 0x00001000u;
    r->d[3] += 0x00001000u;
    r->d[4] -= 0x00002000u;
    r->d[5] += 0x00003800u;
    push_long(m, r, 0x046C3Cu);                          /* 0x046C36 jsr $25676.l */
    push_long(m, r, 0x02567Au);                          /* 0x025676 jsr $256aa(pc) */
    if (Gl_0256AA(m, r) < 0)
        return -1;
    if (Gl_025930(m, r) < 0)                             /* 0x02567A bra.w $25930 */
        return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[1] & 0xFFFFu)); /* 0x046C3C move.w d1,d0 */
    if ((r->d[1] & 0xFFFFu) == 0u)                       /* 0x046C3E beq.b $46c70 */
        goto scan;
    if (rd8(m, a4 + 0x6Fu) == 0u) {                      /* 0x046C40 tst.b $6f(a4) ; 0x046C44 bne */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x3FFFu)); /* 0x046C46 andi.w #$3fff,d0 */
        w = (uint16_t)(rd16(m, a4 + 0x182u) - (uint16_t)(r->d[0] & 0xFFFFu));
        wr16(m, a4 + 0x182u, w);                         /* 0x046C4A sub.w d0,$182(a4) */
        if ((int16_t)w < 0) {                            /* 0x046C4E bmi.w $46d6c */
            /* 0x046D6C death path (no capture reaches it yet, not counted) */
            return -1;
        }
        if (rd8(m, a4 + 0x18Au) != 0u)                   /* 0x046C52 tst.b $18a(a4) ; 0x046C56 bne */
            goto hit_timer2;
        if ((int16_t)rd16(m, a4 + 0x182u) > 0x23)        /* 0x046C58 cmpi.w #$23 ; 0x046C5E bgt */
            goto hit_timer2;
        /* 0x046C60 jsr $46d44(pc): same 0x046D44 body, return address 0x046C64. */
        r->d[0] = 0x00002000u;                           /* 0x046D44 move.l #$2000,d0 */
        push_long(m, r, 0x046D50u);                      /* 0x046D4A jsr $1f24.l */
        if (Gl_001F24(m, r) < 0)
            return -1;
        wr16(m, a5 - 0x4732u, (uint16_t)(rd16(m, a5 - 0x4732u) + 2u)); /* 0x046D50 addq.w #$2,-$4732(a5) */
        wr8(m, a4 + 0x18Au, 0xFFu);                      /* 0x046D54 st.b $18a(a4) */
        r->d[3] = set_word(r->d[3], (uint16_t)(rd16(m, a5 - 0x7F0Au) & 1u)); /* 0x046D58/0x046D5C */
        r->a[0] = 0x00044C0Au;                           /* 0x046D60 lea $44c0a(pc),a0 */
        r->a[2] = a4 + 0x190u;                           /* 0x046D64 lea $190(a4),a2 */
        push_long(m, r, 0x046C64u);                      /* the jsr 0x46d44 return address */
        if (Gl_044BAA(m, r) < 0)                         /* 0x046D68 jmp $44baa(pc) */
            return -1;
        goto hit_timer2;
    }
hit_timer2:
    if ((int16_t)rd16(m, a4 + 0x188u) >= 0)              /* 0x046C64 tst.w $188(a4) ; 0x046C68 bpl */
        goto scan;
    wr16(m, a4 + 0x188u, 1u);                            /* 0x046C6A move.w #$1,$188(a4) */

scan:
    r->a[0] = a4 + 0x1A8u;                               /* 0x046C70 lea.l $1a8(a4),a0 */
    push_long(m, r, 0x046C7Au);                          /* 0x046C74 jsr $307f8.l */
    if (Gl_0307F8(m, r) < 0)
        return -1;
    if ((r->d[1] & 0xFFFFu) == 0u)                       /* 0x046C7A beq.b $46c9c */
        goto draw;
    if (rd8(m, a4 + 0x6Fu) == 0u) {                      /* 0x046C7C tst.b $6f(a4) ; 0x046C80 bne */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[1] & 0x3FFFu)); /* 0x046C82 move.w d1,d0 ; 0x046C84 andi.w #$3fff */
        w = (uint16_t)(rd16(m, a4 + 0x182u) - (uint16_t)(r->d[0] & 0xFFFFu));
        wr16(m, a4 + 0x182u, w);                         /* 0x046C88 sub.w d0,$182(a4) */
        if ((int16_t)w < 0) {                            /* 0x046C8C bmi.w $46d6c */
            /* 0x046D6C death path (no capture reaches it yet, not counted) */
            return -1;
        }
    }
    if ((int16_t)rd16(m, a4 + 0x188u) >= 0)              /* 0x046C90 tst.w $188(a4) ; 0x046C94 bpl */
        goto draw;
    wr16(m, a4 + 0x188u, 1u);                            /* 0x046C96 move.w #$1,$188(a4) */

draw:
    r->d[3] = 0x0000002Au;                               /* 0x046C9C moveq #$2a,d3 */
    if (rd32(m, a4 + 0x198u) != 0u)                      /* 0x046C9E tst.l $198(a4) ; 0x046CA2 beq */
        r->d[3] = 0x00000030u;                           /* 0x046CA4 moveq #$30,d3 */
    w = rd16(m, a4 + 0x188u);                            /* 0x046CA6 tst.w $188(a4) ; 0x046CAA bmi */
    if ((int16_t)w >= 0) {
        w = (uint16_t)(w - 1u);                          /* 0x046CAC subq.w #$1,$188(a4) */
        wr16(m, a4 + 0x188u, w);
        if ((int16_t)w >= 0)                             /* 0x046CB0 bmi */
            r->d[3] = 0x00000002u;                       /* 0x046CB2 moveq #$2,d3 */
    }

    d2 = rd32(m, a4 + 0x198u);                           /* 0x046CC0 move.l $198(a4),d2 */
    r->d[2] = d2;
    r->d[0] = rd32(m, a4 + 0x190u);                      /* 0x046CBA movem.l $190(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x194u);
    if (d2 == 0u) {
        r->a[0] = 0x000C1432u;                           /* 0x046CB4 lea $c1432.l,a0 */
        push_long(m, r, 0x046CCCu);                      /* 0x046CC6 jsr $2d904.l */
        if (Gl_02D904(m, r) < 0)
            return -1;
    } else {
        r->a[0] = 0x000C1432u;                           /* 0x046CB4 lea $c1432.l,a0 */
        push_long(m, r, 0x046CD4u);                      /* 0x046CCE jsr $29ab2.l */
        if (Gl_029AB2(m, r) < 0)
            return -1;
    }

    r->a[0] = 0x000C141Au;                               /* 0x046CD4 lea $c141a.l,a0 */
    r->d[5] = 0u;                                        /* 0x046CDA moveq #$0,d5 */
    if (rd8(m, a4 + 0x18Au) != 0u)                       /* 0x046CDC tst.b $18a(a4) ; 0x046CE0 beq */
        r->d[5] = 1u;                                    /* 0x046CE2 moveq #$1,d5 */
    d2 = rd32(m, a4 + 0x198u);                           /* 0x046CEA move.l $198(a4),d2 */
    r->d[2] = d2;
    r->d[0] = rd32(m, a4 + 0x190u);                      /* 0x046CE4 movem.l $190(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x194u);
    if (d2 == 0u) {
        push_long(m, r, 0x046CF6u);                      /* 0x046CF0 jsr $2db44.l */
        if (Gl_02DB44(m, r) < 0)
            return -1;
    } else {
        r->d[2] = d2 + 0x100u;                           /* 0x046CF8 addi.l #$100,d2 */
        push_long(m, r, 0x046D04u);                      /* 0x046CFE jsr $29bd8.l */
        if (Gl_029BD8(m, r) < 0)
            return -1;
    }

    wr16(m, a4 + 0x18Cu, (uint16_t)r->d[0]);             /* 0x046D04 movem.w d0-d1,$18c(a4) */
    wr16(m, a4 + 0x18Eu, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x18Bu, (uint8_t)r->d[4]);               /* 0x046D0A move.b d4,$18b(a4) */
    r->d[2] = set_word(r->d[2], rd16(m, a4 + 0x182u));   /* 0x046D0E move.w $182(a4),d2 */
    if ((int16_t)(r->d[2] & 0xFFFFu) < 0) {              /* 0x046D12 bmi.b $46d42 */
        r->a[7] += 4u;                                   /* 0x046D42 rts */
        return 0;
    }

    r->a[0] = a4 + 0x1A8u;                               /* 0x046D14 lea.l $1a8(a4),a0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x18Cu); /* 0x046D18 movem.w $18c(a4),d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x18Eu);
    r->d[5] = rd32(m, a4 + 0x190u);                      /* 0x046D1E movem.l $190(a4),d5-d7 */
    r->d[6] = rd32(m, a4 + 0x194u);
    r->d[7] = rd32(m, a4 + 0x198u);
    if (r->d[7] == 0u)                                   /* 0x046D24 tst.l d7 ; 0x046D26 bne */
        return Gl_0306E6(m, r);                          /* 0x046D28 jmp $306e6.l */

    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);         /* 0x046D2E swap d2 */
    r->d[2] = set_word(r->d[2], 2u);                     /* 0x046D30 move.w #$2,d2 */
    r->d[3] = set_word(r->d[3], 6u);                     /* 0x046D34 move.w #$6,d3 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x18Bu); /* 0x046D38 move.b $18b(a4),d4 */
    return Gl_030446(m, r);                              /* 0x046D3C jmp $30446.l */
}
