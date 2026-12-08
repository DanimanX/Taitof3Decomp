/* ROM 0x051FC2: per-slot "turret ready" gate. Compares the camera-relative
 * X at A5-0x5CF0 plus 0x80 with the slot's trigger X at (A3)+0xA:
 *
 *   051FC2  D0 = zero_ext(word(A5-0x5CF0))
 *   051FC8  D0.w += 0x80
 *   051FCC  cmp.w $a(a3),d0 ; 0x051FD0 blt.w $520FC   (D0 signed < trigger)
 *   051FD4  ... slot state 0x51FEA, timer, spawn/render path ...
 *   051FEA  ... (continuation state entered through (A3)) ...
 *   0520FC  rts
 *
 * In every captured call D0 = 0x81 and the trigger word is larger, so the
 * routine returns at 0x520FC and D0 is all that changes. The rest of the
 * routine (0x051FD4..0x0520FC) calls 0x4B4F6, 0x3A982, 0x4B69A and 0x48B8A,
 * none of which is translated yet, so that path is marked "-1" (undecompiled)
 * instead of being guessed. */
#include "gl_auto.h"

int Gl_051FC2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a3 = r->a[3];
    uint16_t d0;

    r->d[0] = 0u;                                      /* 0x051FC2 moveq #$0,d0 */
    d0 = rd16(m, a5 - 0x5CF0u);                        /* 0x051FC4 move.w -$5cf0(a5),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    d0 = (uint16_t)(d0 + 0x0080u);                     /* 0x051FC8 addi.w #$80,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;

    if ((int16_t)d0 < (int16_t)rd16(m, a3 + 0x0Au)) {  /* 0x051FCC cmp.w $a(a3),d0 ; 0x051FD0 blt.w */
        r->a[7] += 4u;                                 /* 0x0520FC rts */
        return 0;
    }

    /* 0x051FD4..0x0520FA: slot animation/fire state machine. No capture
     * reaches it (the captured trigger words are always above D0), and it
     * needs 0x4B4F6, 0x3A982, 0x4B69A and 0x48B8A, which are not translated. */
    return -1;
}
