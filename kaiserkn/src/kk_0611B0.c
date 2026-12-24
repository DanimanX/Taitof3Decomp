/* ROM 0x0611B0: step sprite animation slot 0 (D0=3, D4=0) via 0x05FB8A, then adjust A5+0x677E by -3 and reset D0.w=1 if D0.w==1, else D0.w+1. */
#include "kk_auto.h"

int Kk_0611B0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7] - 8u;                                    /* 0x0611B0 movem.l d0/d4,-(a7) */
    uint16_t d0w;

    r->a[7] = sp;
    wr32(m, sp + 0u, r->d[0]);
    wr32(m, sp + 4u, r->d[4]);

    r->d[0] = 3u;                                                  /* 0x0611B4 moveq #$3,d0 */
    r->d[4] = 0u;                                                  /* 0x0611B6 moveq #$0,d4 */
    push_long(m, r, 0x000611BEu);                                  /* 0x0611B8 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }

    sp = r->a[7];                                                  /* 0x0611BE movem.l (a7)+,d0/d4 */
    r->d[0] = rd32(m, sp + 0u);
    r->d[4] = rd32(m, sp + 4u);
    r->a[7] = sp + 8u;

    d0w = (uint16_t)r->d[0];
    if (d0w == 1u) {                                               /* 0x0611C2..0x0611C6 cmpi.w #$1,d0 ; bne.w $611d2 */
        r->d[0] = 0u;                                              /* 0x0611CA moveq #$0,d0 */
        wr16(m, a5 + 0x677Eu, (uint16_t)(rd16(m, a5 + 0x677Eu) + 0xFFFDu)); /* 0x0611CC addi.w #$fffd,$677e(a5) */
        d0w = 0u;
    }
    r->d[0] = set_word(r->d[0], (uint16_t)(d0w + 1u));             /* 0x0611D2 addq.w #$1,d0 */
    r->a[7] += 4u;                                                 /* 0x0611D4 rts */
    return 0;
}
