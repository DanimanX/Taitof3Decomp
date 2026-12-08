/* ROM 0x068E94: per-block pass over the 0x20-byte table at A4+0x80 (A4+0x62
 * blocks).  Live blocks (type byte != 0) get their hit box from the type table
 * at 0x068E6C/0x068E70 (index*8), run through the 0x025676 hit scan, then are
 * drawn with the type's sprite id (0x068E8A), sprite table (0x068E80) and the
 * list routine 0x02D184 (or 0x029B76 when the block has an extra depth word).
 * Blocks whose x/y fall outside the screen bounds (x+0x78 > 0xF0, y+0xA8 >
 * 0x150) or whose hit points run out are cleared (clr.b (a3)). */
#include "gl_auto.h"

/* ROM 0x025676: push the continuation and tail-call 0x025930 after 0x0256AA. */
static int sub_25676(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x02567Au);                         /* 0x025676 jsr $256aa(pc) */
    if (Gl_0256AA(m, r) < 0)
        return -1;
    return Gl_025930(m, r);                             /* 0x02567A bra.w $25930 */
}

/* ROM 0x03A606: grab a free 0x80-byte slot in the 0x41C608 / 0x41DE08 lists,
 * convert it to a 0x000395 A2-style record (id D3, table entry, D0-D2, D4) and
 * return it in A1; A1 = 0 when every slot is busy (CC: Z set). */
static int sub_3A606(const f3mem_t *m, f3regs_t *r)
{
    uint8_t b;
    uint32_t a1;
    int i, found = 0;

    push_long(m, r, r->d[7]);                           /* 0x03A606 move.l d7,-(a7) */
    b = (uint8_t)(rd8(m, r->a[5] + 0x620Du) ^ 0xFFu);   /* 0x03A608 not.b $620d(a5) */
    wr8(m, r->a[5] + 0x620Du, b);

    if ((b & 0x80u) != 0u) {                            /* 0x03A60C bmi.b $3a62c */
        a1 = 0x0041DE08u;                               /* 0x03A62C lea.l $41de08.l,a1 */
        for (i = 0; i <= 0x2F && !found; i++) {         /* 0x03A632 move.w #$2f,d7 */
            a1 -= 0x80u;                                /* 0x03A636 lea.l -$80(a1),a1 */
            if (rd16(m, a1) == 0u)                      /* 0x03A63A tst.w (a1) ; 0x03A63C beq */
                found = 1;
        }
        if (!found)                                     /* 0x03A642/0x03A644 */
            a1 = 0u;
    } else {
        a1 = 0x0041C608u;                               /* 0x03A60E lea.l $41c608.l,a1 */
        for (i = 0; i <= 0x2F && !found; i++) {         /* 0x03A614 move.w #$2f,d7 */
            if (rd16(m, a1) == 0u)                      /* 0x03A618 tst.w (a1) ; 0x03A61A beq */
                found = 1;
            else
                a1 += 0x80u;                            /* 0x03A61C lea.l $80(a1),a1 */
        }
        if (!found)                                     /* 0x03A624/0x03A626 */
            a1 = 0u;
    }

    r->d[7] = rd32(m, r->a[7]);                         /* 0x03A676 move.l (a7)+,d7 */
    r->a[7] += 4u;
    r->a[1] = a1;

    if (a1 != 0u) {
        wr16(m, a1, (uint16_t)r->d[3]);                 /* 0x03A64A move.w d3,(a1) */
        /* 0x03A64C move.l (d16,PC,D3.w*4),$4(a1): base 0x0394B4, signed word index */
        wr32(m, a1 + 4u, rd32(m, 0x0394B4u + (uint32_t)(int32_t)(int16_t)r->d[3] * 4u));
        wr32(m, a1 + 8u, r->d[0]);                      /* 0x03A654 movem.l d0-d2,$8(a1) */
        wr32(m, a1 + 12u, r->d[1]);
        wr32(m, a1 + 16u, r->d[2]);
        wr32(m, a1 + 0x40u, r->d[4]);                   /* 0x03A65A move.l d4,$40(a1) */
        wr32(m, a1 + 0x3Cu, 0u);                        /* 0x03A65E clr.l $3c(a1) */
        wr16(m, a1 + 0x34u, 0u);                        /* 0x03A662 clr.w $34(a1) */
        wr16(m, a1 + 0x3Au, 0u);                        /* 0x03A666 clr.w $3a(a1) */
        wr16(m, a1 + 0x24u, 0x07FFu);                   /* 0x03A66A move.w #$7ff,$24(a1) */
        wr16(m, a1 + 0x26u, 0x07FFu);                   /* 0x03A670 move.w #$7ff,$26(a1) */
    }
    return (a1 != 0u);                                  /* 0x03A678 tst.l a1 ; 0x03A67A rts */
}

