/* ROM 0x063F1C: clear object-manager work RAM state at 0x401F2C..0x401F4F and zero 0x800 words at 0x401F94..0x402F93. */
#include "pb_auto.h"

int Pb_063F1C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x00401F94u;
    uint16_t d0w = 0x07FFu;

    wr16(m, a5 - 0x60D4u, 0u);                      /* 0x063F1C clr.w -$60d4(a5) */
    wr16(m, a5 - 0x60D2u, 0u);                      /* 0x063F20 clr.w -$60d2(a5) */
    wr32(m, a5 - 0x60D0u, 0u);                      /* 0x063F24 clr.l -$60d0(a5) */

    do {                                            /* 0x063F28..0x063F36 */
        wr16(m, a0, 0u);                            /* 0x063F34 move.w d1, (a0)+ */
        a0 += 2u;
    } while ((uint16_t)(d0w--) != 0u);              /* 0x063F36 dbra d0, $63f34 */

    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], 0xFFFFu);
    r->d[1] = 0u;                                   /* 0x063F32 moveq #$0, d1 */

    wr32(m, a5 - 0x60BCu, 0u);                      /* 0x063F3A move.l #$0, -$60bc(a5) */
    wr32(m, a5 - 0x60B8u, 0u);                      /* 0x063F42 move.l #$0, -$60b8(a5) */
    wr16(m, a5 - 0x60B4u, 0u);                      /* 0x063F4A move.w #$0, -$60b4(a5) */
    wr16(m, a5 - 0x60B2u, 0u);                      /* 0x063F50 move.w #$0, -$60b2(a5) */
    wr16(m, a5 - 0x60CCu, 0u);                      /* 0x063F56 move.w #$0, -$60cc(a5) */
    wr16(m, a5 - 0x60CAu, 0u);                      /* 0x063F5C move.w #$0, -$60ca(a5) */
    wr16(m, a5 - 0x60C8u, 0u);                      /* 0x063F62 move.w #$0, -$60c8(a5) */
    wr16(m, a5 - 0x60C6u, 0u);                      /* 0x063F68 move.w #$0, -$60c6(a5) */

    r->a[7] += 4u;                                  /* 0x063F6E rts */
    return 0;
}
