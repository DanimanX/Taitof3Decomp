/* ROM 0x0A8912: one step of a "walk along the block edge" task. D7 = 0x18 is
 * the step size; the body at 0x0A897E probes the map cell in front of the
 * object and, when the edge is at least 8 units wide, snaps the object's X
 * (A4+0x46) to the edge plus/minus the step, then tail-jumps to 0x3FDE:
 *
 *   0A8912  D7 = 0x18 ; bra 0x0A897E
 *   0A897E  D0 = D1 = 0
 *   0A8982  tst.w $AC(A4) ; bne 0A898E
 *   0A8982  bne 0A898E: ac != 0 -> jsr $4540, ac == 0 -> 0A8988 jsr $4512
 *           (D0.w = edge width). Note the later direction test uses the
 *           opposite arm, as the ROM's duplicated body does.
 *   0A8992  cmpi.w #8,D0 ; blt 0A897A                     (too narrow: skip)
 *   0A8998  jsr $4466                                     (refresh the box words)
 *   0A899C  D0 = (A4+0x64).l ; 0A89A0 if ac: neg.l D0
 *   0A89A8  (A4+0x46).l += D0                             (advance X)
 *   0A89AC  D0.w = (A4+0x46).w
 *   0A89B0  tst.w $AC(A4) ; bne 0A8968 ; bra 0A8950
 *   0A8968  tst.w $C6(A4) ; bge 0A897A                    (ac != 0 arm)
 *   0A896E  D0 += D7 ; D0 -= $C2(A4) ; ble 0A897A
 *   0A8976  (A4+0x46) -= D0
 *   0A8950  tst.w $C4(A4) ; bge 0A897A                    (ac == 0 arm)
 *   0A8956  D7 = -D7 ; D0 += D7 ; D0 -= $C0(A4) ; bge 0A897A
 *   0A8960  D0 = -D0 ; (A4+0x46) += D0
 *   0A897A  jmp $3FDE
 *
 * The capture stops at the jmp (0x0A897A), so this translation ends there
 * too. 0x4466 and its two box probes 0x456E / 0x4590 are written below as
 * static helpers because they are not translated anywhere yet. */
#include "ea_auto.h"

/* ROM 0x00456E: push (x, y-0x28, y-2) and ask 0x0BDB38 for the cell's top
 * edge; returns D0.w = x and A0 = (y-0x28)<<16 | (y-2) from the same words. */
static void h_456e(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0 = rd16(m, a4 + 0x0046u);          /* 0x00456E */
    uint16_t d1 = rd16(m, a4 + 0x004Au);          /* 0x004572 */
    uint16_t d2 = d1;                             /* 0x004576 move.w d1,d2 */
    uint32_t sp = r->a[7];

    d1 = (uint16_t)(d1 - 0x0028u);                /* 0x004578 subi.w #$28 */
    d2 = (uint16_t)(d2 - 2u);                     /* 0x00457C subq.w #2 */

    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);
    r->d[2] = set_word(r->d[2], d2);
    push_word(m, r, d2);                          /* 0x00457E */
    push_word(m, r, d1);                          /* 0x004580 */
    push_word(m, r, d0);                          /* 0x004582 */
    push_long(m, r, 0x00458Au);                   /* 0x004584 jsr $bdb38 */
    Ea_0BDB38(m, r);

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[7]);   /* 0x00458A */
    r->a[0] = rd32(m, r->a[7] + 2u);                        /* 0x00458C */
    r->a[7] = sp + 4u;                                      /* 0x00458E rts */
}

/* ROM 0x004590: the same probe through 0x0BDD0E (the cell's bottom edge). */
static void h_4590(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0 = rd16(m, a4 + 0x0046u);          /* 0x004590 */
    uint16_t d1 = rd16(m, a4 + 0x004Au);          /* 0x004594 */
    uint16_t d2 = d1;                             /* 0x004598 move.w d1,d2 */
    uint32_t sp = r->a[7];

    d1 = (uint16_t)(d1 - 0x0028u);
    d2 = (uint16_t)(d2 - 2u);

    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);
    r->d[2] = set_word(r->d[2], d2);
    push_word(m, r, d2);                          /* 0x0045A0 */
    push_word(m, r, d1);                          /* 0x0045A2 */
    push_word(m, r, d0);                          /* 0x0045A4 */
    push_long(m, r, 0x0045ACu);                   /* 0x0045A6 jsr $bdd0e */
    Ea_0BDD0E(m, r);

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[7]);   /* 0x0045AC */
    r->a[0] = rd32(m, r->a[7] + 2u);                        /* 0x0045AE */
    r->a[7] = sp + 4u;                                      /* 0x0045B0 rts */
}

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
    push_long(m, r, 0x000044B8u);
    h_456e(m, r);                                 /* 0x0044B4 bsr $456e */
    if ((int16_t)(uint16_t)r->d[0] > (int16_t)rd16(m, a4 + 0x00C0u)) /* 0x0044B8 */
        wr16(m, a4 + 0x00C0u, (uint16_t)r->d[0]);
    push_long(m, r, 0x000044C6u);
    h_4590(m, r);                                 /* 0x0044C2 bsr $4590 */
    if ((int16_t)(uint16_t)r->d[0] < (int16_t)rd16(m, a4 + 0x00C2u)) /* 0x0044C6 */
        wr16(m, a4 + 0x00C2u, (uint16_t)r->d[0]);

    r->d[0] = rd32(m, r->a[7]);                   /* 0x0044D0 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                /* 0x0044D4 rts */
}

