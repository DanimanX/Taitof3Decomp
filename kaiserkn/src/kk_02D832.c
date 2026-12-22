/* ROM 0x02D832: task segment; pop return address into A4, pick move/action ID from opponent state ([[A2+0x2C]+0x58]) and distance D2.w (0x07 if nonzero; else 0x3E for D2<=0x60, 0x41 for D2<=0xA0, 0x42 otherwise), then call 0x02A96A (yields via 0x000A86). */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02D832(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02D85Eu: goto L_02D85E;
    case 0x02D868u: goto L_02D868;
    default: break;
    }
    r->a[4] = rd32(m, r->a[7]);                                      /* 0x02D832 movem.l (a7)+, a4 */
    r->a[7] += 4u;
    if (rd16(m, rd32(m, r->a[2] + 0x2Cu) + 0x58u) != 0u) goto L_02D860; /* 0x02D836 tst.w ([$2c, a2], $58) ; 0x02D83E bne.b $2d860 */
    r->d[0] = set_word(r->d[0], 0x3Eu);                              /* 0x02D840 move.w #$3e, d0 */
    if ((uint16_t)r->d[2] <= 0x60u) goto L_02D858;                   /* 0x02D844 cmpi.w #$60, d2 ; 0x02D848 bls.b $2d858 */
    r->d[0] = set_word(r->d[0], 0x41u);                              /* 0x02D84A move.w #$41, d0 */
    if ((uint16_t)r->d[2] <= 0xA0u) goto L_02D858;                   /* 0x02D84E cmpi.w #$a0, d2 ; 0x02D852 bls.b $2d858 */
    r->d[0] = set_word(r->d[0], 0x42u);                              /* 0x02D854 move.w #$42, d0 */
L_02D858:
    CALL(Kk_02A96A, 0x02A96Au, 0x02D85Eu);                           /* 0x02D858 jsr $2a96a.l */
L_02D85E:
    r->pc = r->a[4];                                                 /* 0x02D85E jmp (a4) */
    return 0;
L_02D860:
    r->d[0] = 7u;                                                    /* 0x02D860 moveq #$7, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02D868u);                           /* 0x02D862 jsr $2a96a.l */
L_02D868:
    r->d[0] = 0u;                                                    /* 0x02D868 moveq #$0, d0 */
    r->pc = r->a[4];                                                 /* 0x02D86A jmp (a4) */
    return 0;
}
