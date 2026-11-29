/* ROM 0x1548F4: "enter the screen" prologue for the object at A4.  Puts the
 * inverted word at A4+0xBA into the sprite block at A5+0x3794+1, runs the anim
 * helper 0x0A66EC with (w(A4+0x46), w(A4+0x4A), w(A4+0xCC)), clears the child
 * anim block's +0x10 word, then probes the rectangle list at 0x41B81C for the
 * object origin.  On a probe hit, commands 0x12D and 0x130 are spawned for
 * that position through 0x00393C, the anim block is released (0x0A6954), the
 * object is re-armed at 0x1545E2 with its box at A4+0x34.  Both paths finish
 * through 0x14F2E0 and tail-jump to the state step at 0x003AAC.
 *
 *   1548F4  lea.l $3794(a5),a2
 *   1548F8  move.w $ba(a4),d0 ; eori.w #$ffff,d0 ; move.w d0,$1(a2)
 *   154904  d0 = w($46,A4) ; d1 = w($4A,A4) ; d4 = w($CC,A4) ; jsr $a66ec
 *   154916  a0 = long($4,A4) ; if (a0) w($10,a0) = 0
 *   154926  d0 = w($4A,A4) ; d1 = d0 ; d0 = w($46,A4) ; jsr $bd546
 *   154936  beq.w $15498c
 *   15493A  stage (x,y,0x12d) ; jsr $393c ; stage (x,y,0x130) ; jsr $393c
 *   15496A  jsr $a6954 ; long($4,A4)=0 ; long($1c,A4)=$1545e2
 *   154980  a0 = A4+$34 ; long($20,A4) = a0 ; w($44,A4) = 0
 *   15498C  jsr $14f2e0 ; jmp $3aac
 *
 * Registers follow the ROM: A2 = A5+0x3794, D0/D1/D4/A0 as the helpers leave
 * them, A4/A5 untouched here, and the tail routines pop the caller's return
 * address (A7 = entry SP + 4). */
#include "ea_auto.h"

/* 0x0BD546: rectangle probe for the point (D0.w, D1.w).
 *
 *   0BD546  movem.w d0-d1,-(a7) ; bsr.b $bd516 ; movem.w (a7)+,d0-d1
 *   0BD550  bne.b $bd59c            (Z from 0x0BD516's ext.w: cell solid)
 *   0BD552  tst.w $41b818.l ; bmi.b $bd59a
 *   0BD55A  movem.l d2/a1,-(a7) ; d2 = w($41b818) ; a1 = $41b81c
 *   0BD56A  a0 = long(a1)+
 *           cmp2.w $34(a0),d0 ; bcs next      (outer X box)
 *           cmp2.w $3c(a0),d1 ; bcc ret1      (outer Y box)
 *   0BD57C  tst.l $24(a0) ; beq next
 *           cmp2.w $24(a0),d0 ; bcs next      (inner X box)
 *           cmp2.w $2c(a0),d1 ; bcc ret2      (inner Y box)
 *   0BD592  dbra d2,$bd56a ; movem.l (a7)+,d2/a1 ; moveq #0,d0 ; rts
 *   0BD59E  movem.l (a7)+,d2/a1 ; moveq #2,d0 ; rts
 *   0BD5A6  movem.l (a7)+,d2/a1 ; moveq #1,d0 ; rts
 *
 * Returns 1 when the caller's `beq` must not be taken (Z clear: solid cell or
 * a rectangle hit), 0 when it must (Z set). */

/* CMP2.W (ea),Dn: C set when the signed word v is outside the inclusive
 * bounds {w(ea), w(ea+2)}. */
static int s_outside(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea), hi = (int16_t)rd16(m, ea + 2u);

    return (int16_t)v < lo || (int16_t)v > hi;
}

