/* ROM 0x12D756: tail of the text-sprite call — forward three arguments to
 * the text dispatcher Ea_12C348 (the string in A1, plus the two words at
 * A6+0x0C/0x0E), then tear down the caller's frame: discard the three
 * arguments and the dispatcher's word arguments, restore D0-D7/A0-A4 from
 * the frame, unlk A6 and return through the frame's saved return address.
 *
 *   12D756  move.w $e(a6),-(a7)
 *   12D75A  move.w $c(a6),-(a7)
 *   12D75E  move.l a1,-(a7)
 *   12D760  bsr.w 0x12C348
 *   12D764  lea $12(a7),a7          (drop the args + dispatcher)
 *   12D768  movem.l (a7)+,D0-D7/A0-A4 (13 longs, 0x34 bytes)
 *   12D76C  unlk a6                 (A7 = A6 ; A6 = long(A6) ; A7 += 4)
 *   12D76E  rts
 *
 * Capture: injected at 0x0105B8 with a synthetic frame A6 = 0x41A400 whose
 * [A6] = 0x0000BEEF, [A6+4] = 0x0041A800 (the exit PC), [A6+0xC] = 0x40,
 * [A6+0xE] = 0x60; A1 = the ROM string "CREDIT" at 0x10666. The stack args
 * make (A6+0x18)&0xF = 8, so the dispatcher picks the ninth table pair
 * (handler 0x12C40A, font 0x12CAEE) and queues six 18-byte text records into
 * sprite queue 0 at A5+0x1D00, counting A5+0x1CF0 down 0x20 -> 0x1A. */
#include "ea_auto.h"

int Ea_12D756(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint32_t f;
    int rc, i;

    push_word(m, r, rd16(m, a6 + 0x000Eu));        /* 0x12D756 */
    push_word(m, r, rd16(m, a6 + 0x000Cu));        /* 0x12D75A */
    push_long(m, r, r->a[1]);                      /* 0x12D75E */
    push_long(m, r, 0x0012D764u);                  /* 0x12D760 bsr.w $12c348 */
    rc = Ea_12C348(m, r);
    if (rc < 0)
        return rc;
    r->a[7] += 0x12u;                              /* 0x12D764 lea $12(a7),a7 */

    for (i = 0; i < 8; i++)                        /* 0x12D768 movem.l (a7)+ */
        r->d[i] = rd32(m, r->a[7] + 4u * (uint32_t)i);
    for (i = 0; i < 5; i++)
        r->a[i] = rd32(m, r->a[7] + 32u + 4u * (uint32_t)i);
    r->a[7] += 52u;

    f = r->a[6];                                   /* 0x12D76C unlk a6 */
    r->a[7] = f;
    r->a[6] = rd32(m, f);
    r->a[7] = f + 4u;                              /* 0x12D76E rts pops at f+4 */
    r->a[7] += 4u;
    return 0;
}
