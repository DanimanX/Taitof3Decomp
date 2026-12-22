/* ROM 0x02EC66: pop return address into A4; if A2+0x2C projectile is active and D7 >= 0, return via jmp (A4), else roll attack or yield via 0x02A8A2. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02EC66(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02EC8Cu: goto L_02EC8C;
    case 0x02EC98u: goto L_02EC98;
    default: break;
    }
    r->a[4] = rd32(m, r->a[7]);                                      /* 0x02EC66 movem.l (a7)+, a4 */
    r->a[7] += 4u;
    if ((int8_t)rd8(m, rd32(m, r->a[2] + 0x2Cu) + 1u) < 0) goto L_02EC8E; /* 0x02EC6A tst.b ([$2c, a2], $1) ; 0x02EC72 bmi.b $2ec8e */
L_02EC74:
    CALL(Kk_001FFA, 0x001FFAu, 0x02EC78u);                           /* 0x02EC74 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 7u));           /* 0x02EC78 andi.w #$7, d0 */
    if ((int16_t)r->d[0] >= 5) goto L_02EC74;                        /* 0x02EC7C cmpi.w #$5, d0 ; 0x02EC80 bge.b $2ec74 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x41u));        /* 0x02EC82 addi.w #$41, d0 */
    CALL(Kk_02A9E0, 0x02A9E0u, 0x02EC8Cu);                           /* 0x02EC86 jsr $2a9e0.l */
L_02EC8C:
    r->pc = r->a[4];                                                 /* 0x02EC8C jmp (a4) */
    return 0;
L_02EC8E:
    if ((int32_t)r->d[7] >= 0) goto L_02EC8C;                        /* 0x02EC8E tst.l d7 ; 0x02EC90 bpl.b $2ec8c */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02EC98u);                           /* 0x02EC92 jsr $2a8a2.l */
L_02EC98:
    goto L_02EC8E;                                                   /* 0x02EC98 bra.b $2ec8e */
}