static int s_bd546(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d2, a1, a0;
    uint16_t d0w, d1w;
    int z;

    /* 0x0BD546 movem.w d0-d1,-(a7): D0.w lands at the lower address. */
    r->a[7] = sp - 4u;
    wr16(m, r->a[7] + 0u, (uint16_t)r->d[0]);
    wr16(m, r->a[7] + 2u, (uint16_t)r->d[1]);

    /* 0x0BD54A bsr.b $bd516.  The accepted callee leaves D0 = 0xFFFF/0 (or 0
     * when off the map), so its ext.w sets Z iff D0.w is zero. */
    push_long(m, r, 0x0BD54Cu);
    (void)Ea_0BD516(m, r);
    z = ((uint16_t)r->d[0] == 0u);

    /* 0x0BD54C movem.w (a7)+,d0-d1: low words come back, high words keep what
     * 0x0BD516 left (the ext.l), and the flags survive. */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[7] + 0u);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, r->a[7] + 2u);
    r->a[7] += 4u;

    if (!z) {                                        /* 0x0BD550 bne.b $bd59c */
        r->a[7] += 4u;                               /* 0x0BD59C rts */
        return 1;
    }

    if ((int16_t)rd16(m, 0x41B818u) < 0) {           /* 0x0BD552/0x0BD558 bmi */
        r->d[0] = 0u;                                /* 0x0BD59A moveq #0,d0 */
        r->a[7] += 4u;
        return 0;
    }

    /* 0x0BD55A movem.l d2/a1,-(a7): D2 at the lower address, A1 above. */
    r->a[7] -= 8u;
    wr32(m, r->a[7] + 0u, r->d[2]);
    wr32(m, r->a[7] + 4u, r->a[1]);

    d2 = set_word(r->d[2], rd16(m, 0x41B818u));      /* 0x0BD55E */
    r->d[2] = d2;
    a1 = 0x0041B81Cu;                                /* 0x0BD564 lea.l $41b81c.l,a1 */

    for (;;) {
        a0 = rd32(m, a1);                            /* 0x0BD56A movea.l (a1)+,a0 */
        a1 += 4u;
        r->a[0] = a0;
        r->a[1] = a1;
        d0w = (uint16_t)r->d[0];
        d1w = (uint16_t)r->d[1];

        /* 0x0BD56C cmp2.w $34(a0),d0 ; 0x0BD572 bcs.b $bd57c */
        if (!s_outside(m, a0 + 0x0034u, d0w)) {
            /* 0x0BD574 cmp2.w $3c(a0),d1 ; 0x0BD57A bcc.b $bd5a6 */
            if (!s_outside(m, a0 + 0x003Cu, d1w))
                goto ret1;
        }
        /* 0x0BD57C tst.l $24(a0) ; 0x0BD580 beq.b $bd592 */
        if (rd32(m, a0 + 0x0024u) == 0u)
            goto next;
        /* 0x0BD582 cmp2.w $24(a0),d0 ; 0x0BD588 bcs.b $bd592 */
        if (s_outside(m, a0 + 0x0024u, d0w))
            goto next;
        /* 0x0BD58A cmp2.w $2c(a0),d1 ; 0x0BD590 bcc.b $bd59e */
        if (!s_outside(m, a0 + 0x002Cu, d1w))
            goto ret2;
    next:
        /* 0x0BD592 dbra d2,$bd56a */
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 - 1u));
        r->d[2] = d2;
        if ((uint16_t)d2 == 0xFFFFu)
            break;
    }

    /* 0x0BD596 movem.l (a7)+,d2/a1 ; 0x0BD59A moveq #0,d0 */
    r->d[2] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[0] = 0u;
    r->a[7] += 4u;                                   /* 0x0BD59C rts */
    return 0;

ret1:
    /* 0x0BD5A6 movem.l (a7)+,d2/a1 ; 0x0BD5AA moveq #1,d0 ; 0x0BD5AC rts */
    r->d[2] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[0] = 1u;
    r->a[7] += 4u;
    return 1;

ret2:
    /* 0x0BD59E movem.l (a7)+,d2/a1 ; 0x0BD5A2 moveq #2,d0 ; 0x0BD5A4 rts */
    r->d[2] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[0] = 2u;
    r->a[7] += 4u;
    return 1;
}

