/* ROM 0x1572E4: tail of the spawner state 0x1572BA (0x1572DE does
 * btst.b #$6,$10(a0) on the anim block at A4+4 and falls through here).  The
 * entry bne.w tests that bit: set -> 0x1572F0 (re-arm the object with the
 * 0x150736 step, six spawn records 0x11D/0x121/0x12D/0x128/0x130/0x124 and
 * the 0x15045E effect), clear -> tick $56(A4) down and, once it reaches 0,
 * create four records 0x11D/0x12D/0x130/0x124, then hand the object back with
 * the 0x157792 continuation and run the 0x14F2E0 state hook and the generic
 * step 0x3AAC whose rts returns to our caller.
 *
 * Every record goes through 0x00393C, whose per-type initialiser table
 * 0xA6352[(id-1)&0xFF] maps all six ids to 0x154A1A/0x154A3A; those are the
 * local helpers below (the accepted 0x00393C dispatch does not have them).
 * The verified 0x0039C0/0x0039E0/0x0A68FE/0x0A6954/0x001338/0x0BD9F2/
 * 0x0BD516/0x15033C/0x14F2E0/0x003AAC/0x15779A translations come from
 * ea_auto.h; 0x003A4A, 0x00393C, 0x154A54, 0x14F550 and 0x0BD546 are local.
 * The entry CCR is taken from r->sr, so the capture must carry an SR column
 * (F3_EXITPC=1 F3_SRCOL=1). */
#include "ea_auto.h"

static uint32_t word_of(uint32_t reg)
{
    return reg & 0xFFFFu;
}

static void s_3a4a(const f3mem_t *m, f3regs_t *r);
static int s_393c(const f3mem_t *m, f3regs_t *r);
static void s_154a1a(const f3mem_t *m, f3regs_t *r);
static void s_154a3a(const f3mem_t *m, f3regs_t *r);
static void s_154a_tail(const f3mem_t *m, f3regs_t *r, uint32_t d1);
static void s_14f550(const f3mem_t *m, f3regs_t *r);
static void s_bd546(const f3mem_t *m, f3regs_t *r);

/* 0x003A4A: install the four handler slots, arm +0x20 at +0x34 and the 0x3A7A
 * script loop, then rts to the initialiser's caller. */
static void s_3a4a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x000Cu, 0x00003A9Au);            /* 0x003A4A */
    wr32(m, a4 + 0x0010u, 0x00003AA0u);            /* 0x003A52 */
    wr32(m, a4 + 0x0014u, 0x00003AA6u);            /* 0x003A5A */
    wr32(m, a4 + 0x0018u, 0x00003AACu);            /* 0x003A62 */
    r->a[0] = a4 + 0x0034u;                        /* 0x003A6A lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                /* 0x003A6E move.l a0,$20(a4) */
    r->a[6] = 0x00003A7Au;                         /* 0x003A72 lea.l $3a7a(pc),a6 */
    wr32(m, a4 + 0x0000u, r->a[6]);                /* 0x003A76 move.l a6,(a4) */
    r->a[7] += 4u;                                 /* 0x003A78 rts */
}

/* cmp2.w (ea),Dn: true when v lies outside the signed bounds {lo,hi} at ea. */
static int s_outside(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea), hi = (int16_t)rd16(m, ea + 2u);

    return (int16_t)v < lo || (int16_t)v > hi;
}

/* 0x0BD546: which zone of the 0x41B81C object list holds the probe.  0x0BD516
 * maps (D0.w,D1.w); when its bit is set (D0 = 0xFFFF, Z clear) the bne at
 * 0x0BD550 returns 0 straight away, otherwise walk the 0x41B818+1 records and
 * return 1 for the 0x34/0x3C box, 2 for the 0x24/0x2C box, 0 for no match.
 * A0 is NOT saved: it stays on the caller's value on the early paths and ends
 * at the last record read in the walk.  D2/A1 are saved and restored. */
