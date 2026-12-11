/* ROM 0x09E518: spawn/init the 4-segment "beam" object: fill four 0x20-byte
 * sprite records at A4+0xA0 from the ROM table 0x9E4D8, seed the motion
 * fields, then run the state machine at A4+4 (0x9E5D4): wait for proximity,
 * clear the lock-on lasers, emit the four segment sprites and finally
 * release them. */
#include "gl_auto.h"

static int  sub_3A3B8(const f3mem_t *m, f3regs_t *r);
static void sub_3BBAA(const f3mem_t *m, f3regs_t *r);
static void sub_9E9F0(const f3mem_t *m, f3regs_t *r);
static int  rom_0B562A(const f3mem_t *m, f3regs_t *r);

int Gl_09E518(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a3;
    uint32_t a0;
    uint16_t w;
    uint16_t dw;

    /* ---- build the four 0x20-byte segment records at A4+0xA0 ---- */
    r->d[7] = 3u;                                  /* 0x09E518 moveq #$3,d7 */
    a3 = a4 + 0xA0u;                               /* 0x09E51A lea $a0(a4),a3 */
    r->d[6] = 0u;                                  /* 0x09E51E moveq #$0,d6 */
    r->d[5] = rd32(m, a5 - 0x7F0Au);               /* 0x09E520 move.l -$7f0a(a5),d5 */
    a0 = 0x0009E4D8u;                              /* 0x09E524 lea $9e4d8(pc),a0 */
    for (;;) {                                     /* 0x09E528 */
        wr16(m, a3, (uint16_t)r->d[7]);            /* move.w d7,(a3) */
        w = rd16(m, a0); a0 += 2u;                 /* 0x09E52A move.w (a0)+,$2(a3) */
        wr16(m, a3 + 0x02u, w);
        w = rd16(m, a0); a0 += 2u;                 /* 0x09E52E move.w (a0)+,$4(a3) */
        wr16(m, a3 + 0x04u, w);
        wr16(m, a3 + 0x12u, 0u);                   /* 0x09E532 move.w d6,$12(a3) */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[5] & 0x3Fu);
                                                   /* 0x09E536..0x09E538 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((r->d[0] & 0xFFu) << 8);
                                                   /* 0x09E53C lsl.w #$8,d0 */
        wr16(m, a3 + 0x12u, (uint16_t)(rd16(m, a3 + 0x12u) + (uint16_t)r->d[0]));
                                                   /* 0x09E53E add.w d0,$12(a3) */
        r->d[5] = (r->d[5] >> 8) | (r->d[5] << 24);/* 0x09E542 ror.l #$8,d5 */
        w = rd16(m, a0); a0 += 2u;                 /* 0x09E544 move.w (a0)+,d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(w << 8);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + 0x80u);
                                                   /* 0x09E548 addi.w #$80,d0 */
        wr16(m, a3 + 0x14u, (uint16_t)r->d[0]);    /* 0x09E54C move.w d0,$14(a3) */
        wr32(m, a3 + 0x08u, rd32(m, a0)); a0 += 4u;/* 0x09E550 move.l (a0)+,$8(a3) */
        wr32(m, a3 + 0x0Cu, rd32(m, a0)); a0 += 4u;/* 0x09E554 move.l (a0)+,$c(a3) */
        wr8(m, a3 + 0x06u, 0u);                    /* 0x09E558 sf.b $6(a3) */
        wr8(m, a3 + 0x07u, 0u);                    /* 0x09E55C sf.b $7(a3) */
        wr8(m, a3 + 0x10u, rd8(m, a0)); a0 += 1u;  /* 0x09E560 move.b (a0)+,$10(a3) */
        wr8(m, a3 + 0x11u, rd8(m, a0)); a0 += 1u;  /* 0x09E564 move.b (a0)+,$11(a3) */
        wr16(m, a3 + 0x16u, 0x006Fu);              /* 0x09E568 move.w #$6f,$16(a3) */
        wr32(m, a3 + 0x18u, 0u);                   /* 0x09E56E move.l d6,$18(a3) */
        wr32(m, a3 + 0x1Cu, 0x0FFF0FFFu);          /* 0x09E572 move.l #$fff0fff,$1c(a3) */
        a3 += 0x20u;                               /* 0x09E57A lea $20(a3),a3 */
        dw = (uint16_t)((uint16_t)r->d[7] - 1u);   /* 0x09E57E dbra d7 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | dw;
        if (dw == 0xFFFFu)
            break;
    }

    /* ---- seed the object fields ---- */
    wr32(m, a4 + 0x14u, rd32(m, a4 + 0x14u) + 0x9000u);  /* 0x09E582 */
    wr32(m, a4 + 0x60u, 0x00005000u);              /* 0x09E58A */
    wr32(m, a4 + 0x64u, 0x00006800u);              /* 0x09E592 */
    wr32(m, a4 + 0x68u, 0x0000E000u);              /* 0x09E59A */
    wr32(m, a4 + 0x6Cu, 0x0001A000u);              /* 0x09E5A2 */
    wr8(m, a4 + 0x70u, 0u);                        /* 0x09E5AA */
    wr8(m, a4 + 0x71u, 0u);                        /* 0x09E5AE */
    wr8(m, a4 + 0x72u, 0u);                        /* 0x09E5B2 */
    wr8(m, a4 + 0x73u, 0u);                        /* 0x09E5B6 */
    wr16(m, a4 + 0x80u, 0u);                       /* 0x09E5BA clr.w $80(a4) */
    wr16(m, a4 + 0x82u, 0u);                       /* 0x09E5BE clr.w $82(a4) */
    wr16(m, a4 + 0x36u, 0x07DFu);                  /* 0x09E5C2 move.w #$7df,$36(a4) */
    wr8(m, a4 + 0x78u, 0u);                        /* 0x09E5C8 sf.b $78(a4) */
    wr32(m, a4 + 0x04u, 0x0009E5D4u);              /* 0x09E5CC move.l #$9e5d4,$4(a4) */

    /* ---- state machine entry (callback at A4+4 = 0x9E5D4) ---- */
    {
        uint16_t st = rd16(m, a4 + 0x80u);         /* 0x09E5D4 move.w $80(a4),d0 */
        if (st != 0u) {                            /* 0x09E5D8 beq $9e618 */
            st = (uint16_t)(st + 1u);              /* 0x09E5DA addq.w #$1,d0 */
            wr16(m, a4 + 0x80u, st);               /* 0x09E5DC */
            wr16(m, a4 + 0x46u, 0u);               /* 0x09E5E0 clr.w $46(a4) */
            if (st == 0x000Cu) {                   /* 0x09E5E4 bne */
                r->a[0] = 0x0009EA06u;             /* 0x09E5EA lea $9ea06(pc),a0 */
                r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0100u;
                push_long(m, r, 0x09E5F8u);        /* 0x09E5F2 jsr $3bbaa.l */
                sub_3BBAA(m, r);
                goto L_9E618;                      /* 0x09E5F8 bra */
            }
            if (st == 0x0018u) {                   /* 0x09E5FA bne */
                r->a[0] = 0x0009EA7Eu;             /* 0x09E600 lea $9ea7e(pc),a0 */
                r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0100u;
                push_long(m, r, 0x09E60Eu);        /* 0x09E608 jsr $3bbaa.l */
                sub_3BBAA(m, r);
                goto L_9E618;                      /* 0x09E60E bra */
            }
            if (st >= 0x0030u)                     /* 0x09E610 bcc $9e7da */
                goto L_9E7DA;
        }
    }

    /* ---- proximity / lock-on handling ---- */
L_9E618:
    r->d[0] = rd32(m, a4 + 0x14u) - rd32(m, a5 - 0x2964u);  /* 0x09E618 */
    wr32(m, a4 + 0x0Cu, r->d[0]);                  /* 0x09E620 */
    if ((int32_t)rd32(m, a5 - 0x2964u) < 0x0017D000)
        goto L_9E64A;                              /* 0x09E624 cmpi.l ; blt */
    if ((int8_t)rd8(m, a4 + 0x78u) < 0)
        goto L_9E64A;                              /* 0x09E62E tst.b ; bmi */
    push_long(m, r, 0x0009EE28u);                  /* 0x09E634 move.l #$9ee28,-(a7) */
    push_word(m, r, 0x0001u);                      /* 0x09E63A move.w #$1,-(a7) */
    push_long(m, r, 0x09E644u);                    /* 0x09E63E jsr $1638.l */
    Gl_001638(m, r);
    r->a[7] += 6u;                                 /* 0x09E644 addq.l #$6,a7 */
    wr8(m, a4 + 0x78u, 0xFFu);                     /* 0x09E646 st.b $78(a4) */

L_9E64A:
    if (rd16(m, a4 + 0x80u) != 0u)                 /* 0x09E64A tst.w ; bne */
        goto L_9E6AC;
    r->a[0] = a4 + 0x3Cu;                          /* 0x09E650 lea $3c(a4),a0 */
    push_long(m, r, 0x09E65Au);                    /* 0x09E654 jsr $307f8.l */
    Gl_0307F8(m, r);
    if ((uint16_t)r->d[1] == 0u)                   /* 0x09E65A beq $9e6ac */
        goto L_9E6AC;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ((uint16_t)r->d[1] & 0x3FFFu);
                                                   /* 0x09E65C..0x09E65E */
    wr16(m, a4 + 0x36u,
         (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[0]));  /* 0x09E662 */
    if ((int16_t)rd16(m, a4 + 0x36u) >= 0)         /* 0x09E666 bpl $9e69a */
        goto L_9E69A;

    /* 0x09E668: the lock-on dropped the timer below zero */
    r->d[0] = 0x00020000u;                         /* 0x09E668 move.l #$20000,d0 */
    push_long(m, r, 0x09E674u);                    /* 0x09E66E jsr $1f24.l */
    Gl_001F24(m, r);
    r->a[0] = a4 + 0x3Cu;                          /* 0x09E674 lea $3c(a4),a0 */
    push_long(m, r, 0x09E67Eu);                    /* 0x09E678 jsr $30884.l */
    Gl_030884(m, r);
    wr16(m, a5 - 0x4732u,
         (uint16_t)(rd16(m, a5 - 0x4732u) + 0x000Fu));     /* 0x09E67E */
    r->a[0] = 0x0009EA06u;                         /* 0x09E684 lea $9ea06(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0100u;   /* 0x09E688 move.w #$100,d0 */
    push_long(m, r, 0x09E692u);                    /* 0x09E68C jsr $3bbaa.l */
    sub_3BBAA(m, r);
    wr16(m, a4 + 0x80u, 0x0001u);                  /* 0x09E692 move.w #$1,$80(a4) */
    goto L_9E6AC;                                  /* 0x09E698 bra */

L_9E69A:
    if (rd8(m, a4 + 0x3Au) != 0u)                  /* 0x09E69A tst.b ; bne */
        goto L_9E6AC;
    wr8(m, a4 + 0x3Au, 0xFFu);                     /* 0x09E6A0 st.b $3a(a4) */
    wr16(m, a4 + 0x46u, 0x0002u);                  /* 0x09E6A4 move.w #$2,$46(a4) */
    goto L_9E6B6;                                  /* 0x09E6AA bra */

L_9E6AC:
    wr8(m, a4 + 0x3Au, 0u);                        /* 0x09E6AC sf.b $3a(a4) */
    wr16(m, a4 + 0x46u, 0x0028u);                  /* 0x09E6B0 move.w #$28,$46(a4) */

L_9E6B6:
    if (rd16(m, a4 + 0x80u) >= 0x000Cu)            /* 0x09E6B6 bcc $9e704 */
        goto L_9E704;
    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x09E6BE movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = 0x00000800u;                         /* 0x09E6C4 move.l #$800,d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);
                                                   /* 0x09E6CA move.w $46(a4),d3 */
    r->a[0] = 0x000C4A6Cu;                         /* 0x09E6CE lea $c4a6c.l,a0 */
    push_long(m, r, 0x09E6DAu);                    /* 0x09E6D4 jsr $29dc2.l */
    Gl_029DC2(m, r);
    if (rd16(m, a4 + 0x80u) != 0u)                 /* 0x09E6DA tst.w ; bne */
        goto L_9E704;
    r->a[0] = a4 + 0x3Cu;                          /* 0x09E6E0 lea $3c(a4),a0 */
    r->d[2] = rd32(m, a4 + 0x36u);                 /* 0x09E6E4 move.l $36(a4),d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0004u;   /* 0x09E6E8 move.w #$4,d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0004u;   /* 0x09E6EC move.w #$4,d3 */
    r->d[4] = 0u;                                  /* 0x09E6F0 moveq #$0,d4 */
    r->d[5] = rd32(m, a4 + 0x08u);                 /* 0x09E6F2 movem.l $8(a4),d5-d6 */
    r->d[6] = rd32(m, a4 + 0x0Cu);
    r->d[7] = 0x00000800u;                         /* 0x09E6F8 move.l #$800,d7 */
    push_long(m, r, 0x09E704u);                    /* 0x09E6FE jsr $30446.l */
    Gl_030446(m, r);

L_9E704:
    if (rd16(m, a4 + 0x80u) >= 0x0018u)            /* 0x09E704 bcc $9e72c */
        goto L_9E72C;
    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x09E70C movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = 0x00002000u;                         /* 0x09E712 move.l #$2000,d2 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | 0x0016u;   /* 0x09E718 move.w #$16,d4 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);
                                                   /* 0x09E71C move.w $46(a4),d3 */
    r->a[0] = 0x000C4A6Cu;                         /* 0x09E720 lea $c4a6c.l,a0 */
    push_long(m, r, 0x09E72Cu);                    /* 0x09E726 jsr $29f3a.l */
    Gl_029F3A(m, r);

L_9E72C:
    if (rd16(m, a4 + 0x80u) >= 0x0024u)            /* 0x09E72C bcc $9e754 */
        goto L_9E754;
    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x09E734 movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = 0x00003800u;                         /* 0x09E73A move.l #$3800,d2 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | 0x0028u;   /* 0x09E740 move.w #$28,d4 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);
                                                   /* 0x09E744 move.w $46(a4),d3 */
    r->a[0] = 0x000C4A6Cu;                         /* 0x09E748 lea $c4a6c.l,a0 */
    push_long(m, r, 0x09E754u);                    /* 0x09E74E jsr $29f3a.l */
    Gl_029F3A(m, r);

L_9E754:
    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x09E754 movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = 0x00005000u;                         /* 0x09E75A move.l #$5000,d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0028u;   /* 0x09E760 move.w #$28,d3 */
    r->a[0] = 0x000C4A5Eu;                         /* 0x09E764 lea $c4a5e.l,a0 */
    push_long(m, r, 0x09E770u);                    /* 0x09E76A jsr $29e20.l */
    Gl_029E20(m, r);
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);        /* 0x09E770 movem.w d0-d1,$24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    wr16(m, a4 + 0x44u, 0u);                       /* 0x09E776 clr.w $44(a4) */

    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x09E77A movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = 0x00006800u;                         /* 0x09E780 move.l #$6800,d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0028u;   /* 0x09E786 move.w #$28,d3 */
    r->a[0] = 0x000C4A50u;                         /* 0x09E78A lea $c4a50.l,a0 */
    push_long(m, r, 0x09E796u);                    /* 0x09E790 jsr $29e20.l */
    Gl_029E20(m, r);

    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x09E796 movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = 0x0000E000u;                         /* 0x09E79C move.l #$e000,d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0068u;   /* 0x09E7A2 move.w #$68,d3 */
    r->a[0] = 0x000C4A50u;                         /* 0x09E7A6 lea $c4a50.l,a0 */
    push_long(m, r, 0x09E7B2u);                    /* 0x09E7AC jsr $29e20.l */
    Gl_029E20(m, r);

    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x09E7B2 movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = 0x0001A000u;                         /* 0x09E7B8 move.l #$1a000,d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x00A8u;   /* 0x09E7BE move.w #$a8,d3 */
    r->a[0] = 0x000C4A50u;                         /* 0x09E7C2 lea $c4a50.l,a0 */
    push_long(m, r, 0x09E7CEu);                    /* 0x09E7C8 jsr $29e20.l */
    Gl_029E20(m, r);
    if ((int16_t)r->d[1] <= (int16_t)0xFF10)       /* 0x09E7CE cmpi.w ; ble */
        goto L_9E9BE;
    Gl_09EC02(m, r);                               /* 0x09E7D6 bra $9ec02 (tail) */
    return 0;

    /* ---- state >= 0x30: falling/impact phase ---- */
