/* ROM 0x0B510E: clear active AI candidate/path buffer pair (0x41DFF0/0x41E7F0 or 0x41CFF0/0x41D7F0), reset A0+0xA2, increment A0+0xA0, and exit at 0x0B50F4. */
#include "pb_auto.h"

int Pb_0B510E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1, a2;
    uint16_t d0w;

    if ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) {      /* 0x0B510E..0x0B5116 btst.b #$7, $41f83e.l ; beq.b $b5126 */
        a1 = 0x0041DFF0u;                           /* 0x0B5118 lea.l $41dff0.l, a1 */
        a2 = 0x0041E7F0u;                           /* 0x0B511E lea.l $41e7f0.l, a2 */
    } else {
        a1 = 0x0041CFF0u;                           /* 0x0B5126 lea.l $41cff0.l, a1 */
        a2 = 0x0041D7F0u;                           /* 0x0B512C lea.l $41d7f0.l, a2 */
    }

    d0w = 0x007Fu;                                  /* 0x0B5132 move.w #$7f, d0 */
    do {
        wr32(m, a1 + 0u, 0u);                       /* 0x0B5136 clr.l (a1)+ */
        wr32(m, a1 + 4u, 0u);                       /* 0x0B5138 clr.l (a1)+ */
        wr32(m, a1 + 8u, 0u);                       /* 0x0B513A clr.l (a1)+ */
        wr32(m, a1 + 12u, 0u);                      /* 0x0B513C clr.l (a1)+ */
        a1 += 16u;
        wr32(m, a2 + 0u, 0u);                       /* 0x0B513E clr.l (a2)+ */
        wr32(m, a2 + 4u, 0u);                       /* 0x0B5140 clr.l (a2)+ */
        wr32(m, a2 + 8u, 0u);                       /* 0x0B5142 clr.l (a2)+ */
        wr32(m, a2 + 12u, 0u);                      /* 0x0B5144 clr.l (a2)+ */
        a2 += 16u;
        d0w = (uint16_t)(d0w - 1u);                 /* 0x0B5146 dbra d0, $b5136 */
    } while (d0w != 0xFFFFu);

    r->d[0] = set_word(r->d[0], d0w);
    r->a[1] = a1;
    r->a[2] = a2;
    wr16(m, a0 + 0xA2u, 0u);                        /* 0x0B514A..0x0B50EA bra.b $b50ea ; clr.w $a2(a0) */
    wr16(m, a0 + 0xA0u, (uint16_t)(rd16(m, a0 + 0xA0u) + 1u)); /* 0x0B50EE addi.w #$1, $a0(a0) */
    /* stops at 0x0B50F4 (F3_EXIT=0B50F4 F3_INJECT_ABORT=1), SP stays at entry_SP */
    return 0;
}
