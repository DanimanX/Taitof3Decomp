/* ROM 0x0BE30C: "continue?" prompt step. Marks the object live (w[A4] = 1),
 * and depending on bit (w[A4+4]+2) of the countdown bit mask at A5-0x6108 it
 * either resets the score field (+0x5E, +0x6) and re-seeds +0x3C from
 * A5-0x6104, or BCD-rescales the score in +0x5E by 100 with the +1 remainder
 * clamped to 0x63. Then +0x4C = 0x258, waits until A5-0x6104 == +0x3C
 * (re-seeding both on every change), runs the input/menu step 0xBE906 and
 * finally stores the next handler 0xBE380 at +0x8 (or falls into the
 * continue-screen state at 0xBE3BC when W[A4] went negative):
 *
 *   0BE30C  w[A4] = 1 ; d0 = w[A4+4] ; d1 = l[A5-0x6108] ; d0 += 2 ;
 *           btst.l d0,d1 -> 0BE334
 *   0BE31E  w[A4+6] = 0 ; l[A4+0x5E] = 0 ; w[A4+0x3C] = w[A5-0x6104] ;
 *           jsr 0xC3904
 *   0BE334  w[A4+6] += 1 ; BCD rescale of l[A4+0x5E]
 *   0BE366  w[A4+0x4C] = 0x258 ; until w[A5-0x6104] == w[A4+0x3C]:
 *           w[A4+0x3C] = w[A5-0x6104] ; w[A4+0x4C] = 0x258 ; jsr 0xC3904
 *   0BE38A  bsr 0xBE906 ; a0 = 0xBE3BC ; b[A4+0x8DA] = 0 ;
 *           if w[A4] < 0 -> jmp 0xBE3BC ; b[A4+0x8DA] = 0xFF ;
 *           l[A4+0x8] = 0xBE380 ; rts
 */
#include "ea_auto.h"

/* ROM 0x000C2872: invert the low byte of the player-1/2 switch shadow
 * (A5-0x7F47/-0x7F48, or -0x7F43/-0x7F44 when W[A4+4] is set) and return it
 * in D0's low word. */
static void s_C2872(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint8_t b;

    if (rd16(m, a4 + 0x04u) == 0u) {              /* 0x0C2872 tst.w $4(a4) */
        b = rd8(m, a5 - 0x7F47u);                 /* 0x0C2878 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint32_t)b;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] << 8);
        b = rd8(m, a5 - 0x7F48u);                 /* 0x0C287E */
    } else {
        b = rd8(m, a5 - 0x7F43u);                 /* 0x0C2884 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint32_t)b;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] << 8);
        b = rd8(m, a5 - 0x7F44u);                 /* 0x0C288A */
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint32_t)b;
    /* 0x0C288E not.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint32_t)(uint8_t)~(uint8_t)r->d[0];
    r->a[7] += 4u;                                /* 0x0C2890 rts */
}

/* ROM 0x000C3904: hide the four sprite slots at +0x108..+0x14E (0xFF) and
 * clear the 0x30 records of 0x20 bytes at +0x214. */
static void s_C3904(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t a0;
    uint16_t i;

    /* 0x0C3904 movem.l d0/a0,-(a7) */
    r->a[7] = sp - 8u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);

    r->d[0] = 0xFFFFFFFFu;                        /* 0x0C3908 moveq #$ff (sign-extends) */
    wr16(m, a4 + 0x14Cu, (uint16_t)r->d[0]);      /* 0x0C390A move.w d0 */
    wr16(m, a4 + 0x14Eu, (uint16_t)r->d[0]);      /* 0x0C390E */
    wr16(m, a4 + 0x108u, (uint16_t)r->d[0]);      /* 0x0C3912 */
    wr16(m, a4 + 0x10Au, (uint16_t)r->d[0]);      /* 0x0C3916 */
    a0 = a4 + 0x214u;                             /* 0x0C391A lea.l $214(a4),a0 */
    r->d[0] = set_word(r->d[0], 0x002Fu);         /* 0x0C391E move.w #$2f,d0 */
    i = 0x2Fu;
    for (;;) {
        wr16(m, a0, 0u);                          /* 0x0C3922 clr.w (a0) */
        a0 += 0x20u;                              /* 0x0C3924 lea.l $20(a0),a0 */
        i = (uint16_t)(i - 1u);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)i;
        if (i == 0xFFFFu)                         /* 0x0C3928 dbra d0 */
            break;
    }

    r->d[0] = rd32(m, r->a[7] + 0u);              /* 0x0C392C movem.l (a7)+ */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;                            /* 0x0C3930 rts */
}

