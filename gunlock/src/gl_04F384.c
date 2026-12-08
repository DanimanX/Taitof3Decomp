/* ROM 0x04F384: arm one flying sub-object of the object at A4 (spawned by
 * 0x04436E's state table): set the sprite/window words at A4+0x46, the
 * accelerations A4+0x28/+0x2C, timer A4+0x36, the bounce limit A4+0x68 and the
 * initial velocity A4+0x1C from the shot count A5-0x5CF0; then run one of the
 * two state machines (A4+0x41 selects the "elevator" variant at 0x4F550) that
 * steer it, bounce off the screen edge, plot it with 0x02DA84 and expire it.
 *
 *   04F384  A4+0x46 = (A4+0x40 ? 0x38 : 0x20) ; +0x28 = 0xE00 ; +0x2C = 0x1C00
 *   04F3A6  +0x36 = 8 ; +0x18 = 0 ; +0x20 = 0 ; +0x1C = -(count*0x10+0x200)
 *   04F3CA  +0x64 = count+0xF ; +0x3A = -1 ; A4+0x41 -> 0x4F550
 *   04F3E2  state 0x4F432, +0x6C = +0x6E = 0, +0x68 = 0x4F794[count]
 *   04F40A  (paused && A4+0x43) -> +0x18 = +/-0xF*0x64
 *   04F432  +0x26 < 0 -> 0x4F4AE (home in) else 0x04F748 / 0x00B7B6 range test
 *   04F65C  0x025632 shot test, sprite rows 0xC1C9E/0xC1CB8 via 0x02DA84
 *   04F6F6  0x001F24 / 0x027CAE then jmp 0x03AD4A (not translated)
 */
#include "gl_auto.h"

/* 32-bit register / 16-bit divisor: quotient in the low word, remainder in the
 * high word; the register keeps its value on overflow (68000 divu.w). */
static uint32_t sDivuW(uint32_t n, uint16_t d)
{
    if (d == 0u)
        return n;
    if ((n / d) > 0xFFFFu)
        return n;
    return ((n % d) << 16) | (n / d);
}

/* ---- 0x04F718 with its 0x03A8EA / 0x03C79A / 0x009E4E / 0x009E5E helpers
 * (same code as gl_04F718.c, kept local because only gl_auto.h routines may be
 * called across files and 0x04F718 is not there yet) -------------------- */

/* ROM 0x009E5E: D0 = table[0x9F76 + (D0.b & 0xFF)*2] (sign-extended), A0 = 0x9F76. */
static void s009E5E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00009F76u;                         /* 0x009E5E lea.l $9f76(pc),a0 */
    r->d[0] &= 0x000000FFu;                        /* 0x009E62 andi.w #$ff,d0 */
    r->d[0] = (uint32_t)(int16_t)rd16(m, r->a[0] + r->d[0] * 2u); /* 0x009E66 */
    r->a[7] += 4u;                                 /* 0x009E6C rts */
}

/* ROM 0x009E4E: D0 = table[0x9EF6 + (D0.b & 0xFF)*2] (sign-extended), A0 = 0x9EF6. */
static void s009E4E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00009EF6u;                         /* 0x009E4E lea.l $9ef6(pc),a0 */
    r->d[0] &= 0x000000FFu;                        /* 0x009E52 andi.w #$ff,d0 */
    r->d[0] = (uint32_t)(int16_t)rd16(m, r->a[0] + r->d[0] * 2u); /* 0x009E56 */
    r->a[7] += 4u;                                 /* 0x009E5C rts */
}

/* ROM 0x03A8EA: D0/D1 = A4+0x08/+0x0C; pick the player record whose distance
 * is smaller (0x404B14 / 0x404C14) or, with 0x404B12 clear, the first one.
 * A1 = A5-0x34EC or A5-0x33EC. */
