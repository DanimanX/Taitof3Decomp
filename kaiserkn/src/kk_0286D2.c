/* ROM 0x0286D2: insert sprite display node (code D4.w, x=0xA0, y=0x30+D1.w, prio=(D5.b<<24)|0x7FBC, attr=0x3B2) via Kk_003E3C. */
#include "kk_auto.h"

int Kk_0286D2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t d1w = (uint16_t)(r->d[1] & 0xFFFFu);
    uint16_t d4w = (uint16_t)(r->d[4] & 0xFFFFu);
    uint8_t d5b = (uint8_t)(r->d[5] & 0xFFu);

    r->a[7] = sp - 32u;                            /* 0x0286D2 movem.l d0-d5/a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->d[5]);
    wr32(m, r->a[7] + 24u, r->a[0]);
    wr32(m, r->a[7] + 28u, r->a[1]);

    r->d[0] = set_word(r->d[0], d4w);              /* 0x0286D6 move.w d4,d0 */
    r->d[2] = set_word(r->d[2], 0x00A0u);          /* 0x0286D8 move.w #$a0,d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)(0x0030u + d1w)); /* 0x0286DC..0x0286E0 move.w #$30,d3 ; add.w d1,d3 */
    r->d[4] = ((uint32_t)d5b << 24) | 0x00007FBCu; /* 0x0286E2..0x0286E8 move.b d5,d4 ; lsl.w #8,d4 ; swap d4 ; move.w #$7fbc,d4 */
    r->d[5] = set_word(r->d[5], 0x03B2u);          /* 0x0286EC move.w #$3b2,d5 */

    push_long(m, r, 0x000286F6u);                  /* 0x0286F0 jsr $3e3c.l */
    if (Kk_003E3C(m, r) < 0) {
        return -1;
    }

    r->d[0] = rd32(m, r->a[7] + 0u);               /* 0x0286F6 movem.l (a7)+,d0-d5/a0-a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->a[0] = rd32(m, r->a[7] + 24u);
    r->a[1] = rd32(m, r->a[7] + 28u);
    r->a[7] = sp + 4u;                             /* 0x0286FA rts */
    return 0;
}
