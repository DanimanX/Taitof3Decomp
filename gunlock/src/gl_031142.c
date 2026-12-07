/* ROM 0x031142: queue sprite/trail renderer 0x031E80 via 0x02941E if any of 4 beam slots are active */
#include "gl_auto.h"

int Gl_031142(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = 0u;
    uint16_t d0w;

    /* 0x031142..031154 moveq #0,d0 ; or.l $80/$98/$b0/$c8(a4),d0 ; bne.b $31158 */
    d0 |= rd32(m, a4 + 0x80u);
    d0 |= rd32(m, a4 + 0x98u);
    d0 |= rd32(m, a4 + 0xB0u);
    d0 |= rd32(m, a4 + 0xC8u);
    r->d[0] = d0;
    if (d0 == 0u) {
        r->a[7] += 4u;                                  /* 0x031156 rts */
        return 0;
    }

    /* 0x031158 move.w $45(a4),d0 ; addi.w #$fc,d0 */
    d0w = (uint16_t)(rd16(m, a4 + 0x45u) + 0x00FCu);
    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = 0x00031E80u;                              /* 0x031160 lea.l $31e80(pc),a0 */
    return Gl_02941E(m, r);                             /* 0x031164 jmp $2941e.l */
}
