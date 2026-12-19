/* ROM 0x06EE32: linear-search a 3-byte key against a null-terminated table of
 * 4-byte entries; return matching entry's first byte or -1 if not found. */
#include "kk_auto.h"

int Kk_06EE32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a1, a2, sp = r->a[7];
    uint32_t d0, d1, d2;

    /* 0x06EE32  movem.l a0-a2,-(a7) */
    r->a[7] = sp - 12u;
    wr32(m, r->a[7] + 0u, a0);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);

    /* 0x06EE36  lea.l $6ee6c(pc),a1  — PC = 0x06EE3A, ext = 0x6EE6C */
    a1 = 0x06EE3Au + 0x6EE6Cu;   /* = 0x075CA6 */

    /* 0x06EE3A  move.b (a0),d0 — only low byte changes */
    d0 = (r->d[0] & 0xFFFFFF00u) | rd8(m, a0);
    /* 0x06EE3C  move.b $1(a0),d1 — only low byte changes */
    d1 = (r->d[1] & 0xFFFFFF00u) | rd8(m, a0 + 1u);
    /* 0x06EE40  move.b $2(a0),d2 — only low byte changes */
    d2 = (r->d[2] & 0xFFFFFF00u) | rd8(m, a0 + 2u);

    /* 0x06EE44  loop: tst.l (a1) */
    for (;;) {
        uint32_t tbl = rd32(m, a1);
        if (tbl == 0u) {
            /* 0x06EE46  beq.b $6EE62 — not found */
            d0 = (d0 & 0xFFFFFF00u) | 0xFFu;
            break;
        }
        /* 0x06EE48  cmp.b (a1),d0 */
        if ((d0 & 0xFFu) != (tbl & 0xFFu)) {
            /* 0x06EE4A  bne.b $6EE5C */
            a1 += 4u;
            continue;
        }
        /* 0x06EE4C  cmp.b $1(a1),d1 */
        if ((d1 & 0xFFu) != ((tbl >> 8) & 0xFFu)) {
            /* 0x06EE50  bne.b $6EE5C */
            a1 += 4u;
            continue;
        }
        /* 0x06EE52  cmp.b $2(a1),d2 */
        if ((d2 & 0xFFu) != ((tbl >> 16) & 0xFFu)) {
            /* 0x06EE56  bne.b $6EE5C */
            a1 += 4u;
            continue;
        }
        /* 0x06EE58  clr.b d0 — clears only low byte */
        d0 = d0 & 0xFFFFFF00u;
        break;
    }

    /* 0x06EE66  movem.l (a7)+,a0-a2 */
    a0 = rd32(m, r->a[7] + 0u);
    a1 = rd32(m, r->a[7] + 4u);
    a2 = rd32(m, r->a[7] + 8u);

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[7] = sp + 4u;   /* rts pops return address */
    return 0;
}
