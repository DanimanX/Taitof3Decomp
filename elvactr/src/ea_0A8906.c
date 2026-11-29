/* ROM 0x0A8906: one step of the "walk along the block edge" object task — the
 * twin entry of 0x0A8912. D7 = 0x18 is the step size. The shared body at
 * 0x0A897E probes the map cell in front of the object; when the edge is at
 * least 8 units wide it refreshes the ground box (0x04466), snaps X (A4+0x46)
 * to the edge plus/minus the step, and ends at the 0x3FDE tail dispatch:
 *
 *   0A8906  move.w #$18,d7 ; bra 0A897E
 *   0A897E  D0 = D1 = 0 ; tst.w $AC(A4) ; bne 0A898E
 *           ac == 0 -> 0A8988 jsr $4512, else 0A898E jsr $4540 (D0.w = width)
 *   0A8992  cmpi.w #8,D0 ; blt 0A897A                    (too narrow: skip)
 *   0A8998  jsr $4466                                    (refresh the box words)
 *   0A899C  D0 = (A4+0x64).l ; 0A89A0 if ac: neg.l D0
 *   0A89A8  (A4+0x46).l += D0                           (advance X)
 *   0A89AC  D0.w = (A4+0x46).w
 *   0A89B0  tst.w $AC(A4) ; bne 0A8968 ; bra 0A8950
 *   0A8968  tst.w $C6(A4) ; bge 0A897A                   (ac != 0 arm)
 *   0A896E  D0 += D7 ; D0 -= $C2(A4) ; ble 0A897A
 *   0A8976  (A4+0x46) -= D0
 *   0A8950  tst.w $C4(A4) ; bge 0A897A                   (ac == 0 arm)
 *   0A8956  D7 = -D7 ; D0 += D7 ; D0 -= $C0(A4) ; bge 0A897A
 *   0A8960  D0 = -D0 ; (A4+0x46) += D0
 *   0A897A  jmp $3FDE
 *
 * 0x04466 is not translated: it is the static helper below. 0x04512, 0x04540,
 * 0x0456E, 0x04590 and 0x0BD9F2 are already in ea_auto.h. */
#include "ea_auto.h"

/* 0x003FDE: the object's handler-slot dispatch (0x3FE4 hops through A4+0x18).
 * A tail jump pushes no return address, so the callee's rts pops ours. */
static int tail_3fde(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t target = rd32(m, a4 + 0x0014u);       /* 0x003FDE jmp ([$14,a4]) */

    if (target == 0x00003FE4u)                     /* 0x003FE4 jmp ([$18,a4]) */
        target = rd32(m, a4 + 0x0018u);

    switch (target) {
    case 0x00003FF0u: return Ea_003FF0(m, r);      /* clr.l (a4) ; rts */
    case 0x000A8BA4u: return Ea_0A8BA4(m, r);      /* script 0x0A92CA step */
    default: return -1;                            /* handler not decompiled */
    }
}

/* ROM 0x004466: refresh the actor's ground box. Probe the cell at
 * (A4+0x46, A4+0x4A-8) through 0x0BD9F2, store the height word at A4+0xBE and
 * the record's four words at A4+0xC0..0xC6, walk A4+0x4A by +0x18000 /
 * -0x10000 (long) towards the probed surface, then widen the A4+0xC0 /
 * A4+0xC2 limits with the 0x0456E / 0x04590 answers. */
static void h_4466(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint16_t d0, d1;

    d0 = rd16(m, a4 + 0x0046u);                    /* 0x004466 move.w $46(a4),d0 */
    d1 = rd16(m, a4 + 0x004Au);                    /* 0x00446A move.w $4a(a4),d1 */
    d0 = (uint16_t)(d0 + 0x0000u);                 /* 0x00446E addi.w #$0,d0 */
    d1 = (uint16_t)(d1 - 8u);                      /* 0x004472 addi.w #$fff8,d1 */
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);

    push_long(m, r, 0x00447Cu);                    /* 0x004476 jsr $bd9f2.l */
    Ea_0BD9F2(m, r);

    wr16(m, a4 + 0x00BEu, (uint16_t)r->d[0]);      /* 0x00447C move.w d0,$be(a4) */
    wr16(m, a4 + 0x00C0u, rd16(m, r->a[0]));       /* 0x004480 move.w (a0),$c0(a4) */
    wr16(m, a4 + 0x00C2u, rd16(m, r->a[0] + 2u));  /* 0x004484 */
    wr16(m, a4 + 0x00C4u, rd16(m, r->a[0] + 4u));  /* 0x00448A */
    wr16(m, a4 + 0x00C6u, rd16(m, r->a[0] + 6u));  /* 0x004490 */

    if ((uint16_t)r->d[0] != rd16(m, a4 + 0x004Au)) {           /* 0x004496 cmp.w */
        if ((int16_t)(uint16_t)r->d[0] < (int16_t)rd16(m, a4 + 0x004Au))
            wr32(m, a4 + 0x004Au, rd32(m, a4 + 0x004Au) - 0x00010000u); /* 0x0044A8 */
        else
            wr32(m, a4 + 0x004Au, rd32(m, a4 + 0x004Au) + 0x00018000u); /* 0x00449E */
    }

    push_long(m, r, r->d[0]);                      /* 0x0044B0 movem.l d0,-(a7) */
    push_long(m, r, 0x0044B8u);                    /* 0x0044B4 bsr.w $456e */
    Ea_00456E(m, r);
    if ((int16_t)(uint16_t)r->d[0] > (int16_t)rd16(m, a4 + 0x00C0u)) /* 0x0044B8 ble */
        wr16(m, a4 + 0x00C0u, (uint16_t)r->d[0]);  /* 0x0044BE */

    push_long(m, r, 0x0044C6u);                    /* 0x0044C2 bsr.w $4590 */
    Ea_004590(m, r);
    if ((int16_t)(uint16_t)r->d[0] < (int16_t)rd16(m, a4 + 0x00C2u)) /* 0x0044C6 bge */
        wr16(m, a4 + 0x00C2u, (uint16_t)r->d[0]);  /* 0x0044CC */

    r->d[0] = rd32(m, r->a[7]);                    /* 0x0044D0 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                 /* 0x0044D4 rts */
}

