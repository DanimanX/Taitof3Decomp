/* ROM 0x053CD2: UNVERIFIED (in unver_ok.tsv; 0x053CD2 is mid-instruction of 0x053CD0 move.l #$165964, -(a7) in unreferenced routine 0x053CBC..0x053D00): push two sprite descriptor calls to Pb_0529F0. */
#include "pb_auto.h"

int Pb_053CD2(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_word(m, r, 0x01B7u);                       /* 0x053CBC move.w #$1b7, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x053CC0 move.w #$0, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x053CC4 move.w #$0, -(a7) */
    push_word(m, r, 0x0130u);                       /* 0x053CC8 move.w #$130, -(a7) */
    push_word(m, r, 0x0070u);                       /* 0x053CCC move.w #$70, -(a7) */
    push_long(m, r, 0x00165964u);                   /* 0x053CD0 move.l #$165964, -(a7) (0x053CD2 is mid-instruction) */
    push_long(m, r, 0x00053CDAu);                   /* 0x053CD6 bsr.w $529f0 */
    if ((rc = Pb_0529F0(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 14u;                                 /* 0x053CDA lea.l $e(a7), a7 */

    push_word(m, r, 0x01B7u);                       /* 0x053CDE move.w #$1b7, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x053CE2 move.w #$0, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x053CE6 move.w #$0, -(a7) */
    push_word(m, r, 0x0138u);                       /* 0x053CEA move.w #$138, -(a7) */
    push_word(m, r, 0x0078u);                       /* 0x053CEE move.w #$78, -(a7) */
    push_long(m, r, 0x001659F6u);                   /* 0x053CF2 move.l #$1659f6, -(a7) */
    push_long(m, r, 0x00053CFCu);                   /* 0x053CF8 bsr.w $529f0 */
    if ((rc = Pb_0529F0(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 14u;                                 /* 0x053CFC lea.l $e(a7), a7 */

    r->a[7] += 4u;                                  /* 0x053D00 rts */
    return 0;
}
