/* ROM 0x0B108A: spawn one "bubble-shot" effect record: allocate it from the
 * pool at A5-0x60B8 (0x2b records of 0x40 via 0x0174FE, carry set = full),
 * initialise it (timer 0x320, word 0x3d3d, handler pointer 0x000B29A8, the
 * caller's long/byte arguments at +0x34/+0x14), run its setup 0x0431AE, then
 * take one random step (Line-A 0xA014) and spawn a second record through
 * 0x0BDD3E whose words/longs end up at +0x28/+0x2C and the caller's stack
 * words/longs at +0x15/+6/+0xA.
 *
 * Stack arguments (the 0x042694 dispatcher pushed them before jsr):
 *   +4 word, +6 long, +0xA long, +0x0E long, +0x12 long, +0x16 word.
 * Stack fix: wrote the own and 0x0174FE movem.l save frames and the trap SR word. */
#include "bb_auto.h"

/* Line-A 0xA014 (0x0EA2BC -> table[0x14] = 0x0E9B1E, the random step): the
 * handler saves D0/A0 in its own frame and 0x0E9B1E stores the new seed at
 * A6-8, which is that save slot, so the restored D0 is the new seed and D1 the
 * old one. */
static void line_a_14(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t sv_d0 = r->d[0], sv_a0 = r->a[0], frame, sp0 = r->a[7];

    r->a[7] -= 8u;                             /* the Line-A exception frame */
    wr16(m, r->a[7] + 0u, 0x2700u);            /* stacked SR: supervisor, IPL 7 */
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, r->a[6]);                  /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                             /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_a0);
    r->d[0] = 0x00000014u;                     /* 0x0EA2D0 andi.w #$7f,d0 */
    push_long(m, r, 0x000EA2DAu);              /* 0x0EA2D4 jsr 0x0E9B1E */
    if (Bb_0E9B1E(m, r) < 0) {
        r->a[6] = rd32(m, frame);
        r->a[7] = sp0;
        return;
    }
    r->d[0] = rd32(m, frame - 8u);             /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                  /* 0x0EA2E0 unlk a6 ; rte */
    r->a[7] = sp0;
}

/* ROM 0x0B035C: take the last free record of the A5-0x60B8 pool (0x2b x 0x40,
 * backward scan) through 0x0174FE and initialise it: type 0x8c, word +4 and
 * +0x10 clear, longs +6/+0xA clear, bytes +0xE/+0x26 clear, +0x12 = 0xFE00.
 * Carry set and A3 = 0 when the pool has no free record. */
static int h_0B035C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3;

    push_long(m, r, r->a[5] - 0x60B8u);        /* 0x0B035C pea.l -$60b8(a5) */
    push_word(m, r, 0x0040u);                  /* 0x0B0360 move.w #$40,-(a7) */
    push_word(m, r, 0x002Bu);                  /* 0x0B0364 move.w #$2b,-(a7) */
    push_long(m, r, 0u);                       /* 0x0B0368 move.l #$0,-(a7) */
    push_long(m, r, 0x000B0374u);              /* 0x0B036E jsr $174fe.l */
    /* 0x0174FE movem.l d0-d2/a0,-(a7): the translated Bb_0174FE omits the
     * store, so write its save frame here with the values it saves. */
    wr32(m, r->a[7] - 16u, r->d[0]);
    wr32(m, r->a[7] - 12u, r->d[1]);
    wr32(m, r->a[7] - 8u, r->d[2]);
    wr32(m, r->a[7] - 4u, r->a[0]);
    if (Bb_0174FE(m, r) < 0) {
        r->a[7] += 16u;
        return -1;
    }
    a3 = rd32(m, r->a[7]);                     /* 0x0B0374 movea.l (a7),a3 */
    r->a[7] += 12u;                            /* 0x0B0376 lea.l $c(a7),a7 */
    r->a[3] = a3;
    if (a3 == 0u) {                            /* 0x0B037A cmpa.l #$0,a3 */
        r->sr |= 1u;                           /* 0x0B0382 ori.b #$1,ccr */
        return 0;                              /* 0x0B0386 rts */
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
    return 0;                                  /* 0x0B03B0 rts */
}

