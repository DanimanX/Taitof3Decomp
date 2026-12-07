/* ROM 0x0A4320: "TIMER" countdown overlay of the round-end screen; it seeds the
 * A5-0x610A counter with 0x4CE, paints the timer legend and the counter/0x3C
 * quotient, then yields through TRAP #5 once per frame, beeping when the
 * quotient changes and ending the overlay on the round-end flag. */
#include "ea_auto.h"

/* Set when a callee reached from a helper could not finish: the entry then reports the bail. */
static int ea_callee_bailed;

/* The routine does not return within one frame: it yields at 0x0A4374
 * (TRAP #5) and the kernel resumes it at 0x0A4376 on a later frame with every
 * register and SP exactly as the trap left them. It is captured and translated
 * segment by segment (elvactr/work/SEGMENT_HOWTO.md), so this function
 * dispatches on the entry PC like ea_171B08.c:
 *
 *   segment 1  0x0A4320 (entry)  -> 0x0A4374 (TRAP #5: exit PC, not executed)
 *   segment 2  0x0A4376 (resume) -> 0x0A4374 (the loop goes back to the trap),
 *               or the final rts at 0x0A43FE / 0x0A4410. For the rts the C
 *               executes it: a[7] += 4 and r->pc = the popped return address.
 *
 *   0A4320  move.w #$4ce,-$610a(a5) ; move.w #$ffff,-$60fa(a5)
 *   0A432C  bsr $0A4C70 (blank the two credit strips) ; bsr $0A4412 (credits)
 *   0A4334  print "TIMER" (0x0A4E90) at 0x61C8A0, attribute 5, via 0x0069F4
 *   0A434E  D7.w = counter ; divu.w #$3C,D7 ; ext.l D7 ; D5.w = D7.w
 *   0A435A  print D7 (2 digits, attribute 5) at 0x61C8AC via 0x006AA8
 *   0A4374  trap #5                                     <- segment 1 exit
 *   0A4376  bsr $0A4412 ; D7 = counter/0x3C (ext.l) ; reprint at 0x61C8AC
 *   0A439E  if D7.w != D5.w: D5.w = D7.w ; sound id 0xB1 (0x002F3A)
 *   0A43B2  D0.w = 0 ; gather the input-byte mask (A5-0x6105 bit 2 etc.)
 *   0A43D4  andi.b #$70,D0 ; if set: counter -= 0x3C (clamp at 0)
 *   0A43E6  if bit 3 of A5-0x7854: counter -= 1, bgt -> 0x0A4374 (trap)
 *           else 0x0A42EE (which reloads A5-0x60F8 and clears A5-0x60FA),
 *           jsr 0x006C0E clears the 0x61C000 plane, rts
 *
 * A5 = 0x408000; d16(A5) offsets are signed. The routine saves no register:
 * every callee leaves the registers the ROM leaves them in.
 *
 * Capture evidence (elvactr/work/ram/fn_0A4320_*, checked with SEG=1):
 *   segment 1: F3_INJECT=0A4320, exit 0x0A4374, P_play3500, 20 pairs;
 *   segment 2: F3_INJECT=0A4376, exit "ret" (the 0x0A4400 branch, since bit 3
 *              of A5-0x7854 is clear in that state), P_play3500, 20 pairs.
 * The loop-back branch of segment 2 (bgt.w 0x0A4374) has no clean pair: forcing
 * bit 3 of A5-0x7854 with F3_POKE8 made the game call 0x0A4320 itself in the
 * same frame, so the one pair captured that way is two interleaved calls and
 * cannot be reproduced by a single-instance translation. That branch is
 * translated from the ROM bytes only. */
#include "ea_auto.h"

/* divu.w #$3C,Dn: 32-bit dividend / 16-bit divisor, quotient in the low word
 * and remainder in the high word; a quotient > 0xFFFF is an overflow and leaves
 * Dn completely unchanged (68020 division algorithm). */
static uint32_t s_divu_3c(uint32_t d)
{
    uint32_t q = d / 0x3Cu;

    if (q > 0xFFFFu)
        return d;
    return (q & 0xFFFFu) | ((d % 0x3Cu) << 16);
}

