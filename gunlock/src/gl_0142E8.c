/* ROM 0x0142E8: per-frame tick of the scanline/line-scroll effect. When the
 * mode word A5-0x5CE4 is negative it decrements the +0x40 timer and rebuilds
 * the gradient (0x14322) once it expires; otherwise it just advances the two
 * scroll accumulators A5-0x7F44/A5-0x7F48 and runs the 0x4028C0/0x4030C0
 * line-list builders. */
#include "gl_auto.h"

int Gl_0142E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t w;

    if ((int16_t)rd16(m, a5 - 0x5CE4u) < 0) {               /* 0x0142E8 tst.w ; bpl */
        w = (uint16_t)(rd16(m, r->a[4] + 0x40u) - 1u);      /* 0x0142EE subq.w #1 */
        wr16(m, r->a[4] + 0x40u, w);
        if ((w & 0x8000u) != 0u)
            return -1;  /* 0x0142F2 bmi.b $14322 (rebuild block 0x14322..0x1446C, not reached) */
    }

    wr32(m, a5 - 0x7F44u, rd32(m, a5 - 0x7F44u) + 0x15000u); /* 0x0142F4 addi.l */
    wr32(m, a5 - 0x7F48u, rd32(m, a5 - 0x7F48u) - 0x10000u); /* 0x0142FC subi.l */

    push_long(m, r, r->a[4]);                               /* 0x014304 move.l a4,-(a7) */
    r->a[4] = 0x004028C0u;                                  /* 0x014306 lea.l $4028c0,a4 */
    push_long(m, r, 0x00014312u);                           /* 0x01430C jsr $e2a8 */
    if (Gl_00E2A8(m, r) < 0)
        return -1;
    r->a[4] = 0x004030C0u;                                  /* 0x014312 lea.l $4030c0,a4 */
    push_long(m, r, 0x0001431Eu);                           /* 0x014318 jsr $de2e */
    if (Gl_00DE2E(m, r) < 0)
        return -1;

    r->a[4] = rd32(m, r->a[7]);                             /* 0x01431E movea.l (a7)+,a4 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                          /* 0x014320 rts */
    return 0;
}
