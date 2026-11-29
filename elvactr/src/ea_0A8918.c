/* ROM 0x0A8918: one step of the "walk along the block edge" task for the other
 * facing state: probe the edge width (A4+0xAC picks 0x04512 vs 0x04540), and
 * when the edge is at least 8 units wide refresh the ground box (0x04466),
 * advance X (A4+0x46) by the step length A4+0x64 (negated when A4+0xAC != 0)
 * and then clamp the advance against the probed top edge (+0xC4/+0xC0) when
 * A4+0xAC != 0, or against the bottom edge (+0xC6/+0xC2) when it is 0.
 *
 *   0A8918  D0 = D1 = 0
 *   0A891C  tst.w $AC(A4) ; beq 0A8928
 *   0A8922  jsr $4512            (ac != 0)     0A8928  jsr $4540   (ac == 0)
 *   0A892C  cmpi.w #8,D0 ; blt 0A897A           (too narrow: skip)
 *   0A8932  jsr $4466                            (refresh the box words)
 *   0A8936  D0 = (A4+0x64).l ; 0A8940 if ac: neg.l D0
 *   0A8942  (A4+0x46).l += D0
 *   0A8946  D0.w = (A4+0x46).w
 *   0A894A  tst.w $AC(A4) ; beq 0A8968
 *   0A8950  tst.w $C4(A4) ; bge 0A897A          (ac != 0 arm)
 *   0A8956  D7 = -D7 ; D0 += D7 ; D0 -= $C0(A4) ; bge 0A897A
 *   0A8960  D0 = -D0 ; (A4+0x46) += D0
 *   0A8968  tst.w $C6(A4) ; bge 0A897A          (ac == 0 arm)
 *   0A896E  D0 += D7 ; D0 -= $C2(A4) ; ble 0A897A
 *   0A8976  (A4+0x46) -= D0
 *   0A897A  jmp $3FDE
 *
 * The jmp is a tail dispatch: 0x03FDE = jmp ([$14,a4]), and the trampoline
 * 0x03FE4 forwards to ([$18,a4]). It pushes no return address, so the handler's
 * rts pops ours; the capture runs through it (it queues the draw record into
 * A5+0x1D08), so this translation does too.
 * 0x04466 is written below as a static helper (it is not translated); its
 * sub-callees 0x0456E / 0x04590 / 0x0BD9F2 are already in ea_auto.h. */
#include "ea_auto.h"

/* ROM 0x004466: refresh the map box words of the object at (A4+0x46, A4+0x4A-8)
 * through 0x0BD9F2 (D0 = the cell height word, A0 = its 4-word record), keep the
 * widest/tallest extents in +0xC0/+0xC2 and nudge +0x4A by one map row. */
static void h_4466(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0, d1;

    d0 = rd16(m, a4 + 0x0046u);                   /* 0x004466 */
    d1 = rd16(m, a4 + 0x004Au);                   /* 0x00446A */
    d0 = (uint16_t)(d0 + 0x0000u);                /* 0x00446E addi.w #$0 */
    d1 = (uint16_t)(d1 + 0xFFF8u);                /* 0x004472 addi.w #$fff8 */
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);
    push_long(m, r, 0x00447Cu);                   /* 0x004476 jsr $bd9f2 */
    Ea_0BD9F2(m, r);

    wr16(m, a4 + 0x00BEu, (uint16_t)r->d[0]);     /* 0x00447C */
    wr16(m, a4 + 0x00C0u, rd16(m, r->a[0]));      /* 0x004480 */
    wr16(m, a4 + 0x00C2u, rd16(m, r->a[0] + 2u)); /* 0x004484 */
    wr16(m, a4 + 0x00C4u, rd16(m, r->a[0] + 4u)); /* 0x00448A */
    wr16(m, a4 + 0x00C6u, rd16(m, r->a[0] + 6u)); /* 0x004490 */

    if ((uint16_t)r->d[0] != rd16(m, a4 + 0x004Au)) {          /* 0x004496 */
        if ((int16_t)(uint16_t)r->d[0] < (int16_t)rd16(m, a4 + 0x004Au))
            wr32(m, a4 + 0x004Au, rd32(m, a4 + 0x004Au) - 0x00010000u); /* 0x0044A8 */
        else
            wr32(m, a4 + 0x004Au, rd32(m, a4 + 0x004Au) + 0x00018000u); /* 0x00449E */
    }

    push_long(m, r, r->d[0]);                     /* 0x0044B0 movem.l d0,-(a7) */
    push_long(m, r, 0x0044B8u);                   /* 0x0044B4 bsr.w $456e */
    Ea_00456E(m, r);
    if ((int16_t)(uint16_t)r->d[0] > (int16_t)rd16(m, a4 + 0x00C0u)) /* 0x0044B8 */
        wr16(m, a4 + 0x00C0u, (uint16_t)r->d[0]);
    push_long(m, r, 0x0044C6u);                   /* 0x0044C2 bsr.w $4590 */
    Ea_004590(m, r);
    if ((int16_t)(uint16_t)r->d[0] < (int16_t)rd16(m, a4 + 0x00C2u)) /* 0x0044C6 */
        wr16(m, a4 + 0x00C2u, (uint16_t)r->d[0]);

    r->d[0] = rd32(m, r->a[7]);                   /* 0x0044D0 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                /* 0x0044D4 rts */
}