/* 0x00393C: create one object from the staged record (-$60C0 type, -$60C6 x,
 * -$60C4 y, -$60C2 id): take an object block from the A5-0x60EE pool, attach
 * an anim block from the A5-0xAE8 list, link it into the A5-0x60E2 list, copy
 * the staged words and run the per-type initialiser 0xA6352[(id-1)&0xFF].
 * The two ids this routine stages (0x12D, 0x130) map to the 0x154A1A/0x154A3A
 * initialisers, which the accepted 0x00393C dispatch does not carry (same
 * local-copy approach as the verified 0x1572E4).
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
            case 0x154A1Au:
                (void)Ea_154A1A(m, r);
                /* The accepted Ea_154A1A leaves A7 one long low: its 0x14F550
                 * copy drops the two pushed argument words itself and the
                 * 0x154A96 addq.w #$4 is applied on top.  The ROM's jsr/rts
                 * pair moves A7 by +4, so restore that here. */
                r->a[7] += 4u;
                break;
            case 0x154A3Au: (void)Ea_154A3A(m, r); break;
            case 0x158724u: (void)Ea_158724(m, r); break;
            default: r->a[7] += 4u; break;         /* 0x0B9E32/0x0BC09C/0x0BCA58/
                                                    * 0x15F666: bare rts here */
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

int Ea_1548F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0;
    int hit;

    /* 0x1548F4 lea.l $3794(a5),a2 ; 0x1548F8..0x154900 invert w(A4+0xBA) into
     * the unaligned word at A2+1. */
    r->a[2] = r->a[5] + 0x3794u;
    {
        uint16_t v = (uint16_t)(rd16(m, r->a[4] + 0x00BAu) ^ 0xFFFFu);

        r->d[0] = set_word(r->d[0], v);
        wr16(m, r->a[2] + 1u, v);
    }

    /* 0x154904..0x154910 (x, y, anim word) into the anim helper. */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x0046u));
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x004Au));
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x00CCu));
    push_long(m, r, 0x154916u);
    (void)Ea_0A66EC(m, r);

    /* 0x154916 movea.l $4(a4),a0 ; 0x15491A tst.l a0 ; 0x15491C beq.w */
    a0 = rd32(m, r->a[4] + 0x0004u);
    r->a[0] = a0;
    if (a0 != 0u)
        wr16(m, a0 + 0x0010u, 0u);                   /* 0x154920 */

    /* 0x154926 d0 = w($4a,A4) ; d1 = d0 ; d0 = w($46,A4) ; jsr $bd546 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x004Au));
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x0046u));
    push_long(m, r, 0x154936u);
    hit = s_bd546(m, r);

    if (!hit)                                        /* 0x154936 beq.w $15498c */
        goto tail;

    /* 0x15493A..0x15494C command 0x12D at (x, y). */
    wr16(m, r->a[5] - 0x60C6u, rd16(m, r->a[4] + 0x0046u));
    wr16(m, r->a[5] - 0x60C4u, rd16(m, r->a[4] + 0x004Au));
    wr16(m, r->a[5] - 0x60C2u, 0x012Du);
    push_long(m, r, 0x154952u);
    (void)s_393c(m, r);

    /* 0x154952..0x154964 command 0x130 at (x, y). */
    wr16(m, r->a[5] - 0x60C6u, rd16(m, r->a[4] + 0x0046u));
    wr16(m, r->a[5] - 0x60C4u, rd16(m, r->a[4] + 0x004Au));
    wr16(m, r->a[5] - 0x60C2u, 0x0130u);
    push_long(m, r, 0x15496Au);
    (void)s_393c(m, r);

    /* 0x15496A jsr $a6954 (release the anim block) */
    push_long(m, r, 0x154970u);
    (void)Ea_0A6954(m, r);

    /* 0x154970 move.l #0,$4(a4) ; 0x154978 move.l #$1545e2,$1c(a4) */
    wr32(m, r->a[4] + 0x0004u, 0u);
    wr32(m, r->a[4] + 0x001Cu, 0x001545E2u);
    /* 0x154980 lea.l $34(a4),a0 ; 0x154984 move.l a0,$20(a4) ; 0x154988 clr.w */
    a0 = r->a[4] + 0x0034u;
    r->a[0] = a0;
    wr32(m, r->a[4] + 0x0020u, a0);
    wr16(m, r->a[4] + 0x0044u, 0u);

tail:
    /* 0x15498C jsr $14f2e0 ; 0x154992 jmp $3aac.l (0x3AAC pops the entry's
     * return address itself, so nothing is pushed for the tail jump). */
    push_long(m, r, 0x154992u);
    (void)Ea_14F2E0(m, r);
    return Ea_003AAC(m, r);
}
