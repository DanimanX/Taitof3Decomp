/* ROM 0x060CD0: increment word A5+0x67BE, resetting high word to 0 and negating low word first when A5+0x67BE >= 3 (signed). */
#include "kk_auto.h"

int Kk_060CD0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d3w = rd16(m, a5 + 0x67BEu);                          /* 0x060CD0 move.w $67be(a5),d3 */

    r->d[3] = set_word(r->d[3], d3w);
    if ((int16_t)d3w >= 3) {                                       /* 0x060CD4..0x060CD8 cmpi.w #$3,d3 ; blt.w $60cec */
        uint32_t d3 = rd32(m, a5 + 0x67BEu) & 0x0000FFFFu;         /* 0x060CDC..0x060CE0 move.l $67be(a5),d3 ; andi.l #$ffff,d3 */
        d3 = set_word(d3, (uint16_t)(-(int16_t)(uint16_t)d3));     /* 0x060CE6 neg.w d3 */
        r->d[3] = d3;
        wr32(m, a5 + 0x67BEu, d3);                                 /* 0x060CE8 move.l d3,$67be(a5) */
    }
    wr16(m, a5 + 0x67BEu, (uint16_t)(rd16(m, a5 + 0x67BEu) + 1u)); /* 0x060CEC addq.w #$1,$67be(a5) */
    r->a[7] += 4u;                                                 /* 0x060CF0 rts */
    return 0;
}
