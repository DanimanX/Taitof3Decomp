/* ROM 0x06F0A8: table-based byte lookup with bounds checking, stores result byte at (A0) */
#include "kk_auto.h"

int Kk_06F0A8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t d0 = r->d[0];
    uint32_t d1;
    uint32_t a3;
    uint32_t idx;
    uint32_t byte_at_a1_2;
    uint32_t byte_at_a0_4;
    uint32_t table_byte;
    int32_t d1_signed;

    /* 0x06F0A8: move.b $2(a1), d1 */
    byte_at_a1_2 = rd8(m, a1 + 2u);
    d1 = byte_at_a1_2;

    /* 0x06F0AC: andi.w #$ff, d1 */
    d1 = d1 & 0xFFu;

    /* 0x06F0B0: subq.w #$3, d1 */
    d1 = (d1 - 3u) & 0xFFFFu;

    /* 0x06F0B2: neg.w d1 */
    d1 = (uint32_t)(-(int32_t)(int16_t)d1) & 0xFFFFu;

    /* 0x06F0B4: adda.w d1, a0 — sign-extend d1's low word */
    d1_signed = (int32_t)(int16_t)d1;
    a0 = (uint32_t)((int32_t)a0 + d1_signed);

    /* 0x06F0B6: move.w #$ffff, d1 */
    d1 = 0xFFFFu;

    /* 0x06F0BA: tst.b d0 */
    /* 0x06F0BC: beq.w $6f0c4 */
    if ((d0 & 0xFFu) == 0u) {
        /* branch taken: skip move.w #$1, d1 — d1 stays 0xFFFF */
    } else {
        /* 0x06F0C0: move.w #$1, d1 */
        d1 = 0x0001u;
    }

    /* 0x06F0C4: lea.l $6f126(pc), a3 — PC after = 0x06F0CA, target = 0x06F126 */
    a3 = 0x06F126u;

    /* 0x06F0C8: tst.b $2(a1) */
    /* 0x06F0CC: bne.b $6f0d2 — branch if byte_at_a1_2 != 0 */
    if (byte_at_a1_2 != 0u) {
        /* branch taken: skip lea.l $6f145(pc), a3 */
    } else {
        /* 0x06F0CE: lea.l $6f145(pc), a3 — PC after = 0x06F0D4, target = 0x06F145 */
        a3 = 0x06F145u;
    }

    /* 0x06F0D2: move.w d1, d0 */
    d0 = d1 & 0xFFFFu;

    /* 0x06F0D4: moveq #$0, d1 */
    d1 = 0u;

    /* 0x06F0D6: move.b $4(a0), d1 */
    byte_at_a0_4 = rd8(m, a0 + 4u);
    d1 = byte_at_a0_4;

    /* 0x06F0DA: andi.w #$ff, d1 */
    d1 = d1 & 0xFFu;

    /* 0x06F0DE: add.w d0, d1 */
    d1 = (d0 + d1) & 0xFFFFu;

    /* 0x06F0E0: bmi.b $6f0f2 — branch if signed result < 0 */
    if ((int16_t)d1 < 0) {
        /* 0x06F0F2: move.b #$1d, $4(a0) */
        wr8(m, a0 + 4u, 0x1Du);

        /* 0x06F0F8: move.b #$1d, d1 */
        d1 = 0x1Du;

        /* 0x06F0FC: andi.w #$ff, d1 */
        d1 = d1 & 0xFFu;

        /* 0x06F100: tst.b $2(a1) */
        /* 0x06F104: bne.b $6f0ec — branch if byte_at_a1_2 != 0 */
        if (byte_at_a1_2 != 0u) {
            /* branch taken to 0x06F0EC */
        } else {
            /* 0x06F106: move.b #$1, $4(a0) */
            wr8(m, a0 + 4u, 0x01u);

            /* 0x06F10C: move.b #$1, d1 */
            d1 = 0x01u;

            /* 0x06F110: andi.w #$ff, d1 */
            d1 = d1 & 0xFFu;
            /* 0x06F114: bra.w $6f0ec — falls through to 0x06F0EC */
        }
        /* 0x06F0EC: move.b (a3, d1.w), (a0) */
        idx = a3 + (d1 & 0xFFFFu);
        table_byte = rd8(m, idx);
        wr8(m, a0, table_byte);
    } else {
        /* 0x06F0E2: tst.b (a3, d1.w) */
        idx = a3 + (d1 & 0xFFFFu);
        table_byte = rd8(m, idx);

        /* 0x06F0E6: beq.b $6f118 — branch if table_byte == 0 */
        if (table_byte == 0u) {
            /* 0x06F118: move.b #$0, $4(a0) */
            wr8(m, a0 + 4u, 0x00u);

            /* 0x06F11E: move.w #$0, d1 */
            d1 = 0u;

            /* 0x06F122: bra.w $6f0ec */
            /* 0x06F0EC: move.b (a3, d1.w), (a0) */
            idx = a3 + (d1 & 0xFFFFu);
            table_byte = rd8(m, idx);
            wr8(m, a0, table_byte);
        } else {
            /* 0x06F0E8: move.b d1, $4(a0) */
            wr8(m, a0 + 4u, d1 & 0xFFu);

            /* 0x06F0EC: move.b (a3, d1.w), (a0) */
            idx = a3 + (d1 & 0xFFFFu);
            table_byte = rd8(m, idx);
            wr8(m, a0, table_byte);
        }
    }

    /* 0x06F0F0: rts */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[3] = a3;
    r->a[7] = r->a[7] + 4u;
    return 0;
}
