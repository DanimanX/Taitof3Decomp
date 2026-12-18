/* ROM 0x0618C8: step negative countdown at A5+0x677E every 3 calls via subcounter A5+0x67BA, or clear 0x677E long when >= 0. */
#include "kk_auto.h"

int Kk_0618C8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int16_t timer = (int16_t)rd16(m, a5 + 0x677Eu); /* 0x0618C8 tst.w $677e(a5) */

    if (timer >= 0) {                               /* 0x0618CC bge.w $618ec */
        wr32(m, a5 + 0x677Eu, 0u);                  /* 0x0618EC move.l #$0, $677e(a5) */
        r->a[7] += 4u;                              /* 0x0618F4 rts */
        return 0;
    }

    uint16_t sub = rd16(m, a5 + 0x67BAu);           /* 0x0618D0 move.w $67ba(a5), d0 */
    r->d[0] = set_word(r->d[0], sub);
    if ((int16_t)sub >= 2) {                        /* 0x0618D4..0x0618D8 cmpi.w #$2, d0 ; blt.w $618e6 */
        wr16(m, a5 + 0x677Eu, (uint16_t)(timer + 4)); /* 0x0618DC addq.w #$4, $677e(a5) */
        wr16(m, a5 + 0x67BAu, 0u);                  /* 0x0618E0 move.w #$0, $67ba(a5) */
    }
    wr16(m, a5 + 0x67BAu, (uint16_t)(rd16(m, a5 + 0x67BAu) + 1u)); /* 0x0618E6 addq.w #$1, $67ba(a5) */
    r->a[7] += 4u;                                  /* 0x0618EA rts */
    return 0;
}
