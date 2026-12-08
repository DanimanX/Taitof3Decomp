/* ROM 0x053D00: handler of the spinning/exploding object at A4. It resets the
 * colour/energy fields, arms the effect slot at A4+0x80 with script 3/7
 * (0x47DEA), seeds the drift at 0x70(A4) from A5-0x7F0A, emits the sprite
 * command through 0x47E10, integrates the velocity triple 0x18/0x1C/0x20(A4)
 * into 0x8/0xC/0x10(A4), checks the bullet hits (0x25632 / 0x30798) and the
 * launch flag, then draws the body with 0x2AEF0 + 0x29BD8 and either dies off
 * screen (0x30880) or leaves. Later phases (0x53DB8 onward) are not reached by
 * any capture yet. */
#include "gl_auto.h"

/* 0x047DEA: arm the 0xC-byte script slot at A3: marker 0xFFFF at (A3), the
 * long from the table at 0x47ECC indexed by D1.w*4 at 0xC(A3), and the script
 * the table at 0x47EEC indexed by D0.w*4 points to: first long at 8(A3), next
 * word at 2(A3), cursor at 4(A3). */
static void h_47DEA(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    uint32_t a3 = r->a[3];
    int32_t i1 = (int32_t)(int16_t)(r->d[1] & 0xFFFFu);
    int32_t i0 = (int32_t)(int16_t)(r->d[0] & 0xFFFFu);
    uint32_t a0;

    push_long(m, r, ret);                       /* jsr return address */
    wr16(m, a3 + 0x0u, 0xFFFFu);                /* 0x047DEA move.w #$ffff,(a3) */
    wr32(m, a3 + 0x0Cu, rd32(m, 0x47ECCu + (uint32_t)(i1 * 4))); /* 0x047DEE */
    a0 = rd32(m, 0x47EECu + (uint32_t)(i0 * 4)); /* 0x047DF6 movea.l $f4(pc,d0.w*4),a0 */
    wr32(m, a3 + 0x8u, rd32(m, a0));            /* 0x047DFC move.l (a0)+,$8(a3) */
    a0 += 4u;
    wr16(m, a3 + 0x2u, rd16(m, a0));            /* 0x047E00 move.w (a0)+,$2(a3) */
    a0 += 2u;
    wr32(m, a3 + 0x4u, a0);                     /* 0x047E04 move.l a0,$4(a3) */
    r->a[0] = a0;
    r->a[7] += 4u;                              /* 0x047E08 rts */
}

/* 0x030798: count the live "bullet" slots flagged in the mask bytes at
 * 0x3C(A4) / 0x3E(A4); D1 = 0x10 per live slot. Returns 1 when D1 != 0, which
 * is the Z flag the caller's `beq` sees after the rts. */
static int h_30798(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], a0, a1;
    uint16_t d0, d2, d1 = 0u;
    uint8_t sel;

    push_long(m, r, ret);                       /* jsr return address */
    a0 = a4 + 0x3Cu;                            /* 0x030798 lea $3c(a4),a0 */
    r->a[0] = a0;
    r->d[1] = 0x00000000u;                      /* 0x03079C moveq #$0,d1 */
    sel = rd8(m, a0);                           /* 0x03079E move.b (a0),d3 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | sel;
    if (sel != 0u) {                            /* 0x0307A0 beq.s $307c6 */
        a1 = a5 + 0x4648u;                      /* 0x0307A2 lea $4648(a5),a1 */
        d0 = 0u;
        d2 = 8u;
        for (;;) {
            if ((sel & (uint8_t)(1u << (d0 & 7u))) != 0u && /* 0x0307AA btst.l d0,(a0) */
                rd16(m, a1) != 0u &&                       /* 0x0307AE tst.w (a1) */
                rd8(m, a5 - 0x34EEu) != 0u)                /* 0x0307B2 tst.b -$34ee(a5) */
                d1 = (uint16_t)(d1 + 0x10u);               /* 0x0307B8 addi.w #$10,d1 */
            a1 += 0x1C0u;                       /* 0x0307BC lea $1c0(a1),a1 */
            d0 = (uint16_t)(d0 + 1u);           /* 0x0307C0 addq.w #$1,d0 */
            if (d0 >= d2)                       /* 0x0307C2 cmp.w d2,d0 ; 0x0307C4 bcs.s */
                break;
        }
        r->a[1] = a1;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    }
    sel = rd8(m, a0 + 0x2u);                    /* 0x0307C6 move.b $2(a0),d3 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | sel;
    if (sel != 0u) {                            /* 0x0307CA beq.s $307f0 */
        a1 = a5 + 0x5448u;                      /* 0x0307CC lea $5448(a5),a1 */
        d0 = 0u;
        d2 = 8u;
        for (;;) {
            if ((sel & (uint8_t)(1u << (d0 & 7u))) != 0u &&
                rd16(m, a1) != 0u &&
                rd8(m, a5 - 0x34EEu) != 0u)
                d1 = (uint16_t)(d1 + 0x10u);    /* 0x0307E2 addi.w #$10,d1 */
            a1 += 0x1C0u;                       /* 0x0307E6 */
            d0 = (uint16_t)(d0 + 1u);           /* 0x0307EA */
            if (d0 >= d2)                       /* 0x0307EC/0x0307EE bcs.s */
                break;
        }
        r->a[1] = a1;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->a[7] += 4u;                              /* 0x0307F2 rts (flags: tst.w d1) */
    return (d1 != 0u);                          /* Z flag of 0x0307F0 tst.w d1 */
}

