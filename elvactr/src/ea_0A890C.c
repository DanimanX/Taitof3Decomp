/* ROM 0x0A890C: one step of the "walk along the block edge" task. D7 = 0x18 is
 * the step size; the body at 0x0A8918 probes the map cell under the actor and,
 * when the edge is at least 8 units wide, advances the object's X (A4+0x46) by
 * +-0x18 and clamps it against the box words latched by 0x04466, then
 * tail-jumps through 0x003FDE:
 *
 *   0A890C  D7 = 0x18 ; bra 0A8918
 *   0A8918  D0 = D1 = 0
 *   0A891C  tst.w $AC(A4) ; beq 0A8928
 *   0A8922  jsr $4512   (AC != 0)     0A8928 jsr $4540   (AC == 0)
 *   0A892C  cmpi.w #8,D0 ; blt 0A897A                     (too narrow: skip)
 *   0A8932  jsr $4466                                    (refresh the box words)
 *   0A8936  D0 = (A4+0x64).l ; 0A893A if AC: neg.l D0
 *   0A8942  (A4+0x46).l += D0                            (advance X)
 *   0A8946  D0.w = (A4+0x46).w
 *   0A894A  tst.w $AC(A4) ; beq 0A8968
 *   0A8950  tst.w $C4(A4) ; bge 0A897A                   (AC != 0 arm)
 *   0A8956  D7 = -D7 ; D0 += D7 ; D0 -= $C0(A4) ; bge 0A897A
 *   0A8960  D0 = -D0 ; (A4+0x46) += D0
 *   0A8968  tst.w $C6(A4) ; bge 0A897A                   (AC == 0 arm)
 *   0A896E  D0 += D7 ; D0 -= $C2(A4) ; ble 0A897A
 *   0A8976  (A4+0x46) -= D0
 *   0A897A  jmp $3FDE
 *
 * 0x0A890C is the mirror twin of 0x0A8912: the probe call and the direction
 * arm are BOTH swapped, so AC != 0 probes through 0x004512 and clamps against
 * the top-edge word +0xC4, while AC == 0 probes through 0x004540 and clamps
 * against the bottom-edge word +0xC6.
 *
 * 0x0A897A tail-jumps into the shared 0x003FDE -> 0x003FE4 -> (A4+0x18)
 * chain; on this object that slot is 0x0A8BA4, which returns to our caller
 * (its rts pops the word at the entry SP), so nothing is pushed here. */
#include "ea_auto.h"

/* ROM 0x004466: refresh the map box words of the object at (A4+0x46, A4+0x4A-8)
 * through 0x0BD9F2 (D0 = the cell height word, A0 = its 4-word record), latch
 * the box into +0xBE/+0xC0..+0xC6, nudge +0x4A by one map row, then widen that
 * box with the two side probes 0x0456E / 0x04590. Not translated yet, so it
 * lives here as a static helper. */
static void s_4466(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1;
    uint32_t a0;

    d0 = set_word(r->d[0], rd16(m, a4 + 0x0046u));      /* 0x004466 */
    d1 = set_word(r->d[1], rd16(m, a4 + 0x004Au));      /* 0x00446A */
    /* 0x00446E addi.w #$0,d0 -- no-op */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 0x0008u)); /* 0x004472 addi.w #$fff8 */
    r->d[0] = d0;
    r->d[1] = d1;

    push_long(m, r, 0x00447Cu);                         /* 0x004476 jsr $bd9f2 */
    Ea_0BD9F2(m, r);

    a0 = r->a[0];
    wr16(m, a4 + 0x00BEu, (uint16_t)r->d[0]);           /* 0x00447C */
    wr16(m, a4 + 0x00C0u, rd16(m, a0 + 0x00u));         /* 0x004480 */
    wr16(m, a4 + 0x00C2u, rd16(m, a0 + 0x02u));         /* 0x004484 */
    wr16(m, a4 + 0x00C4u, rd16(m, a0 + 0x04u));         /* 0x00448A */
    wr16(m, a4 + 0x00C6u, rd16(m, a0 + 0x06u));         /* 0x004490 */

    /* 0x004496 cmp.w $4a(a4),d0 = D0 - $4A(A4) */
    if ((int16_t)(uint16_t)r->d[0] == (int16_t)rd16(m, a4 + 0x004Au)) {
        /* 0x00449A beq 0x0044B0: same surface, no nudge */
    } else if ((int16_t)(uint16_t)r->d[0] < (int16_t)rd16(m, a4 + 0x004Au)) {
        wr32(m, a4 + 0x004Au,                           /* 0x0044A8 */
             rd32(m, a4 + 0x004Au) - 0x00010000u);
    } else {
        wr32(m, a4 + 0x004Au,                           /* 0x00449E */
             rd32(m, a4 + 0x004Au) + 0x00018000u);
    }

    push_long(m, r, r->d[0]);                           /* 0x0044B0 movem.l d0,-(a7) */
    push_long(m, r, 0x0044B8u);                         /* 0x0044B4 bsr $456e */
    Ea_00456E(m, r);
    if ((int16_t)(uint16_t)r->d[0] > (int16_t)rd16(m, a4 + 0x00C0u)) /* 0x0044B8 */
        wr16(m, a4 + 0x00C0u, (uint16_t)r->d[0]);       /* 0x0044BE */

    push_long(m, r, 0x0044C2u);                         /* 0x0044C2 bsr $4590 */
    Ea_004590(m, r);
    if ((int16_t)(uint16_t)r->d[0] < (int16_t)rd16(m, a4 + 0x00C2u)) /* 0x0044C6 */
        wr16(m, a4 + 0x00C2u, (uint16_t)r->d[0]);       /* 0x0044CC */

    r->d[0] = rd32(m, r->a[7]);                         /* 0x0044D0 movem.l (a7)+,d0 */
    r->a[7] += 8u;                                      /* pop + 0x0044D4 rts */
}