/* 32-bit / 0x3C, then ext.l: the ROM always follows divu.w #$3C with ext.l. */
static uint32_t s_quotient(uint32_t d)
{
    uint32_t q = s_divu_3c(d);

    return (uint32_t)(int32_t)(int16_t)(uint16_t)q;
}

/* 0x0A4334..0x0A434A: print the NUL-terminated string at `src` into the tile
 * plane at `dst` with attribute 5 through 0x0069F4. Ea_0069F4's unlk reads its
 * saved frame pointer back from the return-address slot (a shared-translation
 * quirk, compensated the same way 0x0A4C70 and 0x0A4412 do), so SP is restated
 * to the ROM's post-`lea.l $a(a7),a7` value. */
static void s_print_timer(const f3mem_t *m, f3regs_t *r, uint32_t dst, uint32_t src)
{
    uint32_t sp0 = r->a[7];

    push_word(m, r, 5u);                            /* 0x0A4334 move.w #$5,-(a7) */
    push_long(m, r, dst);                           /* 0x0A4338 pea.l $61c8a0.l */
    push_long(m, r, src);                           /* 0x0A433E pea.l $a4e90(pc) */
    /* 0x0A4342 nop */
    push_long(m, r, 0x0A434Au);                     /* 0x0A4344 jsr $69f4 */
    (void)Ea_0069F4(m, r);
    r->a[7] = sp0;                                  /* 0x0A434A lea.l $a(a7),a7 */
}

/* 0x0A435A..0x0A4370 and 0x0A4384..0x0A439A: print D7 as two digits at
 * 0x61C8AC with attribute 5 through 0x006AA8. D1-D5 and A0 are restored by the
 * callee; D0 leaves as the destination-cursor end. */
static void s_print_digits(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    push_word(m, r, 5u);                            /* move.w #$5,-(a7) */
    push_long(m, r, 0x0061C8ACu);                   /* pea.l $61c8ac.l */
    push_word(m, r, 2u);                            /* move.w #$2,-(a7) */
    push_long(m, r, r->d[7]);                       /* move.l d7,-(a7) */
    push_long(m, r, ret);                           /* jsr $6aa8 */
    (void)Ea_006AA8(m, r);
    r->a[7] += 0x0Cu;                               /* lea.l $c(a7),a7 */
}

/* Segment 2, entered at 0x0A4376 when the kernel resumes the task after the
 * 0x0A4374 TRAP #5. Returns with r->pc set to the exit reached. */
static void s_seg2(const f3mem_t *m, f3regs_t *r, uint32_t a5)
{
    uint32_t d7;

    push_long(m, r, 0x0A437Au);                     /* 0x0A4376 bsr $a4412 */
    if (Ea_0A4412(m, r) != 0) ea_callee_bailed = 1;

    d7 = (r->d[7] & 0xFFFF0000u) | rd16(m, a5 - 0x610Au); /* 0x0A437A */
    r->d[7] = s_quotient(d7);                       /* 0x0A437E divu + 0x0A4382 ext.l */

    s_print_digits(m, r, 0x0A439Au);                /* 0x0A4384..0x0A439A */

    /* 0x0A439E cmp.w d7,d5 ; 0x0A43A0 beq $a43b2 */
    if ((uint16_t)r->d[5] != (uint16_t)r->d[7]) {
        r->d[5] = set_word(r->d[5], (uint16_t)r->d[7]); /* 0x0A43A2 move.w d7,d5 */
        push_word(m, r, 0x00B1u);                   /* 0x0A43A4 move.w #$b1,-(a7) */
        push_long(m, r, 0x0A43AEu);                 /* 0x0A43A8 jsr $2f3a */
        (void)Ea_002F3A(m, r);
        r->a[7] += 2u;                              /* 0x0A43AE lea.l $2(a7),a7 */
    }

    r->d[0] &= 0xFFFF0000u;                         /* 0x0A43B2 clr.w d0 */

    /* 0x0A43B4 btst.b #$2,-$6105(a5) ; beq $a43d0 */
    if ((rd8(m, a5 - 0x6105u) & 0x04u) == 0u)
        goto or_input;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a5 - 0x7F47u); /* 0x0A43BC */
    if ((rd8(m, a5 - 0x7F32u) & 0x01u) != 0u)       /* 0x0A43C0 btst.b #$0 ; bne */
        goto masked;
    if ((rd8(m, a5 - 0x6105u) & 0x08u) == 0u)       /* 0x0A43C8 btst.b #$3 ; beq */
        goto masked;

