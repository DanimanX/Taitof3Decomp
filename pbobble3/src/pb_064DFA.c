/* ROM 0x064DFA: advance 4-step index A5-0x60B0, pick table 0x064E3E or 0x064E46 by A5-0x60D4 < 2, push word, and call Pb_002FF8. */
#include "pb_auto.h"

int Pb_064DFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 8u;
    uint32_t a0;
    uint16_t d0w;
    int rc;

    r->a[7] = save_sp;                              /* 0x064DFA movem.l d0/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->a[0]);

    a0 = 0x00064E3Eu;                               /* 0x064DFE lea.l $64e3e(pc), a0 ; nop */
    if ((int16_t)rd16(m, a5 - 0x60D4u) >= 2) {      /* 0x064E04..0x064E0A cmpi.w #$2, -$60d4(a5) ; blt.b $64e12 */
        a0 = 0x00064E46u;                           /* 0x064E0C lea.l $64e46(pc), a0 ; nop */
    }

    d0w = (uint16_t)(rd16(m, a5 - 0x60B0u) + 1u);   /* 0x064E12 addq.w #$1, -$60b0(a5) */
    wr16(m, a5 - 0x60B0u, d0w);
    r->d[0] = set_word(r->d[0], d0w);               /* 0x064E16 move.w -$60b0(a5), d0 */
    if ((int16_t)d0w >= 4) {                        /* 0x064E1A..0x064E1E cmpi.w #$4, d0 ; blt.w $64e28 */
        r->d[0] = 0u;                               /* 0x064E22 moveq #$0, d0 */
        d0w = 0u;
        wr16(m, a5 - 0x60B0u, 0u);                  /* 0x064E24 move.w d0, -$60b0(a5) */
    }

    d0w = rd16(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 2)); /* 0x064E28 move.w (a0, d0.w * 2), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = a0;

    push_word(m, r, d0w);                           /* 0x064E2C move.w d0, -(a7) */
    push_long(m, r, 0x00064E34u);                   /* 0x064E2E jsr $2ff8.l */
    if ((rc = Pb_002FF8(m, r)) < 0) {
        return rc;
    }

    r->a[7] += 2u;                                  /* 0x064E34 lea.l $2(a7), a7 */
    r->d[0] = rd32(m, r->a[7]);                     /* 0x064E38 movem.l (a7)+, d0/a0 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                  /* 0x064E3C rts */
    return 0;
}
