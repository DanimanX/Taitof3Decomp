/* ROM 0x0A55B6: draw the two boot copyright strings. The last ROM word
 * (0x1FFFFE = 3) picks entry 3-1 = 2 of the PC-relative long table at
 * 0x0A55FC, i.e. the source string 0x0A5658; it is expanded into text RAM
 * 0x61CB80, then the literal 0x0A567E into text RAM 0x61CC80, both with
 * 0069F4 (byte -> count,byte) and a count byte of 8.
 *
 *   0A55B6  D0.w = ROM word 0x1FFFFE ; -1 ; <<2
 *   0A55C0  A0 = 0x0A55FC ; A0 = *(long *)(A0 + D0.w)   (brief indexed, scale 1)
 *   0A55CA  push 8, 0x61CB80, A0, call 0069F4 ; SP += 10
 *   0A55E0  push 8, 0x61CC80, 0x0A567E, call 0069F4 ; SP += 10
 *   0A55FA  rts
 */
#include "ea_auto.h"

int Ea_0A55B6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0, d0;

    /* 0x0A55B6 move.w $1ffffe.l,d0 ; 0x0A55BC subq.w #1 ; 0x0A55BE lsl.w #2 */
    d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, 0x001FFFFEu);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(((uint16_t)d0 - 1u) << 2);

    /* 0x0A55C0 lea.l $a55fc(pc),a0 */
    a0 = 0x000A55FCu;
    /* 0x0A55C6 movea.l (a0,d0.w),a0 */
    a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0);
    r->d[0] = d0;
    r->a[0] = a0;

    /* 0x0A55CA move.w #$8,-(a7) ; 0x0A55CE pea.l $61cb80 ; 0x0A55D4 pea.l (a0) */
    push_word(m, r, 0x0008u);
    push_long(m, r, 0x0061CB80u);
    push_long(m, r, a0);
    push_long(m, r, 0x000A55DCu);                  /* 0x0A55D6 jsr $69f4 */
    Ea_0069F4(m, r);
    r->a[7] = sp;                                  /* 0x0A55DC lea.l $a(a7),a7 */

    /* 0x0A55E0 move.w #$8,-(a7) ; 0x0A55E4 pea.l $61cc80 ; 0x0A55EA pea.l $a567e */
    push_word(m, r, 0x0008u);
    push_long(m, r, 0x0061CC80u);
    push_long(m, r, 0x000A567Eu);
    push_long(m, r, 0x000A55F6u);                  /* 0x0A55F0 jsr $69f4 */
    Ea_0069F4(m, r);
    r->a[7] = sp;                                  /* 0x0A55F6 lea.l $a(a7),a7 */

    r->a[7] = sp + 4u;                             /* 0x0A55FA rts */
    return 0;
}