/* CMP2.W: C is set when Dn lies outside the signed bound pair at EA. */
static int cmp2_in(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lb = (int16_t)rd16(m, ea);
    int16_t ub = (int16_t)rd16(m, ea + 2u);
    int16_t w = (int16_t)v;

    return w >= lb && w <= ub;
}

/* ---- sound dispatcher 0x2F3A and its handlers (shared with 0x130E5C) ---- */
/* ROM 0x003706: slope-corrected pitch byte from A5-0x7F2A, stored at
 * A5-0x7E18 (D0 is preserved; A5-0x7E1C picks the sign of the correction). */
static void s_3706(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = (r->d[0] & 0xFFFF0000u) | (uint32_t)rd16(m, a5 - 0x7F2Au);
    int16_t v;

    if (rd16(m, a5 - 0x7E1Cu) != 0u) {                    /* 0x003710 */
        v = (int16_t)(uint16_t)(d0 - 0x20u);              /* 0x003716 */
        if (v >= 0) {                                     /* 0x00371A bge */
            v = (int16_t)rd16(m, a5 - 0x7E1Au);
        } else {
            int32_t p = (int32_t)v * (int16_t)rd16(m, a5 - 0x7E1Au);
            v = (int16_t)(uint16_t)(p >> 8);              /* 0x00371C/0x003720 */
            v = (int16_t)(uint16_t)(v + rd16(m, a5 - 0x7E1Au));
        }
    } else {
        v = (int16_t)(uint16_t)(d0 - 0x20u);              /* 0x003728 */
        if (v > 0) {                                      /* 0x00372C ble */
            int32_t p = (int32_t)v * (int16_t)rd16(m, a5 - 0x7E1Au);
            v = (int16_t)(uint16_t)(p >> 8);              /* 0x00372E/0x003732 */
            v = (int16_t)(uint16_t)(0u - (uint16_t)v);    /* 0x003734 neg.w */
            v = (int16_t)(uint16_t)(v + rd16(m, a5 - 0x7E1Au));
        } else {
            v = (int16_t)rd16(m, a5 - 0x7E1Au);           /* 0x00373C */
        }
    }
    wr8(m, a5 - 0x7E18u, (uint8_t)((uint8_t)v & 0x7Fu));  /* 0x003740/0x003744 */
    r->a[7] += 4u;                                        /* 0x00374C rts */
}

