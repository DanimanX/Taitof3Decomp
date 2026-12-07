/* ROM 0x154A1A: initialise a "door/lever" task at A4 - draw a random 0x10000 /
 * 0xF000 palette pick for its two colour slots, then set the movement fields,
 * the 0x154B4C script and finish through the 0x3A4A handler install.
 *
 *   154A1A  jsr $1338 (Rng) ; d1 = (rng & 0xF000) | 0x10000 ; neg.l d1
 *   154A30  w[$ac(a4)] = 1 ; bra.w $154a54
 *   154A54  jsr $a6954 (drop the placeholder sub-record) ; long[4] = 0
 *   154A62  long[0xda] = d1 ; jsr $1338 ; d0 = (d0 & 0xF000) | 0x30000
 *   154A78  long[0xde] = d0 ; long[0x64] = long[0xda] ; long[0x68] = long[0xde]
 *   154A88  jsr $14F550(w[0x46], w[0x4A]) ; addq.w #4,SP
 *   154A98  clear / seed the movement fields, lea $34(a4),a0 ; long[0x20] = a0
 *   154AD2  w[$44] = 0 ; jmp $3a4a */
#include "ea_auto.h"

/* cmp2.w (ea),Dn: true when v lies OUTSIDE the signed inclusive bounds
 * {w[ea], w[ea+2]}. */
static int outside(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea), hi = (int16_t)rd16(m, ea + 2u);

    return (int16_t)v < lo || (int16_t)v > hi;
}

/* ROM 0x0BD546: 0 when the cell is free, else 1/2 for the first 0x41B81C
 * rectangle that spans (D0, D1), or the solid-probe result. Returns a flag
 * class: 1 = solid (N=1), 2 = D0 = 0 (Z=1), 0 = a 1/2 hit (N=0, Z=0).
 * D0/D1 are restored by the movem.w pair, D2/A1 by the movem.l pair. */
static int s_0BD546(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)r->d[0], d1w = (uint16_t)r->d[1];
    uint16_t probe, d2w;
    uint32_t a0, a1;

    /* 0x0BD546 movem.w d0-d1,-(a7) ; 0x0BD54A bsr.b 0x0BD516 */
    push_word(m, r, d1w);
    push_word(m, r, d0w);
    push_long(m, r, 0x000BD54Cu);
    Ea_0BD516(m, r);                                    /* pops its return address */
    probe = (uint16_t)r->d[0];
    a0 = r->a[0];

    /* 0x0BD54C movem.w (a7)+,d0-d1: the words come back sign-extended (MAME
     * too), the flags do not. */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 0u);
    d1w = rd16(m, r->a[7] + 2u);
    r->d[1] = (uint32_t)(int32_t)(int16_t)d1w;
    r->a[7] += 4u;
    r->a[0] = a0;

    /* 0x0BD550 bne.b 0x0BD59C: solid cell -> bare rts with N=1 */
    if (probe != 0u) {
        r->a[7] += 4u;
        return 1;
    }

    /* 0x0BD552 tst.w $41B818 ; 0x0BD558 bmi.b 0x0BD59A */
    if ((int16_t)rd16(m, 0x0041B818u) < 0) {
        r->d[0] = 0u;
        r->a[7] += 4u;
        return 2;
    }

    /* 0x0BD55A movem.l d2/a1,-(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[2]);
    d2w = rd16(m, 0x0041B818u);                         /* 0x0BD55E */
    a1 = 0x0041B81Cu;                                   /* 0x0BD564 lea */
    for (;;) {
        a0 = rd32(m, a1);                               /* 0x0BD56A movea.l (a1)+,a0 */
        a1 += 4u;
        /* 0x0BD56C cmp2.w $34(a0),d0 ; 0x0BD572 bcs.b 0x0BD57C */
        if (!outside(m, a0 + 0x0034u, d0w)) {
            /* 0x0BD574 cmp2.w $3C(a0),d1 ; 0x0BD57A bcc.b 0x0BD5A6 */
            if (!outside(m, a0 + 0x003Cu, d1w)) {
                r->d[2] = rd32(m, r->a[7] + 0u);        /* 0x0BD5A6 movem.l (a7)+ */
                r->a[1] = rd32(m, r->a[7] + 4u);
                r->a[7] += 8u;
                r->d[0] = 1u;                           /* moveq #1,d0 */
                r->a[0] = a0;
                r->a[7] += 4u;                          /* rts */
                return 0;
            }
        }
        /* 0x0BD57C tst.l $24(a0) ; 0x0BD580 beq.b 0x0BD592 */
        if (rd32(m, a0 + 0x0024u) != 0u) {
            /* 0x0BD582 cmp2.w $24(a0),d0 ; 0x0BD588 bcs.b 0x0BD592 */
            if (!outside(m, a0 + 0x0024u, d0w)) {
                /* 0x0BD58A cmp2.w $2C(a0),d1 ; 0x0BD590 bcc.b 0x0BD59E */
                if (!outside(m, a0 + 0x002Cu, d1w)) {
                    r->d[2] = rd32(m, r->a[7] + 0u);    /* 0x0BD59E movem.l (a7)+ */
                    r->a[1] = rd32(m, r->a[7] + 4u);
                    r->a[7] += 8u;
                    r->d[0] = 2u;                       /* moveq #2,d0 */
                    r->a[0] = a0;
                    r->a[7] += 4u;                      /* rts */
                    return 0;
                }
            }
        }
        d2w = (uint16_t)(d2w - 1u);                     /* 0x0BD592 dbra d2 */
        if (d2w == 0xFFFFu)
            break;
    }

    /* 0x0BD596 movem.l (a7)+,d2/a1 ; 0x0BD59A moveq #0,d0 */
    r->d[2] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[0] = 0u;
    r->a[0] = a0;
    r->a[7] += 4u;
    return 2;
}

