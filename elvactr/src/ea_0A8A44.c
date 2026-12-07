/* ROM 0x0A8A44: step the elevator actor on A4 -- refresh the ground box with
 * 0x4466, ask the terrain/object probe 0x468A whether the walker is blocked,
 * count two blocked frames at +0xCC and then push the actor one step back
 * along +0x10(A1), and finally tail-jump through the object's handler slots
 * (0x3FDE -> *A4+0x14 -> 0x3FE4 -> *A4+0x18 = 0x3FEA epilogue).
 *
 *   0A8A44  jsr $4466.w
 *   0A8A48  jsr $468a.w ; tst.w d0 ; beq -> dispatch
 *   0A8A50  tst.w d0 ; blt -> add 0x18000 to +0x10(A1)
 *   0A8A54  w[+0xCC]++ ; if w[+0xCC] < 2 -> dispatch
 *   0A8A60  w[+0xCC] = 0 ; long[+0x10(A1)] -= 0x18000
 *   0A8A76  jmp $3fde.w
 */
#include "ea_auto.h"

/* asr.w #n on a 16-bit word: arithmetic, rounds towards -inf. */
static uint16_t asr16(uint16_t v, unsigned n)
{
    int16_t s = (int16_t)v;

    return s >= 0 ? (uint16_t)(s >> n) : (uint16_t)~((uint16_t)(~s) >> n);
}

/* cmp2.w (d16,An),Dn: true when the value lies outside the signed bounds. */
static int cmp2_out(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea), hi = (int16_t)rd16(m, ea + 2u);

    return (lo <= hi) ? ((int16_t)v < lo || (int16_t)v > hi)
                      : ((int16_t)v < lo && (int16_t)v > hi);
}

/* ROM 0x0456E: probe the record box under (w[+0x46], w[+0x4A]-0x28 .. -2) with
 * 0xBDB38 and leave its key in D0.w and its record pointer in A0. */
static int s_456e(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp;

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);   /* 0x0456E */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x4Au);   /* 0x04572 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] - 0x0002u); /* 0x04576/0x0457C */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] - 0x0028u); /* 0x04578 subi.w #$28 */
    push_word(m, r, (uint16_t)r->d[2]);                        /* 0x0457E */
    push_word(m, r, (uint16_t)r->d[1]);                        /* 0x04580 */
    push_word(m, r, (uint16_t)r->d[0]);                        /* 0x04582 */
    push_long(m, r, 0x0458Au);                            /* 0x04584 jsr $bdb38 */
    (void)Ea_0BDB38(m, r);

    /* 0x0458A move.w (a7)+,d0 ; 0x0458C movea.l (a7)+,a0 */
    sp = r->a[7];
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, sp);
    r->a[0] = rd32(m, sp + 2u);
    r->a[7] = sp + 6u;
    r->a[7] += 4u;                                        /* 0x0458E rts */
    return 0;
}

/* ROM 0x04590: same as 0x456E with the other probe routine, 0xBDD0E. */
static int s_4590(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp;

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);   /* 0x04590 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x4Au);   /* 0x04594 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] - 0x0002u); /* 0x04598/0x0459E */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] - 0x0028u); /* 0x0459A */
    push_word(m, r, (uint16_t)r->d[2]);                        /* 0x045A0 */
    push_word(m, r, (uint16_t)r->d[1]);                        /* 0x045A2 */
    push_word(m, r, (uint16_t)r->d[0]);                        /* 0x045A4 */
    push_long(m, r, 0x045ACu);                            /* 0x045A6 jsr $bdd0e */
    (void)Ea_0BDD0E(m, r);

    /* 0x045AC move.w (a7)+,d0 ; 0x045AE movea.l (a7)+,a0 */
    sp = r->a[7];
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, sp);
    r->a[0] = rd32(m, sp + 2u);
    r->a[7] = sp + 6u;
    r->a[7] += 4u;                                        /* 0x045B0 rts */
    return 0;
}