L_9E7DA:
    push_word(m, r, 0x0047u);                      /* 0x09E7DA move.w #$47,-(a7) */
    push_long(m, r, 0x09E7E4u);                    /* 0x09E7DE jsr $b562a.l */
    if (rom_0B562A(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                 /* 0x09E7E4 addq.l #$2,a7 */
    push_long(m, r, 0x0009EB4Au);                  /* 0x09E7E6 move.l #$9eb4a,-(a7) */
    push_word(m, r, 0x0001u);                      /* 0x09E7EC move.w #$1,-(a7) */
    push_long(m, r, 0x09E7F6u);                    /* 0x09E7F0 jsr $16aa.l */
    Gl_0016AA(m, r);
    r->a[7] += 6u;                                 /* 0x09E7F6 addq.l #$6,a7 */
    if ((int8_t)rd8(m, a4 + 0x78u) < 0)            /* 0x09E7F8 tst.b ; bmi */
        goto L_9E814;
    push_long(m, r, 0x0009EE28u);                  /* 0x09E7FE */
    push_word(m, r, 0x0001u);                      /* 0x09E804 */
    push_long(m, r, 0x09E80Eu);                    /* 0x09E808 jsr $1638.l */
    Gl_001638(m, r);
    r->a[7] += 6u;                                 /* 0x09E80E */
    wr8(m, a4 + 0x78u, 0xFFu);                     /* 0x09E810 st.b $78(a4) */

L_9E814:
    wr32(m, a4 + 0x04u, 0x0009E81Cu);              /* 0x09E814 move.l #$9e81c,$4(a4) */

    r->d[0] = rd32(m, a5 - 0x3CFCu) + 8u;          /* 0x09E81C..0x09E820 */
    if ((int32_t)r->d[0] > 0x000001A0)             /* 0x09E822 cmpi.l ; ble */
        r->d[0] = 0x000001A0u;                     /* 0x09E82A */
    wr32(m, a5 - 0x3CFCu, r->d[0]);                /* 0x09E830 */
    r->d[0] = rd32(m, a4 + 0x14u) - rd32(m, a5 - 0x2964u);
                                                   /* 0x09E834..0x09E83C */
    wr32(m, a4 + 0x0Cu, r->d[0]);

    r->d[0] = rd32(m, a4 + 0x60u) + rd32(m, a5 - 0x3CFCu);  /* 0x09E840 */
    if ((int32_t)r->d[0] > 0x0001C000) {           /* 0x09E848 cmpi.l ; ble */
        r->d[0] = 0x0001C000u;                     /* 0x09E850 */
        if ((int8_t)rd8(m, a4 + 0x70u) >= 0) {     /* 0x09E856 tst.b ; bmi */
            wr8(m, a4 + 0x70u, 0xFFu);             /* 0x09E85C st.b $70(a4) */
            push_word(m, r, 0x0047u);              /* 0x09E860 */
            push_long(m, r, 0x09E86Au);            /* 0x09E864 jsr $b57d2.l */
            Gl_0B57D2(m, r);
            r->a[7] += 2u;                         /* 0x09E86A */
        }
    }
    wr32(m, a4 + 0x60u, r->d[0]);                  /* 0x09E86C */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0050u;   /* 0x09E870 move.w #$50,d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x61u);
                                                   /* 0x09E874 move.w $61(a4),d1 */
    push_long(m, r, 0x09E87Cu);                    /* 0x09E878 jsr $9e9f0(pc) */
    sub_9E9F0(m, r);
    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x09E87C movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x60u);                 /* 0x09E882 move.l $60(a4),d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0028u;   /* 0x09E886 move.w #$28,d3 */
    r->a[0] = 0x000C4A5Eu;                         /* 0x09E88A lea $c4a5e.l,a0 */
    push_long(m, r, 0x09E896u);                    /* 0x09E890 jsr $29f96.l */
    Gl_029F96(m, r);
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);        /* 0x09E896 movem.w d0-d1,$24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    wr16(m, a4 + 0x44u, (uint16_t)r->d[4]);        /* 0x09E89C move.w d4,$44(a4) */

    r->d[0] = rd32(m, a4 + 0x64u) + rd32(m, a5 - 0x3CFCu);  /* 0x09E8A0 */
    if ((int32_t)r->d[0] > 0x0001D000) {           /* 0x09E8A8 cmpi.l ; ble */
        r->d[0] = 0x0001D000u;                     /* 0x09E8B0 */
        if ((int8_t)rd8(m, a4 + 0x71u) >= 0) {     /* 0x09E8B6 tst.b ; bmi */
            push_long(m, r, 0x0009EB6Eu);          /* 0x09E8BC */
            push_word(m, r, 0x0001u);              /* 0x09E8C2 */
            push_long(m, r, 0x09E8CCu);            /* 0x09E8C6 jsr $16aa.l */
            Gl_0016AA(m, r);
            r->a[7] += 6u;                         /* 0x09E8CC */
            wr8(m, a4 + 0x71u, 0xFFu);             /* 0x09E8CE st.b $71(a4) */
        }
    }
    wr32(m, a4 + 0x64u, r->d[0]);                  /* 0x09E8D2 */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0068u;   /* 0x09E8D6 move.w #$68,d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x65u);
                                                   /* 0x09E8DA move.w $65(a4),d1 */
    push_long(m, r, 0x09E8E2u);                    /* 0x09E8DE jsr $9e9f0(pc) */
    sub_9E9F0(m, r);
    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x09E8E2 movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x64u);                 /* 0x09E8E8 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0028u;   /* 0x09E8EC */
    r->a[0] = 0x000C4A50u;                         /* 0x09E8F0 */
    push_long(m, r, 0x09E8FCu);                    /* 0x09E8F6 jsr $29f96.l */
    Gl_029F96(m, r);

    r->d[0] = rd32(m, a4 + 0x68u) + rd32(m, a5 - 0x3CFCu);  /* 0x09E8FC */
    if ((int32_t)r->d[0] > 0x0001E800) {           /* 0x09E904 cmpi.l ; ble */
        r->d[0] = 0x0001E800u;                     /* 0x09E90C */
        if ((int8_t)rd8(m, a4 + 0x72u) >= 0) {     /* 0x09E912 tst.b ; bmi */
            push_long(m, r, 0x0009EB62u);          /* 0x09E918 */
            push_word(m, r, 0x0001u);              /* 0x09E91E */
            push_long(m, r, 0x09E928u);            /* 0x09E922 jsr $16aa.l */
            Gl_0016AA(m, r);
            r->a[7] += 6u;                         /* 0x09E928 */
            wr8(m, a4 + 0x72u, 0xFFu);             /* 0x09E92A st.b $72(a4) */
        }
    }
    wr32(m, a4 + 0x68u, r->d[0]);                  /* 0x09E92E */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x00E0u;   /* 0x09E932 move.w #$e0,d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x69u);
                                                   /* 0x09E936 move.w $69(a4),d1 */
    push_long(m, r, 0x09E93Eu);                    /* 0x09E93A jsr $9e9f0(pc) */
    sub_9E9F0(m, r);
    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x09E93E movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x68u);                 /* 0x09E944 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0068u;   /* 0x09E948 */
    r->a[0] = 0x000C4A50u;                         /* 0x09E94C */
    push_long(m, r, 0x09E958u);                    /* 0x09E952 jsr $29f96.l */
    Gl_029F96(m, r);

    r->d[0] = rd32(m, a4 + 0x6Cu) + rd32(m, a5 - 0x3CFCu);  /* 0x09E958 */
    if ((int32_t)r->d[0] > 0x0001F800) {           /* 0x09E960 cmpi.l ; ble */
        r->d[0] = 0x0001F800u;                     /* 0x09E968 */
        if ((int8_t)rd8(m, a4 + 0x73u) >= 0) {     /* 0x09E96E tst.b ; bmi */
            push_long(m, r, 0x0009EB56u);          /* 0x09E974 */
            push_word(m, r, 0x0001u);              /* 0x09E97A */
            push_long(m, r, 0x09E984u);            /* 0x09E97E jsr $16aa.l */
            Gl_0016AA(m, r);
            r->a[7] += 6u;                         /* 0x09E984 */
            wr8(m, a4 + 0x73u, 0xFFu);             /* 0x09E986 st.b $73(a4) */
        }
    }
    wr32(m, a4 + 0x6Cu, r->d[0]);                  /* 0x09E98A */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x01A0u;   /* 0x09E98E move.w #$1a0,d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x6Du);
                                                   /* 0x09E992 move.w $6d(a4),d1 */
    push_long(m, r, 0x09E99Au);                    /* 0x09E996 jsr $9e9f0(pc) */
    sub_9E9F0(m, r);
    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x09E99A movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x6Cu);                 /* 0x09E9A0 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x00A8u;   /* 0x09E9A4 */
    r->a[0] = 0x000C4A50u;                         /* 0x09E9A8 */
    push_long(m, r, 0x09E9B4u);                    /* 0x09E9AE jsr $29f96.l */
    Gl_029F96(m, r);
    if ((int16_t)r->d[1] <= (int16_t)0xFF10)       /* 0x09E9B4 cmpi.w ; ble */
        goto L_9E9BE;
    Gl_09EC02(m, r);                               /* 0x09E9BA bra $9ec02 (tail) */
    return 0;

    /* ---- release ---- */
