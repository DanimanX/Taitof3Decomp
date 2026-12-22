/* ROM 0x02ED28: pop the return address into A4, press command 0x40, wait up to 8 frames for D7 bit 26 and then for its end; near the opponent, half of the times also run command 0x18; go back through jmp (a4). */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02ED28(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02ED3Eu: goto L_02ED3E;
    case 0x02ED4Eu: goto L_02ED4E;
    case 0x02ED6Au: goto L_02ED6A;
    default: break;
    }
    r->a[4] = rd32(m, r->a[7]);                                      /* 0x02ED28 movem.l (a7)+, a4 */
    r->a[7] += 4u;
    wr16(m, r->a[2] + 0x58u, 0x40u);                                 /* 0x02ED2C move.w #$40, $58(a2) */
    r->d[1] = 8u;                                                    /* 0x02ED32 moveq #$8, d1 */
L_02ED34:
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));           /* 0x02ED34 subq.w #$1, d1 */
    if ((int16_t)r->d[1] < 0) goto L_02ED6A;                         /* 0x02ED36 bmi.b $2ed6a */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02ED3Eu);                           /* 0x02ED38 jsr $2a8a2.l */
L_02ED3E:
    if ((r->d[7] & 0x4000000u) == 0u) goto L_02ED34;                 /* 0x02ED3E btst.b #$1a, d7 ; 0x02ED42 beq.b $2ed34 */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02ED44 clr.w $58(a2) */
L_02ED48:
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02ED4Eu);                           /* 0x02ED48 jsr $2a8a2.l */
L_02ED4E:
    if ((r->d[7] & 0x4000000u) != 0u) goto L_02ED48;                 /* 0x02ED4E btst.b #$1a, d7 ; 0x02ED52 bne.b $2ed48 */
    if ((uint16_t)r->d[2] > 0x80u) goto L_02ED6A;                    /* 0x02ED54 cmpi.w #$80, d2 ; 0x02ED58 bhi.b $2ed6a */
    CALL(Kk_001FFA, 0x001FFAu, 0x02ED5Eu);                           /* 0x02ED5A jsr $1ffa.w */
    if ((int16_t)r->d[0] < 0) goto L_02ED6A;                         /* 0x02ED5E bmi.b $2ed6a */
    r->d[0] = set_word(r->d[0], 0x18u);                              /* 0x02ED60 move.w #$18, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02ED6Au);                           /* 0x02ED64 jsr $2a96a.l */
L_02ED6A:
    r->pc = r->a[4];                                                 /* 0x02ED6A jmp (a4) */
    return 0;
}
