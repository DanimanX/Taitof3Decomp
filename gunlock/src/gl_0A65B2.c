/* ROM 0x0A65B2: pack two 16-bit fields read from A2-4 / A2-8 (offset by -0x30 / +0x60)
 * plus the constants $130 / $120 and the table pointer $C6FCE into D0-D3/A0, then
 * call the 0x02EA7C helper with them. */
#include "gl_auto.h"

int Gl_0A65B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a2 = r->a[2];

    /* 0x0A65B2  movem.l d0-d3/a0,-(a7)  -> 5 longs pushed, D0 lowest */
    r->a[7] = sp - 20u;
    wr32(m, sp - 20u + 0u,  r->d[0]);
    wr32(m, sp - 20u + 4u,  r->d[1]);
    wr32(m, sp - 20u + 8u,  r->d[2]);
    wr32(m, sp - 20u + 12u, r->d[3]);
    wr32(m, sp - 20u + 16u, r->a[0]);

    /* 0x0A65B6  move.w -$4(a2),d0   (A2 = 0x4103F8 -> 0x4103F4, zero-extended) */
    r->d[0] = (uint32_t)rd16(m, a2 - 4u);
    /* 0x0A65BA  move.w -$8(a2),d1   (0x4103F0, zero-extended) */
    r->d[1] = (uint32_t)rd16(m, a2 - 8u);
    /* 0x0A65BE  addi.l #$FFFFFFD0,d0  (d0 -= 0x30, full 32-bit) */
    r->d[0] = r->d[0] + 0xFFFFFFD0u;
    /* 0x0A65C4  addi.l #$60,d1       (d1 += 0x60, full 32-bit) */
    r->d[1] = r->d[1] + 0x00000060u;
    /* 0x0A65CA  move.w #$130,d2      (word move clears the high half) */
    r->d[2] = 0x00000130u;
    /* 0x0A65CE  move.w #$120,d3 */
    r->d[3] = 0x00000120u;
    /* 0x0A65D2  lea.l $C6FCE.l,a0 */
    r->a[0] = 0x000C6FCEu;

    /* 0x0A65D8  jsr $2EA7C.l  (callee pops the return address itself) */
    push_long(m, r, 0x000A65DEu);
    Gl_02EA7C(m, r);

    /* 0x0A65DE  movem.l (a7)+,d0-d3/a0  (a7 is back at sp-20 after the call) */
    r->d[0] = rd32(m, sp - 20u + 0u);
    r->d[1] = rd32(m, sp - 20u + 4u);
    r->d[2] = rd32(m, sp - 20u + 8u);
    r->d[3] = rd32(m, sp - 20u + 12u);
    r->a[0] = rd32(m, sp - 20u + 16u);
    r->a[7] = sp;

    /* 0x0A65E2  rts  (pops the caller's return address) */
    r->a[7] = sp + 4u;
    return 0;
}
