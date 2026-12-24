/* ROM 0x02A9E0: wait while action 0x47 runs, set the command D0.w in A2+0x58, hold it until the attack ends (D7 bit 31), then return D0 = -1; D0 = 0 when it never started. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02A9E0(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02A9EEu: goto L_02A9EE;
    case 0x02A9FAu: goto L_02A9FA;
    case 0x02AA10u: goto L_02AA10;
    default: break;
    }
    push_long(m, r, r->d[0]);                                        /* 0x02A9E0 move.l d0, -(a7) */
L_02A9E2:
    if (rd16(m, r->a[2] + 0x5Au) != 0x47u) goto L_02A9F0;            /* 0x02A9E2 cmpi.w #$47, $5a(a2) ; 0x02A9E8 bne.b $2a9f0 */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02A9EEu);                           /* 0x02A9EA jsr $2a8a2(pc) */
L_02A9EE:
    goto L_02A9E2;                                                   /* 0x02A9EE bra.b $2a9e2 */
L_02A9F0:
    r->d[0] = rd32(m, r->a[7]);                                      /* 0x02A9F0 move.l (a7)+, d0 */
    r->a[7] += 4u;
    wr16(m, r->a[2] + 0x58u, (uint16_t)r->d[0]);                     /* 0x02A9F2 move.w d0, $58(a2) */
L_02A9F6:
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02A9FAu);                           /* 0x02A9F6 jsr $2a8a2(pc) */
L_02A9FA:
    if ((r->d[7] & 0x80000000u) == 0u) goto L_02AA1A;                /* 0x02A9FA btst.b #$1f, d7 ; 0x02A9FE beq.b $2aa1a */
    if ((r->d[7] & 0x20000000u) == 0u) goto L_02A9F6;                /* 0x02AA00 btst.b #$1d, d7 ; 0x02AA04 beq.b $2a9f6 */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02AA06 clr.w $58(a2) */
L_02AA0A:
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02AA10u);                           /* 0x02AA0A jsr $2a8a2.l */
L_02AA10:
    if ((r->d[7] & 0x80000000u) != 0u) goto L_02AA0A;                /* 0x02AA10 btst.b #$1f, d7 ; 0x02AA14 bne.b $2aa0a */
    goto L_02A516;                                                   /* 0x02AA16 bra.w $2a516 */
L_02AA1A:
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02AA1A clr.w $58(a2) */
    goto L_02A500;                                                   /* 0x02AA1E bra.w $2a500 */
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