int Gl_068E94(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4], d5 = r->d[5], d6 = r->d[6], d7 = r->d[7];
    uint32_t a0 = r->a[0], a3;
    uint16_t w;
    uint8_t b;
    int i;

    a3 = a4 + 0x80u;                                    /* 0x068E94 lea.l $80(a4),a3 */
    d7 = (d7 & 0xFFFF0000u) | rd16(m, a4 + 0x62u);      /* 0x068E98 move.w $62(a4),d7 */
    d7 = (d7 & 0xFFFF0000u) | (((d7 & 0xFFFFu) - 1u) & 0xFFFFu); /* 0x068E9C subq.w #$1,d7 */

    for (i = 0; ; i++) {                                /* 0x068F86 dbra d7 */
        d6 = 0u;                                        /* 0x068E9E moveq #$0,d6 */
        d6 = (d6 & 0xFFFFFF00u) | rd8(m, a3);           /* 0x068EA0 move.b (a3),d6 */
        if ((d6 & 0xFFu) == 0u)                         /* 0x068EA2 beq.w $68f82 */
            goto l_68F82;
        if (rd32(m, a3 + 0x10u) != 0u)                  /* 0x068EA6 tst.l $10(a3) ; 0x068EAA bne.b */
            goto l_68EE8;

        /* 0x068EAC/0x068EB0: hit box half-sizes from the type tables, index*8 */
        d0 = rd32(m, 0x068E6Cu + (d6 & 0xFFu) * 8u);
        d1 = rd32(m, 0x068E70u + (d6 & 0xFFu) * 8u);
        d2 = rd32(m, a3 + 8u);                          /* 0x068EB4 move.l $8(a3),d2 */
        d4 = rd32(m, a3 + 0xCu);                        /* 0x068EB8 move.l $c(a3),d4 */
        d3 = d2;                                        /* 0x068EBC */
        d5 = d4;                                        /* 0x068EBE */
        d2 -= d0;                                       /* 0x068EC0 sub.l d0,d2 */
        d3 += d0;                                       /* 0x068EC2 add.l d0,d3 */
        d4 -= d1;                                       /* 0x068EC4 sub.l d1,d4 */
        d5 += d1;                                       /* 0x068EC6 add.l d1,d5 */

        r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
        r->d[4] = d4; r->d[5] = d5; r->d[6] = d6; r->d[7] = d7;
        r->a[0] = a0; r->a[3] = a3;
        push_long(m, r, 0x068ECEu);                     /* 0x068EC8 jsr $25676.l */
        if (sub_25676(m, r) < 0)
            return -1;
        d0 = r->d[0]; d1 = r->d[1]; d2 = r->d[2]; d3 = r->d[3];
        d4 = r->d[4]; d5 = r->d[5]; d6 = r->d[6]; d7 = r->d[7];
        a0 = r->a[0]; a3 = r->a[3];

        d0 = (d0 & 0xFFFF0000u) | (d1 & 0xFFFFu);       /* 0x068ECE move.w d1,d0 */
        if ((d0 & 0xFFFFu) == 0u)                       /* 0x068ED0 beq.b $68ee8 */
            goto l_68EE8;
        d0 = (d0 & 0xFFFF0000u) | (d0 & 0x3FFFu);       /* 0x068ED2 andi.w #$3fff,d0 */
        w = (uint16_t)(rd16(m, a3 + 4u) - (d0 & 0xFFFFu)); /* 0x068ED6 sub.w d0,$4(a3) */
        wr16(m, a3 + 4u, w);
        if ((w & 0x8000u) != 0u)                        /* 0x068EDA bmi.b $68f44 */
            goto l_68F44;
        if ((rd8(m, a3 + 6u) & 0x80u) == 0u)            /* 0x068EDC tst.b $6(a3) ; 0x068EE0 bpl */
            goto l_68EE8;
        wr8(m, a3 + 6u, 1u);                            /* 0x068EE2 move.b #$1,$6(a3) */

l_68EE8:
        /* 0x068EE8 move.w $68e8a(pc,d6.w),d3 : word table, index*2 */
        d3 = (d3 & 0xFFFF0000u) | rd16(m, 0x068E8Au + (d6 & 0xFFu) * 2u);
        b = rd8(m, a3 + 6u);                            /* 0x068EEC tst.b $6(a3) */
        if ((b & 0x80u) != 0u)                          /* 0x068EF0 bmi.b $68efa */
            goto l_68EFA;
        b = (uint8_t)(b - 1u);                          /* 0x068EF2 subq.b #$1,$6(a3) */
        wr8(m, a3 + 6u, b);
        if ((b & 0x80u) != 0u)                          /* 0x068EF6 bmi.b $68efa */
            goto l_68EFA;
        d3 = 2u;                                        /* 0x068EF8 moveq #$2,d3 */

l_68EFA:
        a0 = rd32(m, 0x068E80u + (d6 & 0xFFu) * 4u);    /* 0x068EFA movea.l $68e80(pc,d6.w),a0 */
        d0 = rd32(m, a3 + 8u);                          /* 0x068EFE movem.l $8(a3),d0-d2 */
        d1 = rd32(m, a3 + 0xCu);
        d2 = rd32(m, a3 + 0x10u);
        d5 = 0u;                                        /* 0x068F04 moveq #$0,d5 */
        d5 = (d5 & 0xFFFFFF00u) | rd8(m, a3 + 1u);      /* 0x068F06 move.b $1(a3),d5 */
        d5 = (d5 & 0xFFFF0000u) | (((d5 & 0xFFFFu) * 2u) & 0xFFFFu); /* 0x068F0A add.w d5,d5 */
        d5 = (d5 & 0xFFFF0000u) | (((d5 & 0xFFFFu) * 2u) & 0xFFFFu); /* 0x068F0C add.w d5,d5 */
        d4 = (d4 & 0xFFFFFF00u) | rd8(m, a3 + 2u);      /* 0x068F0E move.b $2(a3),d4 */
        d4 = (d4 & 0xFFFFFF00u) | ((d4 & 0xF0u) >> 4);  /* 0x068F12 lsr.b #$4,d4 */
        d5 = (d5 & 0xFFFFFF00u) | (((d5 & 0xFFu) + (d4 & 0xFFu)) & 0xFFu); /* 0x068F14 add.b d4,d5 */

        r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
        r->d[4] = d4; r->d[5] = d5; r->d[6] = d6; r->d[7] = d7;
        r->a[0] = a0; r->a[3] = a3;
        if (d2 != 0u)                                   /* 0x068F16 tst.l d2 ; 0x068F18 bne.b */
            goto l_68F22;
        push_long(m, r, 0x068F20u);                     /* 0x068F1A jsr $2d184.l */
        if (Gl_02D184(m, r) < 0)
            return -1;
        goto l_68F2E;

l_68F22:
        /* 0x068F22 move.w (d16,PC,D6.w*2),d3 : base 0x068E8E, index*2 */
        d3 = (d3 & 0xFFFF0000u) | rd16(m, 0x068E8Eu + (d6 & 0xFFu) * 2u);
        r->d[3] = d3;
        push_long(m, r, 0x068F2Eu);                     /* 0x068F28 jsr $29b76.l */
        if (Gl_029B76(m, r) < 0)
            return -1;

l_68F2E:
        d0 = r->d[0]; d1 = r->d[1]; d2 = r->d[2]; d3 = r->d[3];
        d4 = r->d[4]; d5 = r->d[5]; d6 = r->d[6]; d7 = r->d[7];
        a0 = r->a[0]; a3 = r->a[3];

        d0 = (d0 & 0xFFFF0000u) | (((d0 & 0xFFFFu) + 0x78u) & 0xFFFFu); /* 0x068F2E addi.w #$78,d0 */
        if ((d0 & 0xFFFFu) > 0x00F0u)                   /* 0x068F32 cmpi.w #$f0,d0 ; 0x068F36 bhi */
            goto l_68F80;
        d1 = (d1 & 0xFFFF0000u) | (((d1 & 0xFFFFu) + 0x00A8u) & 0xFFFFu); /* 0x068F38 addi.w #$a8,d1 */
        if ((d1 & 0xFFFFu) <= 0x0150u)                  /* 0x068F3C cmpi.w #$150,d1 ; 0x068F40 bls */
            goto l_68F82;
        goto l_68F80;                                   /* 0x068F42 bra.b $68f80 */

l_68F44:
        d0 = 0x00000100u;                               /* 0x068F44 move.l #$100,d0 */
        r->d[0] = d0;
        push_long(m, r, 0x068F50u);                     /* 0x068F4A jsr $1f24.l */
        if (Gl_001F24(m, r) < 0)
            return -1;
        d0 = rd32(m, a3 + 8u);                          /* 0x068F50 move.l $8(a3),d0 */
        d1 = rd32(m, a3 + 0xCu);                        /* 0x068F54 move.l $c(a3),d1 */
        d2 = 0u;                                        /* 0x068F58 moveq #$0,d2 */
        d3 = (d3 & 0xFFFF0000u) | 0x003Bu;              /* 0x068F5A move.w #$3b,d3 */
        d4 = 0u;                                        /* 0x068F5E moveq #$0,d4 */
        r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
        r->d[4] = d4; r->d[5] = d5; r->d[6] = d6; r->d[7] = d7;
        r->a[0] = a0; r->a[3] = a3;
        push_long(m, r, 0x068F66u);                     /* 0x068F60 jsr $3a606.l */
        if (sub_3A606(m, r) == 0)                       /* 0x068F66 beq.b $68f80 */
            goto l_68F80;
        /* 0x068F68..0x068F70 clr.l $18/$1c/$20(a1) */
        wr32(m, r->a[1] + 0x18u, 0u);
        wr32(m, r->a[1] + 0x1Cu, 0u);
        wr32(m, r->a[1] + 0x20u, 0u);
        push_word(m, r, 0x0059u);                       /* 0x068F74 move.w #$59,-(a7) */
        /* 0x068F78 jsr $b562a.l: the 0x0B562A sound queue is not translated. */
        return -1;
        r->a[7] += 2u;                                  /* 0x068F7E addq.l #$2,a7 */
        d0 = r->d[0]; d1 = r->d[1]; d2 = r->d[2]; d3 = r->d[3];
        d4 = r->d[4]; d5 = r->d[5]; d6 = r->d[6]; d7 = r->d[7];
        a0 = r->a[0]; a3 = r->a[3];

l_68F80:
        wr8(m, a3, 0u);                                 /* 0x068F80 clr.b (a3) */

l_68F82:
        a3 += 0x20u;                                    /* 0x068F82 adda.w #$20,a3 */
        if ((d7 & 0xFFFFu) == 0u) {                     /* 0x068F86 dbra d7 */
            d7 = (d7 & 0xFFFF0000u) | 0xFFFFu;
            break;
        }
        d7 = (d7 & 0xFFFF0000u) | (((d7 & 0xFFFFu) - 1u) & 0xFFFFu);
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = d6;
    r->d[7] = d7;
    r->a[0] = a0;
    r->a[3] = a3;
    r->a[7] = sp + 4u;                                  /* 0x068F8A rts */
    return 0;
}