L_9E9BE:
    push_word(m, r, 0x0047u);                      /* 0x09E9BE move.w #$47,-(a7) */
    push_long(m, r, 0x09E9C8u);                    /* 0x09E9C2 jsr $b57d2.l */
    Gl_0B57D2(m, r);
    r->a[7] += 2u;                                 /* 0x09E9C8 addq.l #$2,a7 */
    r->a[0] = a4 + 0x3Cu;                          /* 0x09E9CA lea $3c(a4),a0 */
    push_long(m, r, 0x09E9D4u);                    /* 0x09E9CE jsr $30884.l */
    Gl_030884(m, r);
    r->d[7] = 3u;                                  /* 0x09E9D4 moveq #$3,d7 */
    a3 = a4 + 0xA0u;                               /* 0x09E9D6 lea $a0(a4),a3 */
    for (;;) {
        r->a[0] = a3 + 0x18u;                      /* 0x09E9DA lea $18(a3),a0 */
        push_long(m, r, 0x09E9E4u);                /* 0x09E9DE jsr $30884.l */
        Gl_030884(m, r);
        a3 += 0x20u;                               /* 0x09E9E4 lea $20(a3),a3 */
        dw = (uint16_t)((uint16_t)r->d[7] - 1u);   /* 0x09E9E8 dbra d7 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | dw;
        if (dw == 0xFFFFu)
            break;
    }
    wr16(m, a4, 0u);                               /* 0x09E9EC clr.w (a4) */
    r->a[7] += 4u;                                 /* 0x09E9EE rts */
    return 0;
}