static int s03A8EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint8_t d4;
    uint16_t d4w;

    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x03A8EA movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);

    d4 = rd8(m, a5 - 0x34EEu);                     /* 0x03A8F0 move.b -$34ee(a5),d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4;
    if (d4 == 0u)                                  /* 0x03A8F4 beq.b $3a92a */
        goto first;
    if ((d4 & 0x02u) == 0u)                        /* 0x03A8F6 btst.b #$1,d4 */
        goto first;
    if ((d4 & 0x01u) == 0u)                        /* 0x03A8FC btst.b #$0,d4 */
        goto second;

    /* 0x03A902 movem.l d0-d1,-(a7) */
    r->a[7] -= 8u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    r->d[2] = rd32(m, a5 - 0x34E4u);               /* 0x03A906 movem.l -$34e4(a5),d2-d3 */
    r->d[3] = rd32(m, a5 - 0x34E0u);
    push_long(m, r, 0x03A912u);                    /* 0x03A90C jsr $b7b6.l */
    Gl_00B7B6(m, r);
    d4w = (uint16_t)r->d[1];                       /* 0x03A912 move.w d1,d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | d4w;
    r->d[0] = rd32(m, r->a[7] + 0u);               /* 0x03A914 movem.l (a7)+,d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[2] = rd32(m, a5 - 0x33E4u);               /* 0x03A918 movem.l -$33e4(a5),d2-d3 */
    r->d[3] = rd32(m, a5 - 0x33E0u);
    push_long(m, r, 0x03A924u);                    /* 0x03A91E jsr $b7b6.l */
    Gl_00B7B6(m, r);
    if ((uint16_t)r->d[1] <= d4w)                  /* 0x03A924 cmp.w d4,d1 ; bls */
        goto second;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d4w;       /* 0x03A928 move.w d4,d1 */

first:
    r->a[1] = a5 - 0x34ECu;                        /* 0x03A92A lea.l -$34ec(a5),a1 */
    r->a[7] += 4u;                                 /* 0x03A92E rts */
    return 0;

second:
    r->a[1] = a5 - 0x33ECu;                        /* 0x03A930 lea.l -$33ec(a5),a1 */
    r->a[7] += 4u;                                 /* 0x03A934 rts */
    return 0;
}

/* ROM 0x03C79A: allocte a sprite slot (0x03C61C) and store its two scaled
 * 24.8 offsets at A1+0x14/+0x18; A1 = 0 when the slot pool is off or the
 * partner record A2 = A4 is not visible. A0-target (A1) is written -1 first. */
static int s03C79A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a2 = r->a[2];
    uint32_t a1;
    uint8_t d5;

    push_long(m, r, 0x03C79Eu);                    /* 0x03C79A jsr $3c61c(pc) */
    Gl_03C61C(m, r);
    a1 = r->a[1];

    r->d[4] &= 0x00000003u;                        /* 0x03C79E andi.w #$3,d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) |
              (uint16_t)((uint16_t)r->d[4] << 4);  /* 0x03C7A2 lsl.w #$4,d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) |
              (uint16_t)((uint16_t)r->d[4] + rd16(m, a5 - 0x5CF0u)); /* 0x03C7A4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) |
              rd16(m, 0x0003C59Cu + (uint32_t)(int16_t)(uint16_t)r->d[4] * 2u); /* 0x03C7A8 */

    d5 = rd8(m, a5 - 0x34EFu);                     /* 0x03C7AE move.b -$34ef(a5),d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | d5;
    if (d5 == 0u)                                  /* 0x03C7B2 beq.w $3c824 */
        goto empty;

    if (a2 == 0x00404B14u) {                       /* 0x03C7B6 cmpa.l #$404b14,a2 */
        if ((d5 & 0x01u) == 0u)                    /* 0x03C7BE btst.b #$0,d5 */
            goto empty;
    } else {
        if ((d5 & 0x02u) == 0u)                    /* 0x03C7C6 btst.b #$1,d5 */
            goto empty;
    }

    r->d[2] = rd32(m, a2 + 0x08u);                 /* 0x03C7CC movem.l $8(a2),d2-d3 */
    r->d[3] = rd32(m, a2 + 0x0Cu);
    push_long(m, r, 0x03C7D8u);                    /* 0x03C7D2 jsr $a6c2.l */
    Gl_00A6C2(m, r);

    if ((int16_t)(uint16_t)r->d[1] < 0x0050)       /* 0x03C7D8 cmpi.w #$50,d1 ; blt */
        goto empty;
    if ((uint16_t)r->d[1] >= 0x0080u) {            /* 0x03C7DE cmpi.w #$80,d1 ; bcc */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) |
                  (uint8_t)((uint8_t)r->d[0] + 4u);          /* 0x03C7E6 addq.b #$4,d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) |
                  (uint8_t)((uint8_t)r->d[0] & 0xF8u);       /* 0x03C7E8 andi.b #$f8,d0 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) |
                  (uint8_t)((rd8(m, a5 - 0x7F09u) & 0x0Fu) - 7u); /* 0x03C7EC..0x03C7F4 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) |
                  (uint8_t)((uint8_t)r->d[0] + (uint8_t)r->d[1]); /* 0x03C7F6 add.b d1,d0 */
    }

    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)r->d[0]; /* 0x03C7F8 move.b d0,d1 */
    push_long(m, r, 0x03C800u);                    /* 0x03C7FA jsr $9e5e.l */
    s009E5E(m, r);
    r->d[0] = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] *
                         (int32_t)(int16_t)(uint16_t)r->d[4]); /* 0x03C800 muls.w d4,d0 */
    r->d[0] = r->d[0] << 6;                        /* 0x03C802 asl.l #$6,d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);   /* 0x03C804 swap d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]; /* 0x03C806 ext.l d0 */
    wr32(m, a1 + 0x14u, r->d[0]);                  /* 0x03C808 move.l d0,$14(a1) */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[1]; /* 0x03C80C move.b d1,d0 */
    push_long(m, r, 0x03C80Eu);                    /* 0x03C80E jsr $9e4e.l */
    s009E4E(m, r);
    r->d[0] = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] *
                         (int32_t)(int16_t)(uint16_t)r->d[4]); /* 0x03C814 muls.w d4,d0 */
    r->d[0] = r->d[0] << 6;                        /* 0x03C816 asl.l #$6,d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);   /* 0x03C818 swap d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]; /* 0x03C81A ext.l d0 */
    wr32(m, a1 + 0x18u, r->d[0]);                  /* 0x03C81C move.l d0,$18(a1) */
    r->a[7] += 4u;                                 /* 0x03C822 rts */
    return 0;

