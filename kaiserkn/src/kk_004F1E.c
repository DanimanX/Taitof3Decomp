/* ROM 0x004F1E: task-body segment entered from 0x004F14; pop previous task ID, copy (A5+0x13BE)>>2 to A5+0x13C0 when A5+0x13CB==0, and continue at 0x004234. */
#include "kk_auto.h"

int Kk_004F1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (r->pc != 0x00004F1Eu) {
        return -1;
    }

    r->a[7] += 2u;                                                 /* 0x004F1E addq.l #$2,a7 */
    if (rd8(m, a5 + 0x13CBu) == 0u) {                              /* 0x004F20..0x004F24 tst.b $13cb(a5) ; bne.w $4234 */
        uint16_t d0w = (uint16_t)(rd16(m, a5 + 0x13BEu) >> 2);     /* 0x004F28..0x004F2C move.w $13be(a5),d0 ; lsr.w #$2,d0 */
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, a5 + 0x13C0u, d0w);                                /* 0x004F2E move.w d0,$13c0(a5) */
    }
    r->pc = 0x00004234u;                                           /* 0x004F32 bra.w $4234 */
    return 0;
}
