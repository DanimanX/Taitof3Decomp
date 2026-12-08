/* ROM 0x04B4F6: pick one of two object slots and aim at it.  If the "double
 * enemy" flag (A5-0x34EF) has bit 1 and bit 0 set, compute the angle/distance
 * from (D0,D1) to both slots at A5-0x34D4 and A5-0x33D4 and keep the nearer of
 * the two; otherwise aim at slot A5-0x34EC (bit1 clear) or A5-0x33EC (bit1 set,
 * bit0 clear) directly.  Returns D0.b = angle, D1.w = distance, A1 = slot. */
#include "gl_auto.h"

int Gl_04B4F6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t d2b = rd8(m, a5 - 0x34EFu);          /* 0x04B4F6 move.b -$34ef(a5), d2 */
    uint32_t a1;

    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;

    /* 0x04B4FA btst.b #$1, d2 ; beq.b $4b552 */
    if ((d2b & 0x02u) == 0u) {
        /* 0x04B552 lea.l -$34ec(a5), a1 */
        a1 = a5 - 0x34ECu;
        /* 0x04B556 movem.l $18(a1), d2-d3 */
        r->d[2] = rd32(m, a1 + 0x18u);
        r->d[3] = rd32(m, a1 + 0x1Cu);
        /* 0x04B55C asr.l #$5, d2 ; 0x04B55E asr.l #$5, d3 */
        r->d[2] = (uint32_t)((int32_t)r->d[2] >> 5);
        r->d[3] = (uint32_t)((int32_t)r->d[3] >> 5);
        /* 0x04B560 add.w $24(a1), d2 ; 0x04B564 add.w $26(a1), d3 */
        r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + rd16(m, a1 + 0x24u)));
        r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + rd16(m, a1 + 0x26u)));
        r->a[1] = a1;
        /* 0x04B568 jmp $a6ea.l (tail call) */
        return Gl_00A6EA(m, r);
    }

    /* 0x04B500 btst.b #$0, d2 ; beq.b $4b56e */
    if ((d2b & 0x01u) == 0u) {
        /* 0x04B56E lea.l -$33ec(a5), a1 */
        a1 = a5 - 0x33ECu;
        /* 0x04B572 movem.l $18(a1), d2-d3 */
        r->d[2] = rd32(m, a1 + 0x18u);
        r->d[3] = rd32(m, a1 + 0x1Cu);
        /* 0x04B578 asr.l #$5, d2 ; 0x04B57A asr.l #$5, d3 */
        r->d[2] = (uint32_t)((int32_t)r->d[2] >> 5);
        r->d[3] = (uint32_t)((int32_t)r->d[3] >> 5);
        /* 0x04B57C add.w $24(a1), d2 ; 0x04B580 add.w $26(a1), d3 */
        r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + rd16(m, a1 + 0x24u)));
        r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + rd16(m, a1 + 0x26u)));
        r->a[1] = a1;
        /* 0x04B584 jmp $a6ea.l (tail call) */
        return Gl_00A6EA(m, r);
    }

    /* 0x04B506 move.w d0, d4 ; 0x04B508 move.w d1, d5 */
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]);
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[1]);
    /* 0x04B50A movem.l -$34d4(a5), d2-d3 */
    r->d[2] = rd32(m, a5 - 0x34D4u);
    r->d[3] = rd32(m, a5 - 0x34D0u);
    /* 0x04B510 asr.l #$5, d2 ; 0x04B512 asr.l #$5, d3 */
    r->d[2] = (uint32_t)((int32_t)r->d[2] >> 5);
    r->d[3] = (uint32_t)((int32_t)r->d[3] >> 5);
    /* 0x04B514 add.w -$34c8(a5), d2 ; 0x04B518 add.w -$34c6(a5), d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + rd16(m, a5 - 0x34C8u)));
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + rd16(m, a5 - 0x34C6u)));
    /* 0x04B51C jsr $a6ea.l */
    push_long(m, r, 0x0004B522u);
    Gl_00A6EA(m, r);

    /* 0x04B522 exg.l d0, d4 ; 0x04B524 exg.l d1, d5 */
    {
        uint32_t t0 = r->d[0];
        r->d[0] = r->d[4];
        r->d[4] = t0;
        t0 = r->d[1];
        r->d[1] = r->d[5];
        r->d[5] = t0;
    }

    /* 0x04B526 movem.l -$33d4(a5), d2-d3 */
    r->d[2] = rd32(m, a5 - 0x33D4u);
    r->d[3] = rd32(m, a5 - 0x33D0u);
    /* 0x04B52C asr.l #$5, d2 ; 0x04B52E asr.l #$5, d3 */
    r->d[2] = (uint32_t)((int32_t)r->d[2] >> 5);
    r->d[3] = (uint32_t)((int32_t)r->d[3] >> 5);
    /* 0x04B530 add.w -$33c8(a5), d2 ; 0x04B534 add.w -$33c6(a5), d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + rd16(m, a5 - 0x33C8u)));
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + rd16(m, a5 - 0x33C6u)));
    /* 0x04B538 jsr $a6ea.l */
    push_long(m, r, 0x0004B53Eu);
    Gl_00A6EA(m, r);

    /* 0x04B53E cmp.w d5, d1 ; 0x04B540 bls.b $4b54c */
    if ((uint16_t)r->d[1] <= (uint16_t)r->d[5]) {
        /* 0x04B54C lea.l -$33ec(a5), a1 */
        r->a[1] = a5 - 0x33ECu;
        r->a[7] += 4u;                                  /* 0x04B550 rts */
        return 0;
    }

    /* 0x04B542 move.b d4, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[4] & 0xFFu);
    /* 0x04B544 move.w d5, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[5]);
    /* 0x04B546 lea.l -$34ec(a5), a1 */
    r->a[1] = a5 - 0x34ECu;
    r->a[7] += 4u;                                      /* 0x04B54A rts */
    return 0;
}