/* ROM 0x14F550: cache the ground cell under (w[a4+0x46], w[a4+0x4A]) in the
 * A4+0xBC.. block and keep the rect hit record (or 0) at A4+0xC6. */
static void s_14F550(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int cls;

    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x004Au));  /* 0x14F550 move.w $4a(a4),d1 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0046u));  /* 0x14F554 move.w $46(a4),d0 */
    push_long(m, r, 0x0014F55Eu);                        /* 0x14F558 jsr $bd9f2 */
    Ea_0BD9F2(m, r);
    wr16(m, a4 + 0x00BCu, (uint16_t)r->d[0]);            /* 0x14F55E */
    wr16(m, a4 + 0x00BEu, rd16(m, r->a[0] + 0x0000u));   /* 0x14F562 */
    wr16(m, a4 + 0x00C0u, rd16(m, r->a[0] + 0x0002u));   /* 0x14F566 */
    wr16(m, a4 + 0x00C2u, rd16(m, r->a[0] + 0x0004u));   /* 0x14F56C */
    wr16(m, a4 + 0x00C4u, rd16(m, r->a[0] + 0x0006u));   /* 0x14F572 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);      /* 0x14F578 move.w d0,d1 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0046u));  /* 0x14F57A move.w $46(a4),d0 */
    push_long(m, r, 0x0014F584u);                        /* 0x14F57E jsr $bd546 */
    cls = s_0BD546(m, r);
    if (cls != 0)                                        /* 0x14F584 ble.w $14f58e */
        wr32(m, a4 + 0x00C6u, 0u);                       /* 0x14F58E move.l #$0,$c6(a4) */
    else
        wr32(m, a4 + 0x00C6u, r->a[0]);                  /* 0x14F588 move.l a0,$c6(a4) */
    r->a[7] += 4u;                                       /* 0x14F596 rts */
}

/* ROM 0x000A6954: hand the sub-record at A4+4 back to the free list at
 * A5-0xAE8 and clear its "in use" byte. */
static void s_a6954(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];
    uint32_t d0 = rd32(m, a4 + 0x04u);

    if (d0 != 0u) {                                     /* 0x0A6958 beq.b $a6974 */
        uint32_t a0 = rd32(m, a5 - 0xAE8u) - 4u;

        r->a[1] = d0;                                   /* 0x0A695A movea.l d0,a1 */
        wr32(m, a0, d0);                                /* 0x0A6960 move.l a1,-(a0) */
        wr32(m, a5 - 0xAE8u, a0);                       /* 0x0A6962 */
        wr8(m, d0 + 0x13u, 0u);                         /* 0x0A6966 move.b #$0,$13(a1) */
        wr32(m, a4 + 0x04u, 0u);                        /* 0x0A696C clr.l $4(a4) */
    }
    r->d[0] = d0;
}

/* ROM 0x003A4A: install the four fixed renderer slots on the task at A4, point
 * its step vector at 0x3A7A, set A6 to it and store it at (A4). rts. */
