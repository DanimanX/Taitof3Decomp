/* ROM 0x033C00: AI handlers 0x033C00-0x033C25 (reached by call 0x033C14), ending in 0x033C36 */
#include "kk_auto.h"

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_033C00(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x033C1Au: goto L_033C1A;
    case 0x033C36u: goto L_033C36;
    default: goto L_033C00;
    }

L_033C00:
    wr32(m, r->a[2] + 0x134u, r->a[0]);                                /* 0x033C00 move.l a0, $134(a2) */
L_033C04:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 2u));                /* 0x033C04 move.w $2(a1), d0 */
    r->d[0] = r->d[0] & 0xFFFFu;                                       /* 0x033C08 andi.l #$ffff, d0 */
    r->d[0] = r->d[0] + 0xC00000u;                                     /* 0x033C0E addi.l #$c00000, d0 */
    push_long(m, r, 0x033C1Au);                                        /* 0x033C14 jsr $2ac2e.l */
    if ((r->pc = 0x02AC2Eu, Kk_02AC2E(m, r)) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_033C1A:
    if ((r->sr & 8u) == 0u) {                                          /* 0x033C1A bmi.b $33c22 */
        if ((r->sr & 4u) != 0u) goto L_033C36;                         /* 0x033C1C beq.b $33c36 */
        goto L_033C04;                                                 /* 0x033C1E bra.w $33c04 */
    }
    r->a[0] = rd32(m, r->a[2] + 0x134u);                               /* 0x033C22 movea.l $134(a2), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1]));                     /* 0x033C26 move.w (a1), d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x033C28 swap d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x033C2A move.w (a0), d0 */
    r->d[1] = rd32(m, r->a[0] + 2u);                                   /* 0x033C2C move.l $2(a0), d1 */
    push_long(m, r, 0x033C36u);                                        /* 0x033C30 jsr $2aa50.l */
    r->pc = 0x02AA50u;
    if (Kk_02AA50(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_033C36:
    return rts(m, r);                                                  /* 0x033C36 rts */
}