/* ROM 0x04466: re-probe the terrain under the object, store the found key at
 * +0xBE and the box at +0xC0..+0xC6, nudge the long Y at +0x4A one step
 * towards that key, then widen the box with the 0x456E/0x4590 probes. */
static int s_4466(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0, d0;
    int16_t d0s, y4a;

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x46u); /* 0x04466 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x4Au); /* 0x0446A */
    /* 0x0446E addi.w #$0,d0 is a no-op ; 0x04472 addi.w #$fff8,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] - 0x0008u);
    push_long(m, r, 0x0447Cu);                            /* 0x04476 jsr $bd9f2 */
    (void)Ea_0BD9F2(m, r);

    d0 = r->d[0];
    wr16(m, a4 + 0xBEu, (uint16_t)d0);                    /* 0x0447C */
    a0 = r->a[0];
    wr16(m, a4 + 0xC0u, rd16(m, a0));                     /* 0x04480 */
    wr16(m, a4 + 0xC2u, rd16(m, a0 + 2u));                /* 0x04484 */
    wr16(m, a4 + 0xC4u, rd16(m, a0 + 4u));                /* 0x0448A */
    wr16(m, a4 + 0xC6u, rd16(m, a0 + 6u));                /* 0x04490 */

    d0s = (int16_t)d0;
    y4a = (int16_t)rd16(m, a4 + 0x4Au);                   /* 0x04496 cmp.w */
    if (d0s > y4a)                                        /* 0x0449C blt */
        wr32(m, a4 + 0x4Au, rd32(m, a4 + 0x4Au) + 0x18000u);  /* 0x0449E */
    else if (d0s < y4a)
        wr32(m, a4 + 0x4Au, rd32(m, a4 + 0x4Au) - 0x10000u);  /* 0x044A8 */

    push_long(m, r, d0);                                  /* 0x044B0 movem.l d0,-(a7) */
    push_long(m, r, 0x044B8u);                            /* 0x044B4 bsr.w $456e */
    (void)s_456e(m, r);
    if ((int16_t)r->d[0] > (int16_t)rd16(m, a4 + 0xC0u))  /* 0x044B8 cmp.w ; 0x044BC ble */
        wr16(m, a4 + 0xC0u, (uint16_t)r->d[0]);           /* 0x044BE */

    push_long(m, r, 0x044C6u);                            /* 0x044C2 bsr.w $4590 */
    (void)s_4590(m, r);
    if ((int16_t)r->d[0] < (int16_t)rd16(m, a4 + 0xC2u))  /* 0x044C6 cmp.w ; 0x044CA bge */
        wr16(m, a4 + 0xC2u, (uint16_t)r->d[0]);           /* 0x044CC */

    r->d[0] = rd32(m, r->a[7]);                           /* 0x044D0 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                        /* 0x044D4 rts */
    return 0;
}

/* ROM 0x0BD516: terrain bit under (D0.w,D1.w). The column is (D0.w-A5+0x998)
 * >> 2 and the row (D1.w-A5+0x99A) >> 1, both rejected when past A5+0x99C /
 * A5+0x99E; the row bitmap hangs off the word offset in the table at
 * A5+0x994 and the bit under test is signed bit offset D0.l (bftst (a0){d0:1}),
 * MSB first. Returns the bitmap address in *a0p, 1 when the tile bit is set. */
