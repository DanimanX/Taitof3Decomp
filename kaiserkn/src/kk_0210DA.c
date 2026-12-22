/* ROM 0x0210DA: Initialize and update ten debris particles, pausing on the frame flag. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_0210DA(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x000210F0u: goto L_0210F0;   /* other entry of this span */
    case 0x00021132u: goto L_021132;
    case 0x00021188u: goto L_021188;
    case 0x000211AAu: goto L_0211AA;
    case 0x000211C4u: goto L_0211C4;
    default: goto L_0210DA;
    }

L_0210DA:
    r->a[4] = r->a[5] + 0x3FEEu;                                       /* 0x0210DA lea.l $3fee(a5), a4 */
    r->a[3] = r->a[4];                                                 /* 0x0210DE movea.l a4, a3 */
    r->d[0] = set_word(r->d[0], 0xC7u);                                /* 0x0210E0 move.w #$c7, d0 */
L_0210E4:
    wr8(m, r->a[3], 0u);                                               /* 0x0210E4 clr.b (a3)+ */
    r->a[3] += 1u;
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 1u));   /* 0x0210E6 dbra d0, $210e4 */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_0210E4;                   /* 0x0210E6 dbra d0, $210e4 */
L_0210EA:
    r->a[3] = r->a[4];                                                 /* 0x0210EA movea.l a4, a3 */
    r->d[7] = set_word(r->d[7], 9u);                                   /* 0x0210EC move.w #$9, d7 */
L_0210F0:
    if (rd16(m, r->a[3]) == 0u) goto L_02119A;                         /* 0x0210F0 tst.w (a3); 0x0210F2 beq.w $2119a */
    if ((int16_t)rd16(m, r->a[3]) >= 0) {                              /* 0x0210F6 bmi.b $2112e */
        r->d[1] = set_word(r->d[1], rd16(m, r->a[3]));                 /* 0x0210F8 move.w (a3), d1 */
        wr16(m, r->a[3], 0xFFFFu);                                     /* 0x0210FA move.w #$ffff, (a3) */
        wr16(m, r->a[3] + 2u, 0u);                                     /* 0x0210FE clr.w $2(a3) */
        wr32(m, r->a[3] + 0x10u, 0x30000u);                            /* 0x021102 move.l #$30000, $10(a3) */
        wr32(m, r->a[3] + 0xCu, 0x10000u);                             /* 0x02110A move.l #$10000, $c(a3) */
        push_long(m, r, 0x00021116u);                                    /* 0x021112 jsr $1ffa.w */
        if (Kk_001FFA(m, r) < 0) return -1;
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x1Fu));      /* 0x021116 andi.w #$1f, d0 */
        r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x02111A swap d0 */
        r->d[0] = set_word(r->d[0], 0u);                               /* 0x02111C clr.w d0 */
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);                   /* 0x02111E asr.l #$4, d0 */
        wr32(m, r->a[3] + 0xCu, rd32(m, r->a[3] + 0xCu) + r->d[0]);    /* 0x021120 add.l d0, $c(a3) */
        if ((uint16_t)r->d[1] != 2u) {                                 /* 0x021124 cmpi.w #$2, d1; 0x021128 beq.b $2112e */
            wr32(m, r->a[3] + 0xCu, (uint32_t)-rd32(m, r->a[3] + 0xCu)); /* 0x02112A neg.l $c(a3) */
        }
    }
    push_long(m, r, 0x00021132u);                                        /* 0x02112E jsr $211d0(pc) */
    return leave(r, 0x000211D0u);