/* 0x9E9F0: perspective-ish divide used for the segment sprite offsets:
 * D0.w and D1.w are biased by 0x100, the result lands in D4.w. */
static void sub_9E9F0(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w, d1w;
    uint32_t d0;
    int32_t q, rem;

    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0100u;   /* 0x9E9F0 move.w #$100,d2 */
    d0w = (uint16_t)((uint16_t)r->d[0] + 0x0100u); /* 0x9E9F4 add.w d2,d0 */
    d0 = (uint32_t)(int32_t)(int16_t)d0w;          /* 0x9E9F6 ext.l d0 */
    d0 <<= 8;                                      /* 0x9E9F8 asl.l #$8,d0 */
    d1w = (uint16_t)((uint16_t)r->d[1] + 0x0100u); /* 0x9E9FA add.w d2,d1 */
    q = (int32_t)d0 / (int32_t)(int16_t)d1w;       /* 0x9E9FC divs.w d1,d0 */
    rem = (int32_t)d0 % (int32_t)(int16_t)d1w;
    d0 = ((uint32_t)rem << 16) | ((uint32_t)q & 0xFFFFu);
    d0w = (uint16_t)(-(int16_t)(d0 & 0xFFFFu));    /* 0x9E9FE neg.w d0 */
    d0w = (uint16_t)(d0w + 0x0100u);               /* 0x9EA00 add.w d2,d0 */
    r->d[0] = (d0 & 0xFFFF0000u) | d0w;            /* 0x9EA02 move.w d0,d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | d0w;
    (void)m;
    r->a[7] += 4u;                                 /* 0x9EA04 rts */
}

