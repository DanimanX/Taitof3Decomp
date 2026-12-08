/* ROM 0x03BAB6: script/command interpreter step for the object in A4. It picks
 * one of two 4-entry movement-handler tables from (A4+0x43)&3 and (A4+0x42),
 * stores it at A4+0x6C and its own state at A4+4 = 0x3BB10, then loops over the
 * command stream at (A4+0x64): a 0 byte runs one spawn command (allocate a slot
 * with 0x3A606 and apply the 6 movement words through the handler), 0xFF reads
 * the next byte and plays it through 0x0B562A, anything else counts down the
 * byte at A4+0x68. Ends with rts, or clears the word at A4 (clr.w (a4); rts). */
#include "gl_auto.h"

/* ROM 0x0B562A: sound/flow gate; returns -1 if it falls through into the
 * hardware part at 0x0B5644. Called with the return address already pushed. */
static int Hw_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((int8_t)rd8(m, a5 - 0x5D1Cu) < 0)          /* 0x0B562A tst.b -$5d1c(a5) ; bmi */
        goto deep;
    if ((int8_t)rd8(m, a5 - 0x5D50u) == 0) {       /* 0x0B5630 tst.b -$5d50(a5) ; beq */
        r->a[7] += 4u;                             /* 0x0B563C rts */
        return 0;
    }
    if ((int8_t)rd8(m, a5 - 0x5CF7u) != 0)         /* 0x0B5636 tst.b -$5cf7(a5) ; bne */
        goto deep;
    r->a[7] += 4u;                                 /* 0x0B563C rts */
    return 0;
deep:
    if ((int8_t)rd8(m, a5 - 0x7F5Cu) < 0) {        /* 0x0B563E tst.b -$7f5c(a5) ; bmi 0x0B563C */
        r->a[7] += 4u;                             /* rts */
        return 0;
    }
    return -1;                                     /* 0x0B5644 (hardware path not translated) */
}

/* ROM 0x03A606: allocate one object slot (48 slots, 0x80 bytes each, forward
 * from 0x41C608 or backward from 0x41DE08 depending on the byte at A5+0x620D)
 * and seed it with D3 (type), the ROM table 0x394B4[type], D0-D2, D4 and some
 * zeros. A1 = the slot, or 0 if none is free. Called with the return address
 * already pushed. */
static void Alloc_03A606(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t d7;
    int found = 0;

    push_long(m, r, r->d[7]);                      /* 0x03A606 move.l d7,-(a7) */
    wr8(m, a5 + 0x620Du, (uint8_t)~rd8(m, a5 + 0x620Du)); /* 0x03A608 not.b $620d(a5) */

    if ((int8_t)rd8(m, a5 + 0x620Du) < 0) {        /* 0x03A60C bmi.b $3a62c */
        a1 = 0x41DE08u;                            /* 0x03A62C lea.l $41de08.l,a1 */
        d7 = 0x002Fu;                              /* 0x03A632 move.w #$2f,d7 */
        for (;;) {
            a1 -= 0x80u;                           /* 0x03A636 lea.l -$80(a1),a1 */
            if (rd16(m, a1) == 0u) { found = 1; break; } /* 0x03A63A tst.w (a1) ; beq */
            d7--;                                  /* 0x03A63E dbra */
            if (d7 == 0xFFFFu)
                break;
        }
    } else {
        a1 = 0x41C608u;                            /* 0x03A60E lea.l $41c608.l,a1 */
        d7 = 0x002Fu;                              /* 0x03A614 move.w #$2f,d7 */
        for (;;) {
            if (rd16(m, a1) == 0u) { found = 1; break; } /* 0x03A618 tst.w (a1) ; beq */
            a1 += 0x80u;                           /* 0x03A61C lea.l $80(a1),a1 */
            d7--;                                  /* 0x03A620 dbra */
            if (d7 == 0xFFFFu)
                break;
        }
    }

    if (!found) {
        r->d[7] = rd32(m, r->a[7]);                /* 0x03A624/0x03A642 move.l (a7)+,d7 */
        r->a[7] += 4u;
        r->a[1] = 0u;                              /* 0x03A626/0x03A644 suba.l a1,a1 */
        r->a[7] += 4u;                             /* 0x03A648/0x03A62A rts */
        return;
    }

    wr16(m, a1 + 0x00u, (uint16_t)r->d[3]);        /* 0x03A64A move.w d3,(a1) */
    /* 0x03A64C move.l $ee66(a16,d3.w*4),$4(a1) -- table base 0x394B4 */
    wr32(m, a1 + 0x04u, rd32(m, 0x394B4u + (r->d[3] & 0xFFu) * 4u));
    wr32(m, a1 + 0x08u, r->d[0]);                  /* 0x03A654 movem.l d0-d2,$8(a1) */
    wr32(m, a1 + 0x0Cu, r->d[1]);
    wr32(m, a1 + 0x10u, r->d[2]);
    wr32(m, a1 + 0x40u, r->d[4]);                  /* 0x03A65A move.l d4,$40(a1) */
    wr32(m, a1 + 0x3Cu, 0u);                       /* 0x03A65E clr.l $3c(a1) */
    wr16(m, a1 + 0x34u, 0u);                       /* 0x03A662 clr.w $34(a1) */
    wr16(m, a1 + 0x3Au, 0u);                       /* 0x03A666 clr.w $3a(a1) */
    wr16(m, a1 + 0x24u, 0x07FFu);                  /* 0x03A66A move.w #$7ff,$24(a1) */
    wr16(m, a1 + 0x26u, 0x07FFu);                  /* 0x03A670 move.w #$7ff,$26(a1) */
    r->d[7] = rd32(m, r->a[7]);                    /* 0x03A676 move.l (a7)+,d7 */
    r->a[7] += 4u;
    r->a[1] = a1;                                  /* 0x03A678 tst.l a1 */
    r->a[7] += 4u;                                 /* 0x03A67A rts */
}