/* ROM 0x002F8E: handler 0 (object command 0x1E), single or double note. */
static void h_2F8E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0 = r->a[0];
    uint32_t d0 = (uint32_t)rd8(m, a0);                   /* 0x002F8E/0x002F90 */
    uint8_t note;
    uint8_t alt;

    if ((int8_t)d0 < 0)                                   /* 0x002F92 bmi.b $2fd0 */
        goto L2FD0;

    /* 0x002F94 lea.l -$7eac(a5),a2 ; 0x002F98 move.b (a0),(a2,d0.w) */
    wr8(m, a5 - 0x7EACu + d0, (uint8_t)rd8(m, a0));
    /* 0x002F9C..0x002FA6 record 0x381 with byte (a0) */
    wr16(m, a5 - 0x7E2Cu, 0x0381u);
    wr8(m, a5 - 0x7E2Au, rd8(m, a0));
    r->a[2] = a5 - 0x7E28u;
    push_long(m, r, 0x002FAAu);
    Ea_002E8C(m, r);

    wr16(m, a5 - 0x7E1Cu, 0u);                            /* 0x002FAA */
    wr16(m, a5 - 0x7E1Au, 0u);                            /* 0x002FAE */
    wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));                /* 0x002FB2 */
    push_long(m, r, 0x002FBCu);                           /* 0x002FB8 bsr.w $3706 */
    s_3706(m, r);

    /* 0x002FBC..0x002FCA record 0x486 with byte (a0) and the pitch */
    wr16(m, a5 - 0x7E2Cu, 0x0486u);
    wr8(m, a5 - 0x7E2Au, rd8(m, a0));
    wr8(m, a5 - 0x7E29u, rd8(m, a5 - 0x7E18u));
    r->a[2] = a5 - 0x7E28u;
    push_long(m, r, 0x002FCEu);
    Ea_002E8C(m, r);
    r->a[7] += 4u;                                        /* 0x002FCE rts */
    return;

L2FD0:
    /* 0x002FD0 andi.b #$7f,d0 ; 0x002FD8 move.b (a0),(a2,d0.w) ;
     * 0x002FDC move.b d0,d2 */
    d0 = (uint32_t)((uint8_t)d0 & 0x7Fu);
    note = (uint8_t)rd8(m, a0);
    alt = (uint8_t)d0;
    wr8(m, a5 - 0x7EACu + d0, note);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | alt;

    /* 0x002FDE..0x002FE8 */
    wr16(m, a5 - 0x7E2Cu, 0x0381u);
    wr8(m, a5 - 0x7E2Au, note);
    r->a[2] = a5 - 0x7E28u;
    push_long(m, r, 0x002FECu);
    Ea_002E8C(m, r);

    wr16(m, a5 - 0x7E1Cu, 0u);                            /* 0x002FEC */
    wr16(m, a5 - 0x7E1Au, 0u);                            /* 0x002FF0 */
    wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));                /* 0x002FF4 */
    push_long(m, r, 0x002FFEu);                           /* 0x002FFA bsr.w $3706 */
    s_3706(m, r);

    /* 0x002FFE..0x00300C: 0x486 with the note */
    wr16(m, a5 - 0x7E2Cu, 0x0486u);
    wr8(m, a5 - 0x7E2Au, note);
    wr8(m, a5 - 0x7E29u, rd8(m, a5 - 0x7E18u));
    r->a[2] = a5 - 0x7E28u;
    push_long(m, r, 0x003010u);
    Ea_002E8C(m, r);

    /* 0x003010..0x00301E: 0x486 with the second note */
    wr16(m, a5 - 0x7E2Cu, 0x0486u);
    wr8(m, a5 - 0x7E2Au, alt);
    wr8(m, a5 - 0x7E29u, rd8(m, a5 - 0x7E18u));
    r->a[2] = a5 - 0x7E28u;
    push_long(m, r, 0x003022u);
    Ea_002E8C(m, r);
    r->a[7] += 4u;                                        /* 0x003022 rts */
}

