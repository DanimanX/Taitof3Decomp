/* ROM 0x00D0A2: fighter state handler (A2 = fighter, A4 = its animation script): light knock-down (vx 2, vy 5), flight shared with 0x00D0DC.
 * It yields in 0x0066DE every frame and ends by loading a new action through 0x00CD80 or by going back to the control routine A2+0x78. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_00D0A2(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x00D0C2u: goto L_00D0C2;
    default: break;
    }
    r->d[0] = 0x20000u;                                              /* 0x00D0A2 move.l #$20000, d0 */
    r->d[1] = 0x50000u;                                              /* 0x00D0A8 move.l #$50000, d1 */
    r->d[2] = 0xFFFFC000u;                                           /* 0x00D0AE move.l #$ffffc000, d2 */
    if (rd8(m, r->a[5] + 0x3C25u) == 0u) goto L_00D0C4;              /* 0x00D0B4 tst.b $3c25(a5) ; 0x00D0B8 beq.b $d0c4 */
    push_word(m, r, 1u);                                             /* 0x00D0BA move.w #$1, -(a7) */
    push_long(m, r, 0x00D0C2u);                                      /* 0x00D0BE jsr $a86.w */
    r->pc = 0x000A86u; return 0;
L_00D0C2:
    r->a[7] += 2u;                                                   /* 0x00D0C2 addq.l #$2, a7 */
L_00D0C4:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x60u));           /* 0x00D0C4 move.w $60(a2), d0 */
    if ((int16_t)r->d[0] >= 0) { r->pc = 0x00D124u; return Kk_00D0DC(m, r); } /* 0x00D0C8 bpl.b $d124 */
    wr8(m, r->a[5] + 0x139Au, 0xFFu);                                /* 0x00D0CA st.b $139a(a5) */
    wr8(m, r->a[2] + 3u, rd8(m, r->a[2] + 3u) | 0x40u);              /* 0x00D0CE bset.b #$6, $3(a2) */
    r->d[0] = set_word(r->d[0], 0x12u);                              /* 0x00D0D4 move.w #$12, d0 */
    r->pc = 0x00CD80u; return 0;                                     /* 0x00D0D8 bra.w $cd80 */
}