empty:
    wr32(m, a1, 0xFFFFFFFFu);                      /* 0x03C824 move.l #-1,(a1) */
    r->a[1] = 0u;                                  /* 0x03C82A suba.l a1,a1 */
    r->a[7] += 4u;                                 /* 0x03C82E rts */
    return 0;
}

static int s04F718(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    push_long(m, r, 0x04F71Eu);                    /* 0x04F718 jsr $3a8ea.l */
    s03A8EA(m, r);
    r->a[2] = r->a[1];                             /* 0x04F71E movea.l a1,a2 */
    r->d[0] = rd32(m, r->a[2] + 0x0Cu);            /* 0x04F720 move.l $c(a2),d0 */
    if ((int32_t)r->d[0] >= (int32_t)rd32(m, a4 + 0x0Cu)) { /* 0x04F724 bge.w $4f746 */
        r->a[7] += 4u;                             /* 0x04F746 rts */
        return 0;
    }
    r->a[0] = a4 + 0x08u;                          /* 0x04F72C lea.l $8(a4),a0 */
    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x04F730 move.l $8(a4),d0 */
    r->d[1] = rd32(m, a4 + 0x0Cu) - 0x1300u;       /* 0x04F734/0x04F738 */
    r->d[4] = 0x00000001u;                         /* 0x04F73E moveq #$1,d4 */
    push_long(m, r, 0x04F746u);                    /* 0x04F740 jsr $3c79a.l */
    s03C79A(m, r);
    r->a[7] += 4u;                                 /* 0x04F746 rts */
    return 0;
}

