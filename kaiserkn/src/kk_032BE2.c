/* ROM 0x032BE2: AI hold loop: request action 0x1B in A2+0x58 and yield a frame through 0x02A8A2 (then repeat while D6 bit 29 is set, else go to 0x032B90). */
#include "kk_auto.h"

int Kk_032BE2(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[2] + 0x58u, 0x001Bu);                             /* 0x032BE2 move.w #$1b,$58(a2) */
    push_long(m, r, 0x00032BEEu);                                  /* 0x032BE8 jsr $2a8a2.l */
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1,-(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
    /* after the yield (no capture reaches it yet, not counted): 0x032BEE beq.w $32b90 ;
     * 0x032BF2 btst #$1d,d6 ; 0x032BF6 beq.w $32b90 ; 0x032BFA bra.w $32be2 */
}
