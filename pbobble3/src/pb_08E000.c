/* partial 0x08E000: sound/sprite setup sequence after 0x08DFFC (expects word arg on stack); plays sound 0x69 via Pb_003C72, clears D6.b, sets D7.w=0x3B, and calls 0x08E068 (which yields via trap #$5 to 0x001108). */
#include "pb_auto.h"

int Pb_08E000(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    switch (r->pc) {
    case 0x08E000u: goto L_08E000;
    case 0x08E066u: goto L_08E066;
    default: return -1;
    }

L_08E000:
    push_long(m, r, 0x0008E006u);                   /* 0x08E000 jsr $3c72.l */
    if ((rc = Pb_003C72(m, r)) < 0) return rc;
    r->a[7] += 2u;                                  /* 0x08E006 lea.l $2(a7), a7 */
    r->d[6] &= 0xFFFFFF00u;                         /* 0x08E00A sf.b d6 */
    r->d[7] = set_word(r->d[7], 0x003Bu);           /* 0x08E00C move.w #$3b, d7 */
    r->sr &= 0xFFE0u;                               /* 0x003CB0 add.w d1, d1 clears X; 0x08E00C move.w #$3b, d7 clears N/Z/V/C */
    push_long(m, r, 0x0008E014u);                   /* 0x08E010 bsr.w $8e068 */
    {
        /* 0x08E068 trap #$5: push 68020 format-0 exception frame and stop at 0x001108 */
        uint16_t saved_sr = r->sr;
        push_word(m, r, 0x0094u);
        push_long(m, r, 0x0008E06Au);
        push_word(m, r, saved_sr);
        r->pc = 0x00001108u;
        return 0;
    }

L_08E066:
    /* 0x08E066 rts (no capture reaches it yet, not counted) */
    r->pc = 0x0008E066u;
    return 0;
}
