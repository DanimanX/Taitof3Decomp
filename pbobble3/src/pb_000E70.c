/* ROM 0x000E70: print "PUSH TEST SWITCH / TO INITIALIZE / BACKUP DATA" at 0x61C798/89C/9A2 via Pb_005688 and enter the 0x4A0000/0x4A0001 test-switch wait loop at 0x000EBC. */
#include "pb_auto.h"

int Pb_000E70(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, r->a[3]);                       /* 0x000E70 move.l a3, -(a7) */
    push_long(m, r, r->a[2]);                       /* 0x000E72 move.l a2, -(a7) */
    r->a[2] = 0x00005688u;                          /* 0x000E74 movea.l #$5688, a2 */
    r->a[3] = 0x0061C000u;                          /* 0x000E7A movea.l #$61c000, a3 */

    push_word(m, r, 0x0008u);                       /* 0x000E80 move.w #$8, -(a7) */
    push_long(m, r, r->a[3] + 0x0798u);             /* 0x000E84 pea.l $798(a3) */
    push_long(m, r, 0x000313E8u);                   /* 0x000E88 pea.l $313e8.l */
    push_long(m, r, 0x00000E90u);                   /* 0x000E8E jsr (a2) */
    if ((rc = Pb_005688(m, r)) < 0) return rc;

    push_word(m, r, 0x0008u);                       /* 0x000E90 move.w #$8, -(a7) */
    push_long(m, r, r->a[3] + 0x089Cu);             /* 0x000E94 pea.l $89c(a3) */
    push_long(m, r, 0x000313F9u);                   /* 0x000E98 pea.l $313f9.l */
    push_long(m, r, 0x00000EA0u);                   /* 0x000E9E jsr (a2) */
    if ((rc = Pb_005688(m, r)) < 0) return rc;

    push_word(m, r, 0x0008u);                       /* 0x000EA0 move.w #$8, -(a7) */
    push_long(m, r, r->a[3] + 0x09A2u);             /* 0x000EA4 pea.l $9a2(a3) */
    push_long(m, r, 0x00031407u);                   /* 0x000EA8 pea.l $31407.l */
    push_long(m, r, 0x00000EB0u);                   /* 0x000EAE jsr (a2) */
    if ((rc = Pb_005688(m, r)) < 0) return rc;

    r->a[7] += 0x1Eu;                               /* 0x000EB0 lea.l $1e(a7), a7 */
    /* 0x000EB4 bra.b $ebc: capture stops at 0x000EBC before reading hardware input ports 0x4A0000/0x4A0001 (loop 0x000EB6..0x000ED2); SP stays at entry_SP - 8. */
    return 0;
}
