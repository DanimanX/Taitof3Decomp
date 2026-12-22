#include "kk_auto.h"

/* ROM 0x089130: injected scene and object segments. Calls stop at callee entry.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_089130(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    switch (r->pc) {
    case 0x00089130u: goto L089130;
    default: return -1;
    }
L089130:
    /* 0x089130 move.w d0, d1 */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0]);
    /* 0x089132 mulu.w #$14, d0 */ r->d[0] = (uint32_t)(uint16_t)(uint16_t)r->d[0] * (uint16_t)0x14u;
    /* 0x089136 lea.l $ff54(a6, d0.w), a0 */ r->a[0] = r->a[6] - 0xACu + (uint32_t)(int16_t)r->d[0] * 1u;
    /* 0x08913C move.w d2, $4(a0) */ wr16(m, r->a[0] + 0x4u, (uint16_t)r->d[2]);
    /* 0x089140 clr.w $6(a0) */ wr16(m, r->a[0] + 0x6u, 0u);
    /* 0x089144 move.w d3, $8(a0) */ wr16(m, r->a[0] + 0x8u, (uint16_t)r->d[3]);
    /* 0x089148 clr.w $a(a0) */ wr16(m, r->a[0] + 0xAu, 0u);
    /* 0x08914C move.w $891a2(pc, d1.w), (a0) */ wr16(m, r->a[0], rd16(m, 0x000891A2u + (uint32_t)(int16_t)r->d[1] * 2u));
    /* 0x089150 nop  */ (void)0;
    /* 0x089152 nop  */ (void)0;
    /* 0x089154 move.l $8916a(pc, d1.w), $c(a0) */ wr32(m, r->a[0] + 0xCu, rd32(m, 0x0008916Au + (uint32_t)(int16_t)r->d[1] * 8u));
    /* 0x08915A nop  */ (void)0;
    /* 0x08915C nop  */ (void)0;
    /* 0x08915E move.l $8916e(pc, d1.w), $10(a0) */ wr32(m, r->a[0] + 0x10u, rd32(m, 0x0008916Eu + (uint32_t)(int16_t)r->d[1] * 8u));
    /* 0x089164 nop  */ (void)0;
    /* 0x089166 nop  */ (void)0;
    /* 0x089168 rts  */ r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;
}