int Bb_0B108A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t s = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1];
    uint32_t sv_a0 = r->a[0], sv_a3 = r->a[3];
    uint32_t obj;

    r->a[7] = s - 16u;                         /* 0x0B108A movem.l d0-d1/a0/a3,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_d1);
    wr32(m, r->a[7] + 8u, sv_a0);
    wr32(m, r->a[7] + 12u, sv_a3);
    r->a[0] = rd32(m, s + 0x12u);              /* 0x0B108E movea.l $22(a7),a0 */

    push_long(m, r, 0x000B1098u);              /* 0x0B1092 jsr $b035c.l */
    if (h_0B035C(m, r) < 0)
        return -1;
    if (r->sr & 1u)                            /* 0x0B1098 bcs.w $b1132 */
        goto restore;
    obj = r->a[3];

    wr8(m, obj + 0x02u, (uint8_t)(rd8(m, obj + 0x02u) | 0x40u)); /* 0x0B109C bset.b #$6,$2(a3) */
    wr8(m, obj + 0x03u, (uint8_t)(rd8(m, obj + 0x03u) | 0x40u)); /* 0x0B10A2 bset.b #$6,$3(a3) */
    wr32(m, obj + 0x38u, 0x000B29A8u);         /* 0x0B10A8 move.l #$b29a8,$38(a3) */
    wr16(m, obj + 0x3Eu, 0xFFFFu);             /* 0x0B10B0 move.w #$ffff,$3e(a3) */
    wr16(m, obj + 0x3Cu, 0u);                  /* 0x0B10B6 clr.w $3c(a3) */
    wr16(m, obj + 0x18u, 0x3D3Du);             /* 0x0B10BA move.w #$3d3d,$18(a3) */
    wr16(m, obj + 0x16u, 0u);                  /* 0x0B10C0 clr.w $16(a3) */
    wr32(m, obj + 0x34u, rd32(m, s + 0x0Eu));  /* 0x0B10C4 move.l $1e(a7),$34(a3) */
    wr8(m, obj + 0x14u, rd8(m, s + 0x05u));    /* 0x0B10CA move.b $15(a7),$14(a3) */
    wr8(m, obj + 0x22u, 0x38u);                /* 0x0B10D0 move.b #$38,$22(a3) */
    wr16(m, obj + 0x26u, 0u);                  /* 0x0B10D6 clr.w $26(a3) */

    r->a[7] = s - 16u;
    push_long(m, r, obj);                      /* 0x0B10DA pea.l (a3) */
    push_long(m, r, 0x000B10E2u);              /* 0x0B10DC jsr $431ae.l */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x0B10E2 lea.l $4(a7),a7 */

    r->a[7] = s - 16u;
    line_a_14(m, r, 0x000B10E8u);              /* 0x0B10E6 dc.w $a014 ; 0x0B10E8 nop */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0x0000000Fu);      /* 0x0B10EA andi.w #$f,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u)
            | (uint16_t)((r->d[0] & 0xFFFFu) + 0x00B8u);              /* 0x0B10EE addi.w #$b8,d0 */

    push_word(m, r, (uint16_t)(r->d[0] & 0xFFFFu)); /* 0x0B10F2 move.w d0,-(a7) */
    push_word(m, r, 0x00C0u);                  /* 0x0B10F4 move.w #$c0,-(a7) */
    push_long(m, r, 0u);                       /* 0x0B10F8 move.l #$0,-(a7) */
    push_long(m, r, 0u);                       /* 0x0B10FE move.l #$0,-(a7) */
    push_long(m, r, 0x000B110Au);              /* 0x0B1104 jsr $bdd3e.l */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;

    wr32(m, obj + 0x2Cu, rd32(m, r->a[7] + 4u)); /* 0x0B110A move.l $4(a7),$2c(a3) */
    wr32(m, obj + 0x28u, rd32(m, r->a[7]));    /* 0x0B1110 move.l (a7),$28(a3) */
    r->a[7] += 12u;                            /* 0x0B1114 adda.w #$c,a7 */
    wr16(m, obj + 0x12u, 0x0320u);             /* 0x0B1118 move.w #$320,$12(a3) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[7] + 0x26u); /* 0x0B111E move.w $26(a7),d0 */
    wr8(m, obj + 0x15u, (uint8_t)(r->d[0] & 0xFFu));              /* 0x0B1122 move.b d0,$15(a3) */
    wr32(m, obj + 0x06u, rd32(m, r->a[7] + 0x1Au));               /* 0x0B1126 move.l $1a(a7),$6(a3) */
    wr32(m, obj + 0x0Au, rd32(m, r->a[7] + 0x16u));               /* 0x0B112C move.l $16(a7),$a(a3) */

restore:
    r->d[0] = sv_d0;                           /* 0x0B1132 movem.l (a7)+,d0-d1/a0/a3 */
    r->d[1] = sv_d1;
    r->a[0] = sv_a0;
    r->a[3] = sv_a3;
    r->a[7] = s + 4u;                          /* 0x0B1136 rts */
    return 0;
}
