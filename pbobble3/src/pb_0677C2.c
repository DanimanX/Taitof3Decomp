/* ROM 0x0677C2: precision-padded and normal right-aligned output tail of formatter 0x06710E, jumping back to 0x067122. */
#include "pb_auto.h"

static int sub16_le(uint16_t lhs, uint16_t rhs)
{
    uint16_t res = (uint16_t)(lhs - rhs);
    int n = (res & 0x8000u) != 0u;
    int z = (res == 0u);
    int v = (((lhs ^ rhs) & (lhs ^ res)) & 0x8000u) != 0u;
    return z || (n != v);
}

static void emit_fill(const f3mem_t *m, uint32_t *reg, uint32_t *a3, uint8_t ch)
{
    uint16_t w = (uint16_t)*reg;
    uint16_t nw = (uint16_t)(w - 1u);
    int n = (nw & 0x8000u) != 0u;
    int v = (((w ^ 1u) & (w ^ nw)) & 0x8000u) != 0u;
    *reg = set_word(*reg, nw);
    if (n != v) {
        return;
    }
    for (;;) {
        wr8(m, (*a3)++, ch);
        nw = (uint16_t)(nw - 1u);
        *reg = set_word(*reg, nw);
        if (nw == 0xFFFFu) {
            break;
        }
    }
}

static void emit_copy(const f3mem_t *m, uint32_t *reg, uint32_t *src, uint32_t *a3)
{
    uint16_t w = (uint16_t)*reg;
    uint16_t nw = (uint16_t)(w - 1u);
    int n = (nw & 0x8000u) != 0u;
    int v = (((w ^ 1u) & (w ^ nw)) & 0x8000u) != 0u;
    *reg = set_word(*reg, nw);
    if (n != v) {
        return;
    }
    for (;;) {
        wr8(m, (*a3)++, rd8(m, (*src)++));
        nw = (uint16_t)(nw - 1u);
        *reg = set_word(*reg, nw);
        if (nw == 0xFFFFu) {
            break;
        }
    }
}

int Pb_0677C2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d4 = r->d[4];
    uint32_t d5 = r->d[5];
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t a3 = r->a[3];

    if (sub16_le((uint16_t)d5, (uint16_t)d0)) {    /* 0x0677C2..0x0677C4 cmp.w d0, d5 ; ble.b $677fc */
        d4 = set_word(d4, (uint16_t)(d4 - d0));     /* 0x0677FC sub.w d0, d4 */
        d4 = set_word(d4, (uint16_t)(d4 - d1));     /* 0x0677FE sub.w d1, d4 */
        r->d[2] = 0x20u;                            /* 0x067800 moveq #$20, d2 */
        /* 0x067802..0x067808 subq.w #1, d4 ; blt.b $6780c ; move.b d2, (a3)+ ; dbra d4, $67806 */
        emit_fill(m, &d4, &a3, 0x20u);
        /* 0x06780C..0x067812 subq.w #1, d1 ; blt.b $67816 ; move.b (a1)+, (a3)+ ; dbra d1, $67810 */
        emit_copy(m, &d1, &a1, &a3);
        /* 0x067816..0x06781C subq.w #1, d0 ; blt.b $67820 ; move.b (a0)+, (a3)+ ; dbra d0, $6781a */
        emit_copy(m, &d0, &a0, &a3);
        r->pc = 0x00067122u;                        /* 0x067820 bra.w $67122 */
    } else {
        d4 = set_word(d4, (uint16_t)(d4 - d5));     /* 0x0677C6 sub.w d5, d4 */
        d4 = set_word(d4, (uint16_t)(d4 - d1));     /* 0x0677C8 sub.w d1, d4 */
        /* 0x0677CA..0x0677D2 moveq #$20, d2 ; subq.w #1, d4 ; blt.b $677d6 ; move.b d2, (a3)+ ; dbra d4, $677d0 */
        emit_fill(m, &d4, &a3, 0x20u);
        /* 0x0677D6..0x0677DC subq.w #1, d1 ; blt.b $677e0 ; move.b (a1)+, (a3)+ ; dbra d1, $677da */
        emit_copy(m, &d1, &a1, &a3);
        d5 = set_word(d5, (uint16_t)(d5 - d0));     /* 0x0677E0 sub.w d0, d5 */
        r->d[2] = 0x30u;                            /* 0x0677E2 moveq #$30, d2 */
        /* 0x0677E4..0x0677EA subq.w #1, d5 ; blt.b $677ee ; move.b d2, (a3)+ ; dbra d5, $677e8 */
        emit_fill(m, &d5, &a3, 0x30u);
        /* 0x0677EE..0x0677F4 subq.w #1, d0 ; blt.b $677f8 ; move.b (a0)+, (a3)+ ; dbra d0, $677f2 */
        emit_copy(m, &d0, &a0, &a3);
        r->pc = 0x00067122u;                        /* 0x0677F8 bra.w $67122 */
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[4] = d4;
    r->d[5] = d5;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[3] = a3;
    return 0;
}
