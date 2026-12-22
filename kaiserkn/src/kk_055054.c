/* ROM 0x055054: start the win text of fighter A0 (nothing refers to it) */
#include "kk_auto.h"



int Kk_055054(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00055054u: goto L_055054;
    case 0x00055066u: goto L_055066;
    default: return -1;
    }

L_055054:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + 0x56u));             /* 0x055054 move.w $56(a0), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0xFF34u)); /* 0x055058 addi.w #$ff34, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                              /* 0x05505C move.w #$3, d1 */
    push_long(m, r, 0x00055066u);                                      /* 0x055060 jsr $5c6d8.l */
    r->pc = 0x0005C6D8u;
    return 0;
L_055066:
    wr16(m, a5 - 0x7EBCu, 0x0078u);                                    /* 0x055066 move.w #$78, -$7ebc(a5) */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x05506C rts  */
    return 0;
}