/* 0x047E10: build one sprite command from the script slot at A3 (A3 = A4+0x80
 * and friends): D0 += 8(A4), D1 += 0xC(A4), D2 = 0x10(A4), D3 = word 0x46(A4);
 * then 0x47E32 advances the slot cursor, scales the size word through the
 * handler table at 0x47E56 indexed by the script's dispatch word and finally
 * jumps to the emitter stored at 0xC(A3).  The emitters live outside this
 * file, so they are the translated Gl_* routines. */
static int h_47E10(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a3 = r->a[3];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2, d3 = r->d[3];
    uint32_t d5 = r->d[5], d6;
    uint32_t a0;
    uint16_t w;
    int16_t sw;

    d0 += rd32(m, a4 + 0x8u);                   /* 0x047E10 add.l $8(a4),d0 */
    d1 += rd32(m, a4 + 0xCu);                   /* 0x047E14 add.l $c(a4),d1 */
    d2 = rd32(m, a4 + 0x10u);                   /* 0x047E18 move.l $10(a4),d2 */
    d3 = set_word(d3, rd16(m, a4 + 0x46u));     /* 0x047E1C move.w $46(a4),d3 */

    d2 += 0x00000100u;                          /* 0x047E32 addi.l #$100,d2 */
    a0 = rd32(m, a3 + 0x4u);                    /* 0x047E38 movea.l $4(a3),a0 (script cursor) */
    w = (uint16_t)(rd16(m, a3 + 0x0u) + 1u);    /* 0x047E3C addq.w #$1,(a3) */
    wr16(m, a3 + 0x0u, w);
    d6 = set_word(0u, w);                       /* 0x047E3E move.w (a3),d6 */
    w = rd16(m, a0 + (uint32_t)((int32_t)(int16_t)w * 2)); /* 0x047E40 move.w (a0,d6.w*2),d6 */
    d6 = set_word(d6, w);
    if ((int16_t)w < 0) {                       /* 0x047E44 bpl.s $47e4a */
        d6 = 0x00000000u;                       /* 0x047E46 moveq #$0,d6 */
        wr16(m, a3 + 0x0u, 0x0000u);            /* 0x047E48 clr.w (a3) */
    }
    d3 = (d3 << 16) | (d3 >> 16);               /* 0x047E4A swap d3 */
    d3 = set_word(d3, rd16(m, a3 + 0x2u));      /* 0x047E4C move.w $2(a3),d3 */

    sw = (int16_t)(d3 & 0xFFFFu);               /* 0x047E50 jmp ([$47e56,pc,d3.w*4]) */
    switch (sw) {
    case 0:                                     /* 0x047E6A */
        d6 = set_word(d6, (uint16_t)((uint16_t)d6 << 5));
        d5 = set_word(d5, (uint16_t)((uint16_t)d5 + 4u));
        d5 = set_word(d5, (uint16_t)((uint16_t)d5 & 0x00FFu));
        d5 = set_word(d5, (uint16_t)((uint16_t)d5 >> 3));
        break;
    case 1:                                     /* 0x047E76 */
        d6 = set_word(d6, (uint16_t)((uint16_t)d6 << 4));
        d5 = set_word(d5, (uint16_t)((uint16_t)d5 + 8u));
        d5 = set_word(d5, (uint16_t)((uint16_t)d5 & 0x00FFu));
        d5 = set_word(d5, (uint16_t)((uint16_t)d5 >> 4));
        break;
    case 2:                                     /* 0x047E82 */
        d3 = set_word(d3, (uint16_t)d6);
        d6 = set_word(d6, (uint16_t)((uint16_t)d6 << 3));
        d6 = set_word(d6, (uint16_t)((uint16_t)d6 - (uint16_t)d3));
        break;
    case 3:                                     /* 0x047E8A */
        d3 = set_word(d3, (uint16_t)d6);
        d6 = set_word(d6, (uint16_t)((uint16_t)d6 << 3));
        d6 = set_word(d6, (uint16_t)((uint16_t)d6 - (uint16_t)d3));
        d3 = set_word(d3, (uint16_t)d5);
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 >> 8));
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 & 0x00F0u));
        d5 = set_word(d5, (uint16_t)((uint16_t)d5 & 0x000Fu));
        d5 = (d5 << 16) | (d5 >> 16);           /* swap d5 */
        d5 = set_word(d5, (uint16_t)d3);
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 >> 3));
        d5 = set_word(d5, (uint16_t)((uint16_t)d5 - (uint16_t)d3));
        d6 = set_word(d6, (uint16_t)((uint16_t)d6 + (uint16_t)d5));
        d5 = (d5 << 16) | (d5 >> 16);           /* swap d5 */
        break;
    case 4: {                                   /* 0x047EAA exg.l d5,d6 */
        uint32_t t = d5;
        d5 = d6;
        d6 = t;
        d6 = set_word(d6, (uint16_t)((uint16_t)d6 + (uint16_t)d6));
        break;
    }
    default:                                    /* dispatch word outside 0..4 */
        return -1;
    }

    d3 = set_word(d3, (uint16_t)d6);            /* 0x047EAE move.w d6,d3 */
    d6 = set_word(d6, (uint16_t)((uint16_t)d6 << 2));       /* 0x047EB0 lsl.w #$2,d6 */
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 + (uint16_t)d3)); /* 0x047EB2 add.w d3,d3 */
    d6 = set_word(d6, (uint16_t)((uint16_t)d6 + (uint16_t)d3)); /* 0x047EB4 add.w d3,d6 */
    d3 = (d3 << 16) | (d3 >> 16);               /* 0x047EB6 swap d3 */
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 & 0x00C0u));  /* 0x047EB8 andi.w #$c0,d3 */
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 + 0x0012u));  /* 0x047EBC addi.w #$12,d3 */
    a0 = rd32(m, a3 + 0x8u) + (uint32_t)(int32_t)(int16_t)(d6 & 0xFFFFu); /* 0x047EC0/0x047EC4 */
    a3 = rd32(m, a3 + 0xCu);                    /* 0x047EC6 movea.l $c(a3),a3 ; 0x047ECA jmp (a3) */

    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2;
    r->d[3] = d3; r->d[5] = d5; r->d[6] = d6;
    r->a[0] = a0; r->a[3] = a3;

    switch (a3) {
    case 0x0002A04Eu: return Gl_02A04E(m, r);
    case 0x00029BD8u: return Gl_029BD8(m, r);
    case 0x0002D244u: return Gl_02D244(m, r);
    case 0x0002DB44u: return Gl_02DB44(m, r);
    case 0x0002DE44u: return Gl_02DE44(m, r);
    case 0x0002D284u: return Gl_02D284(m, r);
    case 0x0002DE84u: return Gl_02DE84(m, r);
    default: return -1;                         /* 0x2DB84 is not translated */
    }
}

