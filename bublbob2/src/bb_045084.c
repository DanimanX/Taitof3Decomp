/* ROM 0x045084: spawn one "shot/bubble" object (Ghidra lists the entry 0x06
 * bytes early, on the data table at 0x04507E that precedes this code: the words
 * 0x11CC/0x0003, then 0x0000). Allocate a 0x40-byte record from the 44-slot
 * pool at A5-0x60B8 via 0x0174B2; on failure nothing happens. Otherwise stamp
 * the sprite/anim fields, run the animation step 0x0431AE, take the parent
 * pointer and the two 16.16 velocities from the caller's stack frame, scale the
 * horizontal speed from the 0x01BCE0 table by the parent's +0x4C index (negated
 * when bit 1 of the parent is set) and update the "shot fired" flag at
 * A5-0x32B4.
 * Fixed (stack check): updated r->d[0] and r->d[1] before calling Bb_0F42E6. */
#include "bb_auto.h"

/* ROM 0x0174B2: find a free slot: the first of count+1 records (word SP+8,
 * stride word SP+0xA) with bit 7 of byte 0 clear, at the record base SP+0xC;
 * the slot address goes to SP+4. */
static void h_0174B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = rd32(m, sp + 0x0Cu);                                   /* 0x0174B6 */
    uint16_t d0 = rd16(m, sp + 8u), d1 = rd16(m, sp + 0x0Au);            /* 0x0174BA-0x0174BE */
    uint32_t d2 = 0u;                                                    /* 0x0174C2 moveq #0,d2 */

    wr32(m, sp - 16u, r->d[0]);                                          /* 0x0174B2 movem.l d0-d2/a0,-(a7) */
    wr32(m, sp - 12u, r->d[1]);
    wr32(m, sp - 8u, r->d[2]);
    wr32(m, sp - 4u, r->a[0]);
    for (;;) {
        if (!(rd8(m, a0) & 0x80u)) {                                     /* 0x0174C4 btst #7,(a0) */
            wr8(m, a0, 0u);                                              /* 0x0174CA-0x0174E0 */
            wr8(m, a0 + 1u, 0u);
            wr8(m, a0 + 2u, 0u);
            wr8(m, a0 + 3u, 0u);
            wr8(m, a0 + 0x0Fu, 0u);
            wr32(m, sp + 4u, a0);                                        /* 0x0174E6 */
            wr16(m, sp + 8u, (uint16_t)d2);                              /* 0x0174EA */
            break;
        }
        a0 += (uint32_t)(int32_t)(int16_t)d1;                            /* 0x0174F0 adda.w d1,a0 */
        d2 += 1u;                                                        /* 0x0174F2 */
        d0 = (uint16_t)(d0 - 1u);                                        /* 0x0174F4 dbra */
        if (d0 == 0xFFFFu)
            break;
    }
    r->a[7] += 4u;                                                       /* 0x0174F8 movem.l (a7)+ ; 0x0174FC rts */
}

