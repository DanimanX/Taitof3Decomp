/* ROM 0x0C20D6: "is there floor under my target?" probe for the object at A4.
 * Gates on four state fields, computes a probe X (D2 = A4+0xE2 + A4+0xA0, nudged
 * +/-6 when bit 0x2000 of the flag word behind *(A4+0xAE) is set) and the object
 * Y (D3 = A4+0x66), asks 0x0BD8CE for the map band top under (D2, D3+1), checks
 * it against A4+0xEA + A4+0xA4 - 1, then probes 0x0BD546 twice: (D2, band top)
 * must hit the map bit and (D2, A4+0xF4 + A4+0xA4) must land in an object's
 * 0x24/0x2C box (result 2) without hitting the map bit. That box owner must have
 * +4 != 0 and +0x1E < 0, and then the routine answers "below the floor line":
 * D2 = -1 and D3 negated. Every other exit clears D2 (moveq #0 at 0x0C216A) and
 * leaves D0/D1/D3 as they stood. */
#include "ea_auto.h"

/* Flags left by 0x0BD546 at its rts: bpl/ble look only at N and Z, and V is
 * clear on every return path (moveq / ext.w of 0x00FF). */
#define EA_N 1u
#define EA_Z 2u

/* cmp2.w (ea),Dn: C set when the 16-bit value is outside the signed word
 * bounds {lo,hi} at ea/ea+2 (a value equal to a bound counts as inside). */
static int cmp2_w_out(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea), hi = (int16_t)rd16(m, ea + 2u);
    int16_t s = (int16_t)v;

    return (lo <= hi) ? !(s >= lo && s <= hi) : !(s > hi || s < lo);
}

/* ROM 0x0BD546 (not translated elsewhere): probe (D0.w,D1.w).
 *
 *   0BD546  movem.w d0-d1,-(a7) ; bsr 0BD516 ; movem.w (a7)+,d0-d1
 *   0BD550  bne 0BD59C            -- 0BD516 saw floor: rts, N set, D0/D1 restored
 *   0BD552  tst.w $41B818 ; bmi 0BD59A (moveq #0)
 *   0BD55A  movem.l d2/a1,-(a7) ; walk the 0x41B81C object table
 *   0BD56C  cmp2 {0x34,0x3C} inside -> moveq #1
 *   0BD582  tst.l $24(a0) ; cmp2 {0x24,0x2C} inside -> moveq #2
 *   0BD592  dbra d2,0BD56A ; movem.l (a7)+,d2/a1 ; moveq #0
 *
 * A0 ends on the object record whose box matched (the loop's movea.l (a1)+,a0),
 * not on the box itself. */
