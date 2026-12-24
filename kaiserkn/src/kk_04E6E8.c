/* ROM 0x04E6E8: decrement stage effect timer (A2), respawn or reset 7 depth-scaled sprite slots, and update/draw them via 0x04E9AA. */
#include "kk_auto.h"

int Kk_04E6E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a3, a4;
    uint16_t cnt, d0w, d1w, d7w;
    int16_t i;
    int8_t b;

L_04E6E8:
    cnt = (uint16_t)(rd16(m, a2) - 1u);                            /* 0x04E6E8 subq.w #1, (a2) */
    wr16(m, a2, cnt);
    if ((int16_t)cnt >= 0) {                                       /* 0x04E6EA bpl.w $4e7ae */
        goto L_04E7AE;
    }

    /* 0x04E6EE */
    b = (int8_t)(rd8(m, a2 + 2u) - 1u);
    wr8(m, a2 + 2u, (uint8_t)b);
    if (b >= 0) {
        goto L_04E640;
    }
    wr32(m, a2 - 0x0Cu, 0x0004E6FEu);                              /* 0x04E6F6 */

    /* 0x04E6FE */
    a4 = a2 + 4u;
    r->a[4] = a4;
    for (i = 6; i >= 0; i--) {
        r->d[7] = set_word(r->d[7], (uint16_t)i);
        if ((int16_t)rd16(m, a4) >= 0) {
            goto L_04E7AE;
        }
        a4 += 0x14u;
        r->a[4] = a4;
    }
    r->d[7] = set_word(r->d[7], 0xFFFFu);

    /* 0x04E712 */
    a4 = a2 + 4u;
    a3 = 0x0004E768u;
    for (i = 6; i >= 0; i--) {
        uint16_t sh = (uint16_t)i & 15u;
        int32_t d0l;
        int16_t div;
        uint16_t q;

        r->d[7] = set_word(r->d[7], (uint16_t)i);
        d0w = rd16(m, a5 + 0x5E9Au);
        if (sh != 0u) {
            d0w = (uint16_t)((d0w >> sh) | (d0w << (16u - sh)));
        }
        d0w &= 0x03FFu;
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, a4, d0w);

        d0l = (int32_t)(int16_t)rd16(m, a3) << 8; a3 += 2u;
        wr32(m, a4 + 4u, (uint32_t)d0l);
        d0l = (int32_t)(int16_t)rd16(m, a3) << 8; a3 += 2u;
        wr32(m, a4 + 8u, (uint32_t)d0l);
        div = (int16_t)rd16(m, a3); a3 += 2u;
        wr16(m, a4 + 2u, (uint16_t)div);
        wr32(m, a4 + 0x10u, rd32(m, a3)); a3 += 4u;

        q = (uint16_t)((int16_t)(0x0001C000 / (int32_t)div));
        q = (uint16_t)(-(int16_t)q + 0x0100);
        r->d[0] = set_word(r->d[0], q);
        wr8(m, a4 + 0x0Cu, (uint8_t)q);
        wr8(m, a4 + 0x0Du, (uint8_t)q);
        a4 += 0x14u;
    }
    r->d[7] = set_word(r->d[7], 0xFFFFu);
    r->a[3] = a3;
    r->a[4] = a4;
    wr8(m, a2 + 2u, 0x0Bu);                                        /* 0x04E63A */

