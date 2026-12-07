/* ROM 0x13B26C: while A5+0x34FE is clear, push the two sprite records of the
 * object at A4 (position A4+0x1E/A4+0x22, camera-relative) on the A5+0x1D1C
 * stack: at X+0x40 with the 0x13B310 per-frame (offset,width) pair, and at
 * X+0x60 with the 0x13B330 pair; both use Y+0x30 and the 0x90 tile, the
 * second one flagged 1. */
#include "ea_auto.h"

/* Push one 18-byte record: 0, 0, 0x90, y, x, (a1), 0, long 0x42CE2. */
static void h_push13B(const f3mem_t *m, f3regs_t *r, uint16_t x, uint16_t y,
                      uint16_t w1, uint16_t frame)
{
    uint32_t p;
    if (rd16(m, r->a[5] + 0x1CFEu) == 0u)
        return;
    p = rd32(m, r->a[5] + 0x1D1Cu);
    wr16(m, p - 2u, 0u);
    p -= 2u;
    wr16(m, p - 2u, frame);
    p -= 2u;
    wr16(m, p - 2u, 0x0090u);
    p -= 2u;
    wr16(m, p - 2u, y);
    p -= 2u;
    wr16(m, p - 2u, x);
    p -= 2u;
    wr16(m, p - 2u, w1);
    p -= 2u;
    wr16(m, p - 2u, 0u);
    p -= 2u;
    wr32(m, p - 4u, 0x00042CE2u);
    p -= 4u;
    wr16(m, r->a[5] + 0x1CFEu,
         (uint16_t)(rd16(m, r->a[5] + 0x1CFEu) - 1u));
    wr32(m, r->a[5] + 0x1D1Cu, p);
    r->a[0] = p;
}

int Ea_13B26C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t d2, d3, d4, w;

    if (rd16(m, a5 + 0x34FEu) != 0u)                 /* 0x13B26C tst/beq */
        goto L_13B30E;                               /* 0x13B274 rts */

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x1Eu));   /* 0x13B276 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x22u));   /* 0x13B27A */
    r->d[0] = set_word(r->d[0],                         /* 0x13B27E */
                       (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x1BC4u)));
    r->d[1] = set_word(r->d[1],                         /* 0x13B282 */
                       (uint16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x1BC6u)));
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[0]);     /* 0x13B286 */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[1]);     /* 0x13B288 */
    r->d[2] = set_word(r->d[2],                         /* 0x13B28A addi.w #$40 */
                       (uint16_t)((uint16_t)r->d[2] + 0x0040u));
    r->d[3] = set_word(r->d[3],                         /* 0x13B28E addi.w #$30 */
                       (uint16_t)((uint16_t)r->d[3] + 0x0030u));

    /* 0x13B292 d4 = word (a4+0x36) ; lea.l $13b310(pc,d4.w*4),a1 */
    r->d[4] = set_word(r->d[4], rd16(m, a4 + 0x36u));
    d4 = (uint16_t)r->d[4];
    a1 = 0x13B310u + (uint32_t)((int32_t)(int16_t)d4 * 4);
    d2 = (uint16_t)r->d[2];
    d3 = (uint16_t)r->d[3];
    d2 = (uint16_t)(d2 + rd16(m, a1));               /* 0x13B29E add.w (a1)+,d2 */
    r->d[2] = set_word(r->d[2], d2);
    a1 += 2u;
    r->a[1] = a1;
    w = rd16(m, a1);                                 /* 0x13B2B8 move.w (a1) */
    h_push13B(m, r, d2, d3, w, 0u);

    /* 0x13B2CA..0x13B2E2 second record at X+0x60 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[0]);     /* 0x13B2CA move.w d0,d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[1]);     /* 0x13B2CC move.w d1,d3 */
    r->d[2] = set_word(r->d[2],                         /* 0x13B2CE addi.w #$60 */
                       (uint16_t)((uint16_t)r->d[2] + 0x0060u));
    r->d[3] = set_word(r->d[3],                         /* 0x13B2D2 addi.w #$30 */
                       (uint16_t)((uint16_t)r->d[3] + 0x0030u));
    r->d[4] = set_word(r->d[4], rd16(m, a4 + 0x36u));   /* 0x13B2D6 */
    d4 = (uint16_t)r->d[4];
    a1 = 0x13B330u + (uint32_t)((int32_t)(int16_t)d4 * 4);  /* 0x13B2DA */
    d2 = (uint16_t)r->d[2];
    d3 = (uint16_t)r->d[3];
    d2 = (uint16_t)(d2 + rd16(m, a1));               /* 0x13B2E2 add.w (a1)+,d2 */
    r->d[2] = set_word(r->d[2], d2);
    a1 += 2u;
    r->a[1] = a1;
    w = rd16(m, a1);
    h_push13B(m, r, d2, d3, w, 1u);

L_13B30E:
    r->a[7] += 4u;                                   /* 0x13B30E rts */
    return 0;
}
