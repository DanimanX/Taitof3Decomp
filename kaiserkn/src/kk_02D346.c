/* ROM 0x02D346: AI aggressiveness check via Kk_02AE04; on miss, set cooldown A2+0x11E from difficulty table 0x02D49A and exit to 0x02C068. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02D346(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02D356u: goto L_02D356;
    case 0x02D376u: goto L_02D376;
    default: break;
    }
    CALL(Kk_02AE04, 0x02AE04u, 0x02D34Cu);                           /* 0x02D346 jsr $2ae04.l */
    if ((uint16_t)r->d[0] == 0u) goto L_02D48A;                      /* 0x02D34C beq.w $2d48a */
L_02D350:
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02D356u);                           /* 0x02D350 jsr $2a8a2.l */
L_02D356:
    if ((int32_t)r->d[6] >= 0) { r->pc = 0x02C068u; return 0; }      /* 0x02D356 tst.l d6 ; 0x02D358 bpl.w $2c068 */
    if ((int16_t)rd16(m, r->a[3] + 0x62u) > 0x16) { r->pc = 0x02C068u; return 0; } /* 0x02D35C cmpi.w #$16, $62(a3) ; 0x02D362 bgt.w $2c068 */
    if ((uint16_t)r->d[2] > 0x9Au) goto L_02D350;                    /* 0x02D366 cmpi.w #$9a, d2 ; 0x02D36A bhi.b $2d350 */
    r->d[0] = set_word(r->d[0], 0x34u);                              /* 0x02D36C move.w #$34, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02D376u);                           /* 0x02D370 jsr $2a96a.l */
L_02D376:
    r->pc = 0x02C068u; return 0;                                     /* 0x02D376 bra.w $2c068 */
L_02D48A:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x13BCu));         /* 0x02D48A move.w $13bc(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));      /* 0x02D48E add.w d0, d0 */
    wr16(m, r->a[2] + 0x11Eu, rd16(m, 0x02D49Au + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x02D490 move.w $2d49a(pc, d0.w), $11e(a2) */
    r->pc = 0x02C068u; return 0;                                     /* 0x02D496 bra.w $2c068 */
}