int Ea_0A890C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];

    r->d[7] = set_word(r->d[7], 0x0018u);               /* 0x0A890C move.w #$18,d7 */
                                                        /* 0x0A8910 bra 0x0A8918 */

    r->d[0] = 0u;                                       /* 0x0A8918 moveq #0,d0 */
    r->d[1] = 0u;                                       /* 0x0A891A moveq #0,d1 */

    if (rd16(m, a4 + 0x00ACu) != 0u) {                  /* 0x0A891C tst.w ; beq 0A8928 */
        push_long(m, r, 0x0A8926u);                     /* 0x0A8922 jsr $4512 */
        Ea_004512(m, r);
    } else {
        push_long(m, r, 0x0A892Cu);                     /* 0x0A8928 jsr $4540 */
        Ea_004540(m, r);
    }

    if ((int16_t)(uint16_t)r->d[0] < 8)                 /* 0x0A892C cmpi.w #8 ; blt */
        goto tail;                                      /* 0x0A8930 -> 0x0A897A */

    push_long(m, r, 0x0A8938u);                         /* 0x0A8932 jsr $4466 */
    s_4466(m, r);

    r->d[0] = rd32(m, a4 + 0x0064u);                    /* 0x0A8936 move.l $64(a4),d0 */
    if (rd16(m, a4 + 0x00ACu) != 0u)                    /* 0x0A893A tst.w ; beq */
        r->d[0] = 0u - r->d[0];                         /* 0x0A8940 neg.l d0 */
    wr32(m, a4 + 0x0046u, rd32(m, a4 + 0x0046u) + r->d[0]); /* 0x0A8942 add.l d0,$46(a4) */

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0046u)); /* 0x0A8946 move.w $46(a4),d0 */

    if (rd16(m, a4 + 0x00ACu) == 0u)                    /* 0x0A894A tst.w ; beq 0A8968 */
        goto L8968;

    /* 0x0A8950 (fall-through): the AC != 0 arm, against the top edge word +0xC4 */
    if ((int16_t)rd16(m, a4 + 0x00C4u) >= 0)            /* 0x0A8950 bge 0A897A */
        goto tail;
    r->d[7] = set_word(r->d[7], (uint16_t)(0u - (uint16_t)r->d[7])); /* 0x0A8956 neg.w d7 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[7])); /* 0x0A8958 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a4 + 0x00C0u))); /* 0x0A895A */
    if ((int16_t)(uint16_t)r->d[0] >= 0)                /* 0x0A895E bge 0A897A */
        goto tail;
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0])); /* 0x0A8960 neg.w d0 */
    wr16(m, a4 + 0x0046u, (uint16_t)(rd16(m, a4 + 0x0046u) + (uint16_t)r->d[0])); /* 0x0A8962 */
    goto tail;                                          /* 0x0A8966 bra 0A897A */

L8968:
    /* 0x0A8968: the AC == 0 arm, against the bottom edge word +0xC6 */
    if ((int16_t)rd16(m, a4 + 0x00C6u) >= 0)            /* 0x0A8968 bge 0A897A */
        goto tail;
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[7])); /* 0x0A896E */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a4 + 0x00C2u))); /* 0x0A8970 */
    if ((int16_t)(uint16_t)r->d[0] <= 0)                /* 0x0A8974 ble 0A897A */
        goto tail;
    wr16(m, a4 + 0x0046u, (uint16_t)(rd16(m, a4 + 0x0046u) - (uint16_t)r->d[0])); /* 0x0A8976 */

tail:
    /* 0x0A897A jmp $3fde.w = 0x003FDE jmp ([$14,a4]) -> 0x003FE4
     * jmp ([$18,a4]) -> the object's current step body. */
    {
        uint32_t fn = rd32(m, a4 + 0x0014u);

        if (fn == 0x00003FE4u)
            fn = rd32(m, a4 + 0x0018u);
        if (fn == 0x000A8BA4u)
            return Ea_0A8BA4(m, r);                     /* its rts pops the entry PC */
    }

    r->a[7] = sp + 4u;                                  /* rts of the tail chain */
    return -1;                                          /* tail target not translated */
}