static int ea_0BD546(const f3mem_t *m, f3regs_t *r, unsigned *flags)
{
    uint32_t sp = r->a[7];
    uint32_t d2 = r->d[2], a1 = r->a[1];
    uint16_t cnt;
    int hit;

    /* 0x0BD546 movem.w d0-d1,-(a7): D0.w at SP-4, D1.w at SP-2 */
    r->a[7] = sp - 4u;
    wr16(m, sp - 4u, (uint16_t)r->d[0]);
    wr16(m, sp - 2u, (uint16_t)r->d[1]);

    /* 0x0BD54A bsr.b 0x0BD516 */
    push_long(m, r, 0x0BD54Cu);
    if (Ea_0BD516(m, r) < 0)
        return -1;
    hit = (r->d[0] & 0xFFFFu) != 0u;

    /* 0x0BD54C movem.w (a7)+,d0-d1: each word is sign-extended */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, sp - 4u);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, sp - 2u);
    r->a[7] = sp;

    /* 0x0BD550 bne.b 0x0BD59C: 0x0BD516 left N set (0x00FF extended) */
    if (hit) {
        *flags = EA_N;
        return 0;
    }

    /* 0x0BD552 tst.w $41B818.l ; 0x0BD558 bmi.b 0x0BD59A */
    cnt = rd16(m, 0x41B818u);
    if ((int16_t)cnt < 0) {
        r->d[0] = 0u;                              /* 0x0BD59A moveq #$0,d0 */
        *flags = EA_Z;
        return 0;
    }

    /* 0x0BD55A movem.l d2/a1,-(a7) */
    r->a[7] = sp - 8u;
    wr32(m, sp - 8u, d2);
    wr32(m, sp - 4u, a1);

    /* 0x0BD55E move.w $41B818.l,d2 ; 0x0BD564 lea.l $41B81C.l,a1 */
    d2 = set_word(d2, cnt);
    a1 = 0x41B81Cu;

    for (;;) {
        /* 0x0BD56A movea.l (a1)+,a0 */
        r->a[0] = rd32(m, a1);
        a1 += 4u;

        /* 0x0BD56C cmp2.w $34(a0),d0 ; 0x0BD572 bcs.b 0x0BD57C
         * 0x0BD574 cmp2.w $3c(a0),d1 ; 0x0BD57A bcc.b 0x0BD5A6 */
        if (!cmp2_w_out(m, r->a[0] + 0x0034u, (uint16_t)r->d[0]) &&
            !cmp2_w_out(m, r->a[0] + 0x003Cu, (uint16_t)r->d[1])) {
            /* 0x0BD5A6 movem.l (a7)+,d2/a1 ; 0x0BD5AA moveq #$1,d0 */
            r->d[2] = rd32(m, sp - 8u);
            r->a[1] = rd32(m, sp - 4u);
            r->d[0] = 1u;
            r->a[7] = sp;
            *flags = 0u;
            return 0;
        }

        /* 0x0BD57C tst.l $24(a0) ; 0x0BD580 beq.b 0x0BD592 */
        if (rd32(m, r->a[0] + 0x0024u) != 0u) {
            /* 0x0BD582 cmp2.w $24(a0),d0 ; 0x0BD588 bcs.b 0x0BD592
             * 0x0BD58A cmp2.w $2c(a0),d1 ; 0x0BD590 bcc.b 0x0BD59E */
            if (!cmp2_w_out(m, r->a[0] + 0x0024u, (uint16_t)r->d[0]) &&
                !cmp2_w_out(m, r->a[0] + 0x002Cu, (uint16_t)r->d[1])) {
                /* 0x0BD59E movem.l (a7)+,d2/a1 ; 0x0BD5A2 moveq #$2,d0 */
                r->d[2] = rd32(m, sp - 8u);
                r->a[1] = rd32(m, sp - 4u);
                r->d[0] = 2u;
                r->a[7] = sp;
                *flags = 0u;
                return 0;
            }
        }

        /* 0x0BD592 dbra d2,0x0BD56A: only the low word counts down */
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 - 1u));
        if ((uint16_t)d2 == 0xFFFFu)
            break;
    }

    /* 0x0BD596 movem.l (a7)+,d2/a1 ; 0x0BD59A moveq #$0,d0 */
    r->d[2] = rd32(m, sp - 8u);
    r->a[1] = rd32(m, sp - 4u);
    r->d[0] = 0u;
    r->a[7] = sp;
    *flags = EA_Z;
    return 0;
}

