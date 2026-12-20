/* ROM 0x0358B6: initialize D0.w=0x1E and check signed word A3+0x62 against 0x0F; if less, save D0.l, update A2+0x67 via Kk_02A770, clear A2+0x58, and yield via 0x02A8A2; else set A2+0x58=1 and yield via 0x02A8A2 (jsr $A86). */
#include "kk_auto.h"

static int sKk_02A8A2_yield(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1,-(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}

int Kk_0358B6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];

    switch (r->pc) {
    case 0x000358B6u:
        goto L_0358B6;
    default:
        /* 0x0358DA..0x03590C (no capture reaches it yet, not counted) */
        return -1;
    }

L_0358B6:
    r->d[0] = set_word(r->d[0], 0x001Eu);                          /* 0x0358B6 move.w #$1e,d0 */
    if ((int16_t)rd16(m, a3 + 0x62u) < 0x0F) {                     /* 0x0358BA..0x0358C0 cmpi.w #$f,$62(a3) ; bge.b $358e2 */
        push_long(m, r, r->d[0]);                                  /* 0x0358C2 movem.l d0,-(a7) */
        r->d[0] = set_word(r->d[0], 0x001Eu);                      /* 0x0358C6 move.w #$1e,d0 */
        push_long(m, r, 0x000358D0u);                              /* 0x0358CA jsr $2a770.l */
        if (Kk_02A770(m, r) < 0) {
            return -1;
        }
        wr16(m, a2 + 0x58u, 0u);                                   /* 0x0358D0 clr.w $58(a2) */
        push_long(m, r, 0x000358DAu);                              /* 0x0358D4 jsr $2a8a2.l */
        return sKk_02A8A2_yield(m, r);
    }

    wr16(m, a2 + 0x58u, 1u);                                       /* 0x0358E2 move.w #$1,$58(a2) */
    push_long(m, r, 0x000358EEu);                                  /* 0x0358E8 jsr $2a8a2.l */
    return sKk_02A8A2_yield(m, r);
}
