/* ROM 0x0A3400: one drawing pass of the "OFF/ON" option page. It prints the
 * 10-char label at ROM 0x0A34A0 into text RAM at 0x61C000 + 2*D2.w + 128*D3.w,
 * prints the 1-cell label at ROM 0x0A3292 one row below and 5*D1.w+1 cells to
 * the right, then reads the pad byte at A5-0x7F47 (0x4000B9):
 *   bit 5 set  -> D1.w = -1 (OFF) and fall through to the erase,
 *   bit 4 set  -> keep D1.w and fall through to the erase,
 *   neither    -> jump to the enclosing loop head 0x0A33C2 (its TRAP #5
 *                 yield), which is where this segment ends,
 * and the erase clears the 12x3 cell box at the rect in A0 through 0x0A3174,
 * leaving D0.w = D1.w.
 *
 *   0A3400  movem.l d2-d3,-(a7)
 *   0A3404  move.w  #$8,-(a7)                     ; text attribute
 *   0A3408  lsl.w   #$7,d3 ; add.w d2,d2 ; add.w d3,d2
 *   0A340E  ext.l   d2 ; addi.l #$61C000,d2       ; text-RAM cell
 *   0A3416  move.l  d2,-(a7) ; move.l #$A34A0,-(a7) ; jsr 0x69F4
 *   0A3424  lea.l   $a(a7),a7 ; movem.l (a7)+,d2-d3      ; D2/D3 back to entry
 *   0A342C  move.w  d1,d0 ; muls.w #$5,d0 ; addq.w #$1,d0 ; add.w d0,d2
 *   0A3436  movem.l d2-d3,-(a7) ; move.w #$5,-(a7)       ; same cell formula
 *   0A344E  move.l  #$A3292,-(a7) ; jsr 0x69F4
 *   0A345A  lea.l   $a(a7),a7 ; movem.l (a7)+,d2-d3
 *   0A3462  btst.b  #$5,-$7F47(a5) ; beq.w $A3474
 *   0A346C  move.w  #$FFFF,d1 ; bra.w $A347E
 *   0A3474  btst.b  #$4,-$7F47(a5) ; beq.w $A33C2  ; neither bit: loop head
 *   0A347E  movem.l d1,-(a7) ; move.l a0,-(a7) ; #3 ; #$C ; jsr 0x0A3174
 *   0A3490  lea.l   $8(a7),a7 ; movem.l (a7)+,d1
 *   0A3498  move.w  d1,d0 ; movem.l (a7)+,d1-d3/a0 ; rts
 *
 * This entry is the body of the enclosing page loop that starts at 0x0A33A0
 * (0x0A33F6 falls through into it) and yields at TRAP #5 0x0A33C2 on every
 * pass, so the saved D1-D3/A0 frame of that loop lives at the entry SP: the
 * final movem.l (a7)+ pops 16 bytes and the rts pops the caller's PC, i.e.
 * A7 = entry SP + 20. Both exits are reproduced: the TRAP #5 address
 * (0x0A33C2) and the rts (return PC popped from the stack, A7 = entry SP + 20). */
#include "ea_auto.h"

