/* ROM 0x036B5E: AI handlers 0x036B5E-0x036B7B (reached by call 0x036B62) */
#include "kk_auto.h"

/* handlers of this file that a table can jump to */
static int is_entry(uint32_t pc)
{
    return pc == 0x036B5Eu;
}

int Kk_036B5E(const f3mem_t *m, f3regs_t *r)
{
dispatch:
    switch (r->pc) {
    case 0x036B7Au: goto L_036B7A;
    default: goto L_036B5E;
    }

L_036B5E:
    r->a[4] = rd32(m, r->a[7]);                                        /* 0x036B5E movem.l (a7)+, a4 */
    r->a[7] += 4u;
L_036B62:
    push_long(m, r, 0x036B66u);                                        /* 0x036B62 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x036B66 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 3u) goto L_036B62;                        /* 0x036B6A cmpi.w #$3, d0; 0x036B6E beq.b $36b62 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x2Eu));          /* 0x036B70 addi.w #$2e, d0 */
    push_long(m, r, 0x036B7Au);                                        /* 0x036B74 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_036B7A:
    r->pc = r->a[4];                                                   /* 0x036B7A jmp (a4) */
    if (is_entry(r->pc)) goto dispatch;
    return 0;
}