static void s_3a4a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x0Cu, 0x00003A9Au);                   /* 0x003A4A */
    wr32(m, a4 + 0x10u, 0x00003AA0u);                   /* 0x003A52 */
    wr32(m, a4 + 0x14u, 0x00003AA6u);                   /* 0x003A5A */
    wr32(m, a4 + 0x18u, 0x00003AACu);                   /* 0x003A62 */
    r->a[0] = a4 + 0x34u;                               /* 0x003A6A lea $34(a4),a0 */
    wr32(m, a4 + 0x20u, r->a[0]);                       /* 0x003A6E */
    r->a[6] = 0x00003A7Au;                              /* 0x003A72 lea $3a7a(pc),a6 */
    wr32(m, a4, r->a[6]);                               /* 0x003A76 move.l a6,(a4) */
}

int Ea_154A1A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    push_long(m, r, 0x00154A20u);                        /* 0x154A1A jsr $1338 */
    Ea_001338(m, r);
    r->d[1] = r->d[0];                                   /* 0x154A20 move.l d0,d1 */
    r->d[1] &= 0x0000F000u;                              /* 0x154A22 andi.l #$f000 */
    r->d[1] |= 0x00010000u;                              /* 0x154A28 ori.l #$10000 */
    r->d[1] = (uint32_t)(-(int32_t)r->d[1]);             /* 0x154A2E neg.l d1 */
    wr16(m, a4 + 0x00ACu, 1u);                           /* 0x154A30 move.w #$1,$ac(a4) */
    /* 0x154A36 bra.w $154a54 */

    push_long(m, r, 0x00154A5Au);                        /* 0x154A54 jsr $a6954 */
    s_a6954(m, r);
    r->a[7] += 4u;
    wr32(m, a4 + 0x0004u, 0u);                           /* 0x154A5A move.l #$0,$4(a4) */
    wr32(m, a4 + 0x00DAu, r->d[1]);                      /* 0x154A62 move.l d1,$da(a4) */
    push_long(m, r, 0x00154A6Cu);                        /* 0x154A66 jsr $1338 */
    Ea_001338(m, r);
    r->d[0] &= 0x0000F000u;                              /* 0x154A6C andi.l #$f000 */
    r->d[0] |= 0x00030000u;                              /* 0x154A72 ori.l #$30000 */
    wr32(m, a4 + 0x00DEu, r->d[0]);                      /* 0x154A78 move.l d0,$de(a4) */
    wr32(m, a4 + 0x0064u, rd32(m, a4 + 0x00DAu));        /* 0x154A7C */
    wr32(m, a4 + 0x0068u, rd32(m, a4 + 0x00DEu));        /* 0x154A82 */

    push_word(m, r, rd16(m, a4 + 0x004Au));              /* 0x154A88 move.w $4a(a4),-(a7) */
    push_word(m, r, rd16(m, a4 + 0x0046u));              /* 0x154A8C move.w $46(a4),-(a7) */
    push_long(m, r, 0x00154A96u);                        /* 0x154A90 jsr $14f550 */
    s_14F550(m, r);
    r->a[7] += 4u;                                       /* 0x154A96 addq.w #$4,a7 */

    wr16(m, a4 + 0x005Eu, 0u);                           /* 0x154A98 clr.w $5e(a4) */
    wr32(m, a4 + 0x0090u, 0x00002E00u);                  /* 0x154A9C move.l #$2e00 */
    wr16(m, a4 + 0x0096u, 0x0046u);                      /* 0x154AA4 move.w #$46 */
    wr32(m, a4 + 0x001Cu, 0x00154B4Cu);                  /* 0x154AAA move.l #$154b4c */
    wr16(m, a4 + 0x004Eu, 1u);                           /* 0x154AB2 move.w #$1,$4e(a4) */
    wr16(m, a4 + 0x0052u, 2u);                           /* 0x154AB8 move.w #$2,$52(a4) */
    wr16(m, a4 + 0x0054u, 8u);                           /* 0x154ABE move.w #$8,$54(a4) */
    wr16(m, a4 + 0x0056u, 0x0050u);                      /* 0x154AC4 move.w #$50,$56(a4) */
    r->a[0] = a4 + 0x34u;                                /* 0x154ACA lea $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                      /* 0x154ACE move.l a0,$20(a4) */
    wr16(m, a4 + 0x0044u, 0u);                           /* 0x154AD2 clr.w $44(a4) */
    s_3a4a(m, r);                                        /* 0x154AD6 jmp $3a4a */
    r->a[7] += 4u;                                       /* the tail jump keeps the caller's rts */
    return 0;
}