int Gl_053D00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t w;
    uint8_t v;

    wr16(m, a4 + 0x46u, 0x0026u);               /* 0x053D00 move.w #$26,$46(a4) */
    wr16(m, a4 + 0x36u, 0x0048u);               /* 0x053D06 move.w #$48,$36(a4) */
    wr16(m, a4 + 0x3Au, 0xFFFFu);               /* 0x053D0C move.w #$ffff,$3a(a4) */
    wr32(m, a4 + 0x28u, 0x00001000u);           /* 0x053D12/0x053D18 */
    wr32(m, a4 + 0x2Cu, 0x00001000u);           /* 0x053D1C move.l d0,$2c(a4) */
    wr8(m, a4 + 0x62u, 0x00u);                  /* 0x053D20 sf.b $62(a4) */
    wr8(m, a4 + 0x63u, 0x00u);                  /* 0x053D24 sf.b $63(a4) */
    wr8(m, a4 + 0x65u, 0x00u);                  /* 0x053D28 sf.b $65(a4) */
    wr8(m, a4 + 0x64u, 0xFFu);                  /* 0x053D2C st.b $64(a4) */
    wr16(m, a4 + 0x66u, 0x0000u);               /* 0x053D30 clr.w $66(a4) */
    wr16(m, a4 + 0x68u, 0x0000u);               /* 0x053D34 clr.w $68(a4) */
    wr32(m, a4 + 0x4u, 0x00053D8Eu);            /* 0x053D38 move.l #$53d8e,$4(a4) */
    wr16(m, a4 + 0x60u, 0x0006u);               /* 0x053D40 move.w #$6,$60(a4) */
    wr8(m, a4 + 0x62u, 0xFFu);                  /* 0x053D46 st.b $62(a4) */

    r->d[0] = 0x00000003u;                      /* 0x053D4A moveq #$3,d0 */
    r->d[1] = 0x00000007u;                      /* 0x053D4C moveq #$7,d1 */
    r->a[3] = a4 + 0x80u;                       /* 0x053D4E lea $80(a4),a3 */
    h_47DEA(m, r, 0x53D58u);                    /* 0x053D52 jsr $47dea.l */

    wr32(m, a4 + 0x18u, 0x00000000u);           /* 0x053D58 clr.l $18(a4) */
    wr32(m, a4 + 0x20u, 0xFFFFFE80u);           /* 0x053D5C */
    wr32(m, a4 + 0x78u, 0x00000000u);           /* 0x053D64 clr.l $78(a4) */
    wr32(m, a4 + 0x74u, rd32(m, a4 + 0x1Cu) - 0x40u); /* 0x053D68..0x053D72 */

    /* 0x053D76..0x053D8A: drift seed, negated when 8(A4) is positive */
    v = rd8(m, a5 - 0x7F0Au);                   /* 0x053D76 moveq #0,d0 ; 0x053D78 move.b */
    r->d[0] = v;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(v >> 2);         /* 0x053D7C lsr.b #$2 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)(v >> 2) + 0x30u); /* 0x053D7E */
    if ((int32_t)rd32(m, a4 + 0x8u) >= 0)       /* 0x053D82 tst.l $8(a4) ; 0x053D86 bmi.s */
        r->d[0] = 0u - r->d[0];                 /* 0x053D88 neg.l d0 */
    wr32(m, a4 + 0x70u, r->d[0]);               /* 0x053D8A move.l d0,$70(a4) */

    /* 0x053D8E: phase 1 countdown */
    w = (uint16_t)(rd16(m, a4 + 0x60u) - 1u);
    wr16(m, a4 + 0x60u, w);
    if ((int16_t)w < 0)
        return -1;                              /* 0x053D92 bmi.s $53db8 (no capture reaches it yet) */

    /* 0x053D94: one sprite command through the A4+0x80 slot */
    r->d[0] = 0x00000000u;                      /* 0x053D94 moveq #$0,d0 */
    r->d[1] = 0xFFFFFC00u;                      /* 0x053D96 move.l #$fffffc00,d1 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x44u); /* 0x053D9C move.b $44(a4),d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) |
              (uint8_t)((uint8_t)(r->d[4] & 0xFFu) - 0x20u);    /* 0x053DA0 subi.b #$20,d4 */
    if ((int8_t)(r->d[4] & 0xFFu) < 0)          /* 0x053DA4 bpl.s $53da8 */
        r->d[4] = (r->d[4] & 0xFFFF0000u) | 0x0000u;           /* 0x053DA6 clr.w d4 */
    r->d[5] = 0x00000003u;                      /* 0x053DA8 moveq #$3,d5 */
    r->a[3] = a4 + 0x80u;                       /* 0x053DAA lea $80(a4),a3 */
    push_long(m, r, 0x53DB4u);                  /* 0x053DAE jsr $47e10.l (it tail-jumps) */
    if (h_47E10(m, r) < 0)
        return -1;

    /* 0x053E80: ease the velocity triple toward 0x70/0x74/0x78(A4) */
    r->d[0] = rd32(m, a4 + 0x70u);
    r->d[1] = rd32(m, a4 + 0x74u);
    r->d[2] = rd32(m, a4 + 0x78u);
    r->d[0] -= rd32(m, a4 + 0x18u);
    r->d[1] -= rd32(m, a4 + 0x1Cu);
    r->d[2] -= rd32(m, a4 + 0x20u);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 3);
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 3);
    r->d[2] = (uint32_t)((int32_t)r->d[2] >> 3);
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + r->d[0]);
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + r->d[1]);
    wr32(m, a4 + 0x20u, rd32(m, a4 + 0x20u) + r->d[2]);
    r->d[0] = rd32(m, a4 + 0x18u);
    r->d[1] = rd32(m, a4 + 0x1Cu);
    r->d[2] = rd32(m, a4 + 0x20u);
    wr32(m, a4 + 0x8u, rd32(m, a4 + 0x8u) + r->d[0]);
    wr32(m, a4 + 0xCu, rd32(m, a4 + 0xCu) + r->d[1]);
    wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + r->d[2]);

    /* 0x053EB6..0x053EE6: floor bounce / collision flag */
    if (rd32(m, a4 + 0x10u) == 0u)              /* 0x053EB6 tst.l $10(a4) ; 0x053EBA beq.w */
        goto check_hit;
    if ((int32_t)rd32(m, a4 + 0x10u) < 0) {     /* 0x053EBE bpl.s $53ecc */
        wr32(m, a4 + 0x10u, 0x00000000u);       /* 0x053EC0 clr.l $10(a4) */
        wr32(m, a4 + 0x20u, 0x00000000u);       /* 0x053EC4 clr.l $20(a4) */
        goto check_hit;
    }
    if (rd8(m, a4 + 0x65u) == 0u &&             /* 0x053ECC tst.b $65(a4) ; 0x053ED0 bne.w */
        (rd32(m, a4 + 0x3Cu) & 0x0F000F00u) != 0u) { /* 0x053ED4 andi.l #$f000f00,d0 */
        wr8(m, a4 + 0x65u, 0xFFu);              /* 0x053EE2 st.b $65(a4) */
    }

