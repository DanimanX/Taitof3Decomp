/* ROM 0x033486: update fighter status A2+0x67 via Kk_02A770 and exit to 0x030FBC if D2.w exceeds difficulty threshold table 0x03347E[A5+0x13BC]. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

/* ROM 0x001FF4: two PRNG steps: D0 = first word in the high half, second word in the low half. */
static int s_001FF4(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x001FF8u);                                    /* 0x001FF4 jsr $1ffa(pc) */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x001FF8 swap d0 */
    return Kk_001FFA(m, r);                                        /* falls into 0x001FFA */
}

int Kk_033486(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0334B2u: goto L_0334B2;
    default: goto L_033486;
    }

L_033486:
    push_long(m, r, 0x03348Cu);                                        /* 0x033486 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x13BCu));           /* 0x03348C move.w $13bc(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));        /* 0x033490 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x03347Eu + (uint32_t)(int16_t)r->d[0])); /* 0x033492 move.w $3347e(pc, d0.w), d0 */
    if ((uint16_t)r->d[2] > (uint16_t)r->d[0]) return leave(r, 0x030FBCu); /* 0x033496 cmp.w d0, d2; 0x033498 bhi.w $30fbc */
L_03349C:
    push_long(m, r, 0x0334A0u);                                        /* 0x03349C jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x0334A0 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_03349C;                        /* 0x0334A4 beq.w $3349c */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x38u));          /* 0x0334A8 addi.w #$38, d0 */
    push_long(m, r, 0x0334B2u);                                        /* 0x0334AC jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0334B2:
    return leave(r, 0x030FBCu);                                        /* 0x0334B2 bra.w $30fbc */
}
