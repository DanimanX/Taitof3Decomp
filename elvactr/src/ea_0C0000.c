/* ROM 0x0C0000: push D4 onto the A4 stack and report a predicate.
 *   0C0000  move.l d4,-(a4)        A4 -= 4; long(A4) = D4
 *   0C0002  beq.b  $c000e          D4 == 0 -> D0 = 0, rts
 *   0C0004  jmp    $c2a16          tail-jump to 0x0C2A16:
 *                                    tst.w 0x38(a4) ; spl.b d0 ; ext.w d0 ; rts
 *                                  (A4 already decremented, so the word read is
 *                                  the caller's A4+0x34) -> D0 low word = FFFF
 *                                  when that word is >= 0, else 0000; D0's high
 *                                  word is untouched.
 *   0C000A  moveq  #-1,d0 ; rts    dead: the 0C0004 jmp never falls through
 *   0C000E  moveq  #0,d0           (whole 32-bit register)
 *   0C0010  rts
 *
 * The push happens on both paths, so gameplay that leaves D4 == 0 still writes
 * one long below A4 and returns D0 = 0. */
#include "ea_auto.h"

int Ea_0C0000(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d4 = r->d[4];
    uint32_t a4 = r->a[4] - 4u;

    wr32(m, a4, d4);                        /* 0x0C0000 move.l d4,-(a4) */
    r->a[4] = a4;

    if (d4 == 0u) {                         /* 0x0C0002 beq.b -> 0x0C000E */
        r->d[0] = 0u;                       /* 0x0C000E moveq #0,d0 */
        r->a[7] = sp + 4u;                  /* 0x0C0010 rts */
        return 0;
    }

    /* 0x0C0004 jmp 0x0C2A16: tst.w 0x38(a4) ; spl.b d0 ; ext.w d0 ; rts.
     * spl.b sets 0xFF when the word is plus (N = 0, i.e. >= 0), ext.w turns
     * that byte into the word FFFF/0000; the high word of D0 is preserved. */
    {
        int16_t v = (int16_t)rd16(m, a4 + 0x38u);
        uint16_t w = (v >= 0) ? (uint16_t)0xFFFFu : (uint16_t)0x0000u;

        r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    }
    r->a[7] = sp + 4u;                      /* the callee's rts pops the PC */
    return 0;
}
