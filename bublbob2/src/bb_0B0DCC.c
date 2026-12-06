/* ROM 0x0B0DCC: spawn an effect object from the pool at A5-0x60B8 (Bb_0B035C,
 * 0x2B slots of 0x40 bytes): set its active bits, pick one of four template
 * offsets with a random number (Line-A 0xA014 -> Bb_0E9B1E), copy the caller's
 * stack arguments into it and hand it to 0x0431AE/0x0BDD3E. */
#include "bb_auto.h"

/* 0xB035C: take one record from the A5-0x60B8 pool (Bb_0174FE) and clear it;
 * carry set (and A3 = 0) when the pool is full. */
static int sub_0B035C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3;

    push_long(m, r, r->a[5] - 0x60B8u);        /* 0x0B035C pea.l -$60b8(a5) */
    push_word(m, r, 0x0040u);                  /* 0x0B0360 move.w #$40,-(a7) */
    push_word(m, r, 0x002Bu);                  /* 0x0B0364 move.w #$2b,-(a7) */
    push_long(m, r, 0u);                       /* 0x0B0368 move.l #0,-(a7) */
    push_long(m, r, 0x000B036Eu);              /* 0x0B036E jsr 0x0174FE */
    /* 0x0174FE movem.l d0-d2/a0,-(a7): the translated Bb_0174FE omits the
     * store of its own save frame; write it here (same place, same values,
     * it restores A0 from there and never touches these bytes). */
    wr32(m, r->a[7] - 16u, r->d[0]);
    wr32(m, r->a[7] - 12u, r->d[1]);
    wr32(m, r->a[7] - 8u, r->d[2]);
    wr32(m, r->a[7] - 4u, r->a[0]);
    if (Bb_0174FE(m, r) < 0)
        return -1;
    a3 = rd32(m, r->a[7]);                     /* 0x0B0374 movea.l (a7),a3 */
    r->a[3] = a3;
    r->a[7] += 12u;                            /* 0x0B0376 lea.l $c(a7),a7 */
    if (a3 == 0u) {                            /* 0x0B037A-0x0B0380 cmpa.l #0,a3 */
        r->sr |= 1u;                           /* 0x0B0382 ori.b #$1,ccr */
        r->a[7] += 4u;                         /* 0x0B0386 rts */
        return 0;
    }
    wr32(m, a3 + 0x00u, 0u);                   /* 0x0B0388 clr.l (a3) */
    wr8(m, a3 + 0x00u, 0x8Cu);                 /* 0x0B038A move.b #$8c,(a3) */
    wr16(m, a3 + 0x04u, 0u);                   /* 0x0B038E clr.w $4(a3) */
    wr32(m, a3 + 0x06u, 0u);                   /* 0x0B0392 clr.l $6(a3) */
    wr32(m, a3 + 0x0Au, 0u);                   /* 0x0B0396 clr.l $a(a3) */
    wr8(m, a3 + 0x0Eu, 0u);                    /* 0x0B039A clr.b $e(a3) */
    wr16(m, a3 + 0x10u, 0u);                   /* 0x0B039E clr.w $10(a3) */
    wr16(m, a3 + 0x12u, 0xFE00u);              /* 0x0B03A2 move.w #$fe00,$12(a3) */
    wr8(m, a3 + 0x26u, 0u);                    /* 0x0B03A8 clr.b $26(a3) */
    r->sr &= ~1u;                              /* 0x0B03AC andi.b #$fe,ccr */
    r->a[7] += 4u;                             /* 0x0B03B0 rts */
    return 0;
}

/* 0xEA2BC -> 0x0E9B1E: Line-A 0xA014 random number step (the dispatcher saves
 * D0/A0, calls the handler with D0 = opcode & 0x7F and restores them). */
static int line_a_a014(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t frame_a6;
    uint32_t sv_a0 = r->a[0], sv_a6 = r->a[6];

    r->a[7] -= 8u;                             /* 68020 format-0 exception frame */
    wr16(m, r->a[7] + 0u, (uint16_t)r->sr);
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                    /* 0x0EA2BC link.w a6,#0 */
    frame_a6 = r->a[7];
    r->a[6] = frame_a6;
    r->a[7] -= 8u;                             /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, sv_a0);
    r->d[0] = 0x00000014u;                     /* 0x0EA2C8-0x0EA2D0 opcode & 0x7f */
    push_long(m, r, 0x000EA2DAu);              /* 0x0EA2D4 jsr 0x0E9B1E */
    if (Bb_0E9B1E(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, frame_a6 - 8u);          /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = sv_a0;
    r->a[6] = rd32(m, frame_a6);               /* 0x0EA2E0 unlk a6 */
    r->a[7] = frame_a6 + 12u;                  /* rte */
    return 0;
}

