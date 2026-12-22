/* ROM 0x00551C: blink the title sprite 0x13F0 and the text at 0x1620001F for 30 frames, then end the task. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_00551C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x005548u: goto L_005548;
    default: break;
    }
    r->d[7] = set_word(r->d[7], 0x1Du);                              /* 0x00551C move.w #$1d, d7 */
L_005520:
    if ((r->d[7] & 1u) != 0u) goto L_005540;                         /* 0x005520 btst.b #$0, d7 ; 0x005524 bne.b $5540 */
    r->d[0] = set_word(r->d[0], 0x13F0u);                            /* 0x005526 move.w #$13f0, d0 */
    r->d[2] = set_word(r->d[2], 0xA0u);                              /* 0x00552A move.w #$a0, d2 */
    r->d[3] = set_word(r->d[3], 0x88u);                              /* 0x00552E move.w #$88, d3 */
    r->d[4] = 0u;                                                    /* 0x005532 moveq #$0, d4 */
    r->d[4] = set_word(r->d[4], 0x7Fu);                              /* 0x005534 move.w #$7f, d4 */
    r->d[5] = set_word(r->d[5], 0x362u);                             /* 0x005538 move.w #$362, d5 */
    CALL(Kk_003E3C, 0x003E3Cu, 0x005540u);                           /* 0x00553C jsr $3e3c.w */
L_005540:
    push_word(m, r, 1u);                                             /* 0x005540 move.w #$1, -(a7) */
    push_long(m, r, 0x005548u);                                      /* 0x005544 jsr $a86.w */
    r->pc = 0x000A86u; return 0;
L_005548:
    r->a[7] += 2u;                                                   /* 0x005548 addq.l #$2, a7 */
    if ((r->d[7] & 2u) != 0u) goto L_00555C;                         /* 0x00554A btst.b #$1, d7 ; 0x00554E bne.b $555c */
    r->d[0] = 0x1620001Fu;                                           /* 0x005550 move.l #$1620001f, d0 */
    CALL(Kk_0027B4, 0x0027B4u, 0x00555Au);                           /* 0x005556 jsr $27b4.w */
    goto L_00556A;                                                   /* 0x00555A bra.b $556a */
L_00555C:
    r->d[0] = 0x1620001Fu;                                           /* 0x00555C move.l #$1620001f, d0 */
    /* DATA 0x005572-0x0055B1: $5562 loads A0 for $27FA, which queues 32 palette words (D0.w = $1F) via $27E8 and $2D7A. */
    r->a[0] = 0x005572u;                                             /* 0x005562 lea.l $5572(pc), a0 */
    CALL(Kk_0027FA, 0x0027FAu, 0x00556Au);                           /* 0x005566 jsr $27fa.w */
L_00556A:
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));           /* 0x00556A dbra d7, $5520 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_005520;
    push_long(m, r, 0x005572u);                                      /* 0x00556E jsr $cfe.w */
    r->pc = 0x000CFEu;
    return 0;
}
