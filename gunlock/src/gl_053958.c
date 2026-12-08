/* ROM 0x053958: (re)initialisation + per-frame handler of the scripted "dive"
 * object at A4. It re-seeds the sprite/behaviour fields, arms the script slot
 * at A4+0x70 (0x47DEA) and clears the 8 effect slots at A4+0x80 (0x3CDCE),
 * installs the countdown handler 0x539DC, seeds the frame counter at 0x60(A4)
 * from the random bytes at A5-0x7F0A / A5-0x7F09 and runs one phase:
 *   0x539DC countdown, easing 0x6C(A4) from 0x1C(A4) and integrating the
 *           velocity triple 0x18/0x1C/0x20(A4) into 0x8/0xC/0x10(A4);
 *   0x53A12 climb (0x47E10),  0x53A86 dive/impact (0x3A3B8);
 * then the draw tail 0x53B06 emits the sprite through 0x29B14 / 0x29AB2 and,
 * when the object is alive and on screen, 0x3058A. */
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

/* 0x03CDCE: clear the 8 slots of 0x20 bytes that start at A4+0x80; D1 ends at
 * 0xFFFF, D0 = 0, A0 just past the last slot. */
static void h_3CDCE(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    uint32_t a0 = r->a[4] + 0x80u;
    uint16_t c = 7u;

    push_long(m, r, ret);                       /* jsr return address */
    r->d[1] = 0x00000007u;                      /* 0x03CDD2 moveq #$7,d1 */
    r->d[0] = 0x00000000u;                      /* 0x03CDD4 moveq #$0,d0 */
    do {
        wr32(m, a0, 0u);                        /* 0x03CDD6 move.l d0,(a0) */
        a0 += 0x20u;                            /* 0x03CDD8 lea $20(a0),a0 */
        c = (uint16_t)(c - 1u);                 /* 0x03CDDC dbra d1,$3cdd6 */
    } while (c != 0xFFFFu);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | c;
    r->a[0] = a0;
    r->a[7] += 4u;                              /* 0x03CDE0 rts */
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
        d0 = 0u;                                /* 0x0307A6 moveq #$0,d0 */
        d2 = 8u;                                /* 0x0307A8 moveq #$8,d2 */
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

int Gl_053958(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t w;
    uint8_t v;

    wr16(m, a4 + 0x46u, 0x00A6u);               /* 0x053958 move.w #$a6,$46(a4) */
    wr16(m, a4 + 0x36u, 0x00DFu);               /* 0x05395E move.w #$df,$36(a4) */
    wr16(m, a4 + 0x3Au, 0xFFFFu);               /* 0x053964 move.w #$ffff,$3a(a4) */
    wr16(m, a4 + 0x26u, 0x0000u);               /* 0x05396A clr.w $26(a4) */

    /* 0x05396E..0x053976: horizontal drift seed = (byte>>1) + 0x60, byte = A5-0x7F0A */
    v = rd8(m, a5 - 0x7F0Au);                   /* 0x05396E moveq #0,d0 ; 0x053970 move.b */
    r->d[0] = v;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(v >> 1);        /* 0x053974 lsr.b #$1,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)(v >> 1) + 0x60u); /* 0x053976 */
    if ((int32_t)rd32(m, a4 + 0x8u) < 0)        /* 0x05397A tst.l $8(a4) ; 0x05397E bpl */
        r->d[0] = 0u - r->d[0];                 /* 0x053980 neg.l d0 */
    wr32(m, a4 + 0x68u, r->d[0]);               /* 0x053982 move.l d0,$68(a4) */

    wr32(m, a4 + 0x18u, 0x00000000u);           /* 0x053986 clr.l $18(a4) */
    wr32(m, a4 + 0x1Cu, 0xFFFFFF00u);           /* 0x05398A move.l #$ffffff00,$1c(a4) */
    wr32(m, a4 + 0x6Cu, 0xFFFFFC20u);           /* 0x053992 move.l #$fffffc20,$6c(a4) */
    wr32(m, a4 + 0x20u, 0x000000E6u);           /* 0x05399A move.l #$e6,$20(a4) */
    wr8(m, a4 + 0x64u, 0x00u);                  /* 0x0539A2 sf.b $64(a4) */

    r->d[0] = 0x00000000u;                      /* 0x0539A6 moveq #$0,d0 */
    r->d[1] = 0x00000006u;                      /* 0x0539A8 moveq #$6,d1 */
    r->a[3] = a4 + 0x70u;                       /* 0x0539AA lea $70(a4),a3 */
    h_47DEA(m, r, 0x539B4u);                    /* 0x0539AE jsr $47dea.l */
    h_3CDCE(m, r, 0x539BAu);                    /* 0x0539B4 jsr $3cdce.l */
    wr32(m, a4 + 0x4u, 0x000539DCu);            /* 0x0539BA move.l #$539dc,$4(a4) */

    /* 0x0539C2..0x0539D8: seed the countdown */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd8(m, a5 - 0x7F0Au) & 7u); /* 0x0539C2/0x0539C6 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(rd8(m, a5 - 0x7F09u) & 3u); /* 0x0539CA/0x0539CE */
    w = (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[1]);         /* 0x0539D2 add.w d1,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(w + 0x0023u);   /* 0x0539D4 addi.w #$23,d0 */
    wr16(m, a4 + 0x60u, (uint16_t)r->d[0]);     /* 0x0539D8 move.w d0,$60(a4) */

    /* 0x0539DC: countdown phase */
    w = (uint16_t)(rd16(m, a4 + 0x60u) - 1u);
    wr16(m, a4 + 0x60u, w);
    if ((int16_t)w >= 0) {                      /* 0x0539E0 bmi.s $53a06 */
        r->d[0] = rd32(m, a4 + 0x6Cu);          /* 0x0539E2 move.l $6c(a4),d0 */
        r->d[0] -= rd32(m, a4 + 0x1Cu);         /* 0x0539E6 sub.l $1c(a4),d0 */
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 7); /* 0x0539EA asr.l #$7,d0 */
        wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + r->d[0]); /* 0x0539EC add.l d0,$1c(a4) */
        r->d[0] = rd32(m, a4 + 0x18u);          /* 0x0539F0 movem.l $18(a4),d0-d2 */
        r->d[1] = rd32(m, a4 + 0x1Cu);
        r->d[2] = rd32(m, a4 + 0x20u);
        wr32(m, a4 + 0x8u, rd32(m, a4 + 0x8u) + r->d[0]);   /* 0x0539F6 add.l d0,$8(a4) */
        wr32(m, a4 + 0xCu, rd32(m, a4 + 0xCu) + r->d[1]);   /* 0x0539FA add.l d1,$c(a4) */
        wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + r->d[2]); /* 0x0539FE add.l d2,$10(a4) */
        goto draw;                              /* 0x053A02 bra.w $53b06 */
    }

    wr32(m, a4 + 0x4u, 0x00053A12u);            /* 0x053A06 move.l #$53a12,$4(a4) */
    wr32(m, a4 + 0x18u, 0x00000000u);           /* 0x053A0E clr.l $18(a4) */

    /* 0x053A12: climb or dive? */
    if (rd8(m, a4 + 0x3Cu) != 0u)               /* 0x053A12 tst.b $3c(a4) */
        goto dive;                              /* 0x053A16 bne.s $53a86 */
    if (rd8(m, a4 + 0x3Eu) != 0u)               /* 0x053A18 tst.b $3e(a4) */
        goto dive;                              /* 0x053A1C bne.s $53a86 */
    if ((int32_t)rd32(m, a4 + 0xCu) >= (int32_t)0x00001400) /* 0x053A1E cmpi.l #$1400 ; 0x053A26 bge */
        goto dive;                              /* 0x053A86 */

    /* 0x053A28: accelerate upward while below the ceiling, then emit the
     * sprite through 0x47E10.  No capture reaches this phase yet. */
    return -1;

