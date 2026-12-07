/* ROM 0x1589FE: drive the A4 object's contact probe.  A +0x56 timer counts
 * down; while it is still positive only the probe tail runs (0x158A46).  On
 * expiry the object is re-armed (clear +0x64/+0x68, 0x3100 -> +0x90, script
 * 0x14F78E -> +0xC, 0x158F22 -> +0x1C, +0x20 = A4+0x34, +0x44 = 0), its
 * (w+0x46, w+0x4A) position is run through 0x14F550, and then either way the
 * two position words are copied to +0xD8/+0xDC, 0x14F316 is called and the
 * routine tail-jumps to 0x3AAC.
 *
 *   1589FE  subq.w #1,$56(A4) ; tst.w $56(A4) ; bgt.w 0x158A46
 *   158A0A  clr.l $64(A4) ; clr.l $68(A4) ; long 0x3100 -> +0x90
 *   158A1A  long 0x14F78E -> +0xC
 *   158A22  push w($4A,A4) ; push w($46,A4) ; jsr 0x14F550 ; addq.w #4,A7
 *   158A32  long 0x158F22 -> +0x1C ; A0 = A4+0x34 -> +0x20 ; clr.w +0x44
 *   158A46  long($46,A4) -> +0xD8 ; long($4A,A4) -> +0xDC ; jsr 0x14F316
 *   158A58  jmp 0x3AAC
 *
 * The pushes at 0x158A22 are not read by 0x14F550 (it reloads +0x46/+0x4A
 * from A4); they only exist in the caller's frame and are popped right after
 * by addq.w #4,A7. */
#include "ea_auto.h"

/* cmp2.w (ea),Dn: 1 when v lies OUTSIDE the signed inclusive bounds
 * {w[ea], w[ea+2]} (C set, bcs taken), 0 when it lies inside them (bcc). */
static int outside(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea), hi = (int16_t)rd16(m, ea + 2u);

    return (int16_t)v < lo || (int16_t)v > hi;
}

/* ROM 0x0BD546: box test of the probe (D0.w, D1.w) against the rectangle list
 * at 0x41B81C (count in the word at 0x41B818).  A solid map cell (0x0BD516
 * returns 0xFFFF, i.e. Z clear at 0x0BD550) returns at once with the restored
 * D0/D1; otherwise the first entry whose outer box {w+0x34,w+0x36} x
 * {w+0x3C,w+0x3E} holds the probe returns 1, and the first entry with a
 * non-zero long at +0x24 whose inner box {w+0x24,w+0x26} x {w+0x2C,w+0x2E}
 * holds it returns 2; a negative count or an exhausted list returns 0.
 * D0/D1 (movem.w) and D2/A1 (movem.l) are restored; A0 keeps the list entry
 * the loop stopped on (or the 0x0BD516 cell / the caller's A0 on the early
 * exits).
 *
 * Returns 1 when the caller's `ble` after the call is taken - the solid,
 * negative-count and exhausted exits all leave Z or N set - and 0 for the
 * D0 = 1/2 hits (moveq clears both). */
