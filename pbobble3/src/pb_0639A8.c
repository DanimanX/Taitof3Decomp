/* ROM 0x0639A8: scan 64 object slots at 0x403094 (stride 0xE8), calling Pb_0A6B78 if slot+4 is nonzero, and clear A5+0x1D14. */
#include "pb_auto.h"

int Pb_0639A8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = 0x00403094u;                      /* 0x0639A8 lea.l $403094.l, a4 */
    uint32_t d2 = set_word(r->d[2], 0x003Fu);       /* 0x0639AE move.w #$3f, d2 */
    uint32_t d1 = 0u;                               /* 0x0639B2 moveq #$0, d1 */
    uint16_t cnt = 0x003Fu;
    int rc;

    for (;;) {
        if (rd32(m, a4 + 4u) != 0u) {               /* 0x0639B4..0x0639B8 tst.l $4(a4) ; beq.w $639c2 */
            r->d[1] = d1;
            r->d[2] = d2;
            r->a[4] = a4;
            push_long(m, r, 0x000639C2u);           /* 0x0639BC jsr $a6b78.l */
            if ((rc = Pb_0A6B78(m, r)) < 0) {
                return rc;
            }
            /* Pb_0A6B78 pops 20 bytes (return address + 4 caller longs) via movem.l (a7)+, a0-a4
             * and tail-calls Pb_0A0C98 (rts), so control never returns to 0x0639C2. */
            return 0;
        }
        a4 += 0xE8u;                                /* 0x0639C2 lea.l $e8(a4), a4 */
        cnt = (uint16_t)(cnt - 1u);                 /* 0x0639C6 dbra d2, $639b4 */
        d2 = set_word(d2, cnt);
        if (cnt == 0xFFFFu) {
            break;
        }
    }

    r->d[1] = d1;
    r->d[2] = d2;
    r->a[4] = a4;
    wr16(m, a5 + 0x1D14u, 0u);                      /* 0x0639CA move.w #$0, $1d14(a5) */
    r->a[7] += 4u;                                  /* 0x0639D0 rts */
    return 0;
}