/* ROM 0x003024: handler 1, 0x381 + 0x486 pitch + 0x488 with +2(a0). */
static void h_3024(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0 = r->a[0];
    uint32_t d0 = (uint32_t)rd8(m, a0) & 0x7Fu;           /* 0x003024..0x003028 */

    wr8(m, a5 - 0x7EACu + d0, rd8(m, a0));                /* 0x00302C/0x003030 */
    wr16(m, a5 - 0x7E2Cu, 0x0381u);                       /* 0x003034..0x00303C */
    wr8(m, a5 - 0x7E2Au, rd8(m, a0));
    r->a[2] = a5 - 0x7E28u;
    push_long(m, r, 0x003042u);
    Ea_002E8C(m, r);

    wr16(m, a5 - 0x7E1Cu, 0u);                            /* 0x003042 */
    wr16(m, a5 - 0x7E1Au, 0u);                            /* 0x003046 */
    wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));                /* 0x00304A */
    push_long(m, r, 0x003054u);                           /* 0x003050 bsr.w $3706 */
    s_3706(m, r);

    wr16(m, a5 - 0x7E2Cu, 0x0486u);                       /* 0x003054..0x003062 */
    wr8(m, a5 - 0x7E2Au, rd8(m, a0));
    wr8(m, a5 - 0x7E29u, rd8(m, a5 - 0x7E18u));
    r->a[2] = a5 - 0x7E28u;
    push_long(m, r, 0x003066u);
    Ea_002E8C(m, r);

    wr16(m, a5 - 0x7E2Cu, 0x0488u);                       /* 0x003066..0x003074 */
    wr8(m, a5 - 0x7E2Au, rd8(m, a0));
    wr8(m, a5 - 0x7E29u, rd8(m, a0 + 2u));
    r->a[2] = a5 - 0x7E28u;
    push_long(m, r, 0x003078u);
    Ea_002E8C(m, r);
    r->a[7] += 4u;                                        /* 0x003078 rts */
}

/* ROM 0x00307A: handler 2, live-track lookup plus 0x68D/0x68E and a
 * duration written through the two addresses pushed on the stack. */
static void h_307A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0 = r->a[0];
    uint32_t sp = r->a[7];
    uint32_t d0;
    uint32_t adr1, adr2;
    uint8_t b0;

    /* 0x00307A..0x003084: d0 = ((byte(a0) - 1) << 3) + byte $2(a0) */
    d0 = (uint32_t)rd8(m, a0);
    d0 = (d0 - 1u) & 0xFFFFu;
    d0 = (d0 << 3) & 0xFFFFu;
    d0 = (d0 + (uint32_t)rd8(m, a0 + 2u)) & 0xFFFFu;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;

    /* 0x003088 pea.l $9eae(a5,d0.w*2) ; 0x00308E pea.l $9e8f(a5,d0.w) */
    adr2 = a5 + 0x9EAEu + d0 * 2u;
    adr1 = a5 + 0x9E8Fu + d0;
    r->a[7] = sp - 8u;
    wr32(m, r->a[7], adr2);
    wr32(m, r->a[7] + 4u, adr1);

    /* 0x003094 tst.w ; 0x00309A beq.b $30b8 */
    if (rd16(m, adr2) == 0u || rd8(m, adr1) == 0u)        /* 0x00309C/0x0030A2 */
        goto L30B8;

    b0 = rd8(m, adr1);                                    /* 0x00309C move.b ... ,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint32_t)b0;
    wr16(m, a5 - 0x7E2Cu, 0x058Fu);                       /* 0x0030A4..0x0030B4 */
    wr8(m, a5 - 0x7E2Au, rd8(m, a0));
    wr8(m, a5 - 0x7E29u, rd8(m, a0 + 2u));
    wr8(m, a5 - 0x7E28u, b0);
    r->a[2] = a5 - 0x7E27u;
    push_long(m, r, 0x0030B8u);
    Ea_002E8C(m, r);

