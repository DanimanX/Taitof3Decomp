/* ROM 0x01B948: body of the enemy "anger" scan started by 0x01B926 (entered
 * from the 0x01B942 loop head after every dbra, i.e. a mid-body entry of
 * 0x01B926 whose d1/a0/a6 movem frame sits at entry SP). Walks the 16 enemy
 * records from A6 (0x80 apart) looking for the first one that is either hit
 * (+0x3E != 0) or in walk state +0x58 == 4 or < 2; that one lands in A0 and,
 * if a second one matches too, the scan stops early. After a complete pass it
 * calls 0x01B8E2 (angers every matching enemy) when A0 was found. Ends by
 * restoring d1/a0/a6 from the frame and the rts (SP = entry SP + 16).
 * fixed: the mid-body entry now writes the 0x01B8E2 movem.l d1/a6 frame below entry SP and leaves live d1/a6 in the registers.
 */
#include "bb_auto.h"

/* ROM 0x01B8E2: sets the angry flag (bit 4 of +1) and the red colour 0x98 on
 * every live enemy (bit 7 of +0) that is not marked in bit 7 of +3 and is
 * either hit (+0x3E != 0) or still in walk state +0x58 < 2. Saves d1/a6. */
static void h_01B8E2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = 0x408000u, a6 = a5 - 0x3EB8u, d1 = 0xFu;
    uint32_t sp = r->a[7];

    r->a[7] = sp - 8u;                         /* 0x01B8E2 movem.l d1/a6,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->a[6]);
    do {
        /* 0x01B8EE btst.b #7,(a6) ; 0x01B8F2 beq.b 0x1B918 */
        if (!(rd8(m, a6) & 0x80u)) goto next;
        /* 0x01B8F4 btst.b #7,$3(a6) ; 0x01B8FA bne.b 0x1B918 */
        if (rd8(m, a6 + 3) & 0x80u) goto next;
        /* 0x01B8FC cmpi.w #$0,$3e(a6) ; 0x01B902 bne.b 0x1B90C */
        if (rd16(m, a6 + 0x3E) != 0) goto anger;
        /* 0x01B904 cmpi.w #$2,$58(a6) ; 0x01B90A bpl.b 0x1B918 */
        if ((int32_t)(int16_t)(rd16(m, a6 + 0x58) - 2u) >= 0) goto next;
    anger:
        /* 0x01B90C bset.b #$4,$1(a6) */
        wr8(m, a6 + 1, (uint8_t)(rd8(m, a6 + 1) | 0x10u));
        /* 0x01B912 move.b #$98,$e(a6) */
        wr8(m, a6 + 0x0E, 0x98u);
    next:
        /* 0x01B918 adda.w #$80,a6 */
        a6 += 0x80u;
        /* 0x01B91C dbra d1,0x1B8EE */
        d1 = ((d1 - 1u) & 0xFFFFu) | (d1 & 0xFFFF0000u);
    } while ((d1 & 0xFFFFu) != 0xFFFFu);
    r->d[1] = rd32(m, sp - 8u);                /* 0x01B920 movem.l (a7)+,d1/a6 */
    r->a[6] = rd32(m, sp - 4u);
    r->a[7] = sp;                              /* 0x01B924 rts (the caller pops its bsr return) */
}

int Bb_01B948(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6 = r->a[6];
    uint32_t a0 = r->a[0];
    uint32_t d1 = r->d[1];
    int entered = 1;

    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x000Fu;   /* 0x01B93E move.w #$f,d1 */

    for (;;) {
        if (!entered) {
            /* 0x01B942 btst.b #$7,(a6) (loop head of 0x01B926) */
            if (!(rd8(m, a6) & 0x80u)) goto next;
        }
        entered = 0;
        /* 0x01B948 cmpi.w #$0,$3e(a6) ; 0x01B94E bne.b 0x1B960 */
        if (rd16(m, a6 + 0x3E) != 0) goto hit;
        /* 0x01B950 cmpi.w #$4,$58(a6) ; 0x01B956 beq.b 0x1B960 */
        if (rd16(m, a6 + 0x58) == 4u) goto hit;
        /* 0x01B958 cmpi.w #$2,$58(a6) ; 0x01B95E bpl.b 0x1B96A */
        if ((int32_t)(int16_t)(rd16(m, a6 + 0x58) - 2u) >= 0) goto next;
    hit:
        /* 0x01B960 cmpa.l #$0,a0 ; 0x01B966 bne.b 0x1B97E */
        if (a0 != 0u) goto done;
        /* 0x01B968 movea.l a6,a0 */
        a0 = a6;
    next:
        /* 0x01B96A adda.w #$80,a6 */
        a6 += 0x80u;
        /* 0x01B96E dbra d1,0x1B942 */
        d1 = ((d1 - 1u) & 0xFFFFu) | (d1 & 0xFFFF0000u);
        r->d[1] = d1;                          /* 0x01B96E dbra d1 */
        r->a[6] = a6;                          /* live a6 */
        if ((d1 & 0xFFFFu) != 0xFFFFu) continue;
        break;
    }
    /* 0x01B972 cmpa.l #$0,a0 ; 0x01B978 beq.b 0x1B97E */
    if (a0 != 0u) {
        /* 0x01B97A bsr.w $1b8e2 */
        push_long(m, r, 0x01B97Eu);
        h_01B8E2(m, r);
        r->a[7] += 4u;
    }
done:
    /* 0x01B97E movem.l (a7)+,d1/a0/a6 */
    r->d[1] = rd32(m, sp);
    r->a[0] = rd32(m, sp + 4);
    r->a[6] = rd32(m, sp + 8);
    r->a[7] = sp + 0x0Cu;
    /* 0x01B982 rts */
    r->a[7] += 4u;
    return 0;
}
