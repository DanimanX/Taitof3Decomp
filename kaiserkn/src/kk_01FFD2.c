/* ROM 0x01FFD2: set flag at (A4), copy word from A1 to A2+0x1C, check counter
 * at A5+0x615E+0xA0 against A2+4, branch or copy second word and jump to handler */
#include "kk_auto.h"

int Kk_01FFD2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a1 = r->a[1];
    uint32_t d0;

    /* 0x01FFD2: ori.b #$1a, (a4)+ — OR 0x1A into byte at A4, post-increment A4 by 1 */
    {
        uint32_t v = rd8(m, a4) | 0x1A;
        wr8(m, a4, (uint8_t)v);
        r->a[4] = a4 + 1u;
    }

    /* 0x01FFD6: move.w $8(a1), $1c(a2) */
    wr16(m, a2 + 0x1Cu, rd16(m, a1 + 0x8u));

    /* 0x01FFDC: move.w $615e(a5), d0 */
    d0 = rd16(m, a5 + 0x615Eu);

    /* 0x01FFE0: addi.w #$a0, d0 */
    d0 = (uint32_t)(uint16_t)(d0 + 0x00A0u);

    /* 0x01FFE4: cmp.w $4(a2), d0 — compare d0 (signed) with word at A2+4 */
    {
        int32_t d0s = (int32_t)(int16_t)d0;
        int32_t mem = (int32_t)(int16_t)rd16(m, a2 + 0x4u);

        /* 0x01FFE8: bgt.b $1fff0 — branch if d0 > mem (signed) */
        if (d0s > mem) {
            /* 0x01FFF0: movea.l $aa(a2), a0 */
            r->a[0] = rd32(m, a2 + 0xAAu);
            /* 0x01FFF4: jmp $75f8.w — jump to target (callee handles stack) */
            return Kk_0075F8(m, r);
        }
    }

    /* 0x01FFEA: move.w $a(a1), $1c(a2) */
    wr16(m, a2 + 0x1Cu, rd16(m, a1 + 0xAu));

    /* 0x01FFF0: movea.l $aa(a2), a0 */
    r->a[0] = rd32(m, a2 + 0xAAu);

    /* 0x01FFF4: jmp $75f8.w — jump to target (callee handles stack) */
    return Kk_0075F8(m, r);
}
