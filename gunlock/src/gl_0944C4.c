/* ROM 0x0944C4: build a spawn/anim parameter (0x4984 + (byte at A4+0x41)<<7) in D0
 * with type 0x0E in D1 and call the shared object helper at 0x002C50. */
#include "gl_auto.h"

int Gl_0944C4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;

    r->a[0] = 0x00094526u;                         /* 0x0944C4 lea.l $94526(pc),a0 */

    d0 = (uint32_t)rd8(m, a4 + 0x41u);             /* 0x0944CA moveq #0,d0 ; move.b $41(a4),d0 */
    d0 = (uint32_t)(uint16_t)(d0 << 7);            /* 0x0944D0 lsl.w #7,d0 */
    d0 = (uint32_t)(uint16_t)(d0 + 0x4984u);       /* 0x0944D2 addi.w #$4984,d0 */
    r->d[0] = d0;

    r->d[1] = 0x0000000Eu;                         /* 0x0944D6 move.w #$e,d1 */

    push_long(m, r, 0x000944E0u);                  /* 0x0944DA jsr $2c50.l */
    Gl_002C50(m, r);

    r->a[7] = r->a[7] + 4u;                        /* 0x0944E0 rts */
    return 0;
}