/* 0x3BBAA: allocate via 0x3A3B8 and link the callback (A0) plus the argument
 * block (A4+8) into the new slot; D4 gets the allocation type. */
static void sub_3BBAA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[4] = rd32(m, a4 + 0x46u);                 /* 0x3BBAA move.l $46(a4),d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (r->d[0] & 0xFFFFu);
                                                   /* 0x3BBAE move.w d0,d4 */
    r->d[3] = 0x0000000Bu;                         /* 0x3BBB0 moveq #$b,d3 */
    push_long(m, r, 0x03BBB8u);                    /* 0x3BBB2 jsr $3a3b8.l */
    if (!sub_3A3B8(m, r))                          /* 0x3BBB8 beq $3bbc6 */
        return;
    wr32(m, r->a[1] + 0x64u, r->a[0]);             /* 0x3BBBA move.l a0,$64(a1) */
    r->a[0] = a4 + 8u;                             /* 0x3BBBE lea $8(a4),a0 */
    wr32(m, r->a[1] + 0x60u, r->a[0]);             /* 0x3BBC2 move.l a0,$60(a1) */
}

/* 0x3A3B8: allocate a 0x180-byte slot (48 of them at 0x414208 going up or at
 * 0x418A08 going down depending on the toggle at A5+0x6209), seed it from D3
 * and the ROM pointer table 0x3904C + D3.w*4. Returns 1 when found (Z=0). */
