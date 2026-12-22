/* ROM 0x056C30: D0 = result code of the match (A5+0x631B) from the table 0x056C3E */
#include "kk_auto.h"

int Kk_056C30(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    r->d[0] = 0u;                                                      /* 0x056C30 moveq #$0, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a5 + 0x631Bu);          /* 0x056C32 move.b $631b(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x056C36 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x00056C3Eu + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x056C38 move.w $56c3e(pc, d0.w), d0 */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x056C3C rts  */
    return 0;
}
