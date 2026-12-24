/* ROM 0x03A476: walk to within 0x44 of the opponent for a random 0x10..0x40 frames, then start action 9 (up to the first frame yield) */
#include "kk_auto.h"

/* ROM 0x02AC2E: |D2.w| <= D0.w returns -1; otherwise start approaching and yield.
 * Returns 1 when the task yielded, 0 when the routine returned. */
static int approach(const f3mem_t *m, f3regs_t *r)
{
    r->pc = 0x02AC2Eu;
    if (Kk_02AC2E(m, r) < 0) return -1;
    return r->pc == 0x000A86u;   /* 1 = the frame wait was reached */
}

int Kk_03A476(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x03A48Eu) goto L_03A48E;                           /* back from the call, which yielded */
    if (r->pc == 0x03A492u) {
        /* Resume at the return instruction where the preceding segment stops. */
        r->pc = rd32(m, r->a[7]);                                  /* 0x03A492 rts */
        r->a[7] += 4u;
        return 0;
    }

    if (r->pc != 0x03A476u) return -1;

    push_long(m, r, 0x03A47Au);                             /* 0x03A476 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], ((r->d[0] & 3u) + 1u) << 4); /* 0x03A47A andi.w #3 ; 0x03A47E addq.w #1 ; 0x03A480 lsl.w #4 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);            /* 0x03A482 swap d0 */
    r->d[0] = set_word(r->d[0], 0x44u);                     /* 0x03A484 move.w #$44,d0 */
    push_long(m, r, 0x03A48Eu);                             /* 0x03A488 jsr $2ac2e.l */
    if (approach(m, r)) return 0;

L_03A48E:
    if (r->d[0] == 0u) {                                    /* 0x03A48E bne.w $3a668: the approach gave up (moveq #$0, d0) */
        r->pc = rd32(m, r->a[7]);                           /* 0x03A492 rts */
        r->a[7] += 4u;
        return 0;
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;              /* 0x03A668 move.b #$fb,d0 */
    if (rd8(m, r->a[2] + 0x0Cu) & 1u)                       /* 0x03A66C btst #0,$c(a2) ; 0x03A672 beq */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xF7u;          /* 0x03A674 move.b #$f7,d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);            /* 0x03A678 swap d0 */
    r->d[0] = set_word(r->d[0], 9u);                        /* 0x03A67A move.w #9,d0 */
    r->pc = 0x02A902u;                                      /* 0x03A67E jmp $2a902.l */
    return Kk_02A902(m, r);
}
