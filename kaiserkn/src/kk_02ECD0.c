/* ROM 0x02ECD0: AI wait-and-approach loop; calls 0x02A8A2 (yielding 1 frame at 0x000A86), then branches to 0x02E88C or loops/triggers action 0x15 via 0x02A9E0. */
#include "kk_auto.h"

int Kk_02ECD0(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0002ECD0u:
    case 0u:
        break;
    case 0x0002ECD6u:
        goto L_02ECD6;
    default:
        return -1;
    }

L_02ECD0:
    push_long(m, r, 0x0002ECD6u);                                  /* 0x02ECD0 jsr $2a8a2.l */
    /* ROM 0x02A8A2: yield 1 frame via jsr $A86. */
    push_word(m, r, 0x0001u);                                      /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;

L_02ECD6:
    /* 0x02ECD6..0x02ECF8 (no capture reaches it yet, not counted) */
    if ((int32_t)r->d[7] >= 0) {                                   /* 0x02ECD6..0x02ECD8 tst.l d7 ; bpl.w $2e88c */
        r->pc = 0x0002E88Cu;
        return -1;
    }
    if ((uint16_t)r->d[2] > 0x0048u) {                             /* 0x02ECDC..0x02ECE0 cmpi.w #$48, d2 ; bhi.b $2ecd0 */
        goto L_02ECD0;
    }
    if ((int16_t)r->d[3] < (int16_t)0xFFD0) {                      /* 0x02ECE2..0x02ECE6 cmpi.w #$ffd0, d3 ; blt.b $2ecd0 */
        goto L_02ECD0;
    }
    if ((int16_t)r->d[3] > (int16_t)0x0010) {                      /* 0x02ECE8..0x02ECEC cmpi.w #$10, d3 ; bgt.b $2ecd0 */
        goto L_02ECD0;
    }
    r->d[0] = set_word(r->d[0], 0x0015u);                          /* 0x02ECEE move.w #$15, d0 */
    push_long(m, r, 0x0002ECF8u);                                  /* 0x02ECF2 jsr $2a9e0.l */
    r->pc = 0x0002A9E0u;
    return -1;
}