int Bb_0B0DCC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t entry = r->a[7], base, a3;
    uint16_t d0;

    r->a[7] = entry - 16u;                     /* 0x0B0DCC movem.l d0-d1/a0/a3,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    base = r->a[7];
    r->a[0] = rd32(m, base + 0x22u);           /* 0x0B0DD0 movea.l $22(a7),a0 */
    push_long(m, r, 0x000B0DDAu);              /* 0x0B0DD4 jsr $b035c */
    if (sub_0B035C(m, r) < 0)
        return -1;
    a3 = r->a[3];
    if (r->sr & 1u)                            /* 0x0B0DDA bcs.w $b0e84 */
        goto epilogue;
    wr8(m, a3 + 0x02u, (uint8_t)(rd8(m, a3 + 0x02u) | 0x40u)); /* 0x0B0DDE bset.b #6,$2(a3) */
    wr8(m, a3 + 0x03u, (uint8_t)(rd8(m, a3 + 0x03u) | 0x40u)); /* 0x0B0DE4 bset.b #6,$3(a3) */
    if (line_a_a014(m, r, 0x000B0DECu) < 0)    /* 0x0B0DEA dc.w $a014 */
        return -1;
    d0 = (uint16_t)(r->d[0] & 3u);             /* 0x0B0DEE andi.w #$3,d0 */
    r->d[0] = set_word(r->d[0], d0);
    wr16(m, a3 + 0x18u, rd16(m, 0x000B0E9Au + d0 * 2u)); /* 0x0B0DF2 move.w (tbl,pc,d0.w*2),$18(a3) */
    wr16(m, a3 + 0x16u, 0u);                   /* 0x0B0DFA clr.w $16(a3) */
    wr32(m, a3 + 0x38u, rd32(m, 0x000B0E8Au + d0 * 4u)); /* 0x0B0DFE move.l (tbl,pc,d0.w*4),$38(a3) */
    wr16(m, a3 + 0x3Eu, 0xFFFFu);              /* 0x0B0E06 move.w #$ffff,$3e(a3) */
    wr16(m, a3 + 0x3Cu, 0u);                   /* 0x0B0E0C clr.w $3c(a3) */
    wr32(m, a3 + 0x34u, rd32(m, base + 0x1Eu)); /* 0x0B0E10 move.l $1e(a7),$34(a3) */
    wr8(m, a3 + 0x14u, rd8(m, base + 0x15u));  /* 0x0B0E16 move.b $15(a7),$14(a3) */
    wr8(m, a3 + 0x22u, 0x38u);                 /* 0x0B0E1C move.b #$38,$22(a3) */
    wr16(m, a3 + 0x26u, 0u);                   /* 0x0B0E22 clr.w $26(a3) */
    push_long(m, r, a3);                       /* 0x0B0E26 pea.l (a3) */
    push_long(m, r, 0x000B0E2Eu);              /* 0x0B0E28 jsr $431ae */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] = base;                            /* 0x0B0E2E lea.l $4(a7),a7 (drop the pea) */
    if (line_a_a014(m, r, 0x000B0E34u) < 0)    /* 0x0B0E32 dc.w $a014 */
        return -1;
    d0 = (uint16_t)(r->d[0] & 0x3Fu);          /* 0x0B0E36 andi.w #$3f,d0 */
    r->d[0] = set_word(r->d[0], d0);
    if ((int16_t)d0 < 0x20)                    /* 0x0B0E3A-0x0B0E3E cmpi.w #$20,d0 ; bge skips */
        wr8(m, a3 + 0x03u, (uint8_t)(rd8(m, a3 + 0x03u) | 0x01u)); /* 0x0B0E40 bset.b #0,$3(a3) */
    d0 = (uint16_t)(d0 + 0x00A0u);             /* 0x0B0E46 addi.w #$a0,d0 */
    r->d[0] = set_word(r->d[0], d0);
    push_word(m, r, d0);                       /* 0x0B0E4A move.w d0,-(a7) */
    push_word(m, r, 0x0080u);                  /* 0x0B0E4C move.w #$80,-(a7) */
    push_long(m, r, 0u);                       /* 0x0B0E50 move.l #0,-(a7) */
    push_long(m, r, 0u);                       /* 0x0B0E56 move.l #0,-(a7) */
    push_long(m, r, 0x000B0E62u);              /* 0x0B0E5C jsr $bdd3e */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    wr32(m, a3 + 0x2Cu, rd32(m, base - 8u));   /* 0x0B0E62 move.l $4(a7),$2c(a3) */
    wr32(m, a3 + 0x28u, rd32(m, base - 12u));  /* 0x0B0E68 move.l (a7),$28(a3) */
    r->a[7] = base;                            /* 0x0B0E6C adda.w #$c,a7 */
    d0 = rd16(m, base + 0x26u);                /* 0x0B0E70 move.w $26(a7),d0 */
    r->d[0] = set_word(r->d[0], d0);
    wr8(m, a3 + 0x15u, (uint8_t)d0);           /* 0x0B0E74 move.b d0,$15(a3) */
    wr32(m, a3 + 0x06u, rd32(m, base + 0x1Au)); /* 0x0B0E78 move.l $1a(a7),$6(a3) */
    wr32(m, a3 + 0x0Au, rd32(m, base + 0x16u)); /* 0x0B0E7E move.l $16(a7),$a(a3) */

epilogue:
    r->d[0] = rd32(m, base + 0u);              /* 0x0B0E84 movem.l (a7)+,d0-d1/a0/a3 */
    r->d[1] = rd32(m, base + 4u);
    r->a[0] = rd32(m, base + 8u);
    r->a[3] = rd32(m, base + 12u);
    r->a[7] = entry + 4u;                      /* 0x0B0E88 rts */
    return 0;
}
