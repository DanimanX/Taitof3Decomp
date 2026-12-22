/* ROM 0x02EC9A: choose one of three actions, then jump to the saved callback.
 * The extra_code row starts at the MOVEM mask. Enter at $2ec9a, $2ec9e or $2ecb6. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_02EC9C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0002EC9Eu: goto L_02EC9E;   /* other entry of this span */
    case 0x0002ECB6u: goto L_02ECB6;
    default: goto L_02EC9A;
    }

L_02EC9A:
    r->a[4] = rd32(m, r->a[7]);                                        /* 0x02EC9A..0x02EC9C movem.l (a7)+, a4 */
    r->a[7] += 4u;
L_02EC9E:
    push_long(m, r, 0x0002ECA2u);                                        /* 0x02EC9E jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x02ECA2 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 3u) goto L_02EC9E;                        /* 0x02ECA6 cmpi.w #$3, d0; 0x02ECAA beq.b $2ec9e */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x36u));          /* 0x02ECAC addi.w #$36, d0 */
    push_long(m, r, 0x0002ECB6u);                                        /* 0x02ECB0 jsr $2a96a.l */
    return leave(r, 0x0002A96Au);
L_02ECB6:
    return leave(r, r->a[4]);                                          /* 0x02ECB6 jmp (a4) */
}
