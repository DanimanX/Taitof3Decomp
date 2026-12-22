/* ROM 0x0013BA: fatal stop: send code 0x21-0x24 to the sound CPU, then stop at the line-A opcode 0x0013F4. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_0013BA(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x0013C8u: goto L_0013C8;          /* one per fatal condition */
    case 0x0013D6u: goto L_0013D6;          /* one per fatal condition */
    case 0x0013E4u: goto L_0013E4;          /* one per fatal condition */
    case 0x0013F4u: goto L_0013F4;
    case 0x0013F6u: r->pc = 0x0013F6u; return 0;                     /* 0x0013F6 bra.b $13f6 (for ever; the game never gets past 0x0013F4) */
    default: break;
    }
    r->a[7] -= 2u;                                                   /* 0x0013BA move.b #$21, -(a7) */
    wr8(m, r->a[7], 0x21u);
    CALL(Kk_09764A, 0x09764Au, 0x0013C4u);                           /* 0x0013BE jsr $9764a.l */
    r->a[7] += 2u;                                                   /* 0x0013C4 addq.l #$2, a7 */
    goto L_0013F0;                                                   /* 0x0013C6 bra.b $13f0 */
L_0013C8:
    r->a[7] -= 2u;                                                   /* 0x0013C8 move.b #$22, -(a7) */
    wr8(m, r->a[7], 0x22u);
    CALL(Kk_09764A, 0x09764Au, 0x0013D2u);                           /* 0x0013CC jsr $9764a.l */
    r->a[7] += 2u;                                                   /* 0x0013D2 addq.l #$2, a7 */
    goto L_0013F0;                                                   /* 0x0013D4 bra.b $13f0 */
L_0013D6:
    r->a[7] -= 2u;                                                   /* 0x0013D6 move.b #$23, -(a7) */
    wr8(m, r->a[7], 0x23u);
    CALL(Kk_09764A, 0x09764Au, 0x0013E0u);                           /* 0x0013DA jsr $9764a.l */
    r->a[7] += 2u;                                                   /* 0x0013E0 addq.l #$2, a7 */
    goto L_0013F0;                                                   /* 0x0013E2 bra.b $13f0 */
L_0013E4:
    r->a[7] -= 2u;                                                   /* 0x0013E4 move.b #$24, -(a7) */
    wr8(m, r->a[7], 0x24u);
    CALL(Kk_09764A, 0x09764Au, 0x0013EEu);                           /* 0x0013E8 jsr $9764a.l */
    r->a[7] += 2u;                                                   /* 0x0013EE addq.l #$2, a7 */
L_0013F0:
    r->d[0] = set_word(r->d[0], 0x2700u);                            /* 0x0013F0 move.w #$2700, d0 */
    r->pc = 0x0013F4u; return 0;
L_0013F4:                                   /* line-A opcode: the 68020 takes the exception of vector 10 */
    push_word(m, r, 0x0028u);                                        /* 0x0013F4 dc.w $a000: frame = format 0 and vector offset, */
    push_long(m, r, 0x0013F4u);                                      /* address of the opcode, */
    push_word(m, r, (uint16_t)r->sr);                                /* status register */
    r->pc = rd32(m, 0x000028u); return 0;                            /* 0x0021C4: the "1010 EMULATE" screen */
}