dive:
    /* 0x053A86: dive / impact phase (0x3A3B8); no capture reaches it yet. */
    return -1;

draw:
    /* 0x053B06 */
    if ((int16_t)rd16(m, a4 + 0x36u) < 0)       /* 0x053B06 tst.w $36(a4) ; 0x053B0A bmi.s */
        goto draw_body;
    if (rd16(m, a5 - 0x5CE2u) == 2u)            /* 0x053B0C cmpi.w #$2,-$5ce2(a5) */
        return -1;                              /* 0x053B12 beq.w $53bd0 (no capture reaches it yet) */
    if (h_30798(m, r, 0x53B1Cu) == 0)           /* 0x053B16 jsr $30798.l ; 0x053B1C beq.s */
        goto draw_body;
    w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[1]); /* 0x053B1E sub.w d1,$36(a4) */
    wr16(m, a4 + 0x36u, w);
    if ((int16_t)w < 0)                         /* 0x053B22 bmi.w $53bbe */
        return -1;                              /* 0x053BBE path (no capture reaches it yet) */
    if ((int16_t)rd16(m, a4 + 0x3Au) >= 0)      /* 0x053B26 tst.w $3a(a4) ; 0x053B2A bpl.s */
        goto draw_body;
    wr16(m, a4 + 0x3Au, 0x0001u);               /* 0x053B2C move.w #$1,$3a(a4) */

