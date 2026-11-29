/* ROM 0x004C88: scan D5+1 entries of the pointer table at A0 (each +4) and
 * keep in D1 the smallest |entry->+0xC - A4->+0x4A| among the entries whose
 * +0x1D byte is clear and whose distance is <= 0; D0 gets entry->+0x12. */
#include "ea_auto.h"

int Ea_004C88(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint32_t a4 = r->a[4];
    uint16_t d1 = (uint16_t)r->d[1];
    uint16_t d5 = (uint16_t)r->d[5];
    uint16_t d2, d3, d0w;

    d2 = (uint16_t)((uint16_t)r->d[2] + d5);       /* 0x004C88 add.w d5,d2 */
    d2 = (uint16_t)(d2 + 1u);                      /* 0x004C8A addq.w #1,d2 */
    r->d[2] = set_word(r->d[2], d2);
    for (;;) {                                     /* 0x004C8C */
        a1 = rd32(m, a0);                          /* 0x004C8C movea.l (a0)+,a1 */
        a0 += 4u;
        r->a[0] = a0;
        r->a[1] = a1;
        if (rd8(m, a1 + 0x1Du) != 0u)              /* 0x004C8E tst.b $1d(a1) ; bne */
            goto next;
        d3 = rd16(m, a1 + 0x0Cu);                  /* 0x004C94 move.w $c(a1),d3 */
        d0w = rd16(m, a1 + 0x12u);                 /* 0x004C98 move.w $12(a1),d0 */
        r->d[0] = set_word(r->d[0], d0w);
        d3 = (uint16_t)(d3 - rd16(m, a4 + 0x4Au)); /* 0x004C9C sub.w $4a(a4),d3 */
        r->d[3] = set_word(r->d[3], d3);
        if ((int16_t)d3 > 0)                       /* 0x004CA0 bgt */
            goto next;
        d3 = (uint16_t)(-(int16_t)d3);             /* 0x004CA2 neg.w d3 */
        r->d[3] = set_word(r->d[3], d3);
        if ((int16_t)d1 <= (int16_t)d3)            /* 0x004CA4 cmp.w d3,d1 ; ble */
            goto next;
        d1 = d3;                                   /* 0x004CA8 move.w d3,d1 */
        r->d[1] = set_word(r->d[1], d1);
    next:
        d5 = (uint16_t)(d5 - 1u);                  /* 0x004CAA dbra d5,$4c8c */
        if (d5 == 0xFFFFu)
            break;
    }
    r->d[5] = set_word(r->d[5], d5);
    r->a[7] += 4u;                                 /* 0x004CAE rts */
    return 0;
}
