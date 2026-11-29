/* ROM 0x1590DA: probe the floor under an object twice — through the CEILING
 * scanner at 0x0BD6E0 with (x, y-0x14, y-4) and through the FLOOR scanner at
 * 0x0BD7E6 with the same arguments — then write height+0x10 to a4+0xBE and
 * height-0x10 to a4+0xC0 and tail-jump through the object's state handler
 * pointer at a4+0x14 (thunk 0x003AA0: movea.l $14(a4),a0 ; jmp (a0)).
 *
 *   1590DA  arg0 = w($46(a4)) ; arg1 = w($4a(a4)) ; push arg2=arg1-4,
 *           arg1=arg1-$14, arg0 ; jsr $0BD6E0
 *   1590F8  D3.w = popped word (height) ; A1 = popped long (surface block)
 *   1590FC  D3.w += $10 ; w($be(a4)) = D3.w
 *   159104  same three pushes ; jsr $0BD7E6
 *   159122  D3.w = height ; A1 = surface block ; D3.w -= $10 ; w($c0(a4)) = D3
 *   15912E  jmp $3AA0
 *
 * Both scanners save/restore D0-D3/A0-A2 themselves and only report through
 * the three stack words, so afterwards D0/D1/D2 hold the last pushed values,
 * A1 the second probe's block pointer and D3 the second height - $10. */
#include "ea_auto.h"

int Ea_1590DA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];                 /* entry SP: return address at (SP) */
    uint32_t a4 = r->a[4];
    uint16_t d0, d1, d2, d3;
    uint32_t a1;

    /* 0x1590DA..0x1590EA: arg0 = x, arg1 = y-$14, arg2 = y-4 */
    d0 = rd16(m, a4 + 0x0046u);                        /* 0x1590DA move.w $46(a4),d0 */
    r->d[0] = set_word(r->d[0], d0);
    d1 = rd16(m, a4 + 0x004Au);                        /* 0x1590DE move.w $4a(a4),d1 */
    r->d[1] = set_word(r->d[1], d1);
    d2 = d1;                                           /* 0x1590E2 move.w d1,d2 */
    r->d[2] = set_word(r->d[2], d2);
    d1 = (uint16_t)(d1 - 0x14u);                       /* 0x1590E4 subi.w #$14,d1 */
    r->d[1] = set_word(r->d[1], d1);
    d2 = (uint16_t)(d2 - 4u);                          /* 0x1590E8 subi.w #$4,d2 */
    r->d[2] = set_word(r->d[2], d2);

    /* 0x1590EC..0x1590F2: push arg2, arg1, arg0 ; jsr 0x0BD6E0 */
    push_word(m, r, d2);                               /* 0x1590EC move.w d2,-(a7) */
    push_word(m, r, d1);                               /* 0x1590EE move.w d1,-(a7) */
    push_word(m, r, d0);                               /* 0x1590F0 move.w d0,-(a7) */
    push_long(m, r, 0x001590F8u);                      /* 0x1590F2 jsr $bd6e0.l */
    Ea_0BD6E0(m, r);

    /* 0x1590F8..0x159100: D3.w = height, A1 = surface block */
    d3 = rd16(m, r->a[7]);                             /* 0x1590F8 move.w (a7)+,d3 */
    r->a[7] += 2u;
    r->d[3] = set_word(r->d[3], d3);
    a1 = rd32(m, r->a[7]);                             /* 0x1590FA movea.l (a7)+,a1 */
    r->a[7] += 4u;
    r->a[1] = a1;
    d3 = (uint16_t)(d3 + 0x10u);                       /* 0x1590FC addi.w #$10,d3 */
    r->d[3] = set_word(r->d[3], d3);
    wr16(m, a4 + 0x00BEu, d3);                         /* 0x159100 move.w d3,$be(a4) */

    /* 0x159104..0x159114: arg0 = x, arg1 = y-$14, arg2 = y-4 */
    d0 = rd16(m, a4 + 0x0046u);                        /* 0x159104 move.w $46(a4),d0 */
    r->d[0] = set_word(r->d[0], d0);
    d1 = rd16(m, a4 + 0x004Au);                        /* 0x159108 move.w $4a(a4),d1 */
    r->d[1] = set_word(r->d[1], d1);
    d2 = d1;                                           /* 0x15910C move.w d1,d2 */
    r->d[2] = set_word(r->d[2], d2);
    d1 = (uint16_t)(d1 - 0x14u);                       /* 0x15910E subi.w #$14,d1 */
    r->d[1] = set_word(r->d[1], d1);
    d2 = (uint16_t)(d2 - 4u);                          /* 0x159112 subi.w #$4,d2 */
    r->d[2] = set_word(r->d[2], d2);

    /* 0x159116..0x15911C: push arg2, arg1, arg0 ; jsr 0x0BD7E6 */
    push_word(m, r, d2);                               /* 0x159116 move.w d2,-(a7) */
    push_word(m, r, d1);                               /* 0x159118 move.w d1,-(a7) */
    push_word(m, r, d0);                               /* 0x15911A move.w d0,-(a7) */
    push_long(m, r, 0x00159122u);                      /* 0x15911C jsr $bd7e6.l */
    Ea_0BD7E6(m, r);

    /* 0x159122..0x15912A: D3.w = height-$10, A1 = surface block */
    d3 = rd16(m, r->a[7]);                             /* 0x159122 move.w (a7)+,d3 */
    r->a[7] += 2u;
    r->d[3] = set_word(r->d[3], d3);
    a1 = rd32(m, r->a[7]);                             /* 0x159124 movea.l (a7)+,a1 */
    r->a[7] += 4u;
    r->a[1] = a1;
    d3 = (uint16_t)(d3 - 0x10u);                       /* 0x159126 subi.w #$10,d3 */
    r->d[3] = set_word(r->d[3], d3);
    wr16(m, a4 + 0x00C0u, d3);                         /* 0x15912A move.w d3,$c0(a4) */

    /* 0x15912E jmp $3AA0: 0x003AA0 movea.l $14(a4),a0 ; 0x003AA4 jmp (a0).
     * This object type's script (words at 0x158F22: opcode 2 -> 0x1590DA,
     * opcode 3 -> 0x15934C) leaves slot +0x14 at 0x15934C, which runs the timed
     * effects and tail-jumps through slot +0x18; the final handler's rts
     * pops our caller's return address, so SP ends at entry SP + 4. Like
     * 0x003AA0/0x003A9A, resolve the RAM slot at run time. */
    a1 = rd32(m, a4 + 0x0014u);
    r->a[0] = a1;
    switch (a1) {
    case 0x0015934Cu:                              /* object step for this type */
        return Ea_15934C(m, r);
    case 0x00003AACu:                              /* no type step: shared body */
        return Ea_003AAC(m, r);
    default:                                       /* hook not translated */
        r->a[7] = sp + 4u;
        return -1;
    }
}