check_hit:
    /* 0x054100 */
    if (rd32(m, a4 + 0x10u) != 0u)              /* 0x054100 tst.l $10(a4) ; 0x054104 bne.s */
        goto alive;
    if (rd16(m, a5 - 0x5CE2u) == 2u)            /* 0x054106 cmpi.w #$2,-$5ce2(a5) */
        return -1;                              /* 0x05410C beq.w $542b6 (no capture reaches it yet) */
    push_long(m, r, 0x54116u);                  /* 0x054110 jsr $25632.l */
    Gl_025632(m, r);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)r->d[1]; /* 0x054116 move.w d1,d0 */
    if ((uint16_t)r->d[0] == 0u)                /* 0x054118 beq.s $54132 */
        goto alive;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] & 0x3FFFu); /* 0x05411A */
    wr16(m, a4 + 0x36u, (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[0])); /* 0x05411E */
    if ((int16_t)rd16(m, a4 + 0x36u) < 0)       /* 0x054122 bmi.w */
        return -1;                              /* 0x0542A6 (no capture reaches it yet) */
    if ((int16_t)rd16(m, a4 + 0x3Au) >= 0)      /* 0x054126 tst.w $3a(a4) ; 0x05412A bpl.s */
        goto alive;
    wr16(m, a4 + 0x3Au, 0x0001u);               /* 0x05412C move.w #$1,$3a(a4) */

