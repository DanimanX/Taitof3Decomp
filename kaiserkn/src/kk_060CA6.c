/* ROM 0x060CA6: step HUD/animation counter pair at A5+0x67BA (word) and A5+0x67BC (word). */
#include "kk_auto.h"

int Kk_060CA6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d3w = rd16(m, a5 + 0x67BAu);                          /* 0x060CA6 move.w $67ba(a5),d3 */

    r->d[3] = set_word(r->d[3], d3w);
    if ((int16_t)d3w >= 7) {                                       /* 0x060CAA..0x060CAE cmpi.w #$7,d3 ; blt.w $60cc8 */
        uint32_t d3 = rd32(m, a5 + 0x67BAu);                       /* 0x060CB2 move.l $67ba(a5),d3 */
        r->d[3] = d3;
        if ((int16_t)(uint16_t)d3 >= 0x18) {                       /* 0x060CB6..0x060CBA cmpi.w #$18,d3 ; bge.w $60cce */
            r->a[7] += 4u;                                         /* 0x060CCE rts */
            return 0;
        }
        wr16(m, a5 + 0x67BAu, 0u);                                 /* 0x060CBE move.w #$0,$67ba(a5) */
        wr32(m, a5 + 0x67BAu, rd32(m, a5 + 0x67BAu) + 1u);         /* 0x060CC4 addq.l #$1,$67ba(a5) */
    }
    wr16(m, a5 + 0x67BAu, (uint16_t)(rd16(m, a5 + 0x67BAu) + 1u)); /* 0x060CC8 addq.w #$1,$67ba(a5) */
    r->a[7] += 4u;                                                 /* 0x060CCC rts */
    return 0;
}
