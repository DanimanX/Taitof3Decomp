/* ROM 0x04A5C0: tile (D3+1)x(D4+1) copies of block A0 into 0x612000 at (D0.w, D2.w) stepping by D6 via unrelocated 005430. */
#include "pb_auto.h"

int Pb_04A5C0(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1w, d2w, cnt;

    switch (r->pc) {
    case 0x0004A5ECu:
        goto L_04A5EC;
    default:
        break;
    }

L_04A5C0:
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]); /* 0x04A5C0 move.w d0, d1 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);    /* 0x04A5C2 swap d0 */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[0]); /* 0x04A5C4 move.w d0, d3 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);    /* 0x04A5C6 swap d0 */

L_04A5C8:
    r->a[7] -= 8u;                                  /* 0x04A5C8 movem.l d1-d2, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->d[2]);

    push_word(m, r, 0u);                            /* 0x04A5CC clr.w -(a7) */
    push_word(m, r, 0u);                            /* 0x04A5CE clr.w -(a7) */
    push_word(m, r, 0u);                            /* 0x04A5D0 clr.w -(a7) */
    push_word(m, r, (uint16_t)r->d[5]);             /* 0x04A5D2 move.w d5, -(a7) */

    d1w = (uint16_t)((uint16_t)r->d[1] << 2);       /* 0x04A5D4 asl.w #$2, d1 */
    d2w = (uint16_t)((uint16_t)r->d[2] << 7);       /* 0x04A5D6 asl.w #$7, d2 */
    r->d[2] = set_word(r->d[2], d2w);
    d1w = (uint16_t)(d1w + d2w);                    /* 0x04A5D8 add.w d2, d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)d1w;      /* 0x04A5DA ext.l d1 */
    r->d[1] += 0x00612000u;                         /* 0x04A5DC addi.l #$612000, d1 */

    push_long(m, r, r->d[1]);                       /* 0x04A5E2 move.l d1, -(a7) */
    push_long(m, r, r->a[0]);                       /* 0x04A5E4 move.l a0, -(a7) */
    push_long(m, r, 0x0004A5ECu);                   /* 0x04A5E6 jsr $5430.l */
    r->pc = 0x00005430u;
    return 0;

L_04A5EC:
    r->a[7] += 16u;                                 /* 0x04A5EC lea.l $10(a7), a7 */
    r->d[1] = rd32(m, r->a[7] + 0u);                /* 0x04A5F0 movem.l (a7)+, d1-d2 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[6])); /* 0x04A5F4 add.w d6, d1 */
    cnt = (uint16_t)((uint16_t)r->d[3] - 1u);       /* 0x04A5F6 dbra d3, $4a5c8 */
    r->d[3] = set_word(r->d[3], cnt);
    if (cnt != 0xFFFFu) {
        goto L_04A5C8;
    }

    r->d[6] = (r->d[6] >> 16) | (r->d[6] << 16);    /* 0x04A5FA swap d6 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[6])); /* 0x04A5FC add.w d6, d2 */
    r->d[6] = (r->d[6] >> 16) | (r->d[6] << 16);    /* 0x04A5FE swap d6 */
    cnt = (uint16_t)((uint16_t)r->d[4] - 1u);       /* 0x04A600 dbra d4, $4a5c0 */
    r->d[4] = set_word(r->d[4], cnt);
    if (cnt != 0xFFFFu) {
        goto L_04A5C0;
    }

    r->pc = rd32(m, r->a[7]);                       /* 0x04A604 rts */
    r->a[7] += 4u;
    return 0;
}
