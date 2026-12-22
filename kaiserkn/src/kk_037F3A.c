/* ROM 0x037F3A: AI handlers 0x037F3A-0x037F57 (reached by call 0x037F3E) */
#include "kk_auto.h"

/* handlers of this file that a table can jump to */
static int is_entry(uint32_t pc)
{
    return pc == 0x037F3Au;
}

int Kk_037F3A(const f3mem_t *m, f3regs_t *r)
{
dispatch:
    switch (r->pc) {
    case 0x037F56u: goto L_037F56;
    default: goto L_037F3A;
    }

L_037F3A:
    r->a[4] = rd32(m, r->a[7]);                                        /* 0x037F3A movem.l (a7)+, a4 */
    r->a[7] += 4u;
L_037F3E:
    push_long(m, r, 0x037F42u);                                        /* 0x037F3E jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x037F42 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 3u) goto L_037F3E;                        /* 0x037F46 cmpi.w #$3, d0; 0x037F4A beq.b $37f3e */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x38u));          /* 0x037F4C addi.w #$38, d0 */
    push_long(m, r, 0x037F56u);                                        /* 0x037F50 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_037F56:
    r->pc = r->a[4];                                                   /* 0x037F56 jmp (a4) */
    if (is_entry(r->pc)) goto dispatch;
    return 0;
}
