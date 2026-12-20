/* ROM 0x068564: task body that plays UI sprite animation slot 6 (id 0x0073) via Kk_068852 for 0x29 frames with D1=-1, then 0x1D frames with D1=5, yielding 1 frame per step via jsr $A86, then exits via 0x000CFE. */
#include "kk_auto.h"

int Kk_068564(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;

    switch (r->pc) {
    case 0x00068564u:
        goto L_068564;
    case 0x00068578u:
        goto L_068578;
    case 0x00068592u:
        goto L_068592;
    default:
        return -1;
    }

L_068564:
    /* 0x068564  move.w #$28, d0 */
    r->d[0] = set_word(r->d[0], 0x0028u);

L_068568:
    /* 0x068568  move.w #$ffff, d1 */
    r->d[1] = set_word(r->d[1], 0xFFFFu);
    /* 0x06856C  jsr $68852(pc) */
    push_long(m, r, 0x00068570u);
    if (Kk_068852(m, r) < 0) {
        return -1;
    }
    /* 0x068570  move.w #$1, -(a7) */
    push_word(m, r, 1u);
    /* 0x068574  jsr $a86.w */
    push_long(m, r, 0x00068578u);
    r->pc = 0x000A86u;
    return 0;

L_068578:
    /* 0x068578  addq.l #$2, a7 */
    r->a[7] += 2u;
    /* 0x06857A  dbra d0, $68568 */
    d0w = (uint16_t)((uint16_t)r->d[0] - 1u);
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w != 0xFFFFu) {
        goto L_068568;
    }

    /* 0x06857E  move.w #$1c, d0 */
    r->d[0] = set_word(r->d[0], 0x001Cu);

L_068582:
    /* 0x068582  move.w #$5, d1 */
    r->d[1] = set_word(r->d[1], 0x0005u);
    /* 0x068586  jsr $68852(pc) */
    push_long(m, r, 0x0006858Au);
    if (Kk_068852(m, r) < 0) {
        return -1;
    }
    /* 0x06858A  move.w #$1, -(a7) */
    push_word(m, r, 1u);
    /* 0x06858E  jsr $a86.w */
    push_long(m, r, 0x00068592u);
    r->pc = 0x000A86u;
    return 0;

L_068592:
    /* 0x068592  addq.l #$2, a7 */
    r->a[7] += 2u;
    /* 0x068594  dbra d0, $68582 */
    d0w = (uint16_t)((uint16_t)r->d[0] - 1u);
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w != 0xFFFFu) {
        goto L_068582;
    }

    /* 0x068598  jsr $cfe.w */
    push_long(m, r, 0x0006859Cu);
    r->pc = 0x00000CFEu;
    return 0;
}
