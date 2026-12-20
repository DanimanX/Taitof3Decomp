/* ROM 0x007EE4: pop prior word arg, store (A1).w to A5+0x27DC, dispatch sound ID (A1).w via 0x096D1A, then format (A1).w as 4 hex digits with attr 0x8500 backwards into -(A0) via 0x002370 (ends at 0x007EB4). */
#include "kk_auto.h"

int Kk_007EE4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a5 = r->a[5];
    int rc;

    r->a[7] += 2u;                                    /* 0x007EE4 addq.l #$2,a7 */
    wr16(m, a5 + 0x27DCu, rd16(m, a1));               /* 0x007EE6 move.w (a1),$27dc(a5) */
    push_word(m, r, rd16(m, a1));                     /* 0x007EEA move.w (a1),-(a7) */
    push_long(m, r, 0x00007EF2u);                     /* 0x007EEC jsr $96d1a.l */
    rc = Kk_096D1A(m, r);
    if (rc != 0) {
        return rc;
    }
    r->a[7] += 2u;                                    /* 0x007EF2 addq.l #$2,a7 */

    /* 0x007EF4 bra.b $7ea8 */
    r->d[6] = set_word(r->d[6], 0x8500u);             /* 0x007EA8 move.w #$8500,d6 */
    r->d[0] = set_word(r->d[0], rd16(m, a1));         /* 0x007EAC move.w (a1),d0 */
    push_long(m, r, 0x00007EB4u);                     /* 0x007EAE jsr $2370.l */
    rc = Kk_002370(m, r);
    if (rc != 0) {
        return rc;
    }

    r->pc = 0x00007EB4u;                              /* 0x007EB4 rts (exit PC in capture, SP = entry SP + 2) */
    return 0;
}
