/* ROM 0x061DD0: ending cutscene scroll task: each frame draw UI/HUD sprite slot 0 at X offset A5+0x67BA, then move that offset left by 2.25 px until it reaches -160 (0xFF60). */
#include "kk_auto.h"

int Kk_061DD0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x061DD0u:
        wr32(m, a5 + 0x67BAu, 0u);                                 /* 0x061DD0 move.l #$0,$67ba(a5) */
        break;
    case 0x061E0Eu:
        r->a[7] += 2u;                                             /* 0x061E0E addq.l #$2,a7 */
        break;                                                     /* 0x061E10 bra.w $61dd8 */
    default:
        return -1;
    }

    wr16(m, a5 + 0x677Eu, rd16(m, a5 + 0x67BAu));                  /* 0x061DD8 move.w $67ba(a5),$677e(a5) */
    r->d[0] = 6u;                                                  /* 0x061DDE moveq #$6,d0 */
    r->d[4] = 0u;                                                  /* 0x061DE0 moveq #$0,d4 */
    push_long(m, r, 0x00061DE8u);                                  /* 0x061DE2 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0)
        return -1;
    wr16(m, a5 + 0x677Eu, 0u);                                     /* 0x061DE8 move.w #$0,$677e(a5) */

    if ((int16_t)rd16(m, a5 + 0x67BAu) > (int16_t)0xFF60) {        /* 0x061DEE..0x061DF4 cmpi.w #$ff60,$67ba(a5) ; ble.b $61e00 */
        wr32(m, a5 + 0x67BAu, rd32(m, a5 + 0x67BAu) + 0xFFFDC000u); /* 0x061DF6 addi.l #$fffdc000,$67ba(a5) ; 0x061DFE bra.b $61e06 */
    } else {
        wr16(m, a5 + 0x67BAu, 0xFF60u);                            /* 0x061E00 move.w #$ff60,$67ba(a5) */
    }

    push_word(m, r, 1u);                                           /* 0x061E06 move.w #$1,-(a7) */
    push_long(m, r, 0x00061E0Eu);                                  /* 0x061E0A jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}
