/* ROM 0x04F57C: draw compressed tilemap data at 0x10884E to VRAM 0x611000 and 0x610FD0 with attribute 0xC464 via Kk_003FBE, then branch to 0x04F52A. */
#include "kk_auto.h"

int Kk_04F57C(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 0xC464u);                                      /* 0x04F57C move.w #$c464, -(a7) */
    push_long(m, r, 0x00611000u);                                  /* 0x04F580 pea.l $611000.l */
    push_long(m, r, 0x0010884Eu);                                  /* 0x04F586 pea.l $10884e.l */
    push_long(m, r, 0x0004F590u);                                  /* 0x04F58C jsr $3fbe.w */
    if (Kk_003FBE(m, r) < 0) {
        return -1;
    }
    r->a[7] += 0x0Au;                                              /* 0x04F590 lea.l $a(a7), a7 */

    push_word(m, r, 0xC464u);                                      /* 0x04F594 move.w #$c464, -(a7) */
    push_long(m, r, 0x00610FD0u);                                  /* 0x04F598 pea.l $610fd0.l */
    push_long(m, r, 0x0010884Eu);                                  /* 0x04F59E pea.l $10884e.l */
    push_long(m, r, 0x0004F5A8u);                                  /* 0x04F5A4 jsr $3fbe.w */
    if (Kk_003FBE(m, r) < 0) {
        return -1;
    }
    r->a[7] += 0x0Au;                                              /* 0x04F5A8 lea.l $a(a7), a7 */

    r->pc = 0x0004F52Au;                                           /* 0x04F5AC bra.w $4f52a */
    return 0;
}