int Ea_0C20D6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    unsigned flags = 0u;

    /* 0x0C20D6 tst.l $9c(a4) ; 0x0C20DA beq.w 0x0C216A */
    if (rd32(m, a4 + 0x009Cu) == 0u)
        goto ret_zero;
    /* 0x0C20DE tst.w $86(a4) ; 0x0C20E2 bmi.w 0x0C216A */
    if ((int16_t)rd16(m, a4 + 0x0086u) < 0)
        goto ret_zero;
    /* 0x0C20E6 tst.l $42(a4) ; 0x0C20EA ble.b 0x0C216A */
    if ((int32_t)rd32(m, a4 + 0x0042u) <= 0)
        goto ret_zero;
    /* 0x0C20EC tst.w $46(a4) ; 0x0C20F0 bne.b 0x0C216A */
    if (rd16(m, a4 + 0x0046u) != 0u)
        goto ret_zero;

    /* 0x0C20F2 move.w $e2(a4),d2 ; 0x0C20F6 add.w $a0(a4),d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)(rd16(m, a4 + 0x00E2u) +
                                           rd16(m, a4 + 0x00A0u)));
    /* 0x0C20FA move.w $66(a4),d3 */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x0066u));

    /* 0x0C20FE move.l ([$ae,a4],$c),d0: the long at A4+0xAE is a pointer and
     * the flag word is its +0xC (word base displacement, outer displacement
     * 0x000C; the index field is not applied -- the capture's F-scenarios put
     * the 0x2000 flag at exactly this address and saw the +/-6 nudge fire). */
    r->d[0] = rd32(m, rd32(m, a4 + 0x00AEu) + 0x000Cu);
    /* 0x0C2106 andi.l #$2000,d0 ; 0x0C210C beq.b 0x0C211A */
    r->d[0] &= 0x00002000u;
    if (r->d[0] != 0u) {
        /* 0x0C210E tst.w $6a(a4) ; 0x0C2112 bne.b 0x0C2118 */
        if (rd16(m, a4 + 0x006Au) == 0u)
            r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - 6u)); /* 0x0C2114 */
        else
            r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 6u)); /* 0x0C2118 */
    }

    /* 0x0C211A move.w d3,d1 ; 0x0C211E addq.w #$1,d1 ; 0x0C211C move.w d2,d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[3] + 1u));
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]);

    /* 0x0C2120 jsr 0x0BD8CE: D0.w = map band top under (D2, D3+1) */
    push_long(m, r, 0x0C2126u);
    if (Ea_0BD8CE(m, r) < 0)
        return -1;

    /* 0x0C2126 move.w $ea(a4),d1 ; 0x0C212A add.w $a4(a4),d1 ; 0x0C212E subq.w #$1,d1
     * 0x0C2130 cmp.w d0,d1 ; 0x0C2132 bgt.b 0x0C216A (signed D1 > D0) */
    r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x00EAu) +
                                           rd16(m, a4 + 0x00A4u) - 1u));
    if ((int16_t)(uint16_t)r->d[1] > (int16_t)(uint16_t)r->d[0])
        goto ret_zero;

    /* 0x0C2134 sub.w d0,d3 ; 0x0C2136 move.w d0,d1 ; 0x0C2138 move.w d2,d0 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] - (uint16_t)r->d[0]));
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]);

    /* 0x0C213A jsr 0x0BD546 ; 0x0C2140 bpl.b 0x0C216A */
    push_long(m, r, 0x0C2140u);
    if (ea_0BD546(m, r, &flags) < 0)
        return -1;
    if (!(flags & EA_N))
        goto ret_zero;

    /* 0x0C2142 move.w $f4(a4),d1 ; 0x0C2146 add.w $a4(a4),d1 ; 0x0C214A move.w d2,d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x00F4u) +
                                           rd16(m, a4 + 0x00A4u)));
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]);

    /* 0x0C214C jsr 0x0BD546 ; 0x0C2152 ble.b 0x0C216A */
    push_long(m, r, 0x0C2152u);
    if (ea_0BD546(m, r, &flags) < 0)
        return -1;
    if (flags & (EA_N | EA_Z))
        goto ret_zero;

    /* 0x0C2154 subq.w #$2,d0 ; 0x0C2156 bne.b 0x0C216A: only box 0x24 counts */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 2u));
    if ((uint16_t)r->d[0] != 0u)
        goto ret_zero;
    /* 0x0C2158 tst.w $4(a0) ; 0x0C215C beq.b 0x0C216A */
    if (rd16(m, r->a[0] + 4u) == 0u)
        goto ret_zero;
    /* 0x0C215E tst.w $1e(a0) ; 0x0C2162 bge.b 0x0C216A */
    if ((int16_t)rd16(m, r->a[0] + 0x001Eu) >= 0)
        goto ret_zero;

    /* 0x0C2164 neg.w d3 ; 0x0C2166 moveq #$ff,d2 ; 0x0C2168 rts */
    r->d[3] = set_word(r->d[3], (uint16_t)(0u - (uint16_t)r->d[3]));
    r->d[2] = 0xFFFFFFFFu;
    r->sr = (uint16_t)((r->sr & ~0x000Fu) | 0x0008u);
    r->a[7] = sp + 4u;
    return 0;

ret_zero:
    /* 0x0C216A moveq #$0,d2 ; 0x0C216C rts */
    r->d[2] = 0u;
    r->sr = (uint16_t)((r->sr & ~0x000Fu) | 0x0004u);
    r->a[7] = sp + 4u;
    return 0;
}
