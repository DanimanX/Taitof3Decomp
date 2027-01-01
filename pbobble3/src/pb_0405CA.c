/* ROM 0x0405CA: dead/unrelocated task main loop (calls 040612..040838, mid-instruction 003FA6, and sound helpers 003E92/003D04 around trap #5 yields). */
#include "pb_auto.h"

int Pb_0405CA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    switch (r->pc) {
    case 0x000405D6u: goto L_0405D6;
    case 0x000405DAu: goto L_0405DA;
    case 0x000405DEu: goto L_0405DE;
    case 0x000405E2u: goto L_0405E2;
    case 0x000405E6u: goto L_0405E6;
    case 0x000405ECu: goto L_0405EC;
    case 0x000405EEu: goto L_0405EE;
    case 0x000405FCu: goto L_0405FC;
    case 0x0004060Cu: goto L_04060C;
    case 0x00040610u: goto L_040610;
    default: break;
    }

    push_long(m, r, 0x000405CEu);                   /* 0x0405CA bsr.w $40612 */
    if ((rc = Pb_040612(m, r)) < 0) return rc;
    if (r->pc != 0x000405CEu) {
        return 0;
    }
    wr8(m, a5 - 0x04DEu, 0x00u);                    /* 0x0405CE sf.b -$4de(a5) */
    push_long(m, r, 0x000405D6u);                   /* 0x0405D2 bsr.w $4067e */
    r->pc = 0x0004067Eu;
    return 0;

L_0405D6:
    push_long(m, r, 0x000405DAu);                   /* 0x0405D6 bsr.w $4068a */
    r->pc = 0x0004068Au;
    return 0;

L_0405DA:
    push_long(m, r, 0x000405DEu);                   /* 0x0405DA bsr.w $406d2 */
    r->pc = 0x000406D2u;
    return 0;

L_0405DE:
    push_long(m, r, 0x000405E2u);                   /* 0x0405DE bsr.w $4073c */
    r->pc = 0x0004073Cu;
    return 0;

L_0405E2:
    push_long(m, r, 0x000405E6u);                   /* 0x0405E2 bsr.w $40838 */
    r->pc = 0x00040838u;
    return 0;

L_0405E6:
    push_long(m, r, 0x000405ECu);                   /* 0x0405E6 jsr $3fa6.l (mid-instruction inside 003FA4) */
    r->pc = 0x00003FA6u;
    return 0;

L_0405EC:
    {
        uint32_t sp = r->a[7];                      /* 0x0405EC trap #$5 -> 001108 */
        wr16(m, sp - 2u, 0x0094u);
        wr32(m, sp - 6u, 0x000405EEu);
        wr16(m, sp - 8u, (uint16_t)r->sr);
        r->a[7] = sp - 8u;
        r->sr = (r->sr & 0x3FFFu) | 0x2000u;
        r->pc = 0x00001108u;
        return 0;
    }

L_0405EE:
    push_word(m, r, 0x0000u);                       /* 0x0405EE move.w #$0, -(a7) */
    push_long(m, r, 0x000405F8u);                   /* 0x0405F2 jsr $3e92.l */
    if ((rc = Pb_003E92(m, r)) < 0) return rc;
    r->a[7] += 2u;                                  /* 0x0405F8 addq.l #$2, a7 */
    r->pc = 0x000405FAu;                            /* 0x0405FA trap #$5 */
    return 0;

L_0405FC:
    push_word(m, r, 0x0000u);                       /* 0x0405FC move.w #$0, -(a7) */
    push_long(m, r, 0x00040606u);                   /* 0x040600 jsr $3d04.l */
    if ((rc = Pb_003D04(m, r)) < 0) return rc;
    r->a[7] += 2u;                                  /* 0x040606 lea.l $2(a7), a7 */
    r->pc = 0x0004060Au;                            /* 0x04060A trap #$5 */
    return 0;

L_04060C:
    push_long(m, r, 0x00040610u);                   /* 0x04060C bsr.w $4068a */
    r->pc = 0x0004068Au;
    return 0;

L_040610:
    r->pc = 0x000405CAu;                            /* 0x040610 bra.b $405ca */
    return 0;
}