int Gl_04F384(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a0, a1;
    uint16_t w;

    wr16(m, a4 + 0x46u, 0x0020u);                  /* 0x04F384 move.w #$20,$46(a4) */
    if (rd8(m, a4 + 0x40u) != 0u)                  /* 0x04F38A tst.b $40(a4) */
        wr16(m, a4 + 0x46u, 0x0038u);              /* 0x04F390 move.w #$38,$46(a4) */
    wr32(m, a4 + 0x28u, 0x00000E00u);              /* 0x04F396 move.l #$e00,$28(a4) */
    wr32(m, a4 + 0x2Cu, 0x00001C00u);              /* 0x04F39E move.l #$1c00,$2c(a4) */
    wr16(m, a4 + 0x36u, 0x0008u);                  /* 0x04F3A6 move.w #$8,$36(a4) */
    wr32(m, a4 + 0x18u, 0u);                       /* 0x04F3AC clr.l $18(a4) */
    wr32(m, a4 + 0x20u, 0u);                       /* 0x04F3B0 clr.l $20(a4) */

    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x5CF0u); /* 0x04F3B4/0x04F3B8 */
    r->d[2] = r->d[0];                             /* 0x04F3BA move.l d0,d2 */
    r->d[0] = r->d[0] << 4;                        /* 0x04F3BC asl.l #$4,d0 */
    r->d[0] += 0x00000200u;                        /* 0x04F3BE addi.l #$200,d0 */
    r->d[0] = 0u - r->d[0];                        /* 0x04F3C4 neg.l d0 */
    wr32(m, a4 + 0x1Cu, r->d[0]);                  /* 0x04F3C6 move.l d0,$1c(a4) */
    r->d[2] += 0x0000000Fu;                        /* 0x04F3CA addi.l #$f,d2 */
    wr32(m, a4 + 0x64u, r->d[2]);                  /* 0x04F3D0 move.l d2,$64(a4) */
    wr16(m, a4 + 0x3Au, 0xFFFFu);                  /* 0x04F3D4 move.w #$ffff,$3a(a4) */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x41u); /* 0x04F3DA move.b $41(a4),d0 */
    if ((uint8_t)r->d[0] != 0u)                    /* 0x04F3DE bne.w $4f550 */
        goto l4F550;

    wr32(m, a4 + 0x04u, 0x0004F432u);              /* 0x04F3E2 move.l #$4f432,$4(a4) */
    wr16(m, a4 + 0x6Cu, 0u);                       /* 0x04F3EA move.w #$0,$6c(a4) */
    wr16(m, a4 + 0x6Eu, 0u);                       /* 0x04F3F0 move.w #$0,$6e(a4) */
    a0 = 0x0004F794u;                              /* 0x04F3F6 lea.l $4f794(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 - 0x5CF0u); /* 0x04F3FC */
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              (uint16_t)((uint16_t)r->d[0] << 2);  /* 0x04F400 lsl.w #$2,d0 */
    r->d[1] = rd32(m, a0 + (uint32_t)(int16_t)(uint16_t)r->d[0]); /* 0x04F402 */
    wr32(m, a4 + 0x68u, r->d[1]);                  /* 0x04F406 move.l d1,$68(a4) */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 - 0x34EFu); /* 0x04F40A */
    if ((uint16_t)r->d[0] == 0u)                   /* 0x04F40E beq.w $4f432 */
        goto l4F432;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x43u); /* 0x04F412 */
    if ((uint8_t)r->d[0] == 0u)                    /* 0x04F416 beq.w $4f432 */
        goto l4F432;

    r->d[0] = rd32(m, a4 + 0x64u);                 /* 0x04F41A move.l $64(a4),d0 */
    r->d[1] = rd32(m, a5 - 0x2968u);               /* 0x04F41E move.l -$2968(a5),d1 */
    if ((int32_t)r->d[1] < (int32_t)rd32(m, a4 + 0x08u)) /* 0x04F422 bge.w $4f42c */
        r->d[0] = 0u - r->d[0];                    /* 0x04F42A neg.l d0 */
    r->d[0] = r->d[0] << 3;                        /* 0x04F42C asl.l #$3,d0 */
    wr32(m, a4 + 0x18u, r->d[0]);                  /* 0x04F42E move.l d0,$18(a4) */

l4F432:
    r->d[0] = rd32(m, a4 + 0x26u);                 /* 0x04F432 move.l $26(a4),d0 */
    if ((int32_t)r->d[0] < 0)                      /* 0x04F436 bmi.w $4f4ae */
        goto l4F4AE;

    push_long(m, r, 0x04F43Eu);                    /* 0x04F43A jsr $4f748(pc) */
    Gl_04F748(m, r);
    a1 = r->a[1];
    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x04F440 movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a1 + 0x08u);                 /* 0x04F446 movem.l $8(a1),d2-d3 */
    r->d[3] = rd32(m, a1 + 0x0Cu);
    push_long(m, r, 0x04F452u);                    /* 0x04F44C jsr $b7b6.l */
    Gl_00B7B6(m, r);
    if ((uint16_t)r->d[1] < 0x0080u)               /* 0x04F452 bcs.w $4f4ae */
        goto l4F4AE;

    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x04F45A move.l $8(a4),d0 */
    r->d[1] = 0u;                                  /* 0x04F45E moveq #$0,d1 */
    r->d[2] = rd32(m, a1 + 0x08u);                 /* 0x04F460 move.l $8(a1),d2 */
    r->d[3] = 0u;                                  /* 0x04F464 moveq #$0,d3 */
    push_long(m, r, 0x04F46Cu);                    /* 0x04F466 jsr $b7b6.l */
    Gl_00B7B6(m, r);
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              (uint16_t)(0x0030u - rd16(m, a5 - 0x5CF0u)); /* 0x04F46C/0x04F46E */
    if ((uint16_t)r->d[1] >= (uint16_t)r->d[0])    /* 0x04F472 bcc.w $4f49a */
        goto l4F49A;
    if ((rd8(m, a5 - 0x34EFu) & 0x02u) == 0u)      /* 0x04F478 btst.b #$1 */
        goto l4F4AE;
    if ((rd8(m, a5 - 0x34EFu) & 0x01u) == 0u)      /* 0x04F482 btst.b #$0 */
        goto l4F4AE;
    r->d[1] = rd32(m, a4 + 0x0Cu);                 /* 0x04F48C move.l $c(a4),d1 */
    if ((int32_t)r->d[1] < (int32_t)0x0000A000u)   /* 0x04F490 blt.w $4f4ae */
        goto l4F4AE;