static void s_bd546(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d2, a0, a1, sv_d2 = r->d[2], sv_a1 = r->a[1];
    uint16_t probe;
    int ret = 0;

    /* 0x0BD546 movem.w d0-d1,-(a7) ; 0x0BD54A bsr.b $bd516 */
    push_word(m, r, (uint16_t)r->d[0]);
    push_word(m, r, (uint16_t)r->d[1]);
    push_long(m, r, 0x0BD54Cu);
    (void)Ea_0BD516(m, r);
    probe = (uint16_t)r->d[0];                     /* the callee's Z source */
    /* 0x0BD54C movem.w (a7)+,d0-d1: MOVEM.W into a data register sign-extends */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7]);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 2u);
    r->a[7] += 4u;
    if (probe != 0u) {                             /* 0x0BD550 bne -> 0x0BD59C */
        r->d[0] = 0u;                              /* 0x0BD59A moveq #$0,d0 */
        r->a[7] += 4u;
        return;
    }
    if ((int16_t)rd16(m, 0x0041B818u) < 0) {       /* 0x0BD552 tst.w / bmi */
        r->d[0] = 0u;                              /* 0x0BD59A */
        r->a[7] += 4u;
        return;
    }
    /* 0x0BD55A movem.l d2/a1,-(a7) */
    r->a[7] -= 8u;
    wr32(m, r->a[7] + 0u, sv_d2);
    wr32(m, r->a[7] + 4u, sv_a1);
    d2 = rd16(m, 0x0041B818u);                     /* 0x0BD55E move.w $41b818,d2 */
    a1 = 0x0041B81Cu;                              /* 0x0BD564 lea.l */
    for (;;) {
        a0 = rd32(m, a1);                          /* 0x0BD56A movea.l (a1)+,a0 */
        a1 += 4u;
        r->a[0] = a0;
        /* 0x0BD56C cmp2.w $34(a0),d0 ; bcs $bd57c (outside -> skip) */
        if (!s_outside(m, a0 + 0x0034u, (uint16_t)r->d[0])) {
            /* 0x0BD574 cmp2.w $3c(a0),d1 ; bcc $bd5a6 (inside -> 1) */
            if (!s_outside(m, a0 + 0x003Cu, (uint16_t)r->d[1])) {
                ret = 1;
                break;
            }
        }
        /* 0x0BD57C tst.l $24(a0) ; beq $bd592 */
        if (rd32(m, a0 + 0x0024u) != 0u) {
            /* 0x0BD582 cmp2.w $24(a0),d0 ; bcs $bd592 */
            if (!s_outside(m, a0 + 0x0024u, (uint16_t)r->d[0])) {
                /* 0x0BD58A cmp2.w $2c(a0),d1 ; bcc $bd59e (inside -> 2) */
                if (!s_outside(m, a0 + 0x002Cu, (uint16_t)r->d[1])) {
                    ret = 2;
                    break;
                }
            }
        }
        /* 0x0BD592 dbra d2,$bd56a */
        d2 = (d2 - 1u) & 0xFFFFu;
        if (d2 == 0xFFFFu)
            break;
    }
    /* 0x0BD596/0x0BD59E/0x0BD5A6 movem.l (a7)+,d2/a1 */
    r->d[2] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[0] = (uint32_t)ret;                       /* 0x0BD59A/5A2/5AA moveq #0/2/1 */
    r->a[7] += 4u;                                 /* rts */
}

/* 0x14F550: fill the object's terrain record - probe the map at the object's
 * (x,y) through 0x0BD9F2 ($BC = the key word, $BE..$C4 = the record words),
 * then ask 0x0BD546 which zone holds it and store that record pointer at $C6
 * (0 when no zone matches).  The two stack words the caller pushes are
 * ignored: the coordinates come from A4. */
static void s_14f550(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;

    /* 0x14F550 move.w $4a(a4),d1 ; 0x14F554 move.w $46(a4),d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x004Au));
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0046u));
    push_long(m, r, 0x14F55Eu);                    /* 0x14F558 jsr $bd9f2.l */
    (void)Ea_0BD9F2(m, r);
    a0 = r->a[0];
    /* 0x14F55E..0x14F572 the key word and the four record words */
    wr16(m, a4 + 0x00BCu, (uint16_t)r->d[0]);
    wr16(m, a4 + 0x00BEu, rd16(m, a0 + 0x0000u));
    wr16(m, a4 + 0x00C0u, rd16(m, a0 + 0x0002u));
    wr16(m, a4 + 0x00C2u, rd16(m, a0 + 0x0004u));
    wr16(m, a4 + 0x00C4u, rd16(m, a0 + 0x0006u));
    /* 0x14F578 move.w d0,d1 ; 0x14F57A move.w $46(a4),d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0046u));
    push_long(m, r, 0x14F584u);                    /* 0x14F57E jsr $bd546.l */
    s_bd546(m, r);
    /* 0x14F584 ble.w $14f58e (the whole long: moveq #0/1/2) */
    if ((int32_t)r->d[0] <= 0)
        wr32(m, a4 + 0x00C6u, 0u);                 /* 0x14F58E */
    else
        wr32(m, a4 + 0x00C6u, r->a[0]);            /* 0x14F588 move.l a0,$c6(a4) */
    r->a[7] += 4u;                                 /* 0x14F596 rts */
}

