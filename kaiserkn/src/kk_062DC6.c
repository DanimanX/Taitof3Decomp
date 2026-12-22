/* ROM 0x062DC6: delay three or eight frames before returning to the page loop. Verified by injecting entries and resumes. */
#include "kk_auto.h"

int Kk_062DC6(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x062DC6u: goto L_062DC6;
    case 0x062DCEu: goto L_062DCE;
    case 0x062DD4u: goto L_062DD4;
    case 0x062DDCu: goto L_062DDC;
    default: return -1;
    }
L_062DC6:
    push_word(m, r, 0x00000003u);                                /* 0x062DC6 move.w #$3, -(a7) */
    push_long(m, r, 0x00062DCEu);                                /* 0x062DCA jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_062DCE:
    r->a[7] += 2u;                                               /* 0x062DCE addq.l #$2, a7 */
    r->pc = 0x000629A4u; return 0;                               /* 0x062DD0 bra.w $629a4 */
L_062DD4:
    push_word(m, r, 0x00000008u);                                /* 0x062DD4 move.w #$8, -(a7) */
    push_long(m, r, 0x00062DDCu);                                /* 0x062DD8 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_062DDC:
    r->a[7] += 2u;                                               /* 0x062DDC addq.l #$2, a7 */
    r->d[2] = 0u;                                                /* 0x062DDE moveq #$0, d2 */
    r->pc = 0x000629A4u; return 0;                               /* 0x062DE0 bra.w $629a4 */
}
