/* ROM 0x096948: run one-shot init/transition helpers when A5+0x30C8 is zero, then increment A5+0x3084 if A5+0x30C8 was nonzero or Pb_096B04 returned nonzero D0.w. */
#include "pb_auto.h"

int Pb_096948(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    if (rd8(m, a5 + 0x30C8u) == 0u) {               /* 0x096948..0x09694C tst.b $30c8(a5) ; bne.b $9698e */
        push_long(m, r, 0x00096954u);               /* 0x09694E jsr $98920.l */
        if ((rc = Pb_098920(m, r)) < 0) return rc;

        wr8(m, a5 + 0x30C8u, rd8(m, a5 + 0x30CFu)); /* 0x096954 move.b $30cf(a5), $30c8(a5) */

        push_long(m, r, 0x0009695Eu);               /* 0x09695A bsr.w $96b04 */
        if ((rc = Pb_096B04(m, r)) < 0) return rc;

        push_long(m, r, r->d[0]);                   /* 0x09695E movem.l d0, -(a7) */

        push_long(m, r, 0x00096966u);               /* 0x096962 bsr.w $978d4 */
        if ((rc = Pb_0978D4(m, r)) < 0) return rc;

        push_long(m, r, 0x0009696Au);               /* 0x096966 bsr.w $974dc */
        if ((rc = Pb_0974DC(m, r)) < 0) return rc;

        push_long(m, r, 0x0009696Eu);               /* 0x09696A bsr.w $974c0 */
        if ((rc = Pb_0974C0(m, r)) < 0) return rc;

        push_long(m, r, 0x00096972u);               /* 0x09696E bsr.w $96b74 */
        if ((rc = Pb_096B74(m, r)) < 0) return rc;

        push_long(m, r, 0x00096976u);               /* 0x096972 bsr.w $977cc */
        if ((rc = Pb_0977CC(m, r)) < 0) return rc;

        push_long(m, r, 0x0009697Cu);               /* 0x096976 jsr $8a51c.l */
        if ((rc = Pb_08A51C(m, r)) < 0) return rc;

        push_long(m, r, 0x00096980u);               /* 0x09697C bsr.w $97b06 */
        if ((rc = Pb_097B06(m, r)) < 0) return rc;

        r->d[0] = 0u;                               /* 0x096980 moveq #$0, d0 */
        push_long(m, r, 0x00096986u);               /* 0x096982 bsr.w $97bae */
        if ((rc = Pb_097BAE(m, r)) < 0) return rc;

        r->d[0] = rd32(m, r->a[7]);                 /* 0x096986 movem.l (a7)+, d0 */
        r->a[7] += 4u;

        if ((uint16_t)r->d[0] == 0u) {              /* 0x09698A..0x09698C tst.w d0 ; beq.b $96992 */
            r->a[7] += 4u;                          /* 0x096992 rts */
            return 0;
        }
    }

    wr16(m, a5 + 0x3084u, (uint16_t)(rd16(m, a5 + 0x3084u) + 1u)); /* 0x09698E addq.w #$1, $3084(a5) */
    r->a[7] += 4u;                                  /* 0x096992 rts */
    return 0;
}
