/* ROM 0x02683A: select animated player sprite frame and tail-call Gl_002C50 */
#include "gl_auto.h"

int Gl_02683A(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w, d2w;
    uint8_t cf;

    /* 0x02683A tst.w (a4) ; bne.b $26844 */
    d0w = (uint16_t)r->d[0];
    if (rd16(m, r->a[4]) == 0u) {
        /* 0x02683E addi.w #$c40,d0 */
        d0w = (uint16_t)(d0w + 0x0C40u);
    } else {
        /* 0x026844 addi.w #$c80,d0 */
        d0w = (uint16_t)(d0w + 0x0C80u);
    }
    r->d[0] = set_word(r->d[0], d0w);

    /* 0x026848 addq.b #$1,$cf(a4) ; move.b $cf(a4),d2 */
    cf = (uint8_t)(rd8(m, r->a[4] + 0xCFu) + 1u);
    wr8(m, r->a[4] + 0xCFu, cf);
    /* 0x026850 lsr.b #$2,d2 ; andi.w #$7,d2 */
    d2w = (uint16_t)((cf >> 2) & 7u);
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;
    /* 0x026856 lea.l $26862(pc,d2.w*2),a0 */
    r->a[0] = 0x026862u + (uint32_t)(int32_t)(int16_t)d2w * 2u;
    /* 0x02685A nop ; moveq #$0,d1 */
    r->d[1] = 0u;
    /* 0x02685E jmp $2c50.w */
    return Gl_002C50(m, r);
}
