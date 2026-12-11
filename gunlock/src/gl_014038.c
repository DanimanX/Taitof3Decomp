/* ROM 0x014038: initialize stage-3 terrain scroll layer and fall through to 0x014056. */
#include "gl_auto.h"

int Gl_014038(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr16(m, a4 + 0x16u, 0x0103u);                   /* 0x014038 move.w #$103, $16(a4) */
    r->d[0] = 0x00020000u;                          /* 0x01403E move.l #$20000, d0 */
    r->d[1] = set_word(r->d[1], 0xAAABu);           /* 0x014044 move.w #$aaab, d1 */
    r->a[0] = 0x00014070u;                          /* 0x014048 lea.l $14070(pc), a0 */
    push_long(m, r, 0x00014050u);                   /* 0x01404C jsr $13250(pc) */
    if (Gl_013250(m, r) < 0)
        return -1;
    wr32(m, a4, 0x00014056u);                       /* 0x014050 move.l #$14056, (a4) */
    return Gl_014056(m, r);                         /* 0x014056 fallthrough */
}
