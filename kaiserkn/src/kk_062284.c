/* ROM 0x062284: step sprite animation slot 2 (D0=0x2000D, D4=0) via 0x05FB8A, then set D1.w=0xFFFF. */
#include "kk_auto.h"

int Kk_062284(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x0002000Du;                                         /* 0x062284 move.l #$2000d,d0 */
    r->d[4] = 0u;                                                  /* 0x06228A moveq #$0,d4 */

    push_long(m, r, 0x00062292u);                                  /* 0x06228C jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }

    r->d[1] = set_word(r->d[1], 0xFFFFu);                          /* 0x062292 move.w #$ffff,d1 */
    r->a[7] += 4u;                                                 /* 0x062296 rts */
    return 0;
}
