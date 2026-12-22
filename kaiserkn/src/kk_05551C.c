/* ROM 0x05551C: if A0+0x60 < 0, compare (A0+4 - A5+0x616A) against 0x38, add 0x200000 to A5-0x7EE4, and return D1.w = 8 (else 0). */
#include "kk_auto.h"

int Kk_05551C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a5 = r->a[5];
    uint16_t d6w;

    r->d[1] = set_word(r->d[1], 0u);                               /* 0x05551C move.w #$0,d1 */
    if ((int16_t)rd16(m, a0 + 0x60u) >= 0) {                       /* 0x055520..0x055524 tst.w $60(a0) ; bpl.w $55556 */
        r->a[7] += 4u;                                             /* 0x055556 rts */
        return 0;
    }

    d6w = (uint16_t)(rd16(m, a0 + 4u) - rd16(m, a5 + 0x616Au));    /* 0x055528..0x05552C move.w $4(a0),d6 ; sub.w $616a(a5),d6 */
    r->d[6] = set_word(r->d[6], d6w);
    if ((int16_t)d6w >= 0x0038) {                                  /* 0x055530..0x055538 cmpi.w #$38,d6 ; bge.w $5553a ; bra.b $5554a */
        wr32(m, a5 - 0x7EE4u, rd32(m, a5 - 0x7EE4u) + 0x00200000u); /* 0x05553A addi.l #$200000,-$7ee4(a5) */
        r->d[1] = set_word(r->d[1], 8u);                           /* 0x055542 move.w #$8,d1 ; 0x055546 bra.w $55556 */
    } else {
        wr32(m, a5 - 0x7EE4u, rd32(m, a5 - 0x7EE4u) + 0x00200000u); /* 0x05554A addi.l #$200000,-$7ee4(a5) */
        r->d[1] = set_word(r->d[1], 8u);                           /* 0x055552 move.w #$8,d1 */
    }

    r->a[7] += 4u;                                                 /* 0x055556 rts */
    return 0;
}
