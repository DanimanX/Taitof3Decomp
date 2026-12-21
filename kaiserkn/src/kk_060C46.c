/* ROM 0x060C46: endless sprite-shake task; steps the A5+0x67BA / A5+0x67BE offset counters, copies their low words to A5+0x6782 / A5+0x677E, draws sprite slot 1 via 0x060C72 and yields 1 frame via jsr $A86. */
#include "kk_auto.h"

int Kk_060C46(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00060C46u:
        goto L_060C46;
    case 0x00060C6Cu:
        goto L_060C6C;
    default:
        return -1;
    }

L_060C6C:
    r->a[7] += 2u;                                                 /* 0x060C6C addq.l #$2,a7 */
                                                                   /* 0x060C6E bra.w $60c46 */
L_060C46:
    push_long(m, r, 0x00060C4Au);                                  /* 0x060C46 jsr $60ca6(pc) */
    if (Kk_060CA6(m, r) < 0)
        return -1;
    r->d[2] = rd32(m, a5 + 0x67BAu);                               /* 0x060C4A move.l $67ba(a5),d2 */
    wr16(m, a5 + 0x6782u, (uint16_t)r->d[2]);                      /* 0x060C4E move.w d2,$6782(a5) */
    push_long(m, r, 0x00060C56u);                                  /* 0x060C52 jsr $60cd0(pc) */
    if (Kk_060CD0(m, r) < 0)
        return -1;
    r->d[2] = rd32(m, a5 + 0x67BEu);                               /* 0x060C56 move.l $67be(a5),d2 */
    wr16(m, a5 + 0x677Eu, (uint16_t)r->d[2]);                      /* 0x060C5A move.w d2,$677e(a5) */
    push_long(m, r, 0x00060C64u);                                  /* 0x060C5E jsr $60c72.l */
    if (Kk_060C72(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                           /* 0x060C64 move.w #$1,-(a7) */
    push_long(m, r, 0x00060C6Cu);                                  /* 0x060C68 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}