static int sub_BD546(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];
    uint16_t d0w = (uint16_t)r->d[0], d1w = (uint16_t)r->d[1];
    uint16_t d0hi, d2w;
    uint32_t a0, a1;
    int solid;

    /* 0x0BD546 movem.w d0-d1,-(a7) */
    r->a[7] = sp0 - 4u;
    wr16(m, r->a[7] + 0u, d0w);
    wr16(m, r->a[7] + 2u, d1w);

    /* 0x0BD54A bsr.b 0x0BD516 */
    push_long(m, r, 0x000BD54Cu);
    Ea_0BD516(m, r);
    d0hi = (uint16_t)(r->d[0] >> 16);
    solid = (uint16_t)r->d[0] != 0u;                   /* ext.w left 0xFFFF */

    /* 0x0BD54C movem.w (a7)+,d0-d1: only the low words come back */
    d0w = rd16(m, r->a[7] + 0u);
    d1w = rd16(m, r->a[7] + 2u);
    r->d[0] = (uint32_t)(int32_t)(int16_t)d0w;
    r->d[1] = (uint32_t)(int32_t)(int16_t)(uint16_t)(d1w);
    r->a[7] += 4u;

    /* 0x0BD550 bne.b 0x0BD59C: solid cell, bare rts (N=1 from ext.w) */
    if (solid) {
        r->a[7] += 4u;
        return 1;
    }

    /* 0x0BD552 tst.w $41B818 ; 0x0BD558 bmi.b 0x0BD59A */
    if ((int16_t)rd16(m, 0x0041B818u) < 0) {
        r->d[0] = 0u;                                  /* 0x0BD59A moveq #0 */
        r->a[7] += 4u;
        return 1;
    }

    /* 0x0BD55A movem.l d2/a1,-(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[2]);
    d2w = rd16(m, 0x0041B818u);                        /* 0x0BD55E move.w */
    a1 = 0x0041B81Cu;                                  /* 0x0BD564 lea.l */

    for (;;) {
        a0 = rd32(m, a1);                              /* 0x0BD56A movea.l (a1)+,a0 */
        a1 += 4u;
        r->a[0] = a0;

        /* 0x0BD56C cmp2.w $34(a0),d0 ; 0x0BD572 bcs.b 0x0BD57C */
        if (!outside(m, a0 + 0x0034u, d0w)) {
            /* 0x0BD574 cmp2.w $3C(a0),d1 ; 0x0BD57A bcc.b 0x0BD5A6 */
            if (!outside(m, a0 + 0x003Cu, d1w)) {
                r->d[2] = rd32(m, r->a[7] + 0u);       /* 0x0BD5A6 movem.l (a7)+ */
                r->a[1] = rd32(m, r->a[7] + 4u);
                r->a[7] += 8u;
                r->d[0] = 1u;                          /* 0x0BD5AA moveq #1 */
                r->a[7] += 4u;                         /* 0x0BD5AC rts */
                return 0;
            }
        }

        /* 0x0BD57C tst.l $24(a0) ; 0x0BD580 beq.b 0x0BD592 */
        if (rd32(m, a0 + 0x0024u) != 0u) {
            /* 0x0BD582 cmp2.w $24(a0),d0 ; 0x0BD588 bcs.b 0x0BD592 */
            if (!outside(m, a0 + 0x0024u, d0w)) {
                /* 0x0BD58A cmp2.w $2C(a0),d1 ; 0x0BD590 bcc.b 0x0BD59E */
                if (!outside(m, a0 + 0x002Cu, d1w)) {
                    r->d[2] = rd32(m, r->a[7] + 0u);   /* 0x0BD59E movem.l (a7)+ */
                    r->a[1] = rd32(m, r->a[7] + 4u);
                    r->a[7] += 8u;
                    r->d[0] = 2u;                      /* 0x0BD5A2 moveq #2 */
                    r->a[7] += 4u;                     /* 0x0BD5A4 rts */
                    return 0;
                }
            }
        }

        /* 0x0BD592 dbra d2,0x0BD56A */
        d2w = (uint16_t)(d2w - 1u);
        if (d2w == 0xFFFFu)
            break;
    }

    /* 0x0BD596 movem.l (a7)+,d2/a1 ; 0x0BD59A moveq #0,d0 */
    r->d[2] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[0] = 0u;
    r->a[7] += 4u;                                     /* 0x0BD59C rts */
    return 1;
}

/* ROM 0x14F550: refresh the A4 object's contact block.  Probe the map at
 * (w+0x46, w+0x4A) with 0x0BD9F2, store its key word in +0xBC and the four
 * words it returned through A0 in +0xBE..+0xC4, then box-test
 * (w+0x46, that key) through 0x0BD546 and keep the hit entry in +0xC6, or 0
 * when 0x0BD546 reports solid/none (ble). */
