/* ROM 0x0040DE: object-script opcode "move.l (A3)+,D0": fetch the next long
 * from the script stream, pass it to the 0x4216 guard (which arms the delay
 * counter at A4+0x44 with 1 only when the long is the 0x3FF0 terminator),
 * store it at A4+0x14, then fall into the shared epilogue at 0x41FE: record
 * the resumed script pointer at A4+0x1C and, when flag bit 13 of the word at
 * A4+0x5E is set and the counter at A4+0x44 is positive, add that counter to
 * the word at A4+0xB6.
 *
 *   0040DE  move.l (A3)+,D0
 *   0040E0  bsr.w  0x4216            ; leaf, modifies no register
 *   0040E4  move.l D0,$14(A4)
 *   0040E8  bra.w  0x41FE            ; tail call into the epilogue
 *   0041FE  move.l A3,$1C(A4)
 *   004202  bftst  $5E(A4){13:1}     ; bit 13 of the big-endian word = 0x0004
 *   004208  beq.b  0x4214
 *   00420A  move.w $44(A4),D0
 *   00420E  ble.b  0x4214            ; signed: only > 0 adds
 *   004210  add.w  D0,$B6(A4)
 *   004214  rts
 */
#include "ea_auto.h"

int Ea_0040DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4;
    uint16_t flags, cnt;

    /* 0x0040DE move.l (A3)+,D0 */
    r->d[0] = rd32(m, r->a[3]);
    r->a[3] += 4u;

    /* 0x0040E0 bsr.w 0x4216 : pushes 0x0040E4, the callee rts pops it */
    push_long(m, r, 0x0040E4u);
    Ea_004216(m, r);

    /* 0x0040E4 move.l D0,$14(A4) */
    wr32(m, r->a[4] + 0x14u, r->d[0]);

    /* 0x0040E8 bra.w 0x41FE (tail) */
    a4 = r->a[4];

    /* 0x0041FE move.l A3,$1C(A4) : A3 is the already incremented pointer */
    wr32(m, a4 + 0x1Cu, r->a[3]);

    /* 0x004202 bftst $5E(A4){13:1} ; 0x004208 beq.b 0x4214 */
    flags = rd16(m, a4 + 0x5Eu);
    if ((flags & 0x0004u) != 0u) {
        /* 0x00420A move.w $44(A4),D0 (high word of D0 is preserved) */
        cnt = rd16(m, a4 + 0x44u);
        r->d[0] = set_word(r->d[0], cnt);
        /* 0x00420E ble.b 0x4214 */
        if ((int16_t)cnt > 0) {
            /* 0x004210 add.w D0,$B6(A4) */
            wr16(m, a4 + 0xB6u, (uint16_t)(rd16(m, a4 + 0xB6u) + cnt));
        }
    }

    /* 0x004214 rts : pops the caller's return address */
    r->a[7] = sp + 4u;
    return 0;
}