int Ea_0A8906(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t d0;
    uint16_t ac;

    r->d[7] = set_word(r->d[7], 0x0018u);          /* 0x0A8906 move.w #$18,d7 */

    r->d[0] = 0u;                                  /* 0x0A897E moveq #0,d0 */
    r->d[1] = 0u;                                  /* 0x0A8980 moveq #0,d1 */

    ac = rd16(m, a4 + 0x00ACu);                    /* 0x0A8982 tst.w $ac(a4) */
    if (ac == 0u) {
        push_long(m, r, 0x0A898Cu);                /* 0x0A8988 jsr $4512 */
        Ea_004512(m, r);
    } else {
        push_long(m, r, 0x0A8992u);                /* 0x0A898E jsr $4540 */
        Ea_004540(m, r);
    }

    if ((int16_t)(uint16_t)r->d[0] < 8)            /* 0x0A8992 cmpi.w #$8 ; 0x0A8996 blt */
        return tail_3fde(m, r);                    /* 0x0A897A jmp $3fde */

    push_long(m, r, 0x0A899Cu);                    /* 0x0A8998 jsr $4466 */
    h_4466(m, r);

    d0 = rd32(m, a4 + 0x0064u);                    /* 0x0A899C move.l $64(a4),d0 */
    if (ac != 0u)
        d0 = 0u - d0;                              /* 0x0A89A6 neg.l d0 */
    r->d[0] = d0;
    wr32(m, a4 + 0x0046u, rd32(m, a4 + 0x0046u) + d0);   /* 0x0A89A8 add.l d0,$46(a4) */
    r->d[0] = set_word(d0, rd16(m, a4 + 0x0046u));       /* 0x0A89AC move.w $46(a4),d0 */

    ac = rd16(m, a4 + 0x00ACu);                    /* 0x0A89B0 tst.w $ac(a4) */
    if (ac != 0u) {
        /* 0x0A8968: ac != 0 arm, against the bottom edge word A4+0xC6 */
        if ((int16_t)rd16(m, a4 + 0x00C6u) >= 0)   /* 0x0A8968 bge 0A897A */
            return tail_3fde(m, r);
        d0 = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[7])); /* 0x0A896E */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a4 + 0x00C2u)));       /* 0x0A8970 */
        r->d[0] = d0;
        if ((int16_t)(uint16_t)d0 <= 0)            /* 0x0A8974 ble 0A897A */
            return tail_3fde(m, r);
        wr16(m, a4 + 0x0046u, (uint16_t)(rd16(m, a4 + 0x0046u) - (uint16_t)d0));   /* 0x0A8976 */
        return tail_3fde(m, r);                    /* 0x0A897A jmp $3fde */
    }

    /* 0x0A8950: ac == 0 arm, against the top edge word A4+0xC4 */
    if ((int16_t)rd16(m, a4 + 0x00C4u) >= 0)       /* 0x0A8950 bge 0A897A */
        return tail_3fde(m, r);
    r->d[7] = set_word(r->d[7], (uint16_t)(0u - (uint16_t)r->d[7]));               /* 0x0A8956 neg.w d7 */
    d0 = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[7]));     /* 0x0A8958 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a4 + 0x00C0u)));           /* 0x0A895A */
    r->d[0] = d0;
    if ((int16_t)(uint16_t)d0 >= 0)                /* 0x0A895E bge 0A897A */
        return tail_3fde(m, r);
    r->d[0] = set_word(d0, (uint16_t)(0u - (uint16_t)d0));                         /* 0x0A8960 neg.w d0 */
    wr16(m, a4 + 0x0046u, (uint16_t)(rd16(m, a4 + 0x0046u) + (uint16_t)r->d[0]));  /* 0x0A8962 */
    return tail_3fde(m, r);                        /* 0x0A897A jmp $3fde */
}