/* 0x154A54: shared tail of the 0x154A1A/0x154A3A initialisers.  D1 is the
 * negated random word from 0x1338 with its $10000 bit forced. */
static void s_154a_tail(const f3mem_t *m, f3regs_t *r, uint32_t d1)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;

    push_long(m, r, 0x154A5Au);                    /* 0x154A54 jsr $a6954.l */
    (void)Ea_0A6954(m, r);
    wr32(m, a4 + 0x0004u, 0u);                     /* 0x154A5A move.l #$0,$4(a4) */
    wr32(m, a4 + 0x00DAu, d1);                     /* 0x154A62 move.l d1,$da(a4) */
    push_long(m, r, 0x154A6Cu);                    /* 0x154A66 jsr $1338.l */
    (void)Ea_001338(m, r);
    d0 = (r->d[0] & 0x0000F000u) | 0x00030000u;    /* 0x154A6C andi.l/ori.l */
    r->d[0] = d0;
    wr32(m, a4 + 0x00DEu, d0);                     /* 0x154A78 move.l d0,$de(a4) */
    wr32(m, a4 + 0x0064u, rd32(m, a4 + 0x00DAu));  /* 0x154A7C */
    wr32(m, a4 + 0x0068u, rd32(m, a4 + 0x00DEu));  /* 0x154A82 */
    /* 0x154A88 move.w $4a(a4),-(a7) ; 0x154A8C move.w $46(a4),-(a7) ;
     * 0x154A90 jsr $14f550.l ; 0x154A96 addq.w #$4,a7 */
    push_word(m, r, rd16(m, a4 + 0x004Au));
    push_word(m, r, rd16(m, a4 + 0x0046u));
    push_long(m, r, 0x154A96u);
    s_14f550(m, r);
    r->a[7] += 4u;
    wr16(m, a4 + 0x005Eu, 0u);                     /* 0x154A98 clr.w $5e(a4) */
    wr32(m, a4 + 0x0090u, 0x00002E00u);            /* 0x154A9C */
    wr16(m, a4 + 0x0096u, 0x0046u);                /* 0x154AA4 */
    wr32(m, a4 + 0x001Cu, 0x00154B4Cu);            /* 0x154AAA */
    wr16(m, a4 + 0x004Eu, 1u);                     /* 0x154AB2 */
    wr16(m, a4 + 0x0052u, 2u);                     /* 0x154AB8 */
    wr16(m, a4 + 0x0054u, 8u);                     /* 0x154ABE */
    wr16(m, a4 + 0x0056u, 0x0050u);                /* 0x154AC4 */
    r->a[0] = a4 + 0x0034u;                        /* 0x154ACA lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                /* 0x154ACE */
    wr16(m, a4 + 0x0044u, 0u);                     /* 0x154AD2 clr.w $44(a4) */
    s_3a4a(m, r);                                  /* 0x154AD6 jmp $3a4a.l */
}

/* 0x154A1A: spawner record initialiser, odd table index: D1 = -(D0|$10000)
 * with D0 from 0x1338, $AC = 1. */
static void s_154a1a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d1;

    push_long(m, r, 0x154A20u);                    /* 0x154A1A jsr $1338.l */
    (void)Ea_001338(m, r);
    d1 = (r->d[0] & 0x0000F000u) | 0x00010000u;    /* 0x154A20..0x154A28 */
    d1 = 0u - d1;                                  /* 0x154A2E neg.l d1 */
    r->d[1] = d1;
    wr16(m, r->a[4] + 0x00ACu, 1u);                /* 0x154A30 move.w #$1,$ac(a4) */
    s_154a_tail(m, r, d1);                         /* 0x154A36 bra.w $154a54 */
}

/* 0x154A3A: the even-index twin - $AC = 0 and, unlike 0x154A1A, D1 keeps the
 * \$10000 bit and is NOT negated (the 0x154A4A long is 0x154A4E move.w). */