static int s_bd516(const f3mem_t *m, uint32_t a5, uint16_t x, uint16_t y,
                   uint32_t *a0p)
{
    uint16_t col = asr16((uint16_t)(x - rd16(m, a5 + 0x998u)), 2);
    uint16_t row;
    uint32_t table;
    int32_t off, byte_off;

    if (col >= rd16(m, a5 + 0x99Cu))               /* 0x0BD51C cmp.w ; 0x0BD520 bcc */
        return 0;                                  /* 0x0BD542 moveq #$0,d0 */
    row = asr16((uint16_t)(y - rd16(m, a5 + 0x99Au)), 1);
    if (row >= rd16(m, a5 + 0x99Eu))               /* 0x0BD528 cmp.w ; 0x0BD52C bcc */
        return 0;
    /* 0x0BD52E ext.l d0 ; 0x0BD530 movea.l $994(a5),a0 ;
     * 0x0BD534 adda.w (a0,d1.w*2),a0 ; 0x0BD538 bftst (a0){d0:1} */
    table = rd32(m, a5 + 0x994u);
    *a0p = table + (uint32_t)(int32_t)(int16_t)rd16(m, table + (uint32_t)((int32_t)(int16_t)row * 2));
    off = (int32_t)(int16_t)col;
    byte_off = off >= 0 ? (off >> 3) : ~((~off) >> 3);
    return (rd8(m, *a0p + (uint32_t)byte_off) &
            (uint8_t)(0x80u >> (uint32_t)(off & 7))) != 0u;
}

/* ROM 0x0BD546: terrain bit first; when it is set, movem.w restores D0/D1
 * (sign-extended to 32-bit) without changing CCR (so N=1,Z=0 from 0xBD516)
 * and returns -1 as status with A0 = the bitmap. Otherwise it walks the
 * 0x41B81C object list (count 0x41B818, bit 15 = no list) and returns 1 for
 * the box at +0x34/+0x3C or 2 for the box at +0x24/+0x2C, else 0 (all via
 * moveq, clearing the high word of D0). D2/A1 are saved around the loop. */
static int s_bd546(const f3mem_t *m, uint32_t a5, uint32_t *d0p,
                   uint32_t *d1p, uint32_t *a0p)
{
    uint32_t a0 = *a0p;
    uint16_t x = (uint16_t)*d0p, y = (uint16_t)*d1p, n;
    uint32_t a1;

    /* 0x0BD546 movem.w d0-d1,-(a7) ; 0x0BD54A bsr.b $bd516 ; 0x0BD54C movem.w (a7)+,d0-d1 */
    *d0p = (uint32_t)(int32_t)(int16_t)x;
    *d1p = (uint32_t)(int32_t)(int16_t)y;
    if (s_bd516(m, a5, x, y, &a0)) {               /* 0x0BD550 bne.b $bd59c */
        *a0p = a0;
        return -1;
    }
    if ((int16_t)rd16(m, 0x41B818u) < 0) {         /* 0x0BD552 tst.w ; bmi */
        *a0p = a0;
        *d0p = 0u;                                 /* 0x0BD59A moveq #$0,d0 */
        return 0;
    }
    n = rd16(m, 0x41B818u);                        /* 0x0BD55E */
    a1 = 0x41B81Cu;                                /* 0x0BD564 lea */
    for (;;) {
        a0 = rd32(m, a1);                          /* 0x0BD56A movea.l (a1)+,a0 */
        a1 += 4u;
        if (!cmp2_out(m, a0 + 0x34u, x)            /* 0x0BD56C cmp2.w ; bcs */
            && !cmp2_out(m, a0 + 0x3Cu, y)) {      /* 0x0BD574 cmp2.w ; bcc */
            *a0p = a0;
            *d0p = 1u;                             /* 0x0BD5AA moveq #$1,d0 */
            return 1;
        }
        if (rd32(m, a0 + 0x24u) != 0u              /* 0x0BD57C tst.l ; beq */
            && !cmp2_out(m, a0 + 0x24u, x)         /* 0x0BD582 cmp2.w ; bcs */
            && !cmp2_out(m, a0 + 0x2Cu, y)) {      /* 0x0BD58A cmp2.w ; bcc */
            *a0p = a0;
            *d0p = 2u;                             /* 0x0BD5A2 moveq #$2,d0 */
            return 2;
        }
        if (n == 0u)                               /* 0x0BD592 dbra d2 */
            break;
        n = (uint16_t)(n - 1u);
    }
    *a0p = a0;
    *d0p = 0u;                                     /* 0x0BD59A moveq #$0,d0 */
    return 0;
}