l4F49A:
    r->d[0] = rd32(m, a4 + 0x1Cu);                 /* 0x04F49A move.l $1c(a4),d0 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]); /* 0x04F49E */
    r->d[0] = rd32(m, a4 + 0x18u);                 /* 0x04F4A2 move.l $18(a4),d0 */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]); /* 0x04F4A6 */
    goto l4F65C;                                   /* 0x04F4AA bra.w $4f65c */

l4F4AE:
    wr32(m, a4 + 0x04u, 0x0004F4DAu);              /* 0x04F4AE move.l #$4f4da,$4(a4) */
    push_long(m, r, 0x04F4BAu);                    /* 0x04F4B6 jsr $4f718(pc) */
    s04F718(m, r);
    wr32(m, a4 + 0x18u, 0u);                       /* 0x04F4BC clr.l $18(a4) */
    r->d[0] = (uint32_t)((int32_t)rd32(m, a4 + 0x1Cu) >> 1); /* 0x04F4C0/0x04F4C4 */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) - r->d[0]); /* 0x04F4C6 sub.l d0,$1c(a4) */
    r->d[0] = rd32(m, a5 - 0x2968u);               /* 0x04F4CA move.l -$2968(a5),d0 */
    if ((int32_t)r->d[0] >= (int32_t)rd32(m, a4 + 0x08u)) /* 0x04F4CE bge.w $4f4da */
        goto l4F4DA;
    wr32(m, a4 + 0x64u, 0u - rd32(m, a4 + 0x64u)); /* 0x04F4D6 neg.l $64(a4) */

l4F4DA:
    r->d[0] = rd32(m, a4 + 0x18u);                 /* 0x04F4DA move.l $18(a4),d0 */
    if ((int32_t)r->d[0] < 0)                      /* 0x04F4DE bpl.w $4f4e4 */
        r->d[0] = 0u - r->d[0];                    /* 0x04F4E2 neg.l d0 */
    if ((uint32_t)r->d[0] < rd32(m, a4 + 0x68u))   /* 0x04F4E4 bcs.w $4f4f0 */
        goto l4F4F0;
    wr32(m, a4 + 0x64u, 0u - rd32(m, a4 + 0x64u)); /* 0x04F4EC neg.l $64(a4) */

l4F4F0:
    r->d[0] = rd32(m, a4 + 0x64u);                 /* 0x04F4F0 move.l $64(a4),d0 */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + r->d[0]); /* 0x04F4F4 */
    r->d[0] = rd32(m, a4 + 0x18u);                 /* 0x04F4F8 move.l $18(a4),d0 */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]); /* 0x04F4FC */
    r->d[0] = rd32(m, a4 + 0x1Cu);                 /* 0x04F500 move.l $1c(a4),d0 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]); /* 0x04F504 */
    r->d[0] = rd32(m, a4 + 0x18u);                 /* 0x04F508 move.l $18(a4),d0 */
    if ((int32_t)r->d[0] < 0)                      /* 0x04F50C bmi.w $4f530 */
        goto l4F530;

    wr16(m, a4 + 0x6Cu, (uint16_t)(rd16(m, a4 + 0x6Cu) + 3u));   /* 0x04F510 */
    wr16(m, a4 + 0x6Eu, (uint16_t)(rd16(m, a4 + 0x6Eu) + 0x1Cu)); /* 0x04F514 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x6Eu);     /* 0x04F51A */
    if ((int16_t)(uint16_t)r->d[0] < 0x0200)       /* 0x04F51E blt.w $4f65c */
        goto l4F65C;
    wr16(m, a4 + 0x6Eu, 0x0200u);                  /* 0x04F526 move.w #$200,$6e(a4) */
    goto l4F65C;                                   /* 0x04F52C bra.w $4f65c */

