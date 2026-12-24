/* ROM 0x033C38: AI handlers 0x033C38-0x033C6F (reached by call 0x033C50) */
#include "kk_auto.h"

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_033C38(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x033C56u: goto L_033C56;
    case 0x033C6Eu: goto L_033C6E;
    default: goto L_033C38;
    }

L_033C38:
    wr32(m, r->a[2] + 0x134u, r->a[0]);                                /* 0x033C38 move.l a0, $134(a2) */
L_033C3C:
    r->a[0] = rd32(m, r->a[2] + 0x134u);                               /* 0x033C3C movea.l $134(a2), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + 2u));                /* 0x033C40 move.w $2(a0), d0 */
    r->d[0] = r->d[0] & 0xFFFFu;                                       /* 0x033C44 andi.l #$ffff, d0 */
    r->d[0] = r->d[0] + 0xC00000u;                                     /* 0x033C4A addi.l #$c00000, d0 */
    push_long(m, r, 0x033C56u);                                        /* 0x033C50 jsr $2ac2e.l */
    if ((r->pc = 0x02AC2Eu, Kk_02AC2E(m, r)) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_033C56:
    if ((r->sr & 4u) == 0u) {                                          /* 0x033C56 beq.b $33c6e */
        if ((r->sr & 8u) == 0u) {                                      /* 0x033C58 bmi.b $33c5e */
            goto L_033C3C;                                             /* 0x033C5A bra.w $33c3c */
        }
        r->a[0] = rd32(m, r->a[2] + 0x134u);                           /* 0x033C5E movea.l $134(a2), a0 */
        r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                 /* 0x033C62 move.w (a0), d0 */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFFFFu));    /* 0x033C64 andi.w #$ffff, d0 */
        push_long(m, r, 0x033C6Eu);                                    /* 0x033C68 jsr $2a96a.l */
        r->pc = 0x02A96Au;
        if (Kk_02A96A(m, r) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;
        r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
    }
L_033C6E:
    return rts(m, r);                                                  /* 0x033C6E rts */
}