int Ea_0A3400(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];            /* entry SP; saved d1-d3/a0 above it */
    const uint32_t a5 = r->a[5];
    uint8_t b;

    /* 0x0A3400 movem.l d2-d3,-(a7) */
    r->a[7] = sp - 8u;
    wr32(m, sp - 8u, r->d[2]);
    wr32(m, sp - 4u, r->d[3]);

    /* 0x0A3404 move.w #$8,-(a7) : attribute of the page label */
    push_word(m, r, 0x0008u);

    /* 0x0A3408 lsl.w #$7,d3 ; 0x0A340A add.w d2,d2 ; 0x0A340C add.w d3,d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((r->d[3] & 0xFFFFu) << 7));
    r->d[2] = set_word(r->d[2], (uint16_t)((r->d[2] & 0xFFFFu) << 1));
    r->d[2] = set_word(r->d[2],
                       (uint16_t)((r->d[2] & 0xFFFFu) + (r->d[3] & 0xFFFFu)));

    /* 0x0A340E ext.l d2 ; 0x0A3410 addi.l #$61C000,d2 */
    r->d[2] = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[2]) + 0x0061C000u;

    /* 0x0A3416 move.l d2,-(a7) ; 0x0A3418 move.l #$A34A0,-(a7) */
    push_long(m, r, r->d[2]);
    push_long(m, r, 0x000A34A0u);

    /* 0x0A341E jsr $69F4 : draw "  OFF  ON " */
    push_long(m, r, 0x000A3424u);
    (void)Ea_0069F4(m, r);

    /* 0x0A3424 lea.l $a(a7),a7 : drop attribute, dst and src. Ea_0069F4's
     * UNLK leaves A7 at the popped frame pointer, so rebuild it from the entry
     * SP: the pushed frame is 8 (d2-d3) + 2 + 4 + 4 bytes deep. */
    r->a[7] = sp - 8u;
    /* 0x0A3428 movem.l (a7)+,d2-d3 : D2/D3 back to their entry values */
    r->d[2] = rd32(m, sp - 8u);
    r->d[3] = rd32(m, sp - 4u);
    r->a[7] = sp;

    /* 0x0A342C move.w d1,d0 ; 0x0A342E muls.w #$5,d0 ; 0x0A3432 addq.w #$1,d0
     * 0x0A3434 add.w d0,d2 : one row below, 5*D1.w+1 cells right */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[1] & 0xFFFFu));
    r->d[0] = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] * 5);
    r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) + 1u));
    r->d[2] = set_word(r->d[2],
                       (uint16_t)((r->d[2] & 0xFFFFu) + (r->d[0] & 0xFFFFu)));

    /* 0x0A3436 movem.l d2-d3,-(a7) ; 0x0A343A move.w #$5,-(a7) */
    r->a[7] = sp - 8u;
    wr32(m, sp - 8u, r->d[2]);
    wr32(m, sp - 4u, r->d[3]);
    push_word(m, r, 0x0005u);

    /* 0x0A343E..0x0A3446 : same cell formula, D3 shifted from its entry value */
    r->d[3] = set_word(r->d[3], (uint16_t)((r->d[3] & 0xFFFFu) << 7));
    r->d[2] = set_word(r->d[2], (uint16_t)((r->d[2] & 0xFFFFu) << 1));
    r->d[2] = set_word(r->d[2],
                       (uint16_t)((r->d[2] & 0xFFFFu) + (r->d[3] & 0xFFFFu)));
    r->d[2] = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[2]) + 0x0061C000u;

    /* 0x0A344C move.l d2,-(a7) ; 0x0A344E move.l #$A3292,-(a7) */
    push_long(m, r, r->d[2]);
    push_long(m, r, 0x000A3292u);

    /* 0x0A3454 jsr $69F4 : draw the value label (ROM 0x0A3292 = 06 00) */
    push_long(m, r, 0x000A345Au);
    (void)Ea_0069F4(m, r);

    /* 0x0A345A lea.l $a(a7),a7 ; 0x0A345E movem.l (a7)+,d2-d3 */
    r->a[7] = sp - 8u;
    r->d[2] = rd32(m, sp - 8u);
    r->d[3] = rd32(m, sp - 4u);
    r->a[7] = sp;

    /* 0x0A3462 btst.b #$5,-$7F47(a5) = 0x4000B9 bit 5 ; 0x0A3468 beq.w $A3474 */
    b = (uint8_t)rd8(m, a5 - 0x7F47u);
    if ((b & 0x20u) != 0u) {
        /* 0x0A346C move.w #$FFFF,d1 ; 0x0A3470 bra.w $A347E : OFF */
        r->d[1] = set_word(r->d[1], 0xFFFFu);
    } else if ((b & 0x10u) == 0u) {
        /* 0x0A3474 btst.b #$4 ; 0x0A347A beq.w $A33C2 : neither bit set, the
         * page loop's TRAP #5 follows, so this segment ends at 0x0A33C2. */
        r->a[7] = sp;
        r->pc = 0x000A33C2u;
        return 0;
    }

    /* 0x0A347E movem.l d1,-(a7) ; 0x0A3482 move.l a0,-(a7) */
    r->a[7] = sp - 4u;
    wr32(m, sp - 4u, r->d[1]);
    r->a[7] = sp - 8u;
    wr32(m, sp - 8u, r->a[0]);

    /* 0x0A3484 move.w #$3,-(a7) ; 0x0A3488 move.w #$C,-(a7) : rows = 3,
     * columns = 0xC (0x0A3174 reads w at SP+4, h at SP+6, rect at SP+8) */
    push_word(m, r, 0x0003u);
    push_word(m, r, 0x000Cu);

    /* 0x0A348C jsr $A3174(pc) : clear the 12x3 cell box at the rect in A0 */
    push_long(m, r, 0x000A3490u);
    (void)Ea_0A3174(m, r);

    /* 0x0A3490 lea.l $8(a7),a7 : drop rect pointer and both words */
    r->a[7] = sp - 4u;
    /* 0x0A3494 movem.l (a7)+,d1 */
    r->d[1] = rd32(m, sp - 4u);
    r->a[7] = sp;

    /* 0x0A3498 move.w d1,d0 : result word */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[1] & 0xFFFFu));

    /* 0x0A349A movem.l (a7)+,d1-d3/a0 : the enclosing loop's saved set */
    r->d[1] = rd32(m, sp + 0u);
    r->d[2] = rd32(m, sp + 4u);
    r->d[3] = rd32(m, sp + 8u);
    r->a[0] = rd32(m, sp + 12u);

    /* 0x0A349E rts */
    r->pc = rd32(m, sp + 16u);
    r->a[7] = sp + 20u;
    return 0;
}
