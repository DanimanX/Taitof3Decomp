/* ROM 0x150F92: fill a run of the gfx band. arg0 = the destination pointer,
 * arg1/arg2 = the first/last element index; both indices are clamped to
 * {0, 0xE7} with CMP2 (bounds at 0x150E6E) and then ordered, and the words at
 * 0x41DB64 + A5-0x7EC0 are copied over the destination band, same bias. */
#include "ea_auto.h"

/* CMP2.w {0,0xE7}: returns the clamped index. */
static uint32_t clamp_idx(uint32_t d)
{
    const int16_t v = (int16_t)(uint16_t)d;

    if (!(v < 0 || v > 0x00E7))                      /* 150FBC cmp2.w / 150FC2 bcc */
        return d;
    return set_word(d, (uint16_t)(v > 0 ? 0x00E7 : 0x0000)); /* 150FC4..150FD0 */
}

int Ea_150F92(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0, a1, d6, d7;
    int16_t bias;

    /* 150F92 link.w a6,#0 */
    push_long(m, r, r->a[6]);
    r->a[6] = r->a[7];

    /* 150F96 movem.l d5-d7/a1,-(a7) */
    push_movem(m, r, 0x02E0u);

    /* 150F9A tst.w $1c36(a5) ; 150F9E bne.w $151000 */
    if (rd16(m, r->a[5] + 0x1C36u) != 0u)
        goto out;

    bias = (int16_t)rd16(m, r->a[5] - 0x7EC0u);
    /* 150FA2 movea.l $8(a6),a0 ; 150FA6 adda.w -$7ec0(a5),a0 */
    r->a[0] = rd32(m, r->a[6] + 0x8u) + (uint32_t)(int32_t)bias;
    /* 150FAA lea.l $41db64.l,a1 ; 150FB0 adda.w -$7ec0(a5),a1 */
    r->a[1] = 0x0041DB64u + (uint32_t)(int32_t)bias;
    a0 = r->a[0];
    a1 = r->a[1];
    /* 150FB4 move.w $c(a6),d7 ; 150FB8 move.w $e(a6),d6 */
    d7 = set_word(r->d[7], rd16(m, r->a[6] + 0x0Cu));
    d6 = set_word(r->d[6], rd16(m, r->a[6] + 0x0Eu));

    d6 = clamp_idx(d6);                              /* 150FBC..150FD0 */
    d7 = clamp_idx(d7);                              /* 150FD4..150FE8 */
    r->d[6] = d6;
    r->d[7] = d7;

    /* 150FEC cmp.w d6,d7 ; 150FEE ble.w $150ff4 ; 150FF2 exg.l d6,d7 */
    if ((int16_t)d7 > (int16_t)d6) {
        const uint32_t t = d6;

        d6 = d7;
        d7 = t;
        r->d[6] = d6;
        r->d[7] = d7;
    }

    /* 150FF4 move.w (a1,d7.w*2),(a0,d7.w*2) ; 150FFA addq.w #1,d7 ;
     * 150FFC cmp.w d6,d7 ; 150FFE ble.b $150ff4 */
    for (;;) {
        const uint32_t idx = (uint32_t)(int32_t)(int16_t)d7 * 2u;

        wr16(m, a0 + idx, rd16(m, a1 + idx));
        d7 = set_word(d7, (uint16_t)((uint16_t)d7 + 1u));
        if ((int16_t)d7 > (int16_t)d6)
            break;
    }

out:
    r->d[5] = rd32(m, r->a[7] + 0u);                 /* 151000 movem.l (a7)+ */
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    /* 151004 unlk a6 */
    r->a[7] = r->a[6];
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                   /* 151006 rts */
    return 0;
}
