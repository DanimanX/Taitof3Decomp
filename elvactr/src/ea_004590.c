/* ROM 0x004590: pass the object's occupancy word at $46(a4) and its box
 * {Y=$4A(a4), Y-2} to 0x0BDD0E, then rebuild A0 from the two words that
 * callee left on the stack and keep the returned key in D0.w:
 *
 *   004590  move.w $46(a4),d0 ; move.w $4a(a4),d1 ; move.w d1,d2
 *   00459A  subi.w #$28,d1 ; subq.w #2,d2
 *   0045A0  move.w d2,-(a7) ; move.w d1,-(a7) ; move.w d0,-(a7)
 *   0045A6  jsr $0BDD0E
 *   0045AC  move.w (a7)+,d0 ; movea.l (a7)+,a0 ; rts
 *
 * 0x0BDD0E replaces the two lower pushed words: word = key, long = record
 * pointer.  The word it wrote lands in D0.w, the long fills A0. */
#include "ea_auto.h"

int Ea_004590(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint16_t d0, d1, d2;

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x46u));   /* 0x004590 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x4Au));   /* 0x004594 */
    r->d[2] = r->d[1];                                 /* 0x004598 move.w d1,d2 */
    d1 = (uint16_t)(r->d[1] - 0x28u);                  /* 0x00459A subi.w */
    d2 = (uint16_t)(r->d[2] - 2u);                     /* 0x00459E subq.w #2 */
    r->d[1] = set_word(r->d[1], d1);
    r->d[2] = set_word(r->d[2], d2);
    d0 = (uint16_t)r->d[0];

    push_word(m, r, d2);                               /* 0x0045A0 */
    push_word(m, r, d1);                               /* 0x0045A2 */
    push_word(m, r, d0);                               /* 0x0045A4 */
    push_long(m, r, 0x0045ACu);                        /* 0x0045A6 jsr */
    Ea_0BDD0E(m, r);

    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));     /* 0x0045AC move.w (a7)+,d0 */
    r->a[7] += 2u;
    r->a[0] = rd32(m, r->a[7]);                        /* 0x0045AE movea.l (a7)+,a0 */
    r->a[7] += 4u;
    r->a[7] = sp + 4u;                                 /* 0x0045B0 rts */
    return 0;
}
