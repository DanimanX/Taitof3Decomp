/* ROM 0x03FF8C: deactivate task IDs 0x16, 0x03, 0x2C, 0x27, 0x17, 0x61, 0x2A via 0x000B56, then continue at 0x03FFD2. */
#include "kk_auto.h"

int Kk_03FF8C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0003FF8Cu:
        goto L_03FF8C;
    default:
        return -1;
    }

L_03FF8C:
    r->a[7] += 2u;                  /* 0x03FF8C addq.l #$2, a7 */
    push_word(m, r, 0x0016u);       /* 0x03FF8E move.w #$16, -(a7) */
    push_long(m, r, 0x0003FF96u);   /* 0x03FF92 jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                  /* 0x03FF96 addq.l #$2, a7 */
    push_word(m, r, 0x0003u);       /* 0x03FF98 move.w #$3, -(a7) */
    push_long(m, r, 0x0003FFA0u);   /* 0x03FF9C jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                  /* 0x03FFA0 addq.l #$2, a7 */
    push_word(m, r, 0x002Cu);       /* 0x03FFA2 move.w #$2c, -(a7) */
    push_long(m, r, 0x0003FFAAu);   /* 0x03FFA6 jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                  /* 0x03FFAA addq.l #$2, a7 */
    push_word(m, r, 0x0027u);       /* 0x03FFAC move.w #$27, -(a7) */
    push_long(m, r, 0x0003FFB4u);   /* 0x03FFB0 jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                  /* 0x03FFB4 addq.l #$2, a7 */
    push_word(m, r, 0x0017u);       /* 0x03FFB6 move.w #$17, -(a7) */
    push_long(m, r, 0x0003FFBEu);   /* 0x03FFBA jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                  /* 0x03FFBE addq.l #$2, a7 */
    push_word(m, r, 0x0061u);       /* 0x03FFC0 move.w #$61, -(a7) */
    push_long(m, r, 0x0003FFC8u);   /* 0x03FFC4 jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                  /* 0x03FFC8 addq.l #$2, a7 */
    push_word(m, r, 0x002Au);       /* 0x03FFCA move.w #$2a, -(a7) */
    push_long(m, r, 0x0003FFD2u);   /* 0x03FFCE jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->pc = 0x0003FFD2u;            /* fall through to 0x03FFD2 */
    return Kk_03FFD2(m, r);
}