alive:
    /* 0x054132 */
    if (rd16(m, a5 - 0x5CE2u) == 2u)            /* 0x054132 cmpi.w #$2,-$5ce2(a5) */
        return -1;                              /* 0x054138 beq.w $542d6 (no capture reaches it yet) */
    if (h_30798(m, r, 0x54142u) != 0) {         /* 0x05413C jsr $30798.l ; 0x054142 beq.s */
        wr16(m, a4 + 0x36u, (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[1]));
        if ((int16_t)rd16(m, a4 + 0x36u) < 0)   /* 0x054148 bmi.w */
            return -1;                          /* 0x0542C4 (no capture reaches it yet) */
        if ((int16_t)rd16(m, a4 + 0x3Au) >= 0)  /* 0x05414C tst.w $3a(a4) ; 0x054150 bpl.s */
            goto draw;
        wr16(m, a4 + 0x3Au, 0x0001u);           /* 0x054152 move.w #$1,$3a(a4) */
    }

draw:
    /* 0x054158 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | rd16(m, a4 + 0x46u); /* 0x054158 move.w $46(a4),d6 */
    if ((int16_t)rd16(m, a4 + 0x3Au) >= 0) {    /* 0x05415C tst.w $3a(a4) ; 0x054160 bmi.s */
        w = (uint16_t)(rd16(m, a4 + 0x3Au) - 1u);   /* 0x054162 subq.w #$1,$3a(a4) */
        wr16(m, a4 + 0x3Au, w);
        if ((int16_t)w >= 0)                    /* 0x054166 bmi.s */
            r->d[6] = 0x00000002u;              /* 0x054168 moveq #$2,d6 */
    }

    if (rd8(m, a4 + 0x62u) == 0u) {             /* 0x05416A tst.b $62(a4) ; 0x05416E bne.s */
        /* 0x054170: plain body draw; no capture reaches it yet */
        return -1;
    }

    /* 0x0541BE: scripted body draw */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0x66u); /* 0x0541BE move.w $66(a4),d5 */
    if ((int16_t)r->d[5] > 8)                   /* 0x0541C2 cmpi.w #$8,d5 ; 0x0541C6 bls.s */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[5] - 1u); /* 0x0541C8 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[5] >> 1); /* 0x0541CA lsr.w #$1 */
    r->a[0] = 0x000C1BBEu;                      /* 0x0541CC lea $c1bbe.l,a0 */
    r->d[0] = rd32(m, a4 + 0x8u);               /* 0x0541D2 movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0xCu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0040u; /* 0x0541D8 move.w #$40,d3 */
    push_long(m, r, 0x541E2u);                  /* 0x0541DC jsr $2aef0.l */
    Gl_02AEF0(m, r);

    r->d[0] = rd32(m, a4 + 0x8u);               /* 0x0541E2 movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0xCu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)r->d[6]; /* 0x0541E8 move.w d6,d3 */
    push_long(m, r, 0x541F0u);                  /* 0x0541EA jsr $29bd8.l */
    Gl_029BD8(m, r);

    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);     /* 0x0541F0 movem.w d0-d1,$24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x44u, (uint8_t)r->d[4]);       /* 0x0541F6 move.b d4,$44(a4) */

    if (rd8(m, a4 + 0x63u) != 0u)
        return -1;                              /* 0x0541FA tst.b $63(a4) (no capture reaches it yet) */

    /* 0x054254: on-screen test, then leave */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x24u); /* 0x054254 movem.w $24(a4),d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x26u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + 0x00D0u); /* 0x05425A */
    if ((uint16_t)r->d[0] > 0x01A0u)            /* 0x05425E cmpi.w #$1a0,d0 ; 0x054262 bhi.s */
        return -1;                              /* 0x05426E jsr $30880 (no capture reaches it yet) */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] + 0x0100u); /* 0x054264 */
    if ((uint16_t)r->d[1] > 0x0200u)            /* 0x054268 cmpi.w #$200,d1 ; 0x05426C bls.s */
        return -1;                              /* 0x05426E jsr $30880 (no capture reaches it yet) */

    /* 0x054278 */
    if (rd8(m, a4 + 0x64u) != 0u) {             /* 0x054278 tst.b $64(a4) ; 0x05427C bne.s */
        r->a[7] += 4u;                          /* 0x0542A4 rts */
        return 0;
    }
    if ((int16_t)rd16(m, a4 + 0x36u) < 0) {     /* 0x05427E tst.w $36(a4) ; 0x054282 bmi.s */
        r->a[7] += 4u;                          /* 0x0542A4 rts */
        return 0;
    }
    if (rd32(m, a4 + 0x10u) != 0u) {            /* 0x05428A tst.l $10(a4) ; 0x05428E bne.s */
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x44u); /* 0x054296 */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0004u;            /* 0x05429A */
        return Gl_03058A(m, r);                 /* 0x05429E jmp $3058a.l */
    }
    return Gl_030738(m, r);                     /* 0x054290 jmp $30738.l */
}