l4F530:
    wr16(m, a4 + 0x6Cu, (uint16_t)(rd16(m, a4 + 0x6Cu) - 3u));   /* 0x04F530 */
    wr16(m, a4 + 0x6Eu, (uint16_t)(rd16(m, a4 + 0x6Eu) - 0x1Cu)); /* 0x04F534 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x6Eu);     /* 0x04F53A */
    if ((int16_t)(uint16_t)r->d[0] > (int16_t)0xFE00) /* 0x04F53E bgt.w $4f65c */
        goto l4F65C;
    wr16(m, a4 + 0x6Eu, 0xFE00u);                  /* 0x04F546 move.w #$fe00,$6e(a4) */
    goto l4F65C;                                   /* 0x04F54C bra.w $4f65c */

l4F550:
    wr32(m, a4 + 0x04u, 0x0004F5A6u);              /* 0x04F550 move.l #$4f5a6,$4(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 - 0x5CF0u); /* 0x04F558 */
    a0 = 0x0004F7D4u;                              /* 0x04F55C lea.l $4f7d4(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              (uint16_t)((uint16_t)r->d[0] << 2);  /* 0x04F562 lsl.w #$2,d0 */
    wr32(m, a4 + 0x68u,
         rd32(m, a0 + (uint32_t)(int16_t)(uint16_t)r->d[0])); /* 0x04F564 */
    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x04F56A move.l $8(a4),d0 */
    if ((int32_t)r->d[0] >= (int32_t)rd32(m, a5 - 0x2968u)) /* 0x04F56E bpl.w $4f590 */
        goto l4F590;
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x68u));      /* 0x04F576 move.l $68(a4),$18(a4) */
    wr16(m, a4 + 0x6Cu, 0x0010u);                  /* 0x04F57C move.w #$10,$6c(a4) */
    wr16(m, a4 + 0x6Eu, 0x0200u);                  /* 0x04F582 move.w #$200,$6e(a4) */
    wr32(m, a4 + 0x64u, 0u - rd32(m, a4 + 0x64u)); /* 0x04F588 neg.l $64(a4) */
    goto l4F5A6;                                   /* 0x04F58C bra.w $4f5a6 */

l4F590:
    r->d[0] = 0u - rd32(m, a4 + 0x68u);            /* 0x04F590/0x04F594 neg.l d0 */
    wr32(m, a4 + 0x18u, r->d[0]);                  /* 0x04F596 move.l d0,$18(a4) */
    wr16(m, a4 + 0x6Cu, 0x0024u);                  /* 0x04F59A move.w #$24,$6c(a4) */
    wr16(m, a4 + 0x6Eu, 0xFE00u);                  /* 0x04F5A0 move.w #$fe00,$6e(a4) */

l4F5A6:
    push_long(m, r, 0x04F5AAu);                    /* 0x04F5A6 jsr $4f748(pc) */
    Gl_04F748(m, r);
    a1 = r->a[1];
    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x04F5AC move.l $8(a4),d0 */
    r->d[1] = 0u;                                  /* 0x04F5B0 moveq #$0,d1 */
    r->d[2] = rd32(m, a1 + 0x08u);                 /* 0x04F5B2 move.l $8(a1),d2 */
    r->d[3] = 0u;                                  /* 0x04F5B6 moveq #$0,d3 */
    push_long(m, r, 0x04F5BEu);                    /* 0x04F5B8 jsr $b7b6.l */
    Gl_00B7B6(m, r);
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              (uint16_t)(0x0045u - rd16(m, a5 - 0x5CF0u)); /* 0x04F5BE/0x04F5C0 */
    if ((uint16_t)r->d[1] < (uint16_t)r->d[0])     /* 0x04F5C4 bcs.w $4f5de */
        goto l4F5DE;
    r->d[0] = rd32(m, a4 + 0x1Cu);                 /* 0x04F5CA move.l $1c(a4),d0 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]); /* 0x04F5CE */
    r->d[0] = rd32(m, a4 + 0x18u);                 /* 0x04F5D2 move.l $18(a4),d0 */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]); /* 0x04F5D6 */
    goto l4F65C;                                   /* 0x04F5DA bra.w $4f65c */