L_021132:
    if (rd32(m, r->a[3] + 8u) == 0u) goto L_02118C;                    /* 0x021132 tst.l $8(a3); 0x021136 beq.b $2118c */
    r->d[0] = rd32(m, r->a[3] + 0xCu);                                 /* 0x021138 move.l $c(a3), d0 */
    wr32(m, r->a[3] + 4u, rd32(m, r->a[3] + 4u) + r->d[0]);            /* 0x02113C add.l d0, $4(a3) */
    r->d[0] = rd32(m, r->a[3] + 0x10u);                                /* 0x021140 move.l $10(a3), d0 */
    wr32(m, r->a[3] + 8u, rd32(m, r->a[3] + 8u) + r->d[0]);            /* 0x021144 add.l d0, $8(a3) */
    if ((int32_t)rd32(m, r->a[3] + 8u) > 0) {                          /* 0x021148 tst.l $8(a3); 0x02114C ble.b $2116a */
        wr32(m, r->a[3] + 0x10u, rd32(m, r->a[3] + 0x10u) + 0xFFFFC000u); /* 0x02114E addi.l #$ffffc000, $10(a3) */
        wr16(m, r->a[3] + 2u, (uint16_t)(rd16(m, r->a[3] + 2u) + 1u)); /* 0x021156 addq.w #$1, $2(a3) */
        if ((int16_t)rd16(m, r->a[3] + 2u) < 0x1C) goto L_02119A;      /* 0x02115A cmpi.w #$1c, $2(a3); 0x021160 blt.b $2119a */
        wr16(m, r->a[3] + 2u, 0x18u);                                  /* 0x021162 move.w #$18, $2(a3) */
        goto L_02119A;                                                 /* 0x021168 bra.b $2119a */
    }
    wr16(m, r->a[3] + 2u, 0x20u);                                      /* 0x02116A move.w #$20, $2(a3) */
    wr32(m, r->a[3] + 8u, 0u);                                         /* 0x021170 clr.l $8(a3) */
    push_long(m, r, 0x00021178u);                                        /* 0x021174 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 1u));             /* 0x021178 andi.w #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x1F7u));         /* 0x02117C addi.w #$1f7, d0 */
    push_word(m, r, (uint16_t)r->d[0]);                                /* 0x021180 move.w d0, -(a7) */
    push_long(m, r, 0x00021188u);                                        /* 0x021182 jsr $96d0a.l */
    return leave(r, 0x00096D0Au);
L_021188:
    r->a[7] += 2u;                                                     /* 0x021188 addq.l #$2, a7 */
    goto L_02119A;                                                     /* 0x02118A bra.b $2119a */
L_02118C:
    wr16(m, r->a[3] + 2u, (uint16_t)(rd16(m, r->a[3] + 2u) + 1u));     /* 0x02118C addq.w #$1, $2(a3) */
    if ((int16_t)rd16(m, r->a[3] + 2u) >= 0x38) {                      /* 0x021190 cmpi.w #$38, $2(a3); 0x021196 blt.b $2119a */
        wr16(m, r->a[3], 0u);                                          /* 0x021198 clr.w (a3) */
    }
L_02119A:
    r->a[3] += 0x14u;                                                  /* 0x02119A lea.l $14(a3), a3 */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] - 1u));   /* 0x02119E dbra d7, $210f0 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_0210F0;                   /* 0x02119E dbra d7, $210f0 */
    push_word(m, r, 1u);                                               /* 0x0211A2 move.w #$1, -(a7) */
    push_long(m, r, 0x000211AAu);                                        /* 0x0211A6 jsr $a86.w */
    return leave(r, 0x00000A86u);
L_0211AA:
    r->a[7] += 2u;                                                     /* 0x0211AA addq.l #$2, a7 */
    if ((rd8(m, r->a[5] + 0x13A9u) & 0x1u) == 0u) goto L_0210EA;       /* 0x0211AC btst.b #$0, $13a9(a5); 0x0211B2 beq.w $210ea */
    r->a[3] = r->a[4];                                                 /* 0x0211B6 movea.l a4, a3 */
    r->d[7] = set_word(r->d[7], 9u);                                   /* 0x0211B8 move.w #$9, d7 */
L_0211BC:
    if ((int16_t)rd16(m, r->a[3]) < 0) {                               /* 0x0211BC tst.w (a3); 0x0211BE bpl.b $211c4 */
        push_long(m, r, 0x000211C4u);                                    /* 0x0211C0 jsr $211d0(pc) */
        return leave(r, 0x000211D0u);
    }
L_0211C4:
    r->a[3] += 0x14u;                                                  /* 0x0211C4 lea.l $14(a3), a3 */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] - 1u));   /* 0x0211C8 dbra d7, $211bc */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_0211BC;                   /* 0x0211C8 dbra d7, $211bc */
    goto L_0210EA;                                                     /* 0x0211CC bra.w $210ea */
}