/* ROM 0x0468A: blocked-step test. 0xBD546 with the point one pixel below the
 * actor; a positive answer means the tile is solid (A1 = the record), a
 * negative one (D0.w = -1) means the probe failed. Then the same probe at the
 * middle of the sprite cell *(A4+4); the combination sets +0x62 and returns
 * -1 / 0 / 1 in D0.w. D2 is saved and restored. */
static int s_468a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0, d1, d2, a0, sp;
    int st;

    sp = r->a[7];
    push_long(m, r, r->d[2]);                      /* 0x0468A movem.l d2,-(a7) */
    d2 = r->d[2];

    d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);   /* 0x0468E */
    d1 = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x4Au);   /* 0x04692 */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 + 1u); /* 0x04696 addq.w #1 */
    a0 = r->a[0];
    st = s_bd546(m, a5, &d0, &d1, &a0);            /* 0x04698 jsr $bd546 */
    r->a[0] = a0;
    r->d[0] = d0;
    r->d[1] = d1;
    if (st == 0)                                   /* 0x0469E beq.w $4710 */
        goto L4710;
    if (st > 0) {                                  /* 0x046A2 bgt.w $46ae */
        r->a[1] = a0;                              /* 0x046AE movea.l a0,a1 */
    } else {
        d0 = (d0 & 0xFFFF0000u) | 0xFFFFu;         /* 0x046A6 move.w #$ffff,d0 */
        r->d[0] = d0;
    }

    /* 0x046B0 move.w d0,d2 */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)d0;
    /* 0x046B2 movea.l $4(a4),a0 ; 0x046B6 move.w $2(a0),d0 ;
     * 0x046BA sub.w (a0),d0 ; 0x046BC beq.w $4710 */
    a0 = rd32(m, a4 + 0x04u);
    r->a[0] = a0;
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a0 + 2u);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - rd16(m, a0));
    if ((uint16_t)d0 == 0u)
        goto L4710;
    /* 0x046BE asr.w #1,d0 ; 0x046C0 add.w (a0),d0 */
    d0 = (d0 & 0xFFFF0000u) | asr16((uint16_t)d0, 1);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + rd16(m, a0));
    d1 = (d1 & 0xFFFF0000u) | rd16(m, a0 + 4u);    /* 0x046C2 move.w $4(a0),d1 */
    st = s_bd546(m, a5, &d0, &d1, &a0);            /* 0x046C6 jsr $bd546 */
    r->a[0] = a0;
    r->d[0] = d0;
    r->d[1] = d1;
    if (st == 0)                                   /* 0x046CC beq.w $4710 */
        goto L4710;
    if (st > 0)                                    /* 0x046D0 bgt.w $46e0 */
        goto L46E0;
    /* 0x046D4 cmpi.w #1,d2 ; 0x046D8 beq.b $4710 */
    if ((uint16_t)d2 == 1u)
        goto L4710;
    if ((int16_t)d2 <= 0)                          /* 0x046DA tst.w ; 0x046DC ble */
        goto L4710;
    goto L46FE;                                    /* 0x046DE bra.b $46fe */

L46E0:
    if ((uint16_t)d0 == 2u)                        /* 0x046E0 cmpi.w #2,d0 ; beq */
        goto L4710;
    if ((int16_t)d2 >= 0)                          /* 0x046E6 tst.w ; 0x046E8 bge */
        goto L4710;
    r->a[1] = a0;                                  /* 0x046EA movea.l a0,a1 */
    if ((int16_t)rd16(m, r->a[1] + 0x1Au) <= 0)    /* 0x046EC tst.w ; 0x046F0 ble */
        goto L4710;
    d0 = (d0 & 0xFFFF0000u) | 1u;                  /* 0x046F2 move.w #$1,d0 */
    wr16(m, a4 + 0x62u, (uint16_t)d0);             /* 0x046F6 */
    goto L4714;                                    /* 0x046FA bra.w $4714 */