or_input:
    /* 0x0A43D0 or.b -$7f43(a5),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u)
              | (((r->d[0] & 0xFFu) | rd8(m, a5 - 0x7F43u)) & 0xFFu);

masked:
    /* 0x0A43D4 andi.b #$70,d0 ; 0x0A43D8 beq $a43e6 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[0] & 0x70u);
    if ((r->d[0] & 0xFFu) != 0u) {
        uint16_t v = (uint16_t)(rd16(m, a5 - 0x610Au) - 0x003Cu); /* 0x0A43DA */

        wr16(m, a5 - 0x610Au, v);
        if ((int16_t)v < 0)                         /* 0x0A43E0 bge $a43e6 */
            wr16(m, a5 - 0x610Au, 0u);              /* 0x0A43E2 clr.w */
    }

    /* 0x0A43E6 btst.b #$3,-$7854(a5) ; 0x0A43EC beq $a4400 */
    if ((rd8(m, a5 - 0x7854u) & 0x08u) == 0u) {
        /* 0x0A4400 bsr $a42ee ; 0x0A4404 clear A5-0x60FA ; 0x0A440A jsr $6c0e */
        push_long(m, r, 0x0A4404u);
        (void)Ea_0A42EE(m, r);
        wr16(m, a5 - 0x60FAu, 0u);
        push_long(m, r, 0x0A4410u);
        (void)Ea_006C0E(m, r);
        r->pc = rd32(m, r->a[7]);                   /* 0x0A4410 rts */
        r->a[7] += 4u;
        return;
    }

    /* 0x0A43EE subq.w #$1,-$610a(a5) ; 0x0A43F2 bgt $a4374 */
    {
        uint16_t v = (uint16_t)(rd16(m, a5 - 0x610Au) - 1u);

        wr16(m, a5 - 0x610Au, v);
        if ((int16_t)v > 0) {
            r->pc = 0x0A4374u;                      /* the loop-back TRAP #5 */
            return;
        }
    }

    wr16(m, a5 - 0x610Au, 0u);                      /* 0x0A43F4 clr.w */
    wr16(m, a5 - 0x60FAu, 0u);                      /* 0x0A43F8 */
    r->pc = rd32(m, r->a[7]);                       /* 0x0A43FE rts */
    r->a[7] += 4u;
}

int Ea_0A4320(const f3mem_t *m, f3regs_t *r)
{
    ea_callee_bailed = 0;
    uint32_t a5 = r->a[5];
    uint32_t d7;

    /* The kernel resumes the task at 0x0A4376 after the 0x0A4374 TRAP #5. */
    if (r->pc == 0x0A4376u) {
        s_seg2(m, r, a5);
        return ea_callee_bailed ? -1 : 0;
    }

    /* segment 1: 0x0A4320..0x0A4374 */
    wr16(m, a5 - 0x610Au, 0x04CEu);                 /* 0x0A4320 */
    wr16(m, a5 - 0x60FAu, 0xFFFFu);                 /* 0x0A4326 */

    push_long(m, r, 0x0A4330u);                     /* 0x0A432C bsr $a4c70 */
    (void)Ea_0A4C70(m, r);
    push_long(m, r, 0x0A4334u);                     /* 0x0A4330 bsr $a4412 */
    if (Ea_0A4412(m, r) != 0) return -1;

    s_print_timer(m, r, 0x0061C8A0u, 0x000A4E90u);  /* 0x0A4334..0x0A434A */

    d7 = (r->d[7] & 0xFFFF0000u) | rd16(m, a5 - 0x610Au); /* 0x0A434E */
    r->d[7] = s_quotient(d7);                       /* 0x0A4352 divu + 0x0A4356 ext.l */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[7]); /* 0x0A4358 move.w d7,d5 */

    s_print_digits(m, r, 0x0A4370u);                /* 0x0A435A..0x0A4370 */

    /* 0x0A4374 trap #5: the task yields; the exit PC is the trap itself. */
    r->pc = 0x0A4374u;
    return ea_callee_bailed ? -1 : 0;
}
