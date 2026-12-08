/* ROM 0x04F718: if the player record A1 chosen by 0x03A8EA sits closer than
 * the object at A4 on the Y axis (0x0C), plot one shadow/sprite of the object
 * 0x1300 above A4+0x08/+0x0C through 0x03C79A with D4 = 1.
 *
 *   04F718  jsr 0x03A8EA (D0/D1 = A4 position, A1 = the nearest player record)
 *   04F71E  A2 = A1 ; D0 = A2+0x0C ; bge A4+0x0C -> rts
 *   04F72C  A0 = A4+0x08 ; D0/D1 = A4 position with Y-0x1300 ; D4 = 1
 *   04F740  jsr 0x03C79A ; rts
 *
 * 0x03A8EA (6-byte entry in functions.tsv, continues to 0x03A934), 0x03C79A
 * (and its 0x009E4E/0x009E5E byte->word tables) are not in gl_auto.h, so they
 * are static helpers here.
 */
#include "gl_auto.h"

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

int Gl_04F718(const f3mem_t *m, f3regs_t *r)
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
