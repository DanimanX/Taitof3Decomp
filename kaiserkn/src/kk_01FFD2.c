/* ROM 0x01FFD2: set flag at (A4), copy word from A1 to A2+0x1C, check counter
 * at A5+0x615E+0xA0 against A2+4, branch or copy second word and jump to handler */
#include "kk_auto.h"

/* jump into another routine, whose rts goes back to our caller (older C does not set r->pc there) */
static int tail(const f3mem_t *m, f3regs_t *r, int (*fn)(const f3mem_t *, f3regs_t *), uint32_t target)
{
    uint32_t sp = r->a[7], ret = rd32(m, sp);

    r->pc = target;
    if (fn(m, r) < 0) return -1;
    if (r->pc != 0x000A86u && r->a[7] == sp + 4u) r->pc = ret;
    return 0;
}

int Kk_01FFD2(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    wr8(m, r->a[4], (uint8_t)(rd8(m, r->a[4]) | 0x1Au)); r->a[4] += 1u; /* 0x01FFD2 ori.b #$1a, (a4)+ */
    wr16(m, a2 + 0x1Cu, rd16(m, r->a[1] + 0x08u));                     /* 0x01FFD6 move.w $8(a1), $1c(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x615Eu));           /* 0x01FFDC move.w $615e(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x00A0u)); /* 0x01FFE0 addi.w #$a0, d0 */
    if ((int16_t)(uint16_t)r->d[0] > (int16_t)rd16(m, a2 + 0x04u)) goto L_01FFF0; /* 0x01FFE4..0x01FFE8 cmp.w $4(a2), d0 ; bgt.b $1fff0 */
    wr16(m, a2 + 0x1Cu, rd16(m, r->a[1] + 0x0Au));                     /* 0x01FFEA move.w $a(a1), $1c(a2) */
L_01FFF0:
    r->a[0] = rd32(m, a2 + 0xAAu);                                     /* 0x01FFF0..0x01FFF4 movea.l $aa(a2), a0 ; jmp $75f8.w */
    return tail(m, r, Kk_0075F8, 0x0075F8u);
}