L46FE:
    if ((int16_t)rd16(m, r->a[1] + 0x1Au) >= 0)    /* 0x046FE tst.w ; 0x04702 bge */
        goto L4710;
    d0 = (d0 & 0xFFFF0000u) | 0xFFFFu;             /* 0x04704 move.w #$ffff,d0 */
    wr16(m, a4 + 0x62u, (uint16_t)d0);             /* 0x04708 */
    goto L4714;                                    /* 0x0470C bra.w $4714 */

L4710:
    d0 = (d0 & 0xFFFF0000u) | 0u;                  /* 0x04710 move.w #$0,d0 */
L4714:
    r->d[0] = d0;
    r->d[2] = rd32(m, sp - 4u);                    /* 0x04714 movem.l (a7)+,d2 */
    r->a[7] = sp + 4u;                             /* 0x04718 rts */                                 /* 0x04718 rts */
    return 0;
}

int Ea_0A8A44(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, entry_sp = r->a[7];

    push_long(m, r, 0x0A8A48u);                    /* 0x0A8A44 jsr $4466.w */
    (void)s_4466(m, r);
    push_long(m, r, 0x0A8A4Cu);                    /* 0x0A8A48 jsr $468a.w */
    (void)s_468a(m, r);

    d0 = r->d[0];
    if ((uint16_t)d0 == 0u)                        /* 0x0A8A4C tst.w ; 0x0A8A4E beq */
        goto dispatch;
    if ((int16_t)d0 < 0) {                         /* 0x0A8A50 tst.w ; 0x0A8A52 blt */
        /* 0x0A8A6E addi.l #$18000,$10(a1) */
        wr32(m, r->a[1] + 0x10u, rd32(m, r->a[1] + 0x10u) + 0x18000u);
        goto dispatch;
    }
    /* 0x0A8A54 addq.w #$1,$cc(a4) ; 0x0A8A58 cmpi.w #$2 ; 0x0A8A5E blt */
    wr16(m, a4 + 0xCCu, (uint16_t)(rd16(m, a4 + 0xCCu) + 1u));
    if ((int16_t)rd16(m, a4 + 0xCCu) < 2)
        goto dispatch;
    wr16(m, a4 + 0xCCu, 0u);                       /* 0x0A8A60 clr.w $cc(a4) */
    /* 0x0A8A64 subi.l #$18000,$10(a1) */
    wr32(m, r->a[1] + 0x10u, rd32(m, r->a[1] + 0x10u) - 0x18000u);

dispatch:
    /* 0x0A8A76 jmp $3fde.w: 0x3FDE jmp ([$14,a4]) -> 0x3FE4 jmp ([$18,a4])
     * -> 0x3FEA (bsr $3ff4 ; bra $3fb6). A tail jump pushes no return
     * address, so the chain's final rts pops ours. */
    {
        uint32_t target = 0x00003FDEu;

        for (unsigned hop = 0; hop < 4u; ++hop) {
            if (target == 0x00003FDEu)
                target = rd32(m, a4 + 0x14u);      /* 0x003FDE jmp ([$14,a4]) */
            else if (target == 0x00003FE4u)
                target = rd32(m, a4 + 0x18u);      /* 0x003FE4 jmp ([$18,a4]) */
            else
                break;
        }
        if (target != 0x00003FEAu)
            return -1;                             /* handler not decompiled */
        /* 0x003FEA bsr.w $3ff4 ; 0x003FEE bra.w $3fb6 */
        push_long(m, r, 0x00003FEEu);              /* the bsr's return address */
        (void)Ea_003FF4(m, r);
        r->a[6] = 0x00003FBEu;                     /* 0x003FB6 lea $3fbe(pc),a6 */
        wr32(m, a4, r->a[6]);                      /* 0x003FBA move.l a6,(a4) */
        r->a[7] = entry_sp + 4u;                   /* 0x003FBC rts */
    }
    return 0;
}
