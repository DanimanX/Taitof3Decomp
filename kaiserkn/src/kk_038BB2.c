/* ROM 0x038BB2: AI aggressiveness check via Kk_02AE04 and PRNG sign test; on miss update A2+0x11E from difficulty table at 0x038E7C and exit to 0x037B98. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_038BB2(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x038BDEu: goto L_038BDE;
    case 0x038BE6u: goto L_038BE6;
    default: goto L_038BB2;
    }

L_038BB2:
    push_long(m, r, 0x038BB8u);                                        /* 0x038BB2 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) goto L_038E6C;                        /* 0x038BB8 beq.w $38e6c */
    push_long(m, r, 0x038BC0u);                                        /* 0x038BBC jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) goto L_038E6C;                           /* 0x038BC0 bmi.w $38e6c */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x038BC4 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_038BE2;                        /* 0x038BC8 beq.b $38be2 */
    if ((uint16_t)r->d[0] == 3u) goto L_038BE2;                        /* 0x038BCA cmpi.w #$3, d0; 0x038BCE beq.b $38be2 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 1u));             /* 0x038BD0 andi.w #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x1Cu));          /* 0x038BD4 addi.w #$1c, d0 */
    push_long(m, r, 0x038BDEu);                                        /* 0x038BD8 jsr $2a96a.l */
    return leave(r, 0x02A96Au);
L_038BDE:
    return leave(r, 0x037B98u);                                        /* 0x038BDE bra.w $37b98 */
L_038BE2:
    push_long(m, r, 0x038BE6u);                                        /* 0x038BE2 jsr $37efa(pc) */
    return leave(r, 0x037EFAu);
L_038BE6:
    return leave(r, 0x037B98u);                                        /* 0x038BE6 bra.w $37b98 */
L_038E6C:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x13BCu));           /* 0x038E6C move.w $13bc(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));        /* 0x038E70 add.w d0, d0 */
    wr16(m, r->a[2] + 0x11Eu, rd16(m, 0x038E7Cu + (uint32_t)(int16_t)r->d[0])); /* 0x038E72 move.w $38e7c(pc, d0.w), $11e(a2) */
    return leave(r, 0x037B98u);                                        /* 0x038E78 bra.w $37b98 */
}
