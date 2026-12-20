/* ROM 0x06F2A6: draw 2-tile ordinal/suffix sprite pair using table 0x06F288/0x06F290 and 0x06F278. */
#include "kk_auto.h"

int Kk_06F2A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t regs[13];
    uint32_t sv[6];
    uint32_t a0, a2;
    uint16_t d0w, d2w;
    int i, rc;

    /* 0x06F2A6 movem.l d0-d7/a0-a4,-(a7) */
    for (i = 4; i >= 0; i--) push_long(m, r, r->a[i]);
    for (i = 7; i >= 0; i--) push_long(m, r, r->d[i]);

    /* 0x06F2AA..0x06F2AC tst.b (a1) ; bmi.w $6f328 */
    if ((int8_t)rd8(m, r->a[1]) < 0) {
        goto done;
    }

    /* 0x06F2B0 movem.l d0,-(a7) */
    push_long(m, r, r->d[0]);

    /* 0x06F2B4..0x06F2BE lea.l $6f288(pc)/$6f290(pc),a2 */
    a2 = (rd8(m, r->a[5] + 0x6A7Cu) == 0u) ? 0x0006F288u : 0x0006F290u;

    /* 0x06F2C2..0x06F2CE index table $6f29c(pc) by (a1).b * 2, adda.w d0,a2 */
    d0w = (uint16_t)((uint16_t)rd8(m, r->a[1]) << 1);
    d0w = rd16(m, 0x0006F29Cu + (uint32_t)(int32_t)(int16_t)d0w);
    r->d[0] = set_word(r->d[0], d0w);
    a2 = (uint32_t)((int32_t)a2 + (int32_t)(int16_t)d0w);
    r->a[2] = a2;

    /* 0x06F2D0..0x06F2DE d0 = ((a0+4).b & 3) * 4; lea.l $6f278(pc,d0.w),a0 */
    r->d[0] = (uint32_t)(rd8(m, r->a[0] + 4u) & 3u) << 2;
    a0 = 0x0006F278u + (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu);
    r->a[0] = a0;

    /* 0x06F2E2..0x06F2F0 set d4 = ($6a7c == 0) ? 0x008000FF : 0x000000FF */
    r->d[4] = (rd8(m, r->a[5] + 0x6A7Cu) == 0u) ? 0x008000FFu : 0x000000FFu;

    /* 0x06F2F4 movem.l (a7)+,d0 */
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;

    /* 0x06F2F8..0x06F302 setup d2, d3, d0, d5 */
    d2w = (uint16_t)(rd16(m, a2) - (uint16_t)(r->d[0] & 0xFFFFu));
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], rd16(m, a2 + 2u));
    r->d[0] = set_word(r->d[0], rd16(m, a0));
    r->d[5] = set_word(r->d[5], 0x035Eu);

    /* 0x06F306 movem.l d0-d4/a0,-(a7) */
    push_long(m, r, r->a[0]);
    for (i = 4; i >= 0; i--) push_long(m, r, r->d[i]);

    push_long(m, r, 0x0006F310u);                                  /* 0x06F30A jsr $3e3c.l */
    rc = Kk_003E3C(m, r);
    if (rc < 0) return rc;

    /* 0x06F310 movem.l (a7)+,d0-d4/a0 */
    for (i = 0; i < 6; i++) {
        sv[i] = rd32(m, r->a[7]);
        r->a[7] += 4u;
    }
    for (i = 0; i < 5; i++) r->d[i] = sv[i];
    r->a[0] = sv[5];

    /* 0x06F314..0x06F31C subq.w #8,d2 (and another 8 if $6a7c != 0) */
    d2w = (uint16_t)((r->d[2] & 0xFFFFu) - 8u);
    if (rd8(m, r->a[5] + 0x6A7Cu) != 0u) {
        d2w = (uint16_t)(d2w - 8u);
    }
    r->d[2] = set_word(r->d[2], d2w);

    /* 0x06F31E..0x06F322 second tile */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + 2u));
    push_long(m, r, 0x0006F328u);
    rc = Kk_003E3C(m, r);
    if (rc < 0) return rc;

done:
    /* 0x06F328 movem.l (a7)+,d0-d7/a0-a4 */
    for (i = 0; i < 13; i++) {
        regs[i] = rd32(m, r->a[7]);
        r->a[7] += 4u;
    }
    for (i = 0; i < 8; i++) r->d[i] = regs[i];
    for (i = 0; i < 5; i++) r->a[i] = regs[8 + i];

    r->a[7] += 4u;                                                 /* 0x06F32C rts */
    return 0;
}
