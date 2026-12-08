/* ROM 0x099102: pick an 8-byte record from a ROM pointer table (indexed by the
 * entry D0) and copy its four words into the A4 struct fields $7C/$7E/$80/$82,
 * the record being chosen by the index word at 0x402310. */
#include "gl_auto.h"

int Gl_099102(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint32_t idx, base;

    push_long(m, r, a0);                          /* 0x099102 move.l a0,-(a7) */

    /* 0x099104 movea.l $9912a(pc,d0.w*4),a0
     * PC base = extension word 0x099106, displacement 0x24 -> table at 0x09912A
     * (the first byte after this routine's rts); index D0 scaled by 4. */
    r->a[0] = rd32(m, 0x09912Au + ((uint32_t)(int32_t)(int16_t)r->d[0] * 4u));

    /* 0x09910A move.w -$5cf0(a5),d0 : 0x408000 - 0x5CF0 = 0x402310,
     * .w op leaves the high word of D0 untouched. */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)rd16(m, 0x402310u);

    idx  = (uint32_t)(int32_t)(int16_t)r->d[0] * 8u;   /* index scale 8 */
    base = r->a[0];

    wr16(m, a4 + 0x7Cu, rd16(m, base + idx + 0u));    /* 0x09910E */
    wr16(m, a4 + 0x7Eu, rd16(m, base + idx + 2u));    /* 0x099114 */
    wr16(m, a4 + 0x80u, rd16(m, base + idx + 4u));    /* 0x09911A */
    wr16(m, a4 + 0x82u, rd16(m, base + idx + 6u));    /* 0x099120 */

    r->a[0] = rd32(m, r->a[7]);                       /* 0x099126 movea.l (a7)+,a0 */
    r->a[7] = sp + 4u;                                /* 0x099128 rts pops the PC */
    return 0;
}