l4F5DE:
    wr32(m, a4 + 0x04u, 0x0004F5F2u);              /* 0x04F5DE move.l #$4f5f2,$4(a4) */
    push_long(m, r, 0x04F5EAu);                    /* 0x04F5E6 jsr $4f718(pc) */
    s04F718(m, r);
    wr16(m, a4 + 0x70u, 0x0020u);                  /* 0x04F5EC move.w #$20,$70(a4) */

    /* 0x04F5F2 (the 0x4F5DE path falls through here) */
    r->d[0] = rd32(m, a4 + 0x64u);                 /* 0x04F5F2 move.l $64(a4),d0 */
    if ((int32_t)r->d[0] < 0)                      /* 0x04F5F6 bmi.w $4f61a */
        goto l4F61A;
    wr16(m, a4 + 0x6Cu, (uint16_t)(rd16(m, a4 + 0x6Cu) + 3u));   /* 0x04F5FA */
    wr16(m, a4 + 0x6Eu, (uint16_t)(rd16(m, a4 + 0x6Eu) + 0x1Cu)); /* 0x04F5FE */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x6Eu);     /* 0x04F604 */
    if ((int16_t)(uint16_t)r->d[0] >= 0x0200)      /* 0x04F608 blt.w $4f616 */
        wr16(m, a4 + 0x6Eu, 0x0200u);              /* 0x04F610 move.w #$200,$6e(a4) */
    goto l4F636;                                   /* 0x04F616 bra.w $4f636 */

l4F61A:
    wr16(m, a4 + 0x6Cu, (uint16_t)(rd16(m, a4 + 0x6Cu) - 3u));   /* 0x04F61A */
    wr16(m, a4 + 0x6Eu, (uint16_t)(rd16(m, a4 + 0x6Eu) - 0x1Cu)); /* 0x04F61E */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x6Eu);     /* 0x04F624 */
    if ((int16_t)(uint16_t)r->d[0] > (int16_t)0xFE00) /* 0x04F628 bgt.w $4f636 */
        goto l4F636;
    wr16(m, a4 + 0x6Eu, 0xFE00u);                  /* 0x04F630 move.w #$fe00,$6e(a4) */

l4F636:
    w = (uint16_t)(rd16(m, a4 + 0x70u) - 1u);      /* 0x04F636 subq.w #$1,$70(a4) */
    wr16(m, a4 + 0x70u, w);
    if (w != 0u)                                   /* 0x04F63A bne.w $4f644 */
        goto l4F644;
    push_long(m, r, 0x04F642u);                    /* 0x04F63E jsr $4f718(pc) */
    s04F718(m, r);

l4F644:
    r->d[0] = rd32(m, a4 + 0x64u);                 /* 0x04F644 move.l $64(a4),d0 */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + r->d[0]); /* 0x04F648 */
    r->d[0] = rd32(m, a4 + 0x18u);                 /* 0x04F64C move.l $18(a4),d0 */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]); /* 0x04F650 */
    r->d[0] = rd32(m, a4 + 0x1Cu);                 /* 0x04F654 move.l $1c(a4),d0 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]); /* 0x04F658 */

l4F65C:
    push_long(m, r, 0x04F662u);                    /* 0x04F65C jsr $25632.l */
    Gl_025632(m, r);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)r->d[1]; /* 0x04F662 move.w d1,d0 */
    if ((uint16_t)r->d[0] == 0u)                   /* 0x04F664 beq.b $4f67e */
        goto l4F67E;
    r->d[0] &= 0x00003FFFu;                        /* 0x04F666 andi.w #$3fff,d0 */
    w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[0]); /* 0x04F66A */
    wr16(m, a4 + 0x36u, w);
    if ((int16_t)w < 0)                            /* 0x04F66E bmi.w $4f6f6 */
        goto l4F6F6;
    if ((int16_t)rd16(m, a4 + 0x3Au) >= 0)         /* 0x04F672 tst.w $3a(a4) */
        goto l4F67E;
    wr16(m, a4 + 0x3Au, 0x0001u);                  /* 0x04F678 move.w #$1,$3a(a4) */

