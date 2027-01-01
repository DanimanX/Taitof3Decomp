/* ROM 0x09D938: draw border sprites via Pb_09DA96 and sprite table 0x09D9E6[D0.w] via Pb_08A5E2 unless suppressed by A5+0x3106 or A5+0x30FE. */
#include "pb_auto.h"

static int push_sprite_09D938(const f3mem_t *m, f3regs_t *r,
                              uint16_t w6, uint16_t w5, uint16_t w4, uint16_t w3,
                              uint16_t w2, uint16_t w1, uint32_t l0, uint32_t ret)
{
    int rc;

    push_word(m, r, w6);
    push_word(m, r, w5);
    push_word(m, r, w4);
    push_word(m, r, w3);
    push_word(m, r, w2);
    push_word(m, r, w1);
    push_long(m, r, l0);
    push_long(m, r, ret);
    rc = Pb_08A5E2(m, r);
    r->a[7] += 16u;
    return rc;
}

int Pb_09D938(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t a0;

    if (rd8(m, a5 + 0x3106u) != 0u) {              /* 0x09D938..0x09D93C tst.b $3106(a5) ; bne.w $9d9e4 */
        goto L_09D9E4;
    }
    if (rd8(m, a5 + 0x30FEu) != 0u) {              /* 0x09D940..0x09D944 tst.b $30fe(a5) ; bne.w $9d9e4 */
        goto L_09D9E4;
    }

    if (push_sprite_09D938(m, r, 6u, rd16(m, a4 + 0x22u), 0u, 0u, 0x0040u, 0x0050u, 0x00017B22u, 0x0009D96Cu) < 0) { /* 0x09D948..0x09D96C */
        return -1;
    }
    if (push_sprite_09D938(m, r, 8u, 0x01A2u, 0u, 0u, 0x0068u, 0x0068u, 0x00017C38u, 0x0009D994u) < 0) { /* 0x09D970..0x09D994 */
        return -1;
    }

    push_long(m, r, r->d[0]);                       /* 0x09D998 movem.l d0, -(a7) */
    push_long(m, r, 0x0009D9A0u);                   /* 0x09D99C bsr.w $9da96 */
    if (Pb_09DA96(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                     /* 0x09D9A0 movem.l (a7)+, d0 */
    r->a[7] += 4u;

    a0 = 0x0009D9E6u;                               /* 0x09D9A4 lea.l $9d9e6.l, a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)r->d[0] * 4)); /* 0x09D9AA movea.l (a0, d0.w * 4), a0 */
    r->a[0] = a0;

    for (;;) {
        uint32_t d0 = rd32(m, a0);                  /* 0x09D9AE move.l (a0), d0 */
        uint16_t d1w;
        r->d[0] = d0;
        if (d0 == 0u) {                             /* 0x09D9B0 beq.b $9d9e4 */
            break;
        }
        d1w = rd16(m, a0 + 8u);                     /* 0x09D9B2 move.w $8(a0), d1 */
        if (d1w == 0u) {                            /* 0x09D9B6 bne.b $9d9bc */
            d1w = rd16(m, a4 + 0x22u);              /* 0x09D9B8 move.w $22(a4), d1 */
        }
        r->d[1] = set_word(r->d[1], d1w);
        if (push_sprite_09D938(m, r, rd16(m, a0 + 0x0Au), d1w, 0u, 0u, rd16(m, a0 + 6u), rd16(m, a0 + 4u), d0, 0x0009D9DAu) < 0) { /* 0x09D9BC..0x09D9DA */
            return -1;
        }
        a0 += 0x0Cu;                                /* 0x09D9DE lea.l $c(a0), a0 */
        r->a[0] = a0;
        /* 0x09D9E2 bra.b $9d9ae */
    }

L_09D9E4:
    r->a[7] += 4u;                                  /* 0x09D9E4 rts */
    return 0;
}
