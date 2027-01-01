/* ROM 0x09DCBC: task state queueing sprite 0x17DAE via Pb_08A5E2 and looping via 09DCB4 (plus 09DCF2 tail for 09DCFA). */
#include "pb_auto.h"

int Pb_09DCBC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    int rc;

    switch (r->pc) {
    case 0x0009DCF2u: goto L_09DCF2;
    default: break;
    }

    if (rd8(m, a5 + 0x3106u) != 0u) {               /* 0x09DCBC tst.b $3106(a5) ; 0x09DCC0 bne.b $9dcb4 */
        r->pc = 0x0009DCB4u;
        return 0;
    }
    if (rd8(m, a5 + 0x30FEu) != 0u) {               /* 0x09DCC2 tst.b $30fe(a5) ; 0x09DCC6 bne.b $9dcb4 */
        r->pc = 0x0009DCB4u;
        return 0;
    }

    push_word(m, r, 0x0001u);                       /* 0x09DCC8 move.w #$1, -(a7) */
    push_word(m, r, 0x01D0u);                       /* 0x09DCCC move.w #$1d0, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x09DCD0 move.w #$0, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x09DCD4 move.w #$0, -(a7) */
    push_word(m, r, 0x0008u);                       /* 0x09DCD8 move.w #$8, -(a7) */
    push_word(m, r, 0x0014u);                       /* 0x09DCDC move.w #$14, -(a7) */
    push_long(m, r, 0x00017DAEu);                   /* 0x09DCE0 move.l #$17dae, -(a7) */
    push_long(m, r, 0x0009DCECu);                   /* 0x09DCE6 jsr $8a5e2.l */
    if ((rc = Pb_08A5E2(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 16u;                                 /* 0x09DCEC lea.l $10(a7), a7 */
    r->pc = 0x0009DCB4u;                            /* 0x09DCF0 bra.b $9dcb4 */
    return 0;

L_09DCF2:
    wr32(m, a6, 0x0009DCFAu);                       /* 0x09DCF2 move.l #$9dcfa, (a6) */
    r->pc = 0x0009DCF8u;                            /* 0x09DCF8 rts */
    return 0;
}
