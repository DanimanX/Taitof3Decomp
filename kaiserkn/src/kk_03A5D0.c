/* ROM 0x03A5D0: AI handlers 0x03A5D0-0x03A5D9 (reached by call 0x03A5D0) */
#include "kk_auto.h"

/* handlers of this file that a table can jump to */
static int is_entry(uint32_t pc)
{
    return pc == 0x03A5D0u;
}

int Kk_03A5D0(const f3mem_t *m, f3regs_t *r)
{
dispatch:
    switch (r->pc) {
    case 0x03A5DAu: goto L_03A5DA;
    case 0x03A5E6u: goto L_03A5E6;
    default: goto L_03A5D0;
    }

L_03A5D0:
    push_long(m, r, 0x03A5D4u);                                        /* 0x03A5D0 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x03A5D4 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_03A5D0;                        /* 0x03A5D8 beq.b $3a5d0 */
L_03A5DA:
    r->a[4] = rd32(m, r->a[7]);                                        /* 0x03A5DA movea.l (a7)+, a4 */
    r->a[7] += 4u;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x2Du));          /* 0x03A5DC addi.w #$2d, d0 */
    push_long(m, r, 0x03A5E6u);                                        /* 0x03A5E0 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03A5E6:
    r->d[0] = 0u;                                                      /* 0x03A5E6 moveq #$0, d0 */
    r->pc = r->a[4];                                                   /* 0x03A5E8 jmp (a4) */
    if (is_entry(r->pc)) goto dispatch;
    return 0;
}
