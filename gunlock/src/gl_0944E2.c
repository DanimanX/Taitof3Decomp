/* ROM 0x0944E2: build the spawn/anim parameter triple (D0 = 0x4984 + (byte at A4+0x41)<<7,
 * D1 = 0xE, D2 low word = 9) and tail into the shared helper at 0x002CCA, then rts. */
#include "gl_auto.h"

int Gl_0944E2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;

    r->a[0] = 0x00094544u;                          /* 0x0944E2 lea.l $94544(pc),a0 */

    d0 = (uint32_t)rd8(m, a4 + 0x41u);              /* 0x0944E8 moveq #0,D0 ; 0x0944EA move.b $41(a4),D0 */
    d0 = (uint32_t)(uint16_t)(d0 << 7);             /* 0x0944EE lsl.w #7,D0 */
    d0 = (uint32_t)(uint16_t)(d0 + 0x4984u);        /* 0x0944F0 addi.w #$4984,D0 */
    r->d[0] = d0;                                   /* moveq zeroed the whole long */

    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x000Eu;    /* 0x0944F4 move.w #$e,D1 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0009u;    /* 0x0944F8 move.w #$9,D2 (high word kept) */

    push_long(m, r, 0x00094502u);                   /* 0x0944FC jsr $2CCA.l */
    Gl_002CCA(m, r);                                /* callee pops that return address */

    r->a[7] = r->a[7] + 4u;                         /* 0x094502 rts pops the caller's PC */
    return 0;
}