L_04E640:
    /* 0x04E640 */
    a4 = a2 + 4u;
    for (i = 6; i >= 0; i--) {
        r->d[0] = (uint32_t)i;                                     /* 0x04E640 moveq #$6, d0 clears the high word */
        if ((int16_t)rd16(m, a4) < 0) {
            break;
        }
        a4 += 0x14u;
    }
    r->a[4] = a4;
    if (i < 0) {
        r->d[0] = 0x0000FFFFu;
    } else {
        uint16_t sh = (uint16_t)(r->d[7] & 15u);
        uint32_t d0l, d1l;
        int16_t d2s, q;

        d0w = rd16(m, a5 + 0x5E9Au);
        if (sh != 0u) {
            d0w = (uint16_t)((d0w >> sh) | (d0w << (16u - sh)));
        }
        d0w &= 0x03FFu;
        wr16(m, a4, d0w);

        d2s = (int16_t)((rd16(m, a5 + 0x5E9Cu) & 0xFFu) + 0x01C0u);
        wr16(m, a4 + 2u, (uint16_t)d2s);
        d0l = (uint32_t)((int32_t)d2s * 0xB0 + 0x00017000);
        r->d[2] = d0l;
        wr32(m, a4 + 4u, d0l);

        d0l = rd32(m, a5 + 0x5E9Au) & 0xFFFFu;
        d1l = d0l >> 2;
        d0l = d0l - d1l - 0x4000u;
        r->d[1] = d1l;
        wr32(m, a4 + 8u, d0l);
        wr16(m, a4 + 0x10u, 0xFB40u);
        wr16(m, a4 + 0x12u, (uint16_t)((rd16(m, a5 + 0x5E9Au) & 0xFFu) + 0x0080u));

        r->d[0] = (uint32_t)(0x0001C000 % (int32_t)d2s) << 16;      /* 0x04E6B6 divs.w: remainder in the high word */
        q = (int16_t)(0x0001C000 / (int32_t)d2s);
        q = (uint16_t)(-(int16_t)q + 0x0100);
        r->d[0] = set_word(r->d[0], (uint16_t)q);
        wr8(m, a4 + 0x0Cu, (uint8_t)q);
        wr8(m, a4 + 0x0Du, (uint8_t)q);
    }

    d0w = rd16(m, a5 + 0x5E9Bu) & 0xFFu;
    if ((rd8(m, a2 + 2u) & 1u) != 0u) {
        d0w &= 0x1Fu;
    }
    d0w = (uint16_t)(d0w + 8u);
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a2, d0w);
    wr32(m, a2 - 0x0Cu, 0x0004E6E8u);
    goto L_04E6E8;

L_04E7AE:
    r->d[7] = 6u;                                                  /* 0x04E7AE moveq #6, d7 */
    a4 = a2 + 4u;                                                  /* 0x04E7B0 lea.l $4(a2), a4 */
    r->a[4] = a4;
    for (i = 6; i >= 0; i--) {
        if ((int16_t)rd16(m, a4) >= 0) {                           /* 0x04E7B4..0x04E7B6 tst.w (a4) ; bmi $4e7fc */
            if ((rd8(m, a5 + 0x13A9u) & 1u) == 0u) {               /* 0x04E7BA..0x04E7C0 btst.b #0, $13a9(a5) ; bne $4e7f4 */
                d1w = rd16(m, a4 + 0x10u);                         /* 0x04E7C2 move.w $10(a4), d1 */
                wr32(m, a4 + 4u, (uint32_t)((int32_t)rd32(m, a4 + 4u) + (int32_t)(int16_t)d1w)); /* 0x04E7C6..0x04E7C8 */
                d1w = (uint16_t)(rd16(m, a4 + 0x12u) + 4u);        /* 0x04E7CC..0x04E7D0 */
                wr16(m, a4 + 0x12u, d1w);                          /* 0x04E7D2 move.w d1, $12(a4) */
                r->d[1] = (uint32_t)(int32_t)(int16_t)d1w;         /* 0x04E7D6 ext.l d1 */
                wr32(m, a4 + 8u, (uint32_t)((int32_t)rd32(m, a4 + 8u) + (int32_t)(int16_t)d1w)); /* 0x04E7D8 add.l d1, $8(a4) */
                d0w = (uint16_t)((rd16(m, a4) + 0x0050u) & 0x03FFu); /* 0x04E7DC..0x04E7E2 */
                r->d[0] = set_word(r->d[0], d0w);
                wr16(m, a4, d0w);                                  /* 0x04E7E6 move.w d0, (a4) */
                d0w >>= 8;                                         /* 0x04E7E8 lsr.w #8, d0 */
                r->d[0] = set_word(r->d[0], d0w);
                wr16(m, a4 + 0x0Eu, rd16(m, 0x0004E806u + (uint32_t)d0w * 2u)); /* 0x04E7EA move.w $4e806(pc, d0.w*2), $e(a4) */
            }
            r->d[5] = set_word(r->d[5], 0x03F0u);                  /* 0x04E7F4 move.w #$3f0, d5 */
            push_long(m, r, 0x0004E7FCu);                          /* 0x04E7F8 jsr $4e9aa(pc) */
            if (Kk_04E9AA(m, r) < 0) {
                return -1;
            }
        }
        a4 += 0x14u;                                               /* 0x04E7FC lea.l $14(a4), a4 */
        r->a[4] = a4;
        d7w = (uint16_t)(i - 1);
        r->d[7] = set_word(r->d[7], d7w);
    }
    r->a[7] += 4u;                                                 /* 0x04E804 rts */
    return 0;
}
