/* ROM 0x0C80DE: game-mode dispatcher — clamp the mode word at A5-0x6104
 * (0x401EFC) into 0..9 with the helper at 0x0C5778, then TAIL-jump through
 * the 16-entry long-pointer table at 0x0C80EC:
 *   0 -> 0x0C812C, 1 -> 0x0C9318, 2 -> 0x0C97FC, 3 -> 0x0CAE28,
 *   4 -> 0x0CB22C, 5 -> 0x0CB874, 6..15 -> the bare rts at 0x0C80EA.
 * The jump is a tail call: the handler's own rts pops the caller's return
 * address, so A7 ends at entry SP + 4.
 *
 *   0C80DE  6100 D698      bsr.w  0x0C5778
 *   0C80E2  4EFB 0521 0008 jmp ([0x0C80EC,PC,D0.w*4])   ; idx = sxt(D0.w)
 *   0C80E8  4E71           nop
 *   0C80EA  4E75           rts        <- null entries 6..15
 *   0C80EC  000C812C 000C9318 000C97FC 000CAE28 000CB22C 000CB874 000C80EA x10
 * (table read from work/maincpu.bin) */
#include "ea_auto.h"

/* ROM 0x0C5778: D0.w = signed clamp of word[A5-0x6104] into [0,9].
 *   0C5778  move.w  -$6104(a5),d0
 *   0C577C  cmp2.w  <bounds>,d0   ; 02FA 0000 FFF4: the disp word sits at
 *                                 ; 0C5780, so base = 0C5780 - 12 = 0C5774
 *                                 ; (capstone's "$c5772(pc)" is 2 too low);
 *                                 ; bounds = {0000, 0009}, signed, inclusive
 *   0C5782  bcc.b   0C5794        ; C clear (inside) -> keep D0
 *   0C5784  cmp.w   $c5774(pc),d0 ; D0 - 0
 *   0C5788  bgt.b   0C5790        ; above the low bound -> the high bound
 *   0C578A  move.w  $c5774(pc),d0 ; -> 0
 *   0C578E  bra.b   0C5794
 *   0C5790  move.w  $c5776(pc),d0 ; -> 9
 *   0C5794  rts
 * Only D0's low word changes; no memory is written. */
static void ea_0C5778_clamp(const f3mem_t *m, f3regs_t *r, uint32_t a5)
{
    int16_t lo = (int16_t)rd16(m, 0x0C5774u);           /* 0x0000 */
    int16_t hi = (int16_t)rd16(m, 0x0C5776u);           /* 0x0009 */
    int16_t v;

    v = (int16_t)rd16(m, a5 - 0x6104u);                 /* 0x0C5778 move.w */
    r->d[0] = set_word(r->d[0], (uint16_t)v);           /* keeps the high word */

    /* 0x0C577C cmp2.w: C set when v is outside the bounds pair. */
    if (lo <= hi) {
        if (v >= lo && v <= hi)                         /* 0x0C5782 bcc */
            return;
    } else if (v > hi || v < lo) {
        return;
    }
    /* 0x0C5784 cmp.w lo,d0 ; 0x0C5788 bgt -> hi, else lo */
    r->d[0] = set_word(r->d[0], (uint16_t)(v > lo ? hi : lo));
}

int Ea_0C80DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t idx, target;

    /* 0x0C80DE bsr.w 0x0C5778: push 0x0C80E2; the helper's rts pops it. */
    push_long(m, r, 0x000C80E2u);
    ea_0C5778_clamp(m, r, a5);                          /* 0x0C5778..0x0C5794 */
    r->a[7] = sp;

    /* 0x0C80E2 jmp ([0x0C80EC,pc,d0.w*4]): SIGN-EXTENDED word index times 4
     * into the long-pointer table (read from ROM). */
    idx = (uint32_t)(int32_t)(int16_t)(uint16_t)(r->d[0] & 0xFFFFu);
    target = rd32(m, 0x0C80ECu + idx * 4u);

    /* Tail jump: nothing is pushed here; the handler's rts pops the caller's
     * return address, leaving A7 = entry SP + 4. */
    switch (target) {
    case 0x0C812Cu:                                     /* mode 0 -> 0x0C812C */
        Ea_0C812C(m, r);
        return 0;
    case 0x0C9318u:                                     /* mode 1 -> 0x0C9318 */
        Ea_0C9318(m, r);
        return 0;
    case 0x0C97FCu:                                     /* mode 2 -> 0x0C97FC */
        Ea_0C97FC(m, r);
        return 0;
    case 0x0CAE28u:                                     /* mode 3 -> 0x0CAE28 */
        Ea_0CAE28(m, r);
        return 0;
    case 0x0CB22Cu:                                     /* mode 4 -> 0x0CB22C */
        Ea_0CB22C(m, r);
        return 0;
    case 0x0CB874u:                                     /* mode 5 -> 0x0CB874 */
        Ea_0CB874(m, r);
        return 0;
    case 0x0C80EAu:                                     /* 6..15: bare rts */
    default:                                            /* no other pointer */
        r->a[7] = sp + 4u;
        return 0;
    }
}
