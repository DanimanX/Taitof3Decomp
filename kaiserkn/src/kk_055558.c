/* ROM 0x055558, 0x05555C: scroll offset of a character: table 0x055584 by the character at A0+0x56 and by the side of the screen,
 * added to A5-0x7EE4. */
#include "kk_auto.h"

int Kk_055558(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x05555Cu: goto L_05555C;
    default: goto L_055558;
    }
L_055558:
    r->d[1] = set_word(r->d[1], 0x0000u);                              /* 0x055558 move.w #$0, d1 */
L_05555C:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + 0x56u));             /* 0x05555C move.w $56(a0), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x055560 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x055562 add.w d0, d0 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[0] + 0x04u));             /* 0x055564 move.w $4(a0), d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] - rd16(m, r->a[5] + 0x616Au))); /* 0x055568 sub.w $616a(a5), d6 */
    if ((int16_t)(uint16_t)r->d[6] >= 0x38) goto L_055576;             /* 0x05556C cmpi.w #$38, d6 ; 0x055570 bge.w $55576 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0002u)); /* 0x055574 addq.w #$2, d0 */
L_055576:
    r->d[0] = set_word(r->d[0], rd16(m, 0x055584u + (uint32_t)((int32_t)(int16_t)r->d[0]))); /* 0x055576 move.w $55584(pc, d0.w), d0 ; DATA 0x055584-0x0555B3: 12 pairs of words */
    wr16(m, r->a[5] - 0x7EE4u, (uint16_t)(rd16(m, r->a[5] - 0x7EE4u) + (uint16_t)r->d[0])); /* 0x05557A add.w d0, -$7ee4(a5) */
    r->d[1] = set_word(r->d[1], 0x0008u);                              /* 0x05557E move.w #$8, d1 */
    r->pc = rd32(m, r->a[7]);                                          /* 0x055582 rts */
    r->a[7] += 4u;
    return 0;
}