draw_body:
    /* 0x053B32..0x053B58 */
    r->d[0] = rd32(m, a4 + 0x8u);               /* 0x053B32 movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0xCu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u); /* 0x053B38 move.w $46(a4),d3 */
    if ((int16_t)rd16(m, a4 + 0x3Au) >= 0) {    /* 0x053B3C tst.w $3a(a4) ; 0x053B40 bmi.s */
        w = (uint16_t)(rd16(m, a4 + 0x3Au) - 1u);   /* 0x053B42 subq.w #$1,$3a(a4) */
        wr16(m, a4 + 0x3Au, w);
        if ((int16_t)w >= 0)                    /* 0x053B46 bmi.s */
            r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0082u; /* 0x053B48 move.w #$82,d3 */
    }
    r->a[0] = 0x000C1BFAu;                      /* 0x053B4C lea $c1bfa.l,a0 */
    r->a[1] = 0x00029B14u;                      /* 0x053B52 lea $29b14.l,a1 */
    if (rd8(m, a4 + 0x64u) != 0u) {             /* 0x053B58 tst.b $64(a4) ; 0x053B5C beq.s */
        r->a[0] = 0x000C1BF4u;                  /* 0x053B5E lea $c1bf4.l,a0 */
        r->a[1] = 0x00029AB2u;                  /* 0x053B64 lea $29ab2.l,a1 */
    }

    /* 0x053B6A jsr (a1) */
    push_long(m, r, 0x53B6Cu);
    if (rd8(m, a4 + 0x64u) != 0u)
        Gl_029AB2(m, r);
    else
        Gl_029B14(m, r);

    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);     /* 0x053B6C movem.w d0-d1,$24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x44u, (uint8_t)r->d[4]);       /* 0x053B72 move.b d4,$44(a4) */

    /* 0x053B76 movem.w $24(a4),d0-d1 (sign-extended words) */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x24u);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x26u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + 0x0100u); /* 0x053B7C */
    if ((uint16_t)r->d[0] > 0x0200u)            /* 0x053B80 cmpi.w #$200,d0 ; 0x053B84 bhi.s */
        return -1;                              /* 0x053B9E release path (no capture reaches it yet) */
    if (rd8(m, a4 + 0x64u) != 0u) {             /* 0x053B86 tst.b $64(a4) ; 0x053B8A bne.s */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] + 0x00C0u); /* 0x053B94 */
        if ((uint16_t)r->d[1] > 0x0180u)        /* 0x053B98 cmpi.w #$180,d1 ; 0x053B9C bls.s */
            return -1;                          /* 0x053B9E */
    } else if ((int16_t)r->d[1] > 0x00C0) {     /* 0x053B8C cmpi.w #$c0,d1 ; 0x053B90 bgt.s */
        return -1;                              /* 0x053B9E */
    }

    /* 0x053BA8 */
    if ((int16_t)rd16(m, a4 + 0x36u) < 0) {     /* 0x053BA8 tst.w $36(a4) ; 0x053BAC bmi.s */
        r->a[7] += 4u;                          /* 0x053BBC rts */
        return 0;
    }
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x44u); /* 0x053BAE move.b $44(a4),d4 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0004u;/* 0x053BB2 move.w #$4,d2 */
    return Gl_03058A(m, r);                     /* 0x053BB6 jmp $3058a.l */
}
