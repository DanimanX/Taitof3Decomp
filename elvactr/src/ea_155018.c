/* ROM 0x155018: object/script step that resumes after a wait.  Pops the
 * D0/D1/A0 the dispatcher parked on the stack, releases the object's +4 record
 * (0x0A6954) and clears +4, floor-projects its origin (D0.w = Y from +0x46,
 * D1.w = X from +0x4A + 4) through 0x0BD642 and stores the floor word in +0xBC,
 * installs handler 0x155064 in +0x1C with the +0x34 box in +0x20, clears
 * +0x44, calls 0x14F316 and tail-jumps into the shared step 0x003AAC:
 *
 *   155018  tst.w #$3                       (condition codes only)
 *   15501C  movem.l (a7)+,d0-d1/a0
 *   155020  jsr $0a6954 ; move.l #0,$4(a4)
 *   15502E  d0.w = $4a(a4)+4 ; d1.w = d0 ; d0.w = $46(a4) ; jsr $0bd642
 *   155040  $bc(a4).w = d0
 *   155044  $1c(a4) = $155064 ; $20(a4) = a4+$34 ; clr.w $44(a4)
 *   155058  jsr $14f316
 *   15505E  jmp $3aac
 *
 * 0x0A6954, 0x14F316 and 0x003AAC are already translated.
 *
 * SEGMENT: this routine's own code ends at the tail jump 0x15505E, which is a
 * jmp (no return address pushed), so the segment runs on into 0x003AAC and
 * stops at the rts 0x003A78 that closes 0x003AAC's tail.  That rts is not
 * executed: the capture elvactr/work/ram/fn_155018 (F3_EXIT=3A78 F3_EXITPC=1,
 * injected at 0x0C00A2) records post PC 0x003A78 with SP = entry SP + 12, i.e.
 * one long below the post-rts SP, and a same-frame post (frame advance 0), so
 * these pairs are observable.  r->pc = 0x003A78 and SP is restored to its
 * pre-rts value.  Every instruction here and in h_bd642 was checked against the
 * ROM bytes (0x155018-0x155062 and 0x0BD642-0x0BD688), including the movem mask
 * 0x0103 and the brief extension words 0x0200 / 0x02FE (D0.w, scale 2, disp
 * 0 / -2). */
#include "ea_auto.h"

/* 0x0BD642: collide the point (D0.w = Y, D1.w = X) with the floor table whose
 * row pointer hangs off A5+0x988.  Row = (Y - A5+0x998) >> 2 must stay under
 * A5+0x99C and column = (X - A5+0x99A) >> 1 under A5+0x99E (unsigned compares).
 * Then index the row's word table with the row number, negate the word found
 * there, step A0 back by that distance, and walk the row's 4-byte entries with
 * a signed word compare on X; return D0.w = the entry's first word and A0 =
 * that entry advanced by its trailing word.  Out of range: D0.w = 0x7FFF,
 * A0 = 0x0BD5AE.  Saves/restores D2 (word only). */
