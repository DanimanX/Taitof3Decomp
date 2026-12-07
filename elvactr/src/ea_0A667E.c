/* ROM 0x0A667E: per-frame body of the "hotspot cursor box" task.
 *
 *   0A667E  clr.w -$ad4(a5)                     ; re-arm the 0x0A6A7C pass
 *   0A6682  trap #5                             ; yield to the next frame
 *   0A6684  if (A5-0x6105 bit 0)                    ; player 1 object list
 *             for d6 = word[A5-0x73A] down to 0:
 *               a2 = long[A5-0x736 + 4i]        ; d0/d1 = a2+8 / a2+0xC
 *               0x0A6776(d0, d1, d4 = 0, d5 = 0x4077BE, a2)
 *   0A66B2  if (A5-0x6105 bit 1)                    ; player 2 object list
 *             same with A5+0x1A2 / A5+0x1A6, d5 = 0x40809A, d4 = 1
 *   0A66E0  0x0A6A7C                                ; 96-slot box recentre
 *   0A66E4  jsr 0x004356                            ; nearest-entity flags
 *   0A66EA  bra 0A6682                              ; the task never returns
 *
 * The capture enters after the TRAP #5 (0x0A6684) and stops at the loop-back
 * 0x0A66EA, so A7 is left at the entry value here (there is no rts).
 */
#include "ea_auto.h"

int Ea_0A667E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t sp = r->a[7];

    wr16(m, a5 - 0x0AD4u, 0u);                     /* 0x0A667E clr.w -$ad4(a5) */
    /* 0x0A6682 trap #5: yields to the next frame; the kernel resumes the task
     * at 0x0A6684 and the pass below runs up to the same trap again. */

    if ((rd8(m, a5 - 0x6105u) & 0x01u) != 0u) {    /* 0x0A6684 btst.b #$0,-$6105(a5) */
        r->d[6] = set_word(r->d[6], rd16(m, a5 - 0x73Au)); /* 0x0A668C move.w -$73a(a5),d6 */
        if ((int16_t)(uint16_t)r->d[6] >= 0) {     /* 0x0A6690 blt.b */
            r->a[3] = a5 - 0x736u;                 /* 0x0A6692 lea.l -$736(a5),a3 */
            r->d[5] = 0x004077BEu;                 /* 0x0A6696 move.l #$4077be,d5 */
            for (;;) {
                r->a[2] = rd32(m, r->a[3]);        /* 0x0A669C movea.l (a3)+,a2 */
                r->a[3] += 4u;
                r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 8u));  /* 0x0A669E */
                r->d[1] = set_word(r->d[1], rd16(m, r->a[2] + 12u)); /* 0x0A66A2 */
                r->d[4] = set_word(r->d[4], 0u);   /* 0x0A66A6 move.w #$0,d4 */
                push_long(m, r, 0x0A66AEu);        /* 0x0A66AA bsr.w $a6776 */
                if (Ea_0A6776(m, r) != 0)
                    return -1;
                r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] - 1u)); /* 0x0A66AE dbra */
                if ((uint16_t)r->d[6] == 0xFFFFu)
                    break;
            }
        }
    }

    if ((rd8(m, a5 - 0x6105u) & 0x02u) != 0u) {    /* 0x0A66B2 btst.b #$1,-$6105(a5) */
        r->d[6] = set_word(r->d[6], rd16(m, a5 + 0x1A2u)); /* 0x0A66BA move.w $1a2(a5),d6 */
        if ((int16_t)(uint16_t)r->d[6] >= 0) {     /* 0x0A66BE blt.b */
            r->a[3] = a5 + 0x1A6u;                 /* 0x0A66C0 lea.l $1a6(a5),a3 */
            r->d[5] = 0x0040809Au;                 /* 0x0A66C4 move.l #$40809a,d5 */
            for (;;) {
                r->a[2] = rd32(m, r->a[3]);        /* 0x0A66CA movea.l (a3)+,a2 */
                r->a[3] += 4u;
                r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 8u));  /* 0x0A66CC */
                r->d[1] = set_word(r->d[1], rd16(m, r->a[2] + 12u)); /* 0x0A66D0 */
                r->d[4] = set_word(r->d[4], 1u);   /* 0x0A66D4 move.w #$1,d4 */
                push_long(m, r, 0x0A66DCu);        /* 0x0A66D8 bsr.w $a6776 */
                if (Ea_0A6776(m, r) != 0)
                    return -1;
                r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] - 1u)); /* 0x0A66DC dbra */
                if ((uint16_t)r->d[6] == 0xFFFFu)
                    break;
            }
        }
    }

    push_long(m, r, 0x0A66E4u);                    /* 0x0A66E0 bsr.w $a6a7c */
    if (Ea_0A6A7C(m, r) != 0)
        return -1;
    push_long(m, r, 0x0A66EAu);                    /* 0x0A66E4 jsr $4356.l */
    if (Ea_004356(m, r) != 0)
        return -1;
    /* 0x0A66EA bra.b $a6682: back at the trap #5 with the stack balanced; the
     * host resumes there. */
    r->a[7] = sp;
    r->pc = 0x000A6682u;
    return 0;
}
