/* ROM 0x02FC26: AI action segment; advance PRNG via Kk_001FFA and mask low 2 bits: 0 runs 0x02ED28 (set A2+0x58=0x40, D1=7, yield via 0x02A8A2); 3 runs Kk_02A96A with D0=0x1A; 1/2 run Kk_02A96A with D0=0x1C+(D0&1). All paths yield at 0x000A86. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02FC26(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02FC44u: goto L_02FC44;
    case 0x02FC4Cu: goto L_02FC4C;
    case 0x02FC5Au: goto L_02FC5A;
    default: break;
    }
    CALL(Kk_001FFA, 0x001FFAu, 0x02FC2Au);                           /* 0x02FC26 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));           /* 0x02FC2A andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_02FC48;                      /* 0x02FC2E beq.b $2fc48 */
    if ((uint16_t)r->d[0] == 3u) goto L_02FC50;                      /* 0x02FC30 cmpi.w #$3, d0 ; 0x02FC34 beq.b $2fc50 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 1u));           /* 0x02FC36 andi.w #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x1Cu));        /* 0x02FC3A addi.w #$1c, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02FC44u);                           /* 0x02FC3E jsr $2a96a.l */
L_02FC44:
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02FC44 bra.w $2e88c */
L_02FC48:
    CALL(Kk_02ED28, 0x02ED28u, 0x02FC4Cu);                           /* 0x02FC48 jsr $2ed28(pc) */
L_02FC4C:
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02FC4C bra.w $2e88c */
L_02FC50:
    r->d[0] = set_word(r->d[0], 0x1Au);                              /* 0x02FC50 move.w #$1a, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02FC5Au);                           /* 0x02FC54 jsr $2a96a.l */
L_02FC5A:
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02FC5A bra.w $2e88c */
}
