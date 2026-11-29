/* ROM 0x004126: script-stream opcode "call": pop the next long stream
 * pointer from (A3)+ into D0, push the advanced stream pointer onto the
 * small stack rooted at A4+0x20 (grows downwards), then continue in the
 * shared tail at 0x41FE (store the stream pointer at A4+0x1C and, when the
 * flag bit 13 of A4+0x5E is set, add the signed word A4+0x44 to A4+0xB6
 * if it is positive).
 *
 *   004126  move.l  (A3)+,D0        ; next pointer from the stream
 *   004128  movea.l $20(A4),A0      ; top of the pushed-pointer list
 *   00412C  move.l  A3,-(A0)        ; push the advanced stream pointer
 *   00412E  move.l  A0,$20(A4)      ; save the new top
 *   004132  movea.l D0,A3           ; follow the pointer
 *   004134  bra.w   $41FE           ; shared tail
 *   -- tail --
 *   0041FE  move.l  A3,$1C(A4)
 *   004202  bftst   $5E(A4){13:1}   ; bit 2 of the word at A4+0x5E
 *   004208  beq.b   $4214
 *   00420A  move.w  $44(A4),D0
 *   00420E  ble.b   $4214
 *   004210  add.w   D0,$B6(A4)
 *   004214  rts
 *
 * Only A0, A3 and D0 change, plus the two list slots and the writes of the
 * tail. */
#include "ea_auto.h"

int Ea_004126(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3], a4 = r->a[4], a0;
    uint32_t d0;

    /* 0x004126: pop the long stream pointer and advance past it. */
    d0 = rd32(m, a3);
    a3 += 4u;

    /* 0x004128..0x00412E: push A3 on the list rooted at A4+0x20. */
    a0 = rd32(m, a4 + 0x0020u);
    a0 -= 4u;
    wr32(m, a0, a3);
    wr32(m, a4 + 0x0020u, a0);
    r->a[0] = a0;

    /* 0x004132..0x004134: switch the stream to the popped pointer. */
    a3 = d0;
    r->a[3] = a3;

    /* 0x0041FE: remember the current stream position. */
    wr32(m, a4 + 0x001Cu, a3);

    /* 0x004202..0x004210: per-frame accumulator when flag bit 13 is set. */
    if ((rd16(m, a4 + 0x005Eu) & 0x0004u) != 0u) {
        d0 = (d0 & 0xFFFF0000u) | (uint32_t)rd16(m, a4 + 0x0044u);
        if ((int16_t)(d0 & 0xFFFFu) > 0) {
            uint16_t acc = rd16(m, a4 + 0x00B6u);
            wr16(m, a4 + 0x00B6u, (uint16_t)(acc + (uint16_t)d0));
        }
    }
    r->d[0] = d0;

    /* 0x004214: rts pops the caller's PC. */
    r->a[7] = r->a[7] + 4u;
    return 0;
}
