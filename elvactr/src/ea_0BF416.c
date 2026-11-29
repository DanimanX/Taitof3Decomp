/* ROM 0x0BF416: dispatch on the word state at A5-0x6104 — 0x0C5778 clamps it
 * to [0,9] and returns it in D0, then the routine tail-jumps through the
 * long table at 0x0BF424 (entry 0 runs the 0x0BF446 handler, entries 1-7 are
 * bare rts).  The clamp reads its bounds from 0x0C5774: lower 0x0000 (word at
 * 0x0C5774), upper 0x0009 (word at 0x0C5776) — capstone prints $c5772
 * because it bases PC-relative operands on opcode+2 and misses CMP2's
 * register word at 0x0C577E; the 68020 bases the EA on the displacement word
 * at 0x0C5780, so 0x0C5780-12 = 0x0C5774.
 *
 *   0BF416  jsr $0C5778.l
 *   0BF41C  jmp ([$0BF424,pc,d0.w*4])      ; d0.w sign-extended, scaled by 4
 *   0BF422  nop
 *   0BF424  table of 8 longs -> 0BF446, 0BF444 (rts), 0BF444, 0BF470 (rts),
 *                                 0BF444, 0BF444, 0BF444, 0BF444
 *
 * 0x0C5778 helper: D0.W = word(0x401EFC); if it is outside [0,9], clamp it to
 * 0 (state < 0) or 9 (state > 0).  Only D0's low word changes; the rts pops
 * the jsr return address.
 *
 * 0x0BF446 handler: when 0x409BCE != 0, 0x407824 == 0x0490 and bit 0 of
 * 0x4007AC is set, write 0xFFFF to 0x40B4FA and queue sound command 0x01C2
 * through 0x003136.  Every register is preserved.
 */
#include "ea_auto.h"

/* 0x0C5778: clamp word(0x401EFC) into [0,9] and return it in D0.W. */
static void sub_0C5778(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int32_t v;

    r->a[7] += 4u;                                  /* 0x0C5794 rts */

    r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x6104u)); /* 0x0C5778 */
    v = (int32_t)(int16_t)(r->d[0] & 0xFFFFu);

    /* 0x0C577C cmp2.w [0x0C5774=0 .. 0x0C5776=9],d0 ; 0x0C5782 bcc */
    if (v >= 0 && v <= 9)
        return;

    /* 0x0C5784 cmp.w #0,d0 ; 0x0C5788 bgt */
    if (v > 0) {
        r->d[0] = set_word(r->d[0], 9u);            /* 0x0C5790 */
    } else {
        r->d[0] = set_word(r->d[0], 0u);            /* 0x0C578A */
    }
    /* 0x0C578E bra 0x0C5794 */
}

/* 0x0BF446: handler for dispatch index 0. */
static void sub_0BF446(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];

    if (rd16(m, a5 + 0x1BCEu) == 0)                 /* 0x0BF446 tst.w $1bce(a5) */
        return;                                     /* 0x0BF44A beq 0x0BF46E (rts) */

    if (rd16(m, a4 + 0x0066u) != 0x0490u)           /* 0x0BF44C cmpi.w #$490,$66(a4) */
        return;                                     /* 0x0BF452 bne 0x0BF46E (rts) */

    wr16(m, a5 + 0x34FAu, 0xFFFFu);                 /* 0x0BF454 move.w #$ffff,$34fa(a5) */

    if ((rd8(m, a5 - 0x7854u) & 1u) == 0)           /* 0x0BF45A btst.b #$0,-$7854(a5) */
        return;                                     /* 0x0BF460 beq 0x0BF46E (rts) */

    push_word(m, r, 0x01C2u);                       /* 0x0BF462 move.w #$1c2,-(a7) */
    push_long(m, r, 0x0BF46Cu);                     /* 0x0BF466 jsr $3136.l */
    Ea_003136(m, r);
    r->a[7] += 2u;                                  /* 0x0BF46C addq.l #$2,a7 */
}

int Ea_0BF416(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t target;
    int32_t idx;

    push_long(m, r, 0x0BF41Cu);                     /* 0x0BF416 jsr $0C5778.l */
    sub_0C5778(m, r);

    idx = (int32_t)(int16_t)(r->d[0] & 0xFFFFu);
    target = rd32(m, 0x0BF424u + (uint32_t)(idx * 4)); /* 0x0BF41C jmp ([...]) */

    switch (target) {
    case 0x0BF446u:
        sub_0BF446(m, r);                           /* handler, ends in rts */
        break;
    case 0x0BF444u:                                 /* 0x0BF444 rts */
    case 0x0BF470u:                                 /* 0x0BF470 rts */
        break;
    default:                                        /* index past the table */
        return -1;                                  /* not decompiled */
    }

    r->a[7] = sp + 4u;                              /* the rts pops the caller's PC */
    return 0;
}
