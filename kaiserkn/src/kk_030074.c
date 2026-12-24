/* ROM 0x03009A: also translated in this file (lines with its addresses) */
/* ROM 0x030074, 0x03009A: CPU AI behaviour (pointer table 0x02FF0E): by distance D2 first make sure the
   range is right (0x02AC20 approach when < 0x74, 0x02AC2E back off when > 0xCC; both yield), then on a
   random draw issue command 0x0B via 0x02A96A (yields) or go back to the AI dispatcher 0x02FDDE.
   0x03009A is Ghidra's bogus entry on the operand of the jsr $2ac2e.l at 0x030098 (covered here). */
#include "kk_auto.h"

int Kk_030074(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x030086u) goto L_030086;                        /* back from 0x02AC20 / 0x02AC2E, which wait several frames */
    if (r->pc == 0x03009Eu) goto L_03009E;
    if (r->pc == 0x0300A2u) goto L_0300A2;
    if (r->pc == 0x0300B4u) {
        r->pc = 0x02FDDEu;                                        /* 0x0300B4 bra.w */
        return 0;
    }

    uint16_t d2w = (uint16_t)r->d[2];

    if (d2w < 0x0074u) {                                           /* 0x030074 cmpi.w #$74,d2 ; 0x030078 bcc.b $3008c */
        r->d[0] = 0x01200074u;                                     /* 0x03007A move.l #$1200074,d0 */
        push_long(m, r, 0x00030086u);                              /* 0x030080 jsr $2ac20.l */
        if (Kk_02AC20(m, r) < 0)
            return -1;
        if (r->pc == 0x000A86u)                                    /* the callee yields: the task goes on inside it */
            return 0;
L_030086:
        if ((r->sr & 4u) != 0u) {                                  /* 0x030086 beq.w $2fdde */
            r->pc = 0x0002FDDEu;
            return 0;
        }
    } else if (d2w > 0x00CCu) {                                    /* 0x03008C cmpi.w #$cc,d2 ; 0x030090 bls.b $300a2 */
        r->d[0] = 0x012000CCu;                                     /* 0x030092 move.l #$12000cc,d0 */
        push_long(m, r, 0x0003009Eu);                              /* 0x030098 jsr $2ac2e.l */
        if (Kk_02AC2E(m, r) < 0)
            return -1;
        if (r->pc == 0x000A86u)                                    /* the callee yields: the task goes on inside it */
            return 0;
L_03009E:
        if ((r->sr & 4u) != 0u) {                                  /* 0x03009E beq.w $2fdde */
            r->pc = 0x0002FDDEu;
            return 0;
        }
    }

L_0300A2:
    push_long(m, r, 0x000300A6u);                                  /* 0x0300A2 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0)
        return -1;
    if (r->d[0] & 0x8000u) {                                       /* 0x0300A6 bmi.w $2fdde (flags of the move.w d0,-$1e40(a5)) */
        r->pc = 0x0002FDDEu;
        return 0;
    }
    r->d[0] = set_word(r->d[0], 0x000Bu);                          /* 0x0300AA move.w #$b,d0 */
    push_long(m, r, 0x000300B4u);                                  /* 0x0300AE jsr $2a96a.l (yields) */
    r->pc = 0x0002A96Au;
    return Kk_02A96A(m, r);
}
