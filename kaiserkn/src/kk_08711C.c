/* ROM 0x08711C: zoom-out task: every frame ease the zoom D6 (16.16) from 0xF8 towards -0xC, clamped at 0, and rebuild the scroll deltas with Kk_087156. */
#include "kk_auto.h"

/* Task body: one call runs from r->pc (the entry, or the resume point after
 * jsr $A86) to the next arrival at the yield 0x000A86. */
int Kk_08711C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x08711Cu: goto L_08711C;
    case 0x087144u: goto L_087144;
    default: return -1;
    }

L_08711C:
    r->d[6] = 0x00F80000u;                                         /* 0x08711C move.l #$f80000, d6 */
    goto L_087122;

L_087144:
    r->a[7] += 2u;                                                 /* 0x087144 addq.l #2, a7 ; 0x087146 bra $87122 */

L_087122:
    r->d[0] = 0xFFF40000u - r->d[6];                               /* 0x087122 move.l #$fff40000, d0 ; 0x087128 sub.l d6, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 3);                   /* 0x08712A asr.l #3, d0 */
    r->d[1] = (uint32_t)((int32_t)r->d[0] >> 2);                   /* 0x08712C move.l d0, d1 ; 0x08712E asr.l #2, d1 */
    r->d[0] -= r->d[1];                                            /* 0x087130 sub.l d1, d0 */
    r->d[6] += r->d[0];                                            /* 0x087132 add.l d0, d6 */
    if (r->d[6] & 0x80000000u) {                                   /* 0x087134 bpl $87138 */
        r->d[6] = 0u;                                              /* 0x087136 moveq #0, d6 */
    }
    push_long(m, r, 0x0008713Cu);                                  /* 0x087138 jsr $87156(pc) */
    if (Kk_087156(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 1u);                                           /* 0x08713C move.w #1, -(a7) */
    push_long(m, r, 0x00087144u);                                  /* 0x087140 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}