int Ea_0A8918(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;

    r->d[0] = 0u;                                 /* 0x0A8918 moveq #0,d0 */
    r->d[1] = 0u;                                 /* 0x0A891A moveq #0,d1 */

    /* 0x0A891C tst.w $ac(a4) ; 0x0A8920 beq 0x0A8928 (ac == 0 -> 0x04540) */
    if (rd16(m, a4 + 0x00ACu) == 0u) {
        push_long(m, r, 0x0A892Cu);               /* 0x0A8928 jsr $4540 */
        Ea_004540(m, r);
    } else {
        push_long(m, r, 0x0A8926u);               /* 0x0A8922 jsr $4512 */
        Ea_004512(m, r);
    }

    if ((int16_t)(uint16_t)r->d[0] < 8)           /* 0x0A892C cmpi.w #8 ; blt */
        goto dispatch;                            /* 0x0A897A jmp $3FDE */

    push_long(m, r, 0x0A8936u);                   /* 0x0A8932 jsr $4466 */
    h_4466(m, r);

    r->d[0] = rd32(m, a4 + 0x0064u);              /* 0x0A8936 move.l $64(a4),d0 */
    if (rd16(m, a4 + 0x00ACu) != 0u)              /* 0x0A893A tst.w ; beq */
        r->d[0] = 0u - r->d[0];                   /* 0x0A8940 neg.l d0 */
    wr32(m, a4 + 0x0046u, rd32(m, a4 + 0x0046u) + r->d[0]);  /* 0x0A8942 */

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0046u));      /* 0x0A8946 */

    if (rd16(m, a4 + 0x00ACu) == 0u)              /* 0x0A894A beq 0x0A8968 */
        goto c6_arm;

    /* 0x0A8950: the ac != 0 arm, against the top edge word +0xC4 */
    if ((int16_t)rd16(m, a4 + 0x00C4u) >= 0)      /* 0x0A8950 bge 0x0A897A */
        goto dispatch;
    r->d[7] = set_word(r->d[7], (uint16_t)(0u - (uint16_t)r->d[7]));            /* 0x0A8956 */
    d0 = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[7]));  /* 0x0A8958 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a4 + 0x00C0u)));        /* 0x0A895A */
    r->d[0] = d0;
    if ((int16_t)(uint16_t)d0 >= 0)               /* 0x0A895E bge 0x0A897A */
        goto dispatch;
    d0 = set_word(d0, (uint16_t)(0u - (uint16_t)d0));                           /* 0x0A8960 */
    r->d[0] = d0;
    wr16(m, a4 + 0x0046u, (uint16_t)(rd16(m, a4 + 0x0046u) + (uint16_t)d0));    /* 0x0A8962 */
    goto dispatch;                                /* 0x0A8966 bra 0x0A897A */

c6_arm:
    /* 0x0A8968: the ac == 0 arm, against the bottom edge word +0xC6 */
    if ((int16_t)rd16(m, a4 + 0x00C6u) >= 0)      /* 0x0A8968 bge 0x0A897A */
        goto dispatch;
    d0 = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[7]));  /* 0x0A896E */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a4 + 0x00C2u)));        /* 0x0A8970 */
    r->d[0] = d0;
    if ((int16_t)(uint16_t)d0 <= 0)               /* 0x0A8974 ble 0x0A897A */
        goto dispatch;
    wr16(m, a4 + 0x0046u, (uint16_t)(rd16(m, a4 + 0x0046u) - (uint16_t)d0));    /* 0x0A8976 */

dispatch:
    /* 0x0A897A jmp $3fde.w: 0x03FDE is jmp ([$14,a4]) and the 0x03FE4
     * trampoline forwards to jmp ([$18,a4]); a tail jump pushes no return
     * address, so the handler's rts pops our caller's. */
    {
        uint32_t target = rd32(m, a4 + 0x0014u);
        unsigned hop;

        for (hop = 0u; hop < 4u && target == 0x00003FE4u; ++hop)
            target = rd32(m, a4 + 0x0018u);
        if (target != 0x000A8BA4u)
            return -1;                            /* handler not decompiled */
        return Ea_0A8BA4(m, r);
    }
}