L30B8:
    wr16(m, a5 - 0x7E2Cu, 0x068Du);                       /* 0x0030B8..0x0030CA */
    wr8(m, a5 - 0x7E2Au, rd8(m, a0));
    wr8(m, a5 - 0x7E29u, rd8(m, a0 + 2u));
    wr8(m, a5 - 0x7E28u, rd8(m, a0 + 3u));
    wr8(m, a5 - 0x7E27u, rd8(m, a0 + 4u));
    r->a[2] = a5 - 0x7E26u;
    push_long(m, r, 0x0030D2u);
    Ea_002E8C(m, r);

    wr16(m, a5 - 0x7E1Cu, 0xFFFFu);                       /* 0x0030D2 move.w #$ffff */
    wr16(m, a5 - 0x7E1Au, 0u);                            /* 0x0030D8 */
    wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));                /* 0x0030DC */
    push_long(m, r, 0x0030E6u);                           /* 0x0030E2 bsr.w $3706 */
    s_3706(m, r);

    wr16(m, a5 - 0x7E2Cu, 0x068Eu);                       /* 0x0030E6..0x0030FC */
    wr8(m, a5 - 0x7E2Au, rd8(m, a0));
    wr8(m, a5 - 0x7E29u, rd8(m, a0 + 2u));
    wr8(m, a5 - 0x7E28u, rd8(m, a0 + 5u));
    wr8(m, a5 - 0x7E27u, rd8(m, a5 - 0x7E18u));
    r->a[2] = a5 - 0x7E26u;
    push_long(m, r, 0x003100u);
    Ea_002E8C(m, r);

    /* 0x003100 movea.l (a7)+,a2 ; 0x003102 move.b $5(a0),(a2) */
    r->a[2] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    wr8(m, r->a[2], rd8(m, a0 + 5u));

    /* 0x003106 movea.l (a7)+,a2 ; 0x003108..0x00310E d0 = ext.w(byte $6(a0)) */
    r->a[2] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[0] = (uint32_t)(int32_t)(int16_t)(int8_t)rd8(m, a0 + 6u);
    /* 0x003110 bmi.b $311a */
    if ((int16_t)r->d[0] >= 0) {
        /* 0x003112 bne.b $3116 ; 0x003114 moveq #$1,d0 */
        if ((int16_t)r->d[0] == 0)
            r->d[0] = 1u;
        /* 0x003116 muls.w #$3c,d0 */
        r->d[0] = (uint32_t)(int32_t)(int16_t)((int16_t)r->d[0] * 0x3C);
    }
    /* 0x00311A move.w d0,(a2) */
    wr16(m, r->a[2], (uint16_t)r->d[0]);
    r->a[7] += 4u;                                        /* 0x00311C rts */
}

/* ROM 0x002F3A: sound-command dispatcher. Arg word at $1C(a7) indexes the
 * object table at l[A5-0x7EB4]; the object's first byte selects one of the
 * five handlers in the offset table at 0x2F84 (0x2F8E, 0x3024, 0x307A,
 * 0x311E, 0x3134), then the DPRAM counter at 0xC00480 is doubled back. */
