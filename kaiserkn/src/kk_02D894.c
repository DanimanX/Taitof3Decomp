/* ROM 0x02D894: pop return address into A4 and return via jmp (A4) if A3+0x5C==1 or *(A3+0x2C)+1<0 or *(A3+0x30)+1<0; else roll PRNG and enter 0x02A96A. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02D894(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02D8CEu: goto L_02D8CE;
    default: break;
    }
    r->a[4] = rd32(m, r->a[7]);                                      /* 0x02D894 movem.l (a7)+, a4 */
    r->a[7] += 4u;
    if (rd16(m, r->a[3] + 0x5Cu) == 1u) goto L_02D8CE;               /* 0x02D898 cmpi.w #$1, $5c(a3) ; 0x02D89E beq.b $2d8ce */
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) < 0) goto L_02D8CE; /* 0x02D8A0 tst.b ([$2c, a3], $1) ; 0x02D8A8 bmi.b $2d8ce */
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x30u) + 1u) < 0) goto L_02D8CE; /* 0x02D8AA tst.b ([$30, a3], $1) ; 0x02D8B2 bmi.w $2d8ce */
L_02D8B6:
    CALL(Kk_001FFA, 0x001FFAu, 0x02D8BAu);                           /* 0x02D8B6 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));           /* 0x02D8BA andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 3u) goto L_02D8B6;                      /* 0x02D8BE cmpi.w #$3, d0 ; 0x02D8C2 beq.b $2d8b6 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x2Eu));        /* 0x02D8C4 addi.w #$2e, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02D8CEu);                           /* 0x02D8C8 jsr $2a96a.l */
L_02D8CE:
    r->pc = r->a[4];                                                 /* 0x02D8CE jmp (a4) */
    return 0;
}