l4F67E:
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u); /* 0x04F67E */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x3Au);  /* 0x04F682 */
    if ((int16_t)(uint16_t)r->d[0] < 0)            /* 0x04F686 bmi.b $4f692 */
        goto l4F692;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] - 1u); /* 0x04F688 */
    wr16(m, a4 + 0x3Au, (uint16_t)r->d[0]);        /* 0x04F68A move.w d0,$3a(a4) */
    if ((int16_t)(uint16_t)r->d[0] < 0)            /* 0x04F68E bmi.b $4f692 */
        goto l4F692;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0002u;   /* 0x04F690 moveq #$2,d3 */

l4F692:
    r->d[5] = 0u;                                  /* 0x04F692 moveq #$0,d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0x6Cu); /* 0x04F694 */
    r->d[5] = set_word(r->d[5], (uint16_t)((int16_t)(uint16_t)r->d[5] >> 1)); /* 0x04F698 */
    r->d[5] = sDivuW(r->d[5], 0x0018u);            /* 0x04F69A divu.w #$18,d5 */
    r->d[5] = (r->d[5] << 16) | (r->d[5] >> 16);   /* 0x04F69E swap d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] >> 2)); /* 0x04F6A0 */
    r->a[0] = 0x000C1C9Eu;                         /* 0x04F6A2 lea.l $c1c9e.l,a0 */
    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x04F6A8 move.l $8(a4),d0 */
    r->d[1] = rd32(m, a4 + 0x0Cu);                 /* 0x04F6AC move.l $c(a4),d1 */
    push_long(m, r, 0x04F6B6u);                    /* 0x04F6B0 jsr $2da84.l */
    Gl_02DA84(m, r);

    r->d[5] = 0u;                                  /* 0x04F6B6 moveq #$0,d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0x6Eu); /* 0x04F6B8 */
    r->d[5] = set_word(r->d[5], (uint16_t)((int16_t)(uint16_t)r->d[5] >> 8)); /* 0x04F6BC */
    r->d[5] = (r->d[5] & 0xFFFF0000u) |
              (uint16_t)((uint16_t)r->d[5] + 2u);  /* 0x04F6BE addq.w #$2,d5 */
    r->a[0] = 0x000C1CB8u;                         /* 0x04F6C0 lea.l $c1cb8.l,a0 */
    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x04F6C6 move.l $8(a4),d0 */
    r->d[1] = rd32(m, a4 + 0x0Cu);                 /* 0x04F6CA move.l $c(a4),d1 */
    push_long(m, r, 0x04F6D4u);                    /* 0x04F6CE jsr $2da84.l */
    Gl_02DA84(m, r);

    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);        /* 0x04F6D4 move.w d0,$24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);        /* 0x04F6D8 move.w d1,$26(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              (uint16_t)((uint16_t)r->d[0] + 0x00B8u); /* 0x04F6DC addi.w #$b8,d0 */
    if ((uint16_t)r->d[0] > 0x0170u)               /* 0x04F6E0 bhi.w $4f714 */
        goto l4F714;
    r->d[1] = (r->d[1] & 0xFFFF0000u) |
              (uint16_t)((uint16_t)r->d[1] + 0x0100u); /* 0x04F6E8 addi.w #$100,d1 */
    if ((uint16_t)r->d[1] > 0x0200u)               /* 0x04F6EC bhi.w $4f714 */
        goto l4F714;

    r->a[7] += 4u;                                 /* 0x04F6F4 rts */
    return 0;

l4F6F6:
    r->d[0] = 0x00000100u;                         /* 0x04F6F6 move.l #$100,d0 */
    push_long(m, r, 0x04F6FCu);                    /* 0x04F6FC jsr $1f24.l */
    Gl_001F24(m, r);
    wr16(m, a5 - 0x4732u,
         (uint16_t)(rd16(m, a5 - 0x4732u) + 1u));  /* 0x04F702 addq.w #$1 */
    push_long(m, r, 0x04F70Cu);                    /* 0x04F706 jsr $27cae.l */
    Gl_027CAE(m, r);
    r->d[4] = 0u;                                  /* 0x04F70C moveq #$0,d4 */
    (void)a0;
    return -1;                                     /* 0x04F70E jmp $3ad4a.l (not translated) */

l4F714:
    wr16(m, a4, 0u);                               /* 0x04F714 clr.w (a4) */
    r->a[7] += 4u;                                 /* 0x04F716 rts */
    return 0;
}