static void s_154a3a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d1;

    push_long(m, r, 0x154A40u);                    /* 0x154A3A jsr $1338.l */
    (void)Ea_001338(m, r);
    d1 = (r->d[0] & 0x0000F000u) | 0x00010000u;    /* 0x154A40..0x154A48,
                                                    * no neg.l on this arm */
    r->d[1] = d1;
    wr16(m, r->a[4] + 0x00ACu, 0u);                /* 0x154A4E move.w #$0,$ac(a4) */
    s_154a_tail(m, r, d1);
}

/* 0x00393C: create one object from the staged record (-$60C0 type, -$60C6 x,
 * -$60C4 y, -$60C2 id): take an object block from the A5-0x60EE pool, attach
 * an anim block from the A5-0xAE8 list, link it into the A5-0x60E2 list, copy
 * the staged words and run the per-type initialiser from 0xA6352[(id-1)&0xFF].
 * D0 = the new object, 0 when a pool ran dry. */
static int s_393c(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t d1, a4;
    uint16_t type;

    /* 0x00393C movem.l d1-d2/a0-a2/a4,-(a7) */
    r->a[7] -= 24u;
    wr32(m, r->a[7] + 0u, r->a[4]);
    wr32(m, r->a[7] + 4u, r->a[2]);
    wr32(m, r->a[7] + 8u, r->a[1]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->d[2]);
    wr32(m, r->a[7] + 20u, r->d[1]);

    push_long(m, r, 0x003944u);                    /* 0x003940 bsr.w $39c0 */
    (void)Ea_0039C0(m, r);
    push_long(m, r, r->d[0]);                      /* 0x003944 movem.l d0,-(a7) */

    if (r->d[0] != 0u) {                           /* 0x003948 tst.l d0 ; beq.b $39b6 */
        push_long(m, r, 0x003952u);                /* 0x00394C jsr $a68fe.l */
        (void)Ea_0A68FE(m, r);
        if (r->d[0] != 0u) {                       /* 0x003952 tst.l d0 ; beq.b $39b6 */
            a4 = r->a[4];
            /* 0x003956 addq.w #$1,-$60f0(a5) */
            wr16(m, a5 - 0x60F0u, (uint16_t)(rd16(m, a5 - 0x60F0u) + 1u));
            wr32(m, a4 + 0x0038u, 0u);             /* 0x00395A */
            d1 = rd32(m, a5 - 0x60E2u);            /* 0x003962 move.l -$60e2(a5),d1 */
            if (d1 == 0u)
                wr32(m, a5 - 0x60E6u, a4);         /* 0x003968 */
            wr32(m, a5 - 0x60E2u, a4);             /* 0x00396C */
            wr32(m, a4 + 0x0034u, d1);             /* 0x003970 */
            if (d1 != 0u) {                        /* 0x003974 beq.b $397c */
                r->a[0] = d1;                      /* 0x003976 movea.l d1,a0 */
                wr32(m, d1 + 0x0038u, a4);         /* 0x003978 */
            }
            wr16(m, a4 + 0x005Cu, rd16(m, a5 - 0x60C0u)); /* 0x00397C */
            wr16(m, a4 + 0x00D2u, rd16(m, a5 + 0x1BACu)); /* 0x003982 */
            wr16(m, a4 + 0x0046u, rd16(m, a5 - 0x60C6u)); /* 0x003988 */
            wr16(m, a4 + 0x004Au, rd16(m, a5 - 0x60C4u)); /* 0x00398E */

            /* 0x003994 move.w -$60c2(a5),d1 ; 0x003998 move.w d1,$5a(a4) */
            type = rd16(m, a5 - 0x60C2u);
            d1 = set_word(r->d[1], type);
            r->d[1] = d1;
            wr16(m, a4 + 0x005Au, (uint16_t)d1);
            /* 0x00399C subq.w #$1,d1 ; 0x00399E andi.w #$ff,d1 */
            d1 = set_word(d1, (uint16_t)(((uint16_t)d1 - 1u) & 0x00FFu));
            r->d[1] = d1;
            /* 0x0039A2 lea.l $a6352.l,a0 ; 0x0039A8 movea.l (a0,d1.w*4),a1 */
            r->a[0] = 0x000A6352u;
            r->a[1] = rd32(m, 0x000A6352u + (uint32_t)(int32_t)(int16_t)(uint16_t)d1 * 4u);
            /* 0x0039AC movem.l d0,-(a7) ; 0x0039B0 jsr (a1) ;
             * 0x0039B2 movem.l (a7)+,d0 */
            push_long(m, r, r->d[0]);
            push_long(m, r, 0x0039B2u);
            switch (r->a[1]) {
            case 0x154A1Au: s_154a1a(m, r); break;
            case 0x154A3Au: s_154a3a(m, r); break;
            default: r->a[7] += 4u; break;         /* the rts of one not here */
            }
            r->d[0] = rd32(m, r->a[7]);            /* 0x0039B2 movem.l (a7)+,d0 */
            r->a[7] += 4u;
        }
    }

    r->d[0] = rd32(m, r->a[7]);                    /* 0x0039B6 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    /* 0x0039BA movem.l (a7)+,d1-d2/a0-a2/a4 */
    r->a[4] = rd32(m, r->a[7] + 0u);
    r->a[2] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->d[2] = rd32(m, r->a[7] + 16u);
    r->d[1] = rd32(m, r->a[7] + 20u);
    r->a[7] += 28u;                                /* 0x0039BE rts */
    return 0;
}

