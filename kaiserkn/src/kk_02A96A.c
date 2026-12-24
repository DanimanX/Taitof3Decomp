/* ROM 0x02A96A: task segment; store D0.w to A2+0x58, set D1=7, and call 0x02A8A2 which yields 1 frame via jsr $A86. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02A96A(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02A97Au: goto L_02A97A;
    case 0x02A98Eu: goto L_02A98E;
    default: break;
    }
    wr16(m, r->a[2] + 0x58u, (uint16_t)r->d[0]);                     /* 0x02A96A move.w d0, $58(a2) */
    r->d[1] = 8u;                                                    /* 0x02A96E moveq #$8, d1 */
L_02A970:
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));           /* 0x02A970 subq.w #$1, d1 */
    if ((int16_t)r->d[1] < 0) goto L_02A500;                         /* 0x02A972 bmi.w $2a500 */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02A97Au);                           /* 0x02A976 jsr $2a8a2(pc) */
L_02A97A:
    if ((r->d[7] & 0x20000000u) == 0u) goto L_02A970;                /* 0x02A97A btst.b #$1d, d7 ; 0x02A97E beq.b $2a970 */
    if ((r->d[7] & 0x200000u) != 0u) goto L_02A98A;                  /* 0x02A980 btst.b #$15, d7 ; 0x02A984 bne.b $2a98a */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02A986 clr.w $58(a2) */
L_02A98A:
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02A98Eu);                           /* 0x02A98A jsr $2a8a2(pc) */
L_02A98E:
    if ((r->d[7] & 0x20000000u) != 0u) goto L_02A98A;                /* 0x02A98E btst.b #$1d, d7 ; 0x02A992 bne.b $2a98a */
    goto L_02A516;                                                   /* 0x02A994 bra.w $2a516 */
L_02A500:
    r->d[0] = 0u;                                                    /* 0x02A500 moveq #$0, d0 */
    r->sr = (uint16_t)((r->sr & 0xFFF0u) | 4u);                      /* its flags: a beq / bmi after the rts reads them */
    r->pc = rd32(m, r->a[7]);                                        /* 0x02A502 rts */
    r->a[7] += 4u;
    return 0;
L_02A516:
    r->d[0] = 0xFFFFFFFFu;                                           /* 0x02A516 moveq #$ff, d0 */
    r->sr = (uint16_t)((r->sr & 0xFFF0u) | 8u);                      /* its flags: a beq / bmi after the rts reads them */
    r->pc = rd32(m, r->a[7]);                                        /* 0x02A518 rts */
    r->a[7] += 4u;
    return 0;
}