static void h_bd642(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint16_t d0 = (uint16_t)r->d[0];
    const uint16_t d1 = (uint16_t)r->d[1];
    uint16_t d2 = (uint16_t)r->d[2];
    uint32_t a0;

    r->a[7] -= 2u;                                        /* 0x0BD642 move.w d2,-(a7) */
    wr16(m, r->a[7], d2);

    d0 = (uint16_t)(d0 - rd16(m, a5 + 0x0998u));          /* 0x0BD644 sub.w $998(a5),d0 */
    d0 = (uint16_t)((int16_t)d0 >> 2);                    /* 0x0BD648 asr.w #2,d0 */
    if (d0 >= rd16(m, a5 + 0x099Cu))                      /* 0x0BD64A/4E cmp.w $99c(a5),d0 ; bcc */
        goto out;

    d2 = (uint16_t)(d1 - rd16(m, a5 + 0x099Au));          /* 0x0BD650/52 move.w d1,d2 ; sub.w $99a(a5),d2 */
    d2 = (uint16_t)((int16_t)d2 >> 1);                    /* 0x0BD656 asr.w #1,d2 */
    if (d2 >= rd16(m, a5 + 0x099Eu))                      /* 0x0BD658/5C cmp.w $99e(a5),d2 ; bcc */
        goto out;

    a0 = rd32(m, a5 + 0x0988u);                           /* 0x0BD65E movea.l $988(a5),a0 */
    /* 0x0BD662 move.w (a0,d0.w*2),d0 : brief ext 0x0200 = D0.w, scale 2, disp 0 */
    d0 = rd16(m, a0 + (uint32_t)(int32_t)((int32_t)(int16_t)d0 * 2));
    d0 = (uint16_t)(-(int16_t)d0);                        /* 0x0BD666 neg.w d0 */
    /* 0x0BD668 adda.w -$2(a0,d0.w*2),a0 : brief ext 0x02FE = D0.w, scale 2, disp -2 */
    a0 = a0 + (uint32_t)(int32_t)(int16_t)
              rd16(m, a0 + (uint32_t)(int32_t)((int32_t)(int16_t)d0 * 2) - 2u);

    /* 0x0BD66C subq.w #4,a0 then 0x0BD66E addq.w #4,a0 (the bgt at 0x0BD672
     * re-targets 0x0BD66E).  With a small positive immediate an ADDQ.W/SUBQ.W
     * on an address register is a plain 32-bit +/- 4, so the two cancel before
     * the first compare: scan forward by 4 while D1.w > (a0) signed. */
    while ((int16_t)d1 > (int16_t)rd16(m, a0))            /* 0x0BD670/72 cmp.w (a0),d1 ; bgt */
        a0 += 4u;

    d0 = rd16(m, a0);                                     /* 0x0BD674 move.w (a0)+,d0 */
    a0 += 2u;
    a0 = a0 + (uint32_t)(int32_t)(int16_t)rd16(m, a0);    /* 0x0BD676 adda.w (a0),a0 */
    goto done;

out:
    d0 = 0x7FFFu;                                         /* 0x0BD67C move.w #$7fff,d0 */
    a0 = 0x000BD5AEu;                                     /* 0x0BD680 movea.l #$bd5ae,a0 */

done:
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;               /* .w ops: low word only */
    r->a[0] = a0;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, r->a[7]); /* 0x0BD678 move.w (a7)+,d2 */
    r->a[7] += 2u;
    r->a[7] += 4u;                                        /* 0x0BD67A/88 rts pops our return address */
}

int Ea_155018(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4, sp;

    /* 0x155018 tst.w #$3: condition codes only, no register change. */

    r->d[0] = rd32(m, r->a[7] + 0u);                      /* 0x15501C movem.l (a7)+,d0-d1/a0 ($0103) */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;

    push_long(m, r, 0x00155026u);                         /* 0x155020 jsr $0a6954 */
    Ea_0A6954(m, r);

    a4 = r->a[4];
    wr32(m, a4 + 0x0004u, 0u);                            /* 0x155026 move.l #0,$4(a4) */

    /* 0x15502E..0x155036: D0.w = Y = $46(a4), D1.w = X = $4a(a4) + 4 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x004Au);      /* 0x15502E move.w $4a(a4),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u)
            | (uint16_t)((uint16_t)r->d[0] + 4u);                   /* 0x155032 addq.w #4,d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)r->d[0];          /* 0x155034 move.w d0,d1 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x0046u);      /* 0x155036 move.w $46(a4),d0 */

    push_long(m, r, 0x00155040u);                         /* 0x15503A jsr $0bd642 */
    h_bd642(m, r);

    a4 = r->a[4];
    wr16(m, a4 + 0x00BCu, (uint16_t)r->d[0]);             /* 0x155040 move.w d0,$bc(a4) */
    wr32(m, a4 + 0x001Cu, 0x00155064u);                   /* 0x155044 move.l #$155064,$1c(a4) */
    r->a[0] = a4 + 0x0034u;                               /* 0x15504C lea $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                       /* 0x155050 move.l a0,$20(a4) */
    wr16(m, a4 + 0x0044u, 0u);                            /* 0x155054 clr.w $44(a4) */

    push_long(m, r, 0x0015505Eu);                         /* 0x155058 jsr $14f316 */
    if (Ea_14F316(m, r) < 0)
        return -1;                                        /* the 0x0039F0 retire path is not translated */

    /* 0x15505E jmp $3aac: a tail jump, so no return address is pushed and
     * 0x003AAC's closing rts 0x003A78 would pop this routine's caller return
     * address.  The segment stops at that rts: it is not executed, so SP goes
     * back to its pre-rts value and r->pc is the exit PC. */
    sp = r->a[7];
    Ea_003AAC(m, r);
    r->a[7] = sp;
    r->pc = 0x003A78u;
    return 0;
}
