/* ROM 0x002C68: shared routine (was private in 6 files) */
#include "kk_auto.h"

/* ROM 0x002C68: find a free DMA slot in A5-0x28C via 0x002C92 and queue a 0x002DAA block fill via Kk_002C70; return 1 if queued (Z=1), 0 if full. */
int Kk_002C68(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1w;
    int found = 0;

    push_long(m, r, 0x00002C6Au);                                  /* 0x002C68 bsr.b $2c92 */
    r->d[1] = rd32(m, r->a[7]);                                    /* 0x002C92 move.l (a7)+, d1 */
    r->a[7] += 4u;
    push_long(m, r, r->a[1]);                                      /* 0x002C94 movem.l a0-a1, -(a7) */
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[1]);                                      /* 0x002C98 move.l d1, -(a7) */

    r->a[0] = r->a[5] - 0x028Cu;                                   /* 0x002C9A lea.l -$28c(a5), a0 */
    r->d[1] = 0x0000000Fu;                                         /* 0x002C9E moveq #$f, d1 */
    d1w = 0x000Fu;
    for (;;) {
        if (rd32(m, r->a[0]) == 0u) {                              /* 0x002CA0..0x002CA2 tst.l (a0) ; beq.b $2cac */
            found = 1;
            break;
        }
        r->a[0] += 0x12u;                                          /* 0x002CA4 lea.l $12(a0), a0 */
        d1w = (uint16_t)(d1w - 1u);                                /* 0x002CA8 dbra d1, $2ca0 */
        if (d1w == 0xFFFFu) {
            r->d[1] = set_word(r->d[1], 0xFFFFu);
            break;
        }
    }
    r->a[7] += 4u;                                                 /* 0x002CAC rts */

    if (!found) {                                                  /* 0x002C6A bne.b $2c8c */
        r->a[0] = rd32(m, r->a[7]);                                /* 0x002C8C movem.l (a7)+, a0-a1 */
        r->a[7] += 4u;
        r->a[1] = rd32(m, r->a[7]);
        r->a[7] += 4u;
        r->a[7] += 4u;                                             /* 0x002C90 rts */
        return 0;
    }

    r->a[1] = 0x00002DAAu;                                         /* 0x002C6C lea.l $2daa(pc), a1 */
    if (Kk_002C70(m, r) < 0) {                                     /* 0x002C70..0x002C8A Kk_002C70 */
        return -1;
    }
    return 1;
}