static void sub_14F550(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;

    /* 0x14F550 move.w $4A(A4),D1 ; 0x14F554 move.w $46(A4),D0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x004Au));
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0046u));

    /* 0x14F558 jsr 0x0BD9F2 */
    push_long(m, r, 0x0014F55Eu);
    Ea_0BD9F2(m, r);
    a0 = r->a[0];

    wr16(m, a4 + 0x00BCu, (uint16_t)r->d[0]);          /* 0x14F55E */
    wr16(m, a4 + 0x00BEu, rd16(m, a0 + 0x00u));        /* 0x14F562 */
    wr16(m, a4 + 0x00C0u, rd16(m, a0 + 0x02u));        /* 0x14F566 */
    wr16(m, a4 + 0x00C2u, rd16(m, a0 + 0x04u));        /* 0x14F56C */
    wr16(m, a4 + 0x00C4u, rd16(m, a0 + 0x06u));        /* 0x14F572 */

    /* 0x14F578 move.w D0,D1 ; 0x14F57A move.w $46(A4),D0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0046u));

    /* 0x14F57E jsr 0x0BD546 ; 0x14F584 ble.w 0x14F58E */
    push_long(m, r, 0x0014F584u);
    if (sub_BD546(m, r)) {
        wr32(m, a4 + 0x00C6u, 0u);                     /* 0x14F58E move.l #0 */
    } else {
        wr32(m, a4 + 0x00C6u, r->a[0]);                /* 0x14F588 move.l A0 */
    }
    r->a[7] += 4u;                                     /* 0x14F596 rts */
}

int Ea_1589FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;
    uint16_t n;

    /* 0x1589FE subq.w #1,$56(A4) ; 0x158A02 tst.w ; 0x158A06 bgt.w 0x158A46 */
    n = (uint16_t)(rd16(m, a4 + 0x0056u) - 1u);
    wr16(m, a4 + 0x0056u, n);
    if ((int16_t)n <= 0) {
        /* 0x158A0A clr.l $64(A4) ; 0x158A0E clr.l $68(A4) */
        wr32(m, a4 + 0x0064u, 0u);
        wr32(m, a4 + 0x0068u, 0u);
        wr32(m, a4 + 0x0090u, 0x00003100u);            /* 0x158A12 move.l #0x3100 */
        wr32(m, a4 + 0x000Cu, 0x0014F78Eu);            /* 0x158A1A move.l #0x14F78E */

        /* 0x158A22/0x158A26: two words pushed for the callee's frame */
        push_word(m, r, rd16(m, a4 + 0x004Au));
        push_word(m, r, rd16(m, a4 + 0x0046u));

        /* 0x158A2A jsr 0x14F550 ; 0x158A30 addq.w #4,A7 */
        push_long(m, r, 0x00158A30u);
        sub_14F550(m, r);
        r->a[7] += 4u;

        wr32(m, a4 + 0x001Cu, 0x00158F22u);            /* 0x158A32 move.l #0x158F22 */
        a0 = a4 + 0x0034u;                             /* 0x158A3A lea.l $34(A4),A0 */
        r->a[0] = a0;
        wr32(m, a4 + 0x0020u, r->a[0]);                /* 0x158A3E move.l A0,$20(A4) */
        wr16(m, a4 + 0x0044u, 0u);                     /* 0x158A42 clr.w $44(A4) */
    }

    /* 0x158A46 move.l $46(A4),$D8(A4) */
    wr32(m, a4 + 0x00D8u, rd32(m, a4 + 0x0046u));
    /* 0x158A4C move.l $4A(A4),$DC(A4) */
    wr32(m, a4 + 0x00DCu, rd32(m, a4 + 0x004Au));

    /* 0x158A52 jsr 0x14F316 */
    push_long(m, r, 0x00158A58u);
    if (Ea_14F316(m, r) != 0) return -1;

    /* 0x158A58 jmp 0x3AAC: the tail callee's own rts pops our caller's PC */
    (void)Ea_003AAC(m, r);
    return 0;
}
