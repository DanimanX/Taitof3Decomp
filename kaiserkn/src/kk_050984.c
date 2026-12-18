/* ROM 0x050984: reset camera state A5+0x615E..0x6174 from player midpoint via Kk_050B10 and respawn tasks 0x28/0x29. */
#include "kk_auto.h"

/* ROM 0x000C34: deactivate task slots matching arg0 via Kk_000B56, then fall through to Kk_000C3E. */
static int sKk_000C34(const f3mem_t *m, f3regs_t *r)
{
    uint16_t id = rd16(m, r->a[7] + 4u);

    push_word(m, r, id);                                           /* 0x000C34 move.w $4(a7), -(a7) */
    push_long(m, r, 0x00000C3Cu);                                  /* 0x000C38 jsr $b56(pc) */
    if (Kk_000B56(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x000C3C addq.l #$2, a7 */
    return Kk_000C3E(m, r);                                        /* 0x000C3E fallthrough */
}

int Kk_050984(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0;

    r->a[2] = a5 + 0x31CCu;                                        /* 0x050984 lea.l $31cc(a5), a2 */
    r->a[3] = a5 + 0x33CCu;                                        /* 0x050988 lea.l $33cc(a5), a3 */
    push_long(m, r, 0x00050990u);                                  /* 0x05098C jsr $50b10(pc) */
    if (Kk_050B10(m, r) < 0) {
        return -1;
    }

    d0 = r->d[0] & 0xFFFF0000u;                                    /* 0x050990 clr.w d0 */
    r->d[0] = d0;
    wr32(m, a5 + 0x615Eu, d0);                                     /* 0x050992 move.l d0, $615e(a5) */
    wr32(m, a5 + 0x6162u, 0u);                                     /* 0x050996 clr.l $6162(a5) */
    wr32(m, a5 + 0x616Au, d0);                                     /* 0x05099A move.l d0, $616a(a5) */
    wr32(m, a5 + 0x616Eu, 0xFFD80000u);                            /* 0x05099E move.l #$ffd80000, $616e(a5) */
    wr32(m, a5 + 0x6166u, 0u);                                     /* 0x0509A6 clr.l $6166(a5) */
    wr8(m, a5 + 0x6174u, 0u);                                      /* 0x0509AA sf.b $6174(a5) */

    push_word(m, r, 0x0028u);                                      /* 0x0509AE move.w #$28, -(a7) */
    push_long(m, r, 0x000509B6u);                                  /* 0x0509B2 jsr $c4c.w */
    if (Kk_000C4C(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x0509B6 addq.l #$2, a7 */

    push_word(m, r, 0x0029u);                                      /* 0x0509B8 move.w #$29, -(a7) */
    push_long(m, r, 0x000509C0u);                                  /* 0x0509BC jsr $c34.w */
    if (sKk_000C34(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x0509C0 addq.l #$2, a7 */

    push_word(m, r, 0x0028u);                                      /* 0x0509C2 move.w #$28, -(a7) */
    push_long(m, r, 0x000509CAu);                                  /* 0x0509C6 jsr $b98.w */
    if (Kk_000B98(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x0509CA addq.l #$2, a7 */

    push_word(m, r, 0x0029u);                                      /* 0x0509CC move.w #$29, -(a7) */
    push_long(m, r, 0x000509D4u);                                  /* 0x0509D0 jsr $b98.w */
    if (Kk_000B98(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x0509D4 addq.l #$2, a7 */

    r->a[7] += 4u;                                                 /* 0x0509D6 rts */
    return 0;
}
