/* ROM 0x064376: UNVERIFIED (in unver_ok.tsv; 0x064376-0x0643A5 is a ROM word table read by Pb_064324 so inj.py gives 0 pairs, followed by dead routine 0x0643A6..0x0643F6 and Pb_0643F8): find closest active slot in 0x401F94..0x402E94 (stride 0x100) within dy in [-0x20,0] of D1.w, returning dx from D0.w in D0.w (0x7FFF if none). */
#include "pb_auto.h"

static int sub16_gt(uint16_t lhs, uint16_t rhs)
{
    uint16_t res = (uint16_t)(lhs - rhs);
    int n = (res & 0x8000u) != 0u;
    int z = (res == 0u);
    int v = (((lhs ^ rhs) & (lhs ^ res)) & 0x8000u) != 0u;
    return !z && (n == v);
}

static int sub16_ge(uint16_t lhs, uint16_t rhs)
{
    uint16_t res = (uint16_t)(lhs - rhs);
    int n = (res & 0x8000u) != 0u;
    int v = (((lhs ^ rhs) & (lhs ^ res)) & 0x8000u) != 0u;
    return n == v;
}

int Pb_064376(const f3mem_t *m, f3regs_t *r)
{
    /* DATA 0x064376-0x0643A5: two 12-word difficulty threshold tables read by Pb_064324 (0x064376 and 0x06438E) */
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 24u;
    uint32_t a0 = r->a[5] - 0x606Cu;                /* 0x0643AE lea.l -$606c(a5), a0 */
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d2w = 0x7FFFu;                         /* 0x0643AA move.w #$7fff, d2 */
    uint16_t d7w = 0x000Fu;                         /* 0x0643B2 move.w #$f, d7 */

    r->a[7] = save_sp;                              /* 0x0643A6 movem.l d2-d7, -(a7) */
    wr32(m, save_sp + 0u, r->d[2]);
    wr32(m, save_sp + 4u, r->d[3]);
    wr32(m, save_sp + 8u, r->d[4]);
    wr32(m, save_sp + 12u, r->d[5]);
    wr32(m, save_sp + 16u, r->d[6]);
    wr32(m, save_sp + 20u, r->d[7]);

    for (;;) {
        if (rd32(m, a0) != 0u &&                    /* 0x0643B6..0x0643B8 tst.l (a0) ; beq.b $643e8 */
            (int16_t)rd16(m, a0 + 0x56u) >= 0) {    /* 0x0643BA..0x0643BE tst.w $56(a0) ; blt.b $643e8 */
            uint16_t y = rd16(m, a0 + 0x4Au);       /* 0x0643C0 move.w $4a(a0), d3 */
            if (!sub16_gt(y, d1w)) {                /* 0x0643C4..0x0643C6 sub.w d1, d3 ; bgt.b $643e8 */
                uint16_t dy = (uint16_t)(0u - (uint16_t)(y - d1w)); /* 0x0643C8 neg.w d3 */
                if (!sub16_gt(dy, 0x0020u)) {       /* 0x0643CA..0x0643CE cmpi.w #$20, d3 ; bgt.b $643e8 */
                    uint16_t dx = (uint16_t)(rd16(m, a0 + 0x46u) - d0w); /* 0x0643D0..0x0643D4 move.w $46(a0), d3 ; sub.w d0, d3 */
                    uint16_t adx = dx;              /* 0x0643D6 move.w d3, d4 */
                    uint16_t best_abs = d2w;
                    if ((int16_t)adx < 0) {         /* 0x0643D8 bge.b $643dc */
                        adx = (uint16_t)(0u - adx); /* 0x0643DA neg.w d4 */
                    }
                    /* 0x0643DC..0x0643E0 move.w d2, d5 ; bge.b $643e2 ; neg.w d5 */
                    if ((int16_t)best_abs < 0) {
                        best_abs = (uint16_t)(0u - best_abs);
                    }
                    if (!sub16_ge(adx, best_abs)) { /* 0x0643E2..0x0643E4 cmp.w d5, d4 ; bge.b $643e8 */
                        d2w = dx;                   /* 0x0643E6 move.w d3, d2 */
                    }
                }
            }
        }
        a0 += 0x100u;                               /* 0x0643E8 lea.l $100(a0), a0 */
        d7w = (uint16_t)(d7w - 1u);                 /* 0x0643EC dbra d7, $643b6 */
        if (d7w == 0xFFFFu) {
            break;
        }
    }

    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], d2w);               /* 0x0643F0 move.w d2, d0 */

    r->d[2] = rd32(m, save_sp + 0u);                /* 0x0643F2 movem.l (a7)+, d2-d7 */
    r->d[3] = rd32(m, save_sp + 4u);
    r->d[4] = rd32(m, save_sp + 8u);
    r->d[5] = rd32(m, save_sp + 12u);
    r->d[6] = rd32(m, save_sp + 16u);
    r->d[7] = rd32(m, save_sp + 20u);
    r->a[7] = sp + 4u;                              /* 0x0643F6 rts */
    return 0;

    /* 0x0643F8-0x064452: separate routine Pb_0643F8 (pbobble3/src/pb_0643F8.c) */
}