static int s_2F3A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a1, d0;
    uint16_t off;

    /* 0x002F3A movem.l d0-d2/a0-a2,-(a7) */
    r->a[7] = sp - 24u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);
    wr32(m, r->a[7] + 20u, r->a[2]);

    /* 0x002F3E tst.b -$7eb0(a5) ; 0x002F42 bne.b $2f7e */
    if (rd8(m, a5 - 0x7EB0u) == 0u) {
        /* 0x002F44 move.w $1c(a7),d0 ; 0x002F48 bmi.b $2f7e */
        d0 = (uint32_t)rd16(m, r->a[7] + 0x1Cu);
        r->d[0] = d0;
        if ((int16_t)d0 >= 0) {
            /* 0x002F4A move.w $8334.l,d2 ; 0x002F50 cmp.w d2,d0 ; 0x002F52 bgt */
            r->d[2] = (uint32_t)rd16(m, 0x00008334u);
            if ((int16_t)d0 <= (int16_t)r->d[2]) {
                /* 0x002F54 lea.l $c00000.l,a1 ; 0x002F5A move.w $480(a1),d1 ;
                 * 0x002F5E lsr.w #$1,d1 */
                a1 = 0xC00000u;
                r->a[1] = a1;
                r->d[1] = (uint32_t)(rd16(m, a1 + 0x0480u) >> 1);
                r->a[0] = rd32(m, a5 - 0x7EB4u);       /* 0x002F60 */
                r->a[0] = rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 4));
                r->d[0] = 0u;                          /* 0x002F68 moveq #$0,d0 */
                r->d[0] = (uint32_t)rd8(m, r->a[0]);   /* 0x002F6A move.b (a0)+,d0 */
                r->a[0] += 1u;

                /* 0x002F6C move.w $2f84(pc,d0.w),d0 — brief PC-indexed EA,
                 * base 0x2F6E + 0x16 = 0x2F84, byte offset from the command */
                off = rd16(m, 0x002F84u + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]);
                r->d[0] = (uint32_t)off;

                /* 0x002F74 jsr $2f84(pc,d0.w) — target 0x2F84 + offset */
                switch (off) {
                case 0x000Au:                          /* 0x002F8E */
                    push_long(m, r, 0x002F78u);
                    h_2F8E(m, r);
                    break;
                case 0x00A0u:                          /* 0x003024 */
                    push_long(m, r, 0x002F78u);
                    h_3024(m, r);
                    break;
                case 0x00F6u:                          /* 0x00307A */
                    push_long(m, r, 0x002F78u);
                    h_307A(m, r);
                    break;
                case 0x019Au:                          /* 0x00311E */
                    push_long(m, r, 0x002F78u);
                    Ea_00311E(m, r);
                    break;
                case 0x01B0u:                          /* 0x003134: bare rts */
                    break;
                default:
                    r->a[7] += 4u;                     /* 0x002F82 rts */
                    return -1;                         /* outside the table */
                }

                /* 0x002F78 add.w d1,d1 ; 0x002F7A move.w d1,$480(a1) */
                r->d[1] = (r->d[1] + r->d[1]) & 0xFFFFu;
                wr16(m, a1 + 0x0480u, (uint16_t)r->d[1]);
            }
        }
    }

    /* 0x002F7E movem.l (a7)+,d0-d2/a0-a2 ; 0x002F82 rts */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[7] = sp + 4u;
    return 0;
}


/* ROM 0x000BE906: input/menu step for the continue prompt. Reads the switch
 * shadow via 0xC2872 into D7, fires sound 0xB2 on each of bits 10/11, moves
 * the +0x4E menu index inside 0..2, mirrors it against the player-2 object at
 * A3, and either kills the object (W[A4] = -1) or counts +0x4C down. */