/* 0x14F2E0 (jsr) followed by 0x3AAC (jmp): the second is entered as a tail
 * call, so its own rts consumes our caller's return address. */
static void s_14f2e0(const f3mem_t *m, f3regs_t *r, uint32_t ret, int *rc)
{
    int rcs;

    push_long(m, r, ret);
    rcs = Ea_14F2E0(m, r);
    if (rcs < 0)
        *rc = rcs;
}

int Ea_1572E4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    const uint32_t entry_sp = r->a[7];
    int rc = 0;

    /* 0x1572E4 bne.w $1572f0: Z comes from the caller's btst.b #$6,$10(a0)
     * at 0x1572DE, so it is read from the captured SR (Z = bit 2): Z set
     * falls through into the 0x1572E8 timer path, Z clear is taken. */
    if ((r->sr & 0x0004u) != 0u) {
        uint32_t d1, d2, d3;
        static const uint16_t ids[4] = { 0x011Du, 0x012Du, 0x0130u, 0x0124u };
        static const uint32_t rets[4] = { 0x157340u, 0x157354u, 0x157368u, 0x15737Cu };
        int i;

        /* 0x1572E8 subq.w #$1,$56(a4) ; 0x1572EC moveq #$0,d0 ;
         * 0x1572EE bra.b $15730c (Z = 1, so the bne there falls through) */
        wr16(m, a4 + 0x0056u, (uint16_t)(rd16(m, a4 + 0x0056u) - 1u));
        r->d[0] = 0u;

        /* 0x157310 tst.w $56(a4) ; bgt.w $1573b0 */
        if ((int16_t)rd16(m, a4 + 0x0056u) > 0) {
            s_14f2e0(m, r, 0x1573B6u, &rc);
            goto tail;
        }

        /* 0x157318 move.w $46(a4),d3 ; 0x15731C move.w $4a(a4),d1 ;
         * 0x157320 movea.l $8(a4),a1 ; 0x157324 move.w (a1),d2 ;
         * 0x157326 addq.w #$1,d2 ; 0x157328 lsl.w #$2,d2 ;
         * 0x15732A sub.w d2,d1 */
        d3 = set_word(r->d[3], rd16(m, a4 + 0x0046u));
        d1 = set_word(r->d[1], rd16(m, a4 + 0x004Au));
        r->a[1] = rd32(m, a4 + 0x0008u);
        d2 = set_word(r->d[2], (uint16_t)(rd16(m, r->a[1]) + 1u));
        d2 = set_word(d2, (uint16_t)(word_of(d2) << 2));
        d1 = set_word(d1, (uint16_t)(word_of(d1) - word_of(d2)));
        r->d[1] = d1;
        r->d[2] = d2;
        r->d[3] = d3;

        for (i = 0; i < 4; i++) {
            /* move.w d3,-$60c6(a5) ; move.w d1,-$60c4(a5) ;
             * move.w #id,-$60c2(a5) ; jsr $393c.l */
            wr16(m, a5 - 0x60C6u, (uint16_t)d3);
            wr16(m, a5 - 0x60C4u, (uint16_t)d1);
            wr16(m, a5 - 0x60C2u, ids[i]);
            push_long(m, r, rets[i]);
            (void)s_393c(m, r);
        }
        push_long(m, r, 0x157382u);                /* 0x15737C jsr $15033c.l */
        if (Ea_15033C(m, r) < 0)
            rc = -1;
        push_long(m, r, 0x157388u);                /* 0x157382 jsr $a6954.l */
        (void)Ea_0A6954(m, r);
        wr32(m, a4 + 0x0004u, 0u);                 /* 0x157388 move.l #$0,$4(a4) */
        /* 0x157390 move.w $5a(a4),d0 ; 0x157394 subi.w #$131,d0 ;
         * 0x157398 lea.l $157792(pc),a0 ; 0x15739C move.l (a0,d0.w*4),$1c(a4) */
        r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x005Au));
        r->d[0] = set_word(r->d[0], (uint16_t)(word_of(r->d[0]) - 0x0131u));
        wr32(m, a4 + 0x001Cu,
             rd32(m, 0x00157792u + (uint32_t)(int32_t)(int16_t)word_of(r->d[0]) * 4u));
        /* 0x1573A2 lea.l $34(a4),a0 ; 0x1573A6 move.l a0,$20(a4) ;
         * 0x1573AA move.w #$0,$44(a4) */
        r->a[0] = a4 + 0x0034u;
        wr32(m, a4 + 0x0020u, r->a[0]);
        wr16(m, a4 + 0x0044u, 0u);
        s_14f2e0(m, r, 0x1573B6u, &rc);            /* 0x1573B0 jsr $14f2e0.l */
    } else {
        uint32_t d1, d2, d3;
        static const uint16_t ids[6] = { 0x011Du, 0x0121u, 0x012Du,
                                         0x0128u, 0x0130u, 0x0124u };
        static const uint32_t rets[6] = { 0x1573E4u, 0x1573F8u, 0x15740Cu,
                                          0x157420u, 0x157434u, 0x157448u };
        int i;

        /* 0x1572F0 move.l #$150736,$1c(a4) ; 0x1572F8 lea.l $34(a4),a0 ;
         * 0x1572FC move.l a0,$20(a4) ; 0x157300 clr.w $44(a4) ;
         * 0x157304 move.w #$0,$56(a4) ; 0x15730A moveq #$1,d0
         * (Z = 0 -> the 0x15730C bne is taken, on to 0x1573BC) */
        wr32(m, a4 + 0x001Cu, 0x00150736u);
        r->a[0] = a4 + 0x0034u;
        wr32(m, a4 + 0x0020u, r->a[0]);
        wr16(m, a4 + 0x0044u, 0u);
        wr16(m, a4 + 0x0056u, 0u);
        r->d[0] = 1u;

        /* 0x1573BC move.w $46(a4),d3 ; 0x1573C0 move.w $4a(a4),d1 ;
         * 0x1573C4 movea.l $8(a4),a1 ; 0x1573C8 move.w (a1),d2 ;
         * 0x1573CA addq.w #$1,d2 ; 0x1573CC lsl.w #$2,d2 ;
         * 0x1573CE sub.w d2,d1 */
        d3 = set_word(r->d[3], rd16(m, a4 + 0x0046u));
        d1 = set_word(r->d[1], rd16(m, a4 + 0x004Au));
        r->a[1] = rd32(m, a4 + 0x0008u);
        d2 = set_word(r->d[2], (uint16_t)(rd16(m, r->a[1]) + 1u));
        d2 = set_word(d2, (uint16_t)(word_of(d2) << 2));
        d1 = set_word(d1, (uint16_t)(word_of(d1) - word_of(d2)));
        r->d[1] = d1;
        r->d[2] = d2;
        r->d[3] = d3;

        for (i = 0; i < 6; i++) {
            wr16(m, a5 - 0x60C6u, (uint16_t)d3);
            wr16(m, a5 - 0x60C4u, (uint16_t)d1);
            wr16(m, a5 - 0x60C2u, ids[i]);
            push_long(m, r, rets[i]);
            (void)s_393c(m, r);
        }
        push_long(m, r, 0x15744Eu);                /* 0x157448 jsr $15033c.l */
        if (Ea_15033C(m, r) < 0)
            rc = -1;
        push_long(m, r, 0x157452u);                /* 0x15744E bsr.w $15779a */
        if (Ea_15779A(m, r) < 0)
            rc = -1;
        s_14f2e0(m, r, 0x157458u, &rc);            /* 0x157452 jsr $14f2e0.l */
    }

tail:
    /* 0x1573B6/0x157458 jmp $3aac.l: its rts returns to our caller */
    if (Ea_003AAC(m, r) < 0)
        rc = -1;
    r->a[7] = entry_sp + 4u;
    return rc;
}
