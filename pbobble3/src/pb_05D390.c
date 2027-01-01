/* ROM 0x05D390: enqueue two palette transfers via unrelocated kernel entry 0x002E7E, set D6/D7 and next state 0x13ED62 at A5-0x44E (dead/unrelocated code captured segment-by-segment). */
#include "pb_auto.h"

int Pb_05D390(const f3mem_t *m, f3regs_t *r)
{
    int seg = 1;
    int rc;

    switch (r->pc) {
    case 0x0005D390u: goto L_05D390;
    case 0x0005D3A8u: goto L_05D3A8;
    case 0x0005D3C0u: goto L_05D3C0;
    default: seg = 0; break;
    }

L_05D390:
    r->d[6] = set_word(r->d[6], 0x0002u);           /* 0x05D390 move.w #$2, d6 */
    push_word(m, r, 0x0040u);                       /* 0x05D394 move.w #$40, -(a7) */
    push_word(m, r, 0x0010u);                       /* 0x05D398 move.w #$10, -(a7) */
    push_long(m, r, 0x0000336Au);                   /* 0x05D39C move.l #$336a, -(a7) */
    push_long(m, r, 0x0005D3A8u);                   /* 0x05D3A2 jsr $2e7e.l */
    if (seg) {
        r->pc = 0x00002E7Eu;
        return 0;
    }
    if ((rc = Pb_002E7E(m, r)) < 0) {
        return rc;
    }

L_05D3A8:
    r->a[7] += 8u;                                  /* 0x05D3A8 lea.l $8(a7), a7 */
    push_word(m, r, 0x0010u);                       /* 0x05D3AC move.w #$10, -(a7) */
    push_word(m, r, 0x0020u);                       /* 0x05D3B0 move.w #$20, -(a7) */
    push_long(m, r, 0x0000336Au);                   /* 0x05D3B4 move.l #$336a, -(a7) */
    push_long(m, r, 0x0005D3C0u);                   /* 0x05D3BA jsr $2e7e.l */
    if (seg) {
        r->pc = 0x00002E7Eu;
        return 0;
    }
    if ((rc = Pb_002E7E(m, r)) < 0) {
        return rc;
    }

L_05D3C0:
    r->a[7] += 8u;                                  /* 0x05D3C0 lea.l $8(a7), a7 */
    r->d[7] = set_word(r->d[7], 0x0003u);           /* 0x05D3C4 move.w #$3, d7 */
    wr32(m, r->a[5] - 0x044Eu, 0x0013ED62u);        /* 0x05D3C8 move.l #$13ed62, -$44e(a5) */
    if (seg) {
        r->pc = rd32(m, r->a[7]);
    }
    r->a[7] += 4u;                                  /* 0x05D3D0 rts */
    return 0;
}