static void s_BE906(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], a3 = r->a[3];

    push_long(m, r, 0x000BE90Cu);                 /* 0x0BE906 jsr $c2872.l */
    s_C2872(m, r);

    r->d[7] = set_word(r->d[7], (uint16_t)r->d[0]);  /* 0x0BE90C move.w d0,d7 */
    r->d[6] = 0u;                                    /* 0x0BE90E moveq #$0,d6 */

    /* 0x0BE910 btst.b #$a,d7 ; 0x0BE914 beq.b $be924 */
    if (r->d[7] & (1u << 10)) {
        r->d[6] = 1u;                                /* 0x0BE916 moveq #$1,d6 */
        push_word(m, r, 0x00B2u);                    /* 0x0BE918 */
        push_long(m, r, 0x000BE922u);
        s_2F3A(m, r);
        r->a[7] += 2u;                               /* 0x0BE922 addq.l #$2,a7 */
    }
    /* 0x0BE924 btst.b #$b,d7 ; 0x0BE928 beq.b $be938 */
    if (r->d[7] & (1u << 11)) {
        r->d[6] = 1u;                                /* 0x0BE92A */
        push_word(m, r, 0x00B2u);                    /* 0x0BE92C */
        push_long(m, r, 0x000BE936u);
        s_2F3A(m, r);
        r->a[7] += 2u;                               /* 0x0BE936 */
    }

    /* 0x0BE938 add.w d6,$4e(a4) ; 0x0BE93C move.w $4e(a4),d0 */
    wr16(m, a4 + 0x4Eu, (uint16_t)(rd16(m, a4 + 0x4Eu) + (uint16_t)r->d[6]));
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x4Eu));

    /* 0x0BE940 cmp2.w (0x09f4,PC),d0  EA = 0x0BE944+0x09F4 = 0xBF338
     * (bounds 0x0000..0x0002) ; 0x0BE946 bcc.b $be958 */
    if (!cmp2_in(m, 0xBF338u, (uint16_t)r->d[0])) {
        /* 0x0BE948 tst.w d0 ; 0x0BE94A bmi.b $be952 */
        if ((int16_t)r->d[0] >= 0)
            wr16(m, a4 + 0x4Eu, 0u);                 /* 0x0BE94C clr.w */
        else
            wr16(m, a4 + 0x4Eu, 2u);                 /* 0x0BE952 move.w #$2 */
    }

    /* 0x0BE958 tst.w (a3) ; 0x0BE95A beq.b $be98a */
    if (rd16(m, a3) != 0u) {
        /* 0x0BE95C move.w $4e(a4),d0 ; 0x0BE960 cmp.w $4e(a3),d0 ;
         * 0x0BE964 bne.b $be98a */
        r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x4Eu));
        if (rd16(m, a3 + 0x4Eu) == (uint16_t)r->d[0]) {
            /* 0x0BE966 tst.w d6 ; 0x0BE968 bmi.b $be97e */
            if ((int16_t)r->d[6] >= 0) {
                /* 0x0BE96A addq.w #1 ; 0x0BE96E move.w ; 0x0BE972 cmp.w
                 * (0x09c6,PC) = 0xBF33A ; 0x0BE976 bls.b $be98a */
                wr16(m, a4 + 0x4Eu, (uint16_t)(rd16(m, a4 + 0x4Eu) + 1u));
                r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x4Eu));
                if ((uint16_t)r->d[0] > rd16(m, 0xBF33Au))
                    wr16(m, a4 + 0x4Eu, 0u);         /* 0x0BE978 clr.w */
            } else {
                /* 0x0BE97E subq.w #1 ; 0x0BE982 bpl.b $be98a ;
                 * 0x0BE984 move.w (0x09b4,PC) = 0xBF33A,$4e(a4) */
                wr16(m, a4 + 0x4Eu, (uint16_t)(rd16(m, a4 + 0x4Eu) - 1u));
                if ((int16_t)rd16(m, a4 + 0x4Eu) < 0)
                    wr16(m, a4 + 0x4Eu, rd16(m, 0xBF33Au));
            }
        }
    }

    /* 0x0BE98A btst.b #$c,d7 ; 0x0BE98E bne.b $be9a6 */
    if (r->d[7] & (1u << 12)) {
        wr16(m, a4, 0xFFFFu);                        /* 0x0BE9A6 move.w #$ffff */
    } else if (rd16(m, a5 + 0x1BEEu) != 0u) {        /* 0x0BE990 tst.w $1bee(a5) */
        /* 0x0BE996 cmpi.w #$5,-$6104(a5) ; 0x0BE99C beq.b $be9a6 ;
         * 0x0BE99E bra.b $be9aa */
        if (rd16(m, a5 - 0x6104u) == 5u)
            wr16(m, a4, 0xFFFFu);
    } else {
        /* 0x0BE9A0 subq.w #1,$4c(a4) ; 0x0BE9A4 bpl.b $be9aa */
        wr16(m, a4 + 0x4Cu, (uint16_t)(rd16(m, a4 + 0x4Cu) - 1u));
        if ((int16_t)rd16(m, a4 + 0x4Cu) < 0)
            wr16(m, a4, 0xFFFFu);
    }
    r->a[7] += 4u;                                   /* 0x0BE9AA rts */
}

