/* ROM 0x006D66: draw cursor marker string (0x00616A) at text VRAM cell (base_x+1+D0.w, base_y+1+D2.w) via Pb_005688. */
#include "pb_auto.h"

int Pb_006D66(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t outer_sp = sp - 16u;
    uint32_t inner_sp = outer_sp - 8u;
    uint32_t a0, addr;
    uint16_t d1w, d2w;
    int rc;

    r->a[7] = outer_sp;                             /* 0x006D66 movem.l d0-d2/a0, -(a7) */
    wr32(m, outer_sp + 0u, r->d[0]);
    wr32(m, outer_sp + 4u, r->d[1]);
    wr32(m, outer_sp + 8u, r->d[2]);
    wr32(m, outer_sp + 12u, r->a[0]);

    a0 = rd32(m, a5 - 0x0562u);                     /* 0x006D6A movea.l -$562(a5), a0 */
    d1w = rd16(m, a0);                              /* 0x006D6E move.w (a0)+, d1 */
    a0 += 2u;
    d2w = (uint16_t)(r->d[2] + rd16(m, a0));        /* 0x006D70 add.w (a0)+, d2 */
    a0 += 2u;
    d1w = (uint16_t)(d1w + 1u);                     /* 0x006D72 addq.w #$1, d1 */
    d2w = (uint16_t)(d2w + 1u);                     /* 0x006D74 addq.w #$1, d2 */
    d1w = (uint16_t)(d1w + (uint16_t)r->d[0]);      /* 0x006D76 add.w d0, d1 */

    r->a[0] = a0;
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);

    r->a[7] = inner_sp;                             /* 0x006D78 movem.l d1-d2, -(a7) */
    wr32(m, inner_sp + 0u, r->d[1]);
    wr32(m, inner_sp + 4u, r->d[2]);

    push_word(m, r, 0x0005u);                       /* 0x006D7C move.w #$5, -(a7) */
    d2w <<= 7;                                      /* 0x006D80 lsl.w #$7, d2 */
    d1w <<= 1;                                      /* 0x006D82 add.w d1, d1 */
    d1w = (uint16_t)(d1w + d2w);                    /* 0x006D84 add.w d2, d1 */
    addr = 0x0061C000u + (uint32_t)(int32_t)(int16_t)d1w; /* 0x006D86..0x006D88 ext.l d1 ; addi.l #$61c000, d1 */
    r->d[1] = addr;
    r->d[2] = set_word(r->d[2], d2w);
    push_long(m, r, addr);                          /* 0x006D8E move.l d1, -(a7) */
    push_long(m, r, 0x0000616Au);                   /* 0x006D90 move.l #$616a, -(a7) */
    push_long(m, r, 0x00006D9Cu);                   /* 0x006D96 jsr $5688.l */
    if ((rc = Pb_005688(m, r)) < 0) return rc;
    r->a[7] += 10u;                                 /* 0x006D9C lea.l $a(a7), a7 */

    r->d[1] = rd32(m, inner_sp + 0u);               /* 0x006DA0 movem.l (a7)+, d1-d2 */
    r->d[2] = rd32(m, inner_sp + 4u);
    r->a[7] = outer_sp;

    r->d[0] = rd32(m, outer_sp + 0u);               /* 0x006DA4 movem.l (a7)+, d0-d2/a0 */
    r->d[1] = rd32(m, outer_sp + 4u);
    r->d[2] = rd32(m, outer_sp + 8u);
    r->a[0] = rd32(m, outer_sp + 12u);
    r->a[7] = sp + 4u;                              /* 0x006DA8 rts */
    return 0;
}
