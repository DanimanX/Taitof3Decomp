/* ROM 0x09F0BE: tick jump animation and sprite for A4, apply gravity +0x2000 to Y velocity/position, and advance (A6) to $9F114 on landing. */
#include "pb_auto.h"

/* Helper 0x09A876 (already validated in pb_09C9C2.c): decode sprite descriptor from A0+4->+4 and queue it via Pb_08A5E2. */
static int sub_09A876(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 32u;
    uint32_t a0 = r->a[0];
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d2w = (uint16_t)r->d[2];
    uint16_t d3w = (uint16_t)r->d[3];
    uint16_t d4w = (uint16_t)r->d[4];
    uint16_t d5w;
    uint16_t d6w = (uint16_t)r->d[6];
    int rc;

    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[5]);
    wr32(m, save_sp + 24u, r->a[0]);
    wr32(m, save_sp + 28u, r->a[1]);

    a0 = rd32(m, a0 + 4u);
    a0 = rd32(m, a0 + 4u);
    d5w = rd16(m, a0 + 8u);
    d0w &= 1u;
    d5w ^= d0w;
    d6w = (uint16_t)(d6w + rd16(m, a0 + 0x0Au));

    if ((d5w & 1u) != 0u) {
        d1w = (uint16_t)(d1w - rd16(m, a0 + 4u));
    } else {
        d1w = (uint16_t)(d1w + rd16(m, a0 + 4u));
    }
    d2w = (uint16_t)(d2w + rd16(m, a0 + 6u));
    a0 = rd32(m, a0);

    d0w = (uint16_t)((((uint16_t)rd8(m, a0 + 1u) & 0x00FFu) + 1u) << 3);
    d1w = (uint16_t)(d1w - d0w);
    d0w = (uint16_t)((((uint16_t)rd8(m, a0) & 0x00FFu) + 1u) << 4);
    d2w = (uint16_t)(d2w - d0w);

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->d[5] = set_word(r->d[5], d5w);
    r->d[6] = set_word(r->d[6], d6w);
    r->a[0] = a0;

    push_word(m, r, d3w);
    push_word(m, r, d4w);
    push_word(m, r, d5w);
    push_word(m, r, 0x0000u);
    push_word(m, r, d2w);
    push_word(m, r, d1w);
    push_long(m, r, a0);
    push_long(m, r, 0x0009A8D6u);
    if ((rc = Pb_08A5E2(m, r)) < 0) {
        return rc;
    }

    r->a[7] += 16u;
    r->d[0] = rd32(m, save_sp + 0u);
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[5] = rd32(m, save_sp + 20u);
    r->a[0] = rd32(m, save_sp + 24u);
    r->a[1] = rd32(m, save_sp + 28u);
    r->a[7] = sp + 4u;
    return 0;
}

int Pb_09F0BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t d0;
    uint16_t d0w;
    int rc;

    push_long(m, r, a4);                            /* 0x09F0BE move.l a4, -(a7) */
    push_long(m, r, 0x0009F0C6u);                   /* 0x09F0C0 jsr $8a436.l */
    if ((rc = Pb_08A436(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 4u;                                  /* 0x09F0C6 addq.w #$4, a7 */

    r->a[0] = a4;                                   /* 0x09F0C8 movea.l a4, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x30FAu)); /* 0x09F0CA move.w $30fa(a5), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 8u));  /* 0x09F0CE move.w $8(a4), d1 */
    r->d[2] = set_word(r->d[2], rd16(m, a4 + 0x0Cu)); /* 0x09F0D2 move.w $c(a4), d2 */
    r->d[3] = set_word(r->d[3], 0x000Du);           /* 0x09F0D6 move.w #$d, d3 */
    r->d[4] = set_word(r->d[4], rd16(m, a4 + 0x22u)); /* 0x09F0DA move.w $22(a4), d4 */
    push_long(m, r, 0x0009F0E4u);                   /* 0x09F0DE jsr $9a876.l */
    if ((rc = sub_09A876(m, r)) < 0) {
        return rc;
    }

    d0 = rd32(m, a4 + 0x14u);                       /* 0x09F0E4 move.l $14(a4), d0 */
    d0 += 0x00002000u;                              /* 0x09F0E8 addi.l #$2000, d0 */
    r->d[0] = d0;
    wr32(m, a4 + 0x14u, d0);                        /* 0x09F0EE move.l d0, $14(a4) */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0);  /* 0x09F0F2 add.l d0, $c(a4) */

    if ((int32_t)d0 < 0) {                          /* 0x09F0F6..0x09F0F8 tst.l d0 ; bmi.b $9f106 */
        goto L_09F106;
    }
    d0w = rd16(m, a4 + 0x28u);                      /* 0x09F0FA move.w $28(a4), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if ((int16_t)d0w <= (int16_t)rd16(m, a4 + 0x0Cu)) { /* 0x09F0FE..0x09F102 cmp.w $c(a4), d0 ; ble.w $9f108 */
        wr16(m, a4 + 0x0Cu, d0w);                   /* 0x09F108 move.w d0, $c(a4) */
        wr32(m, r->a[6], 0x0009F114u);              /* 0x09F10C move.l #$9f114, (a6) */
        r->a[7] += 4u;                              /* 0x09F112 rts */
        return 0;
    }

L_09F106:
    wr32(m, r->a[6], 0x0009F0BEu);                  /* 0x09F106 bra.b $9f0b6 -> move.l #$9f0be, (a6) */
    r->a[7] += 4u;
    return 0;
}
