/* ROM 0x09499C: draw sprite at stack args (ptr, x, y, flags, prio, attr) offset by camera (A5+0x3040, A5+0x3044) via Pb_002A70. */
#include "pb_auto.h"

int Pb_09499C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6;
    uint16_t d0, d1;

    push_long(m, r, r->a[6]);                       /* 0x09499C link.w a6, #$0 */
    a6 = r->a[7];
    r->a[6] = a6;

    r->a[7] -= 8u;                                  /* 0x0949A0 movem.l d0-d1, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);

    d0 = (uint16_t)(rd16(m, a6 + 0x0Cu) - rd16(m, a5 + 0x3040u)); /* 0x0949A4..0x0949A8 */
    r->d[0] = set_word(r->d[0], d0);
    d1 = (uint16_t)(rd16(m, a6 + 0x0Eu) - rd16(m, a5 + 0x3044u)); /* 0x0949AC..0x0949B0 */
    r->d[1] = set_word(r->d[1], d1);

    push_word(m, r, rd16(m, a6 + 0x12u));           /* 0x0949B4 move.w $12(a6), -(a7) */
    push_word(m, r, rd16(m, a6 + 0x14u));           /* 0x0949B8 move.w $14(a6), -(a7) */
    push_word(m, r, d1);                            /* 0x0949BC move.w d1, -(a7) */
    push_word(m, r, d0);                            /* 0x0949BE move.w d0, -(a7) */
    push_word(m, r, rd16(m, a6 + 0x10u));           /* 0x0949C0 move.w $10(a6), -(a7) */
    push_long(m, r, rd32(m, a6 + 8u));              /* 0x0949C4 move.l $8(a6), -(a7) */
    push_long(m, r, 0x000949CEu);                   /* 0x0949C8 jsr $2a70.l */
    Pb_002A70(m, r);
    r->a[7] += 0x0Eu;                               /* 0x0949CE lea.l $e(a7), a7 */

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0949D2 movem.l (a7)+, d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    r->a[7] = a6;                                   /* 0x0949D6 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;

    r->a[7] += 4u;                                  /* 0x0949D8 rts */
    return 0;
}
