/* ROM 0x0643F8: find closest active slot in 0x401F94..0x402E94 (stride 0x100) within dy in [-0x20,0] of D1.w on side D6.w of D0.w, returning dx in D0.w (0x7FFF if none). */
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

int Pb_0643F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 24u;
    uint32_t a0 = r->a[5] - 0x606Cu;                /* 0x064400 lea.l -$606c(a5), a0 */
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d6w = (uint16_t)r->d[6];
    uint16_t d2w = 0x7FFFu;                         /* 0x0643FC move.w #$7fff, d2 */
    uint16_t d7w = 0x000Fu;                         /* 0x064404 move.w #$f, d7 */

    r->a[7] = save_sp;                              /* 0x0643F8 movem.l d2-d7, -(a7) */
    wr32(m, save_sp + 0u, r->d[2]);
    wr32(m, save_sp + 4u, r->d[3]);
    wr32(m, save_sp + 8u, r->d[4]);
    wr32(m, save_sp + 12u, r->d[5]);
    wr32(m, save_sp + 16u, r->d[6]);
    wr32(m, save_sp + 20u, r->d[7]);

    for (;;) {
        if (rd32(m, a0) != 0u &&                    /* 0x064408 tst.l (a0) */
            (int16_t)rd16(m, a0 + 0x56u) > 0) {     /* 0x06440C tst.w $56(a0) ; ble */
            uint16_t y = rd16(m, a0 + 0x4Au);       /* 0x064412 move.w $4a(a0), d3 */
            if (!sub16_gt(y, d1w)) {                /* 0x064416 sub.w d1, d3 ; bgt */
                uint16_t dy = (uint16_t)(0u - (uint16_t)(y - d1w)); /* 0x06441A neg.w d3 */
                if (!sub16_gt(dy, 0x0020u)) {       /* 0x06441C cmpi.w #$20, d3 ; bgt */
                    uint16_t dx = (uint16_t)(rd16(m, a0 + 0x46u) - d0w); /* 0x064422..0x064426 */
                    uint16_t adx = dx;              /* 0x064428 move.w d3, d4 */
                    int side_ok;
                    if ((int16_t)adx < 0) {         /* 0x06442A bge.b $64434 */
                        adx = (uint16_t)(0u - adx); /* 0x06442C neg.w d4 */
                        side_ok = (d6w != 0u);      /* 0x06442E..0x064430 tst.w d6 ; beq */
                    } else {
                        side_ok = ((int16_t)d6w <= 0); /* 0x064434..0x064436 tst.w d6 ; bgt */
                    }
                    if (side_ok) {
                        uint16_t best_abs = d2w;    /* 0x064438 move.w d2, d5 */
                        if ((int16_t)best_abs < 0) { /* 0x06443A bge.b $6443e */
                            best_abs = (uint16_t)(0u - best_abs); /* 0x06443C neg.w d5 */
                        }
                        if (!sub16_ge(adx, best_abs)) { /* 0x06443E cmp.w d5, d4 ; bge */
                            d2w = dx;               /* 0x064442 move.w d3, d2 */
                        }
                    }
                }
            }
        }
        a0 += 0x100u;                               /* 0x064444 lea.l $100(a0), a0 */
        d7w = (uint16_t)(d7w - 1u);                 /* 0x064448 dbra d7, $64408 */
        if (d7w == 0xFFFFu) {
            break;
        }
    }

    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], d2w);               /* 0x06444C move.w d2, d0 */

    r->d[2] = rd32(m, save_sp + 0u);                /* 0x06444E movem.l (a7)+, d2-d7 */
    r->d[3] = rd32(m, save_sp + 4u);
    r->d[4] = rd32(m, save_sp + 8u);
    r->d[5] = rd32(m, save_sp + 12u);
    r->d[6] = rd32(m, save_sp + 16u);
    r->d[7] = rd32(m, save_sp + 20u);
    r->a[7] = sp + 4u;                              /* 0x064452 rts */
    return 0;
}
