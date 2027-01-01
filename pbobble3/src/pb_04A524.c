/* ROM 0x04A524: tile (D3+1)x(D4+1) copies of block A0 into 0x610000 at (D0.w, D2.w) stepping by D6 via unrelocated 005430. */
#include "pb_auto.h"

int Pb_04A524(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1w, d2w, cnt;

    switch (r->pc) {
    case 0x0004A550u:
        goto L_04A550;
    default:
        break;
    }

L_04A524:
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]); /* 0x04A524 move.w d0, d1 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);    /* 0x04A526 swap d0 */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[0]); /* 0x04A528 move.w d0, d3 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);    /* 0x04A52A swap d0 */

L_04A52C:
    r->a[7] -= 8u;                                  /* 0x04A52C movem.l d1-d2, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->d[2]);

    push_word(m, r, 0u);                            /* 0x04A530 clr.w -(a7) */
    push_word(m, r, 0u);                            /* 0x04A532 clr.w -(a7) */
    push_word(m, r, 0u);                            /* 0x04A534 clr.w -(a7) */
    push_word(m, r, (uint16_t)r->d[5]);             /* 0x04A536 move.w d5, -(a7) */

    d1w = (uint16_t)((uint16_t)r->d[1] << 2);       /* 0x04A538 asl.w #$2, d1 */
    d2w = (uint16_t)((uint16_t)r->d[2] << 7);       /* 0x04A53A asl.w #$7, d2 */
    r->d[2] = set_word(r->d[2], d2w);
    d1w = (uint16_t)(d1w + d2w);                    /* 0x04A53C add.w d2, d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)d1w;      /* 0x04A53E ext.l d1 */
    r->d[1] += 0x00610000u;                         /* 0x04A540 addi.l #$610000, d1 */

    push_long(m, r, r->d[1]);                       /* 0x04A546 move.l d1, -(a7) */
    push_long(m, r, r->a[0]);                       /* 0x04A548 move.l a0, -(a7) */
    push_long(m, r, 0x0004A550u);                   /* 0x04A54A jsr $5430.l */
    r->pc = 0x00005430u;
    return 0;

L_04A550:
    r->a[7] += 16u;                                 /* 0x04A550 lea.l $10(a7), a7 */
    r->d[1] = rd32(m, r->a[7] + 0u);                /* 0x04A554 movem.l (a7)+, d1-d2 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[6])); /* 0x04A558 add.w d6, d1 */
    cnt = (uint16_t)((uint16_t)r->d[3] - 1u);       /* 0x04A55A dbra d3, $4a52c */
    r->d[3] = set_word(r->d[3], cnt);
    if (cnt != 0xFFFFu) {
        goto L_04A52C;
    }

    r->d[6] = (r->d[6] >> 16) | (r->d[6] << 16);    /* 0x04A55E swap d6 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[6])); /* 0x04A560 add.w d6, d2 */
    r->d[6] = (r->d[6] >> 16) | (r->d[6] << 16);    /* 0x04A562 swap d6 */
    cnt = (uint16_t)((uint16_t)r->d[4] - 1u);       /* 0x04A564 dbra d4, $4a524 */
    r->d[4] = set_word(r->d[4], cnt);
    if (cnt != 0xFFFFu) {
        goto L_04A524;
    }

    r->pc = rd32(m, r->a[7]);                       /* 0x04A568 rts */
    r->a[7] += 4u;
    return 0;
}
