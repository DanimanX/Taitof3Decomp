/* ROM 0x09D9A2: add a global delta to a frame field, run the 0x29DC2 processor, and clear (A4) if D1+0xE0 > 0x1C0 */
#include "gl_auto.h"

int Gl_09D9A2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    /* 0x09D9A2 move.l -$294c(a5), d0   (A5-0x294C = 0x4056B4) */
    uint32_t d0 = rd32(m, r->a[5] - 0x294Cu);

    /* 0x09D9A6 add.l d0, $c(a4) */
    wr32(m, r->a[4] + 0x0Cu, rd32(m, r->a[4] + 0x0Cu) + d0);

    /* 0x09D9AA movem.l $8(a4), d0-d2 */
    r->d[0] = rd32(m, r->a[4] + 0x08u);
    r->d[1] = rd32(m, r->a[4] + 0x0Cu);
    r->d[2] = rd32(m, r->a[4] + 0x10u);

    /* 0x09D9B0 lea.l $c49be.l, a0 */
    r->a[0] = 0x000C49BEu;

    /* 0x09D9B6 move.w $46(a4), d3 (sign-extended to long) */
    r->d[3] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4] + 0x46u);

    /* 0x09D9BA move.w $44(a4), d4 (sign-extended to long) */
    r->d[4] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4] + 0x44u);

    /* 0x09D9BE jsr $29dc2.l */
    push_long(m, r, 0x09D9C4u);
    Gl_029DC2(m, r);

    /* 0x09D9C4 addi.w #$e0, d1 (only the low word changes) */
    r->d[1] = (r->d[1] & 0xFFFF0000u) |
              (uint16_t)((r->d[1] & 0xFFFFu) + 0x00E0u);

    /* 0x09D9C8 cmpi.w #$1c0, d1 ; 0x09D9CC bhi.b $9d9d0 (unsigned >) */
    if ((r->d[1] & 0xFFFFu) > 0x01C0u) {
        /* 0x09D9D0 clr.w (a4) */
        wr16(m, r->a[4] + 0x00u, 0u);
    }

    /* 0x09D9CE rts (fall-through) / 0x09D9D2 rts (branch target) */
    r->a[7] = sp + 4u;
    return 0;
}