int Bb_045084(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t d0, d1, a0, a6;
    uint16_t w;

    /* 0x045084 movem.l d0-d1/a0/a6,-(a7): highest register first */
    push_long(m, r, r->a[6]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    push_long(m, r, a5 - 0x60B8u);                        /* 0x045088 pea -$60b8(a5) */
    push_word(m, r, 0x40u);                               /* 0x04508C move.w #$40,-(a7) */
    push_word(m, r, 0x2Bu);                               /* 0x045090 move.w #$2b,-(a7) */
    push_long(m, r, 0u);                                  /* 0x045094 pea $0.w */
    push_long(m, r, 0x0004509Eu);                         /* 0x045098 jsr 0x0174B2 */
    h_0174B2(m, r);
    a6 = rd32(m, r->a[7]);                                /* 0x04509E movea.l (a7),a6 */
    r->a[6] = a6;
    r->a[7] += 0x0Cu;                                     /* 0x0450A0 adda.w #$c,a7 */
    if (a6 == 0u)                                         /* 0x0450A4 cmpa.l #0,a6 ; beq.w */
        goto done;                                        /* 0x0450AA */

    wr32(m, a6, 0u);                                      /* 0x0450AE move.l #0,(a6) */
    wr8(m, a6 + 0x0Fu, 0u);                               /* 0x0450B4 move.b #0,$f(a6) */
    wr8(m, a6, 0x84u);                                    /* 0x0450BA move.b #$84,(a6) */
    wr16(m, a6 + 4u, 0u);                                 /* 0x0450BE */
    wr16(m, a6 + 0x10u, 0u);                              /* 0x0450C4 */
    wr16(m, a6 + 0x12u, 0u);                              /* 0x0450CA */
    wr16(m, a6 + 0x18u, 0x7777u);                         /* 0x0450D0 */
    wr16(m, a6 + 0x16u, 6u);                              /* 0x0450D6 */
    wr8(m, a6 + 0x0Eu, 0x60u);                            /* 0x0450DC */
    wr32(m, a6 + 0x38u, 0x000451B6u);                     /* 0x0450E2 */
    wr16(m, a6 + 0x3Eu, 0xFFFFu);                         /* 0x0450EA */
    wr16(m, a6 + 0x3Cu, 0u);                              /* 0x0450F0 */

    push_long(m, r, a6);                                  /* 0x0450F6 pea.l (a6) */
    push_long(m, r, 0x000450FCu);                         /* 0x0450F8 jsr 0x0431AE */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                        /* 0x0450FC adda.w #$4,a7 */

    a0 = rd32(m, r->a[7] + 0x22u);                        /* 0x045100 movea.l $22(a7),a0 */
    r->a[0] = a0;
    wr32(m, a6 + 0x30u, a0);                              /* 0x045104 move.l a0,$30(a6) */
    wr32(m, a6 + 0x34u, rd32(m, r->a[7] + 0x1Eu));        /* 0x045108 move.l $1e(a7),$34(a6) */
    wr8(m, a6 + 0x14u, rd8(m, r->a[7] + 0x15u));          /* 0x04510E move.b $15(a7),$14(a6) */
    wr8(m, a6 + 0x22u, 0x20u);                            /* 0x045114 move.b #$20,$22(a6) */

    d0 = rd32(m, 0x01BCE0u + 4u * (uint32_t)(int16_t)rd16(m, a0 + 0x4Cu)); /* 0x04511A-0x04511E */
    d0 += 0x18000u;                                       /* 0x045126 addi.l #$18000,d0 */
    d1 = 0x20000u;                                        /* 0x04512C move.l #$20000,d1 */
    if ((rd8(m, a0) & 0x02u) != 0u) {                     /* 0x045132 btst.b #1,(a0) ; beq */
        d0 = (uint32_t)(-(int32_t)d0);                    /* 0x045138 neg.l d0 */
        d1 = (uint32_t)(-(int32_t)d1);                    /* 0x04513A neg.l d1 */
        wr8(m, a6, (uint8_t)(rd8(m, a6) | 0x02u));        /* 0x04513C bset.b #1,(a6) */
    }
    wr32(m, a6 + 0x2Cu, d0);                              /* 0x045140 move.l d0,$2c(a6) */
    d1 += rd32(m, r->a[7] + 0x1Au);                       /* 0x045144 add.l $1a(a7),d1 */
    wr32(m, a6 + 6u, d1);                                 /* 0x045148 move.l d1,$6(a6) */
    wr32(m, a6 + 0x0Au, rd32(m, r->a[7] + 0x16u));        /* 0x04514C move.l $16(a7),$a(a6) */
    r->d[0] = d0;
    r->d[1] = d1;

    if (rd8(m, a5 - 0x7E62u) != 0u)                       /* 0x045152 tst.b -$7e62(a5) ; bne */
        goto flag;
    if (rd8(m, a5 + 0x21Cu) == 0u)                        /* 0x045158 tst.b $21c(a5) ; beq */
        goto flag;
    if (rd8(m, a5 - 0x326Bu) == 2u)                       /* 0x04515E cmpi.b #2 ; beq */
        goto flag;

    /* 0x045166: push 0x41, compare it with 0x8B, drop it; never equal. */
    push_word(m, r, 0x41u);
    w = rd16(m, r->a[7]);
    r->a[7] += 2u;                                        /* 0x04516E adda.w #$2,a7 */
    if (w != 0x8Bu)                                       /* 0x045172 bne.w $45186 */
        goto done;

flag:
    wr16(m, a5 - 0x32B4u, 0x41u);                         /* 0x045174 move.w #$41,-$32b4(a5) */
    push_word(m, r, 0x41u);                               /* 0x04517A move.w #$41,-(a7) */
    push_long(m, r, 0x00045184u);                         /* 0x04517E jsr 0x0F42E6 */
    if (Bb_0F42E6(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                        /* 0x045184 addq.l #$2,a7 */

done:
    /* 0x045186 movem.l (a7)+,d0-d1/a0/a6 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[6] = rd32(m, r->a[7] + 12u);
    r->a[7] = sp + 4u;                                    /* 0x04518A rts */
    return 0;
}