int Ea_0A8912(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d7;
    uint32_t d0;
    uint16_t ac = rd16(m, a4 + 0x00ACu);
    int16_t v;

    d7 = set_word(r->d[7], 0x0018u);              /* 0x0A8912 move.w #$18,d7 */
    r->d[7] = d7;

    r->d[0] = 0u;                                 /* 0x0A897E moveq #0,d0 */
    r->d[1] = 0u;                                 /* 0x0A8980 moveq #0,d1 */

    if (ac != 0u) {                               /* 0x0A8982 tst.w ; bne 0A898E */
        push_long(m, r, 0x0A8992u);               /* 0x0A898E jsr $4540 */
        Ea_004540(m, r);
    } else {
        push_long(m, r, 0x0A8992u);               /* 0x0A8988 jsr $4512 */
        Ea_004512(m, r);
    }

    if ((int16_t)(uint16_t)r->d[0] < 8)           /* 0x0A8992 cmpi.w #8 ; blt */
        goto yield;                                 /* 0x0A897A jmp $3FDE */

    push_long(m, r, 0x0A899Cu);                   /* 0x0A8998 jsr $4466 */
    h_4466(m, r);

    r->d[0] = rd32(m, a4 + 0x0064u);              /* 0x0A899C move.l $64(a4),d0 */
    if (rd16(m, a4 + 0x00ACu) != 0u)              /* 0x0A89A0 */
        r->d[0] = (uint32_t)0u - r->d[0];         /* 0x0A89A6 neg.l d0 */
    wr32(m, a4 + 0x0046u, rd32(m, a4 + 0x0046u) + r->d[0]);  /* 0x0A89A8 */

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0046u));      /* 0x0A89AC */

    if (rd16(m, a4 + 0x00ACu) == 0u)              /* 0x0A89B0 bne 0A8968 */
        goto c4_arm;                              /* 0x0A89B6 bra 0A8950 */

    /* 0x0A8968: the ac != 0 arm, against the bottom edge word +0xC6 */
    v = (int16_t)rd16(m, a4 + 0x00C6u);
    if (v >= 0)                                   /* 0x0A8968 bge 0A897A */
        goto yield;
    d0 = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[7]));  /* 0x0A896E */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a4 + 0x00C2u)));        /* 0x0A8970 */
    r->d[0] = d0;
    if ((int16_t)(uint16_t)d0 <= 0)               /* 0x0A8974 ble 0A897A */
        goto yield;
    wr16(m, a4 + 0x0046u, (uint16_t)(rd16(m, a4 + 0x0046u) - (uint16_t)d0));    /* 0x0A8976 */
    goto yield;

c4_arm:
    /* 0x0A8950: the ac == 0 arm, against the top edge word +0xC4 */
    v = (int16_t)rd16(m, a4 + 0x00C4u);
    if (v >= 0)                                   /* 0x0A8950 bge 0A897A */
        goto yield;
    r->d[7] = set_word(r->d[7], (uint16_t)(0u - (uint16_t)r->d[7]));            /* 0x0A8956 */
    d0 = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[7]));  /* 0x0A8958 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a4 + 0x00C0u)));        /* 0x0A895A */
    r->d[0] = d0;
    if ((int16_t)(uint16_t)d0 >= 0)               /* 0x0A895E bge 0A897A */
        goto yield;
    d0 = set_word(d0, (uint16_t)(0u - (uint16_t)d0));                           /* 0x0A8960 */
    r->d[0] = d0;
    wr16(m, a4 + 0x0046u, (uint16_t)(rd16(m, a4 + 0x0046u) + (uint16_t)d0));    /* 0x0A8962 */
    goto yield;                                     /* 0x0A897A jmp $3FDE */
yield:
    r->pc = 0x00003FDEu;                          /* 0x0A897A jmp $3fde: the host goes on there */
    return 0;
}
