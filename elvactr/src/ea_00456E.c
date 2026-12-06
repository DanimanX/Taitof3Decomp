/* ROM 0x00456E: pass the object's occupancy word at $46(a4) and its box
 * {Y=$4A(a4), Y-2} to 0x0BDB38, then rebuild A0 from the two words that
 * callee left on the stack and keep the returned key in D0.w:
 *
 *   00456E  move.w $46(a4),d0 ; move.w $4a(a4),d1 ; move.w d1,d2
 *   004578  subi.w #$28,d1 ; subq.w #2,d2
 *   00457E  move.w d2,-(a7) ; move.w d1,-(a7) ; move.w d0,-(a7)
 *   004584  jsr $0BDB38
 *   00458A  move.w (a7)+,d0 ; movea.l (a7)+,a0 ; rts
 *
 * 0x0BDB38 replaces the two lower pushed words: word = key, long = record
 * pointer.  The word it wrote lands in D0.w, the long fills A0. */
#include "ea_auto.h"

int Ea_00456E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint16_t d0, d1, d2;

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x46u));   /* 0x00456E */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x4Au));   /* 0x004572 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[1]);   /* 0x004576 move.w d1,d2 (low word only) */
    d1 = (uint16_t)(r->d[1] - 0x28u);                  /* 0x004578 subi.w */
    d2 = (uint16_t)(r->d[2] - 2u);                     /* 0x00457C subq.w #2 */
    r->d[1] = set_word(r->d[1], d1);
    r->d[2] = set_word(r->d[2], d2);
    d0 = (uint16_t)r->d[0];

    push_word(m, r, d2);                               /* 0x00457E */
    push_word(m, r, d1);                               /* 0x004580 */
    push_word(m, r, d0);                               /* 0x004582 */
    push_long(m, r, 0x00458Au);                        /* 0x004584 jsr */
    Ea_0BDB38(m, r);

    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));     /* 0x00458A move.w (a7)+,d0 */
    r->a[7] += 2u;
    r->a[0] = rd32(m, r->a[7]);                        /* 0x00458C movea.l (a7)+,a0 */
    r->a[7] += 4u;
    r->a[7] = sp + 4u;                                 /* 0x00458E rts */
    return 0;
}
