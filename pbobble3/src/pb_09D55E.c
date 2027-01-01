/* ROM 0x09D55E: draw sprite at (A4+8, A4+12), apply gravity +0x2000 to Y velocity/position, and advance (A6) to $9D5AA on landing. */
#include "pb_auto.h"

/* partial 0x09A876: decode sprite descriptor from A0+4->+4 and queue it via Pb_08A5E2. */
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

int Pb_09D55E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t d0;
    uint16_t d0w;
    int rc;

    r->a[0] = a4;                                   /* 0x09D55E movea.l a4, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x30FAu)); /* 0x09D560 move.w $30fa(a5), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 8u));  /* 0x09D564 move.w $8(a4), d1 */
    r->d[2] = set_word(r->d[2], rd16(m, a4 + 0x0Cu)); /* 0x09D568 move.w $c(a4), d2 */
    r->d[3] = set_word(r->d[3], 0x0004u);           /* 0x09D56C move.w #$4, d3 */
    r->d[4] = set_word(r->d[4], rd16(m, a4 + 0x22u)); /* 0x09D570 move.w $22(a4), d4 */
    push_long(m, r, 0x0009D57Au);                   /* 0x09D574 jsr $9a876.l */
    if ((rc = sub_09A876(m, r)) < 0) {
        return rc;
    }

    d0 = rd32(m, a4 + 0x14u);                       /* 0x09D57A move.l $14(a4), d0 */
    d0 += 0x00002000u;                              /* 0x09D57E addi.l #$2000, d0 */
    r->d[0] = d0;                                   /* 0x09D584 move.l d0, $14(a4) */
    wr32(m, a4 + 0x14u, d0);
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0);  /* 0x09D588 add.l d0, $c(a4) */

    if ((int32_t)d0 < 0) {                          /* 0x09D58C tst.l d0 ; 0x09D58E bmi.b $9d59c */
        goto L_09D59C;
    }
    d0w = rd16(m, a4 + 0x28u);                      /* 0x09D590 move.w $28(a4), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if ((int16_t)d0w <= (int16_t)rd16(m, a4 + 0x0Cu)) { /* 0x09D594 cmp.w $c(a4), d0 ; 0x09D598 ble.w $9d59e */
        wr16(m, a4 + 0x0Cu, d0w);                   /* 0x09D59E move.w d0, $c(a4) */
        wr32(m, r->a[6], 0x0009D5AAu);              /* 0x09D5A2 move.l #$9d5aa, (a6) */
        r->a[7] += 4u;                              /* 0x09D5A8 rts */
        return 0;
    }

L_09D59C:
    wr32(m, r->a[6], 0x0009D55Eu);                  /* 0x09D59C bra.b $9d556 ; 0x09D556 move.l #$9d55e, (a6) */
    r->a[7] += 4u;                                  /* 0x09D55C rts */
    return 0;
}