static int sub_3A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d3 = r->d[3], d7 = r->d[7];
    uint32_t a1 = r->a[1], a5 = r->a[5];
    uint8_t t;
    int i, found = 0;

    push_long(m, r, d7);                           /* 0x03A3B8 move.l d7,-(a7) */
    t = (uint8_t)~rd8(m, a5 + 0x6209u);            /* 0x03A3BA not.b $6209(a5) */
    wr8(m, a5 + 0x6209u, t);
    if ((t & 0x80u) != 0u) {                       /* 0x03A3BE bmi 0x3A3DE */
        a1 = 0x00418A08u;
        d7 = (d7 & 0xFFFF0000u) | 0x002Fu;
        for (i = 0; i < 48; i++) {
            a1 -= 0x180u;
            if (rd16(m, a1) == 0u) { found = 1; break; }
            d7 = (d7 & 0xFFFF0000u) | (uint16_t)((d7 & 0xFFFFu) - 1u);
            if ((d7 & 0xFFFFu) == 0xFFFFu) break;
        }
    } else {
        a1 = 0x00414208u;
        d7 = (d7 & 0xFFFF0000u) | 0x002Fu;
        for (i = 0; i < 48; i++) {
            if (rd16(m, a1) == 0u) { found = 1; break; }
            a1 += 0x180u;
            d7 = (d7 & 0xFFFF0000u) | (uint16_t)((d7 & 0xFFFFu) - 1u);
            if ((d7 & 0xFFFFu) == 0xFFFFu) break;
        }
    }

    if (found) {
        wr16(m, a1, (uint16_t)(d3 & 0xFFFFu));
        wr32(m, a1 + 4u,
             rd32(m, 0x0003904Cu + (uint32_t)(int32_t)(int16_t)(d3 & 0xFFFFu) * 4u));
        wr32(m, a1 + 8u, r->d[0]);
        wr32(m, a1 + 12u, r->d[1]);
        wr32(m, a1 + 16u, r->d[2]);
        wr32(m, a1 + 0x40u, r->d[4]);
        wr32(m, a1 + 0x3Cu, 0u);
        wr16(m, a1 + 0x34u, 0u);
        wr16(m, a1 + 0x3Au, 0u);
        wr16(m, a1 + 0x24u, 0x07FFu);
        wr16(m, a1 + 0x26u, 0x07FFu);
    }
    r->d[7] = rd32(m, r->a[7]);                    /* 0x03A428 move.l (a7)+,d7 */
    r->a[7] = sp + 4u;                             /* the rts pops the jsr PC */
    if (!found) {
        r->a[1] = 0u;
        return 0;
    }
    r->a[1] = a1;
    return 1;
}

/* 0x0B562A: sound gate; only the early-exit paths are modelled here. */
static int rom_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((int8_t)rd8(m, a5 - 0x5d1cu) >= 0 &&
        (rd8(m, a5 - 0x5d50u) == 0u || rd8(m, a5 - 0x5cf7u) == 0u)) {
        r->a[7] += 4u;
        return 0;
    }
    if ((int8_t)rd8(m, a5 - 0x7f5cu) < 0) {
        r->a[7] += 4u;
        return 0;
    }
    return -1;  /* 0x0B5644.. sound queue path not decompiled */
}
