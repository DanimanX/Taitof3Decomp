/* ROM 0x0326E4: index A2 and A3 sprite coordinate tables from low/high bytes of D4.w and tail-call 0x0326FA */
#include "gl_auto.h"

int Gl_0326E4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t base = 0x00035050u;                        /* 0x0326E4 lea.l $35050(pc),a2 */
    uint16_t d0w;

    r->a[2] = base;
    r->a[3] = base;                                     /* 0x0326E8 lea.l (a2),a3 */
    d0w = (uint16_t)(uint8_t)r->d[4];                   /* 0x0326EA..0x0326EC moveq #0,d0; move.b d4,d0 */
    d0w = (uint16_t)(d0w << 6);                         /* 0x0326EE lsl.w #6,d0 */
    r->a[2] += (uint32_t)(int32_t)(int16_t)d0w;         /* 0x0326F0 adda.w d0,a2 */

    d0w = (uint16_t)(r->d[4] & 0xFF00u);                /* 0x0326F2..0x0326F4 move.w d4,d0; clr.b d0 */
    d0w >>= 2;                                          /* 0x0326F6 lsr.w #2,d0 */
    r->d[0] = (uint32_t)d0w;
    r->a[3] += (uint32_t)(int32_t)(int16_t)d0w;         /* 0x0326F8 adda.w d0,a3 */

    return Gl_0326FA(m, r);                             /* falls through to 0x0326FA */
}