int Gl_03BAB6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t ptr, h;
    uint16_t v;
    int8_t sb;

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (rd8(m, a4 + 0x43u)); /* 0x03BAB6 move.b $43(a4),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ((r->d[0] & 0xFFu) & 3u); /* 0x03BABA andi.w #$3,d0 */

    r->a[0] = 0x3BAA6u;                            /* 0x03BABE lea.l $3baa6(pc),a0 */
    if ((int8_t)rd8(m, a4 + 0x42u) != 0)           /* 0x03BAC2 tst.b $42(a4) ; beq.b */
        r->a[0] = 0x3BAAEu;                        /* 0x03BAC8 lea.l $3baae(pc),a0 */
    /* 0x03BACC adda.w (a0,d0.w*2),a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[0] + (r->d[0] & 3u) * 2u);
    wr32(m, a4 + 0x6Cu, r->a[0]);                  /* 0x03BAD0 move.l a0,$6c(a4) */
    wr32(m, a4 + 0x04u, 0x0003BB10u);              /* 0x03BAD4 move.l #$3bb10,$4(a4) */

loop:
    /* 0x03BADC move.b ([$64,a4]),$68(a4) */
    ptr = rd32(m, a4 + 0x64u);
    sb = (int8_t)rd8(m, ptr);
    wr8(m, a4 + 0x68u, (uint8_t)sb);
    if (sb == 0)                                   /* 0x03BAE4 beq.b $3bb18 */
        goto at_3BB18;
    if (rd8(m, a4 + 0x68u) != 0xFFu)               /* 0x03BAE6 cmpi.b #$ff,$68(a4) ; bne.b $3bb10 */
        goto at_3BB10;

    v = rd8(m, ptr + 1u);                          /* 0x03BAEE move.b ([$64,a4],$1),d0 */
    if (v == 0xFFu) {                              /* 0x03BAF6 cmpi.b #$ff,d0 ; beq.b $3baa2 */
        wr16(m, a4, 0u);                           /* 0x03BAA2 clr.w (a4) */
        r->a[7] += 4u;                             /* 0x03BAA4 rts */
        return 0;
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | v;         /* 0x03BAFC andi.w #$ff,d0 */
    push_word(m, r, (uint16_t)r->d[0]);            /* 0x03BB00 move.w d0,-(a7) */
    push_long(m, r, 0x03BB08u);                    /* 0x03BB02 jsr $b562a.l */
    if (Hw_0B562A(m, r) < 0)
        return -1;                                 /* 0x0B5644 not translated */
    r->a[7] += 2u;                                 /* 0x03BB08 addq.l #$2,a7 */
    wr32(m, a4 + 0x64u, rd32(m, a4 + 0x64u) + 2u); /* 0x03BB0A addq.l #$2,$64(a4) */
    goto loop;                                     /* 0x03BB0E bra.b $3badc */

at_3BB10:
    /* 0x03BB10 subq.b #1,$68(a4) ; 0x03BB14 bmi.b $3bb18 */
    {
        uint8_t c = (uint8_t)(rd8(m, a4 + 0x68u) - 1u);
        wr8(m, a4 + 0x68u, c);
        if ((int8_t)c >= 0) {
            r->a[7] += 4u;                         /* 0x03BB16 rts */
            return 0;
        }
    }

at_3BB18:
    r->a[3] = rd32(m, a4 + 0x64u);                 /* 0x03BB18 movea.l $64(a4),a3 */
    {   /* 0x03BB1C movem.l ([$60,a4]),d0-d2 */
        uint32_t p = rd32(m, a4 + 0x60u);
        r->d[0] = rd32(m, p);
        r->d[1] = rd32(m, p + 4u);
        r->d[2] = rd32(m, p + 8u);
    }
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, r->a[3]); /* 0x03BB24 move.w (a3)+,d3 */
    r->a[3] += 2u;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (r->d[3] & 0xFFu); /* 0x03BB26 andi.w #$ff,d3 */
    r->d[4] = rd32(m, a4 + 0x40u);                 /* 0x03BB2A move.l $40(a4),d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | rd16(m, r->a[3]); /* 0x03BB2E move.w (a3)+,d4 */
    r->a[3] += 2u;
    push_long(m, r, 0x03BB36u);                    /* 0x03BB30 jsr $3a606.l */
    Alloc_03A606(m, r);
    if (r->a[1] == 0u) {                           /* 0x03BB36 bne.b $3bb42 */
        r->a[3] += 0x0Cu;                          /* 0x03BB38 lea.l $c(a3),a3 */
        wr32(m, a4 + 0x64u, r->a[3]);              /* 0x03BB3C move.l a3,$64(a4) */
        goto loop;                                 /* 0x03BB40 bra.b $3badc */
    }

    /* 0x03BB42 movem.w (a3)+,d0-d5 (sign extended) */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[3]); r->a[3] += 2u;
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[3]); r->a[3] += 2u;
    r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[3]); r->a[3] += 2u;
    r->d[3] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[3]); r->a[3] += 2u;
    r->d[4] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[3]); r->a[3] += 2u;
    r->d[5] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[3]); r->a[3] += 2u;
    r->d[0] = (uint32_t)((int32_t)r->d[0] << 8);   /* 0x03BB46 ext.l d0 ; 0x03BB48 asl.l #8,d0 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] << 8);   /* 0x03BB4A ext.l d1 ; 0x03BB4C asl.l #8,d1 */
    r->d[2] = (uint32_t)((int32_t)r->d[2] << 8);   /* 0x03BB4E ext.l d2 ; 0x03BB50 asl.l #8,d2 */
    /* 0x03BB52..0x03BB56 ext.l d3,d4,d5 (already sign extended by movem.w) */

    /* 0x03BB58 jmp ([$6c,a4]) -- the handler tables at 0x3BAA6 / 0x3BAAE */
    h = rd32(m, a4 + 0x6Cu);
    if (h == 0x3BB5Eu) {                           /* neg.l d0/d1/d3/d4 */
        r->d[0] = (uint32_t)(-(int32_t)r->d[0]);
        r->d[1] = (uint32_t)(-(int32_t)r->d[1]);
        r->d[3] = (uint32_t)(-(int32_t)r->d[3]);
        r->d[4] = (uint32_t)(-(int32_t)r->d[4]);
    } else if (h == 0x3BB68u) {                    /* neg.l d0/d3 */
        r->d[0] = (uint32_t)(-(int32_t)r->d[0]);
        r->d[3] = (uint32_t)(-(int32_t)r->d[3]);
    } else if (h == 0x3BB6Eu) {                    /* neg.l d1/d4 */
        r->d[1] = (uint32_t)(-(int32_t)r->d[1]);
        r->d[4] = (uint32_t)(-(int32_t)r->d[4]);
    } else if (h == 0x3BB74u) {                    /* neg.l d0/d1/d3/d4 then bias */
        r->d[0] = (uint32_t)(-(int32_t)r->d[0]);
        r->d[1] = (uint32_t)(-(int32_t)r->d[1]);
        r->d[3] = (uint32_t)(-(int32_t)r->d[3]);
        r->d[4] = (uint32_t)(-(int32_t)r->d[4]);
        goto bias;
    } else if (h == 0x3BB7Eu) {                    /* neg.l d0/d3 then bias */
        r->d[0] = (uint32_t)(-(int32_t)r->d[0]);
        r->d[3] = (uint32_t)(-(int32_t)r->d[3]);
        goto bias;
    } else if (h == 0x3BB84u) {                    /* neg.l d1/d4 then bias */
        r->d[1] = (uint32_t)(-(int32_t)r->d[1]);
        r->d[4] = (uint32_t)(-(int32_t)r->d[4]);
        goto bias;
    } else if (h == 0x3BB88u) {
        goto bias;
    } else if (h != 0x3BB90u) {
        return -1;                                 /* unknown handler */
    }
    goto apply;

bias:
    r->d[4] -= rd32(m, a5 - 0x2954u);              /* 0x03BB88 sub.l -$2954(a5),d4 */
    r->d[5] -= rd32(m, a5 - 0x2950u);              /* 0x03BB8C sub.l -$2950(a5),d5 */

apply:
    /* 0x03BB90 add.l d0,$8(a1) ... */
    wr32(m, r->a[1] + 0x08u, rd32(m, r->a[1] + 0x08u) + r->d[0]);
    wr32(m, r->a[1] + 0x0Cu, rd32(m, r->a[1] + 0x0Cu) + r->d[1]);
    wr32(m, r->a[1] + 0x10u, rd32(m, r->a[1] + 0x10u) + r->d[2]);
    wr32(m, r->a[1] + 0x18u, r->d[3]);             /* 0x03BB9C movem.l d3-d5,$18(a1) */
    wr32(m, r->a[1] + 0x1Cu, r->d[4]);
    wr32(m, r->a[1] + 0x20u, r->d[5]);
    wr32(m, a4 + 0x64u, r->a[3]);                  /* 0x03BBA2 move.l a3,$64(a4) */
    goto loop;                                     /* 0x03BBA6 bra.w $3badc */
}
