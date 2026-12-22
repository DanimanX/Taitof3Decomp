/* ROM 0x02FC5E: AI aggressiveness check via Kk_02AE04; on miss set cooldown A2+0x11E from difficulty table 0x02FDA0 and exit to 0x02E88C, or exit to 0x02E88C if A3+0x5C == 0. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02FC5E(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02FC80u: goto L_02FC80;
    case 0x02FC9Cu: goto L_02FC9C;
    default: break;
    }
    CALL(Kk_02AE04, 0x02AE04u, 0x02FC64u);                           /* 0x02FC5E jsr $2ae04.l */
    if ((uint16_t)r->d[0] == 0u) goto L_02FD90;                      /* 0x02FC64 beq.w $2fd90 */
L_02FC68:
    if (rd16(m, r->a[3] + 0x5Cu) == 0u) { r->pc = 0x02E88Cu; return 0; } /* 0x02FC68 tst.w $5c(a3) ; 0x02FC6C beq.w $2e88c */
    CALL(Kk_02A770, 0x02A770u, 0x02FC76u);                           /* 0x02FC70 jsr $2a770.l */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02FC76 clr.w $58(a2) */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02FC80u);                           /* 0x02FC7A jsr $2a8a2.l */
L_02FC80:
    if ((int32_t)rd32(m, r->a[2] + 0x3Cu) >= 0) goto L_02FC68;       /* 0x02FC80 tst.l $3c(a2) ; 0x02FC84 bpl.b $2fc68 */
    if ((int16_t)r->d[3] > 0x4E) goto L_02FC68;                      /* 0x02FC86 cmpi.w #$4e, d3 ; 0x02FC8A bgt.b $2fc68 */
    if ((uint16_t)r->d[2] > 0x74u) goto L_02FC68;                    /* 0x02FC8C cmpi.w #$74, d2 ; 0x02FC90 bhi.b $2fc68 */
    r->d[0] = set_word(r->d[0], 0x3Au);                              /* 0x02FC92 move.w #$3a, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02FC9Cu);                           /* 0x02FC96 jsr $2a96a.l */
L_02FC9C:
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02FC9C bra.w $2e88c */
L_02FD90:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x13BCu));         /* 0x02FD90 move.w $13bc(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));      /* 0x02FD94 add.w d0, d0 */
    wr16(m, r->a[2] + 0x11Eu, rd16(m, 0x02FDA0u + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x02FD96 move.w $2fda0(pc, d0.w), $11e(a2) */
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02FD9C bra.w $2e88c */
}