int Ea_0BE30C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];

    wr16(m, a4, 1u);                              /* 0x0BE30C move.w #$1,(a4) */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 4u));        /* 0x0BE310 */
    r->d[1] = rd32(m, a5 - 0x6108u);                      /* 0x0BE314 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 2u)); /* 0x0BE318 */
    /* 0x0BE31A btst.l d0,d1 ; 0x0BE31C bne.b $be334 */
    if ((r->d[1] & (1u << ((uint16_t)r->d[0] & 31u))) == 0u) {
        wr16(m, a4 + 6u, 0u);                             /* 0x0BE31E */
        wr32(m, a4 + 0x5Eu, 0u);                          /* 0x0BE322 */
        wr16(m, a4 + 0x3Cu, rd16(m, a5 - 0x6104u));       /* 0x0BE326 */
        push_long(m, r, 0x000BE332u);                     /* 0x0BE32C jsr */
        s_C3904(m, r);
    } else {
        /* 0x0BE334 addq.w #1,$6(a4) ; 0x0BE338 move.l $5e(a4),d0 ;
         * 0x0BE33C move.l d0,d1 */
        uint32_t q, r32;

        wr16(m, a4 + 6u, (uint16_t)(rd16(m, a4 + 6u) + 1u));
        r->d[0] = rd32(m, a4 + 0x5Eu);
        r->d[1] = r->d[0];
        /* 0x0BE33E divu.l #$64,d0 (32/32) ; 0x0BE346 divu.w #$64,d1 */
        q = r->d[0] / 0x64u;
        r->d[0] = q;
        r32 = r->d[1];
        if (r32 / 0x64u <= 0xFFFFu)
            r->d[1] = ((r32 % 0x64u) << 16) | (r32 / 0x64u);
        /* 0x0BE34A swap d1 ; 0x0BE34C ext.l d1 ; 0x0BE34E addq.w #1,d1 */
        r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);
        r->d[1] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1];
        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 1u));
        /* 0x0BE350 cmpi.w #$63,d1 ; 0x0BE354 bls.b $be358 ;
         * 0x0BE356 moveq #$63,d1 */
        if ((uint16_t)r->d[1] > 0x0063u)
            r->d[1] = 0x63u;
        /* 0x0BE358 mulu.l #$64,d0 ; 0x0BE360 add.l d1,d0 ;
         * 0x0BE362 move.l d0,$5e(a4) */
        r->d[0] = r->d[0] * 0x64u;
        r->d[0] = r->d[0] + r->d[1];
        wr32(m, a4 + 0x5Eu, r->d[0]);
    }

    wr16(m, a4 + 0x4Cu, 0x0258u);                 /* 0x0BE366 */
    for (;;) {
        /* 0x0BE380 move.w -$6104(a5),d0 ; 0x0BE384 cmp.w $3c(a4),d0 ;
         * 0x0BE388 bne.b $be36e */
        r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x6104u));
        if (rd16(m, a4 + 0x3Cu) == (uint16_t)r->d[0])
            break;
        /* 0x0BE36E move.w -$6104(a5),$3c(a4) ; 0x0BE374 move.w #$258,$4c(a4) ;
         * 0x0BE37A jsr $c3904.l */
        wr16(m, a4 + 0x3Cu, rd16(m, a5 - 0x6104u));
        wr16(m, a4 + 0x4Cu, 0x0258u);
        push_long(m, r, 0x000BE380u);
        s_C3904(m, r);
    }

    push_long(m, r, 0x000BE38Eu);                 /* 0x0BE38A bsr.w $be906 */
    s_BE906(m, r);

    r->a[0] = 0x000BE3BCu;                        /* 0x0BE38E lea.l $be3bc(pc),a0 */
    wr8(m, a4 + 0x8DAu, 0u);                      /* 0x0BE392 sf.b $8da(a4) */
    if ((int16_t)rd16(m, a4) < 0)                 /* 0x0BE396/0x0BE398 bmi */
        return -1;                                /* 0x0BE3BC continue-screen state */
    wr8(m, a4 + 0x8DAu, 0xFFu);                   /* 0x0BE39A st.b $8da(a4) */
    wr32(m, a4 + 0x08u, 0x000BE380u);             /* 0x0BE39E move.l #$be380 */
    r->a[7] += 4u;                                /* 0x0BE3A6 rts */
    return 0;
}
