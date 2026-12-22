/* ROM 0x036B40: AI handlers 0x036B40-0x036B5D (jsr 0377D8) */
#include "kk_auto.h"

/* handlers of this file that a table can jump to */
static int is_entry(uint32_t pc)
{
    return pc == 0x036B40u;
}

int Kk_036B40(const f3mem_t *m, f3regs_t *r)
{
dispatch:
    switch (r->pc) {
    case 0x036B5Cu: goto L_036B5C;
    default: goto L_036B40;
    }

L_036B40:
    r->a[4] = rd32(m, r->a[7]);                                        /* 0x036B40 movem.l (a7)+, a4 */
    r->a[7] += 4u;
L_036B44:
    push_long(m, r, 0x036B48u);                                        /* 0x036B44 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x036B48 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 3u) goto L_036B44;                        /* 0x036B4C cmpi.w #$3, d0; 0x036B50 beq.b $36b44 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x38u));          /* 0x036B52 addi.w #$38, d0 */
    push_long(m, r, 0x036B5Cu);                                        /* 0x036B56 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_036B5C:
    r->pc = r->a[4];                                                   /* 0x036B5C jmp (a4) */
    if (is_entry(r->pc)) goto dispatch;
    return 0;
}
