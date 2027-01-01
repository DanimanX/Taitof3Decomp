/* ROM 0x0406D2: task body showing player-select/countdown prompt via Pb_002E7E and Pb_005430, then polling 00280E and drawing string from 0409DA via Pb_040888 until timeout or A5-0x690 != 0. */
#include "pb_auto.h"

/* partial 0x00280E: add (A2, D6.w*8) to A5, subtract A5-0x241E from D0.w, and clear D0 if signed <= 0 or A5-0x2420 != 0. */
static int sub_00280E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t dst, src, diff;

    r->a[5] += rd32(m, r->a[2] + (uint32_t)((int32_t)(int16_t)r->d[6] * 8));

    dst = (uint16_t)r->d[0];
    src = rd16(m, r->a[5] - 0x241Eu);
    diff = (uint16_t)(dst - src);
    r->d[0] = set_word(r->d[0], diff);
    r->sr = (uint16_t)((r->sr & ~0x001Fu) | ((dst < src) ? 0x0011u : 0u));

    if ((int16_t)dst <= (int16_t)src || rd16(m, r->a[5] - 0x2420u) != 0u) {
        r->d[0] = 0u;
    }

    r->a[7] += 4u;
    return 0;
}

int Pb_0406D2(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    switch (r->pc) {
    case 0x000406ECu:
        goto L_0406EC;
    case 0x00040730u:
        goto L_040730;
    default:
        break;
    }

    push_word(m, r, 0x0010u);                       /* 0x0406D2 move.w #$10, -(a7) */
    push_word(m, r, 0x0020u);                       /* 0x0406D6 move.w #$20, -(a7) */
    push_long(m, r, 0x001281F0u);                   /* 0x0406DA move.l #$1281f0, -(a7) */
    push_long(m, r, 0x000406E6u);                   /* 0x0406E0 jsr $2e7e.l */
    if ((rc = Pb_002E7E(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 8u;                                  /* 0x0406E6 lea.l $8(a7), a7 */
    r->pc = 0x000406EAu;                            /* 0x0406EA trap #$5 */
    return 0;

L_0406EC:
    push_word(m, r, 0x0000u);                       /* 0x0406EC clr.w -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x0406EE clr.w -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x0406F0 clr.w -(a7) */
    push_word(m, r, 0x0020u);                       /* 0x0406F2 move.w #$20, -(a7) */
    push_long(m, r, 0x00613000u);                   /* 0x0406F6 pea.l $613000.l */
    push_long(m, r, 0x0016C50Au);                   /* 0x0406FC move.l #$16c50a, -(a7) */
    push_long(m, r, 0x00040708u);                   /* 0x040702 jsr $5430.l */
    if ((rc = Pb_005430(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 16u;                                 /* 0x040708 lea.l $10(a7), a7 */
    if (rd8(m, r->a[5] - 0x0690u) != 0u) {          /* 0x04070C..0x040710 tst.b -$690(a5) ; bne.b $4073a */
        goto L_04073A;
    }
    goto L_04072E;                                  /* 0x040712 bra.w $4072e */

L_040716:
    {
        uint16_t d0w = (uint16_t)(int16_t)(int8_t)r->d[0]; /* 0x040716 ext.w d0 */
        uint32_t tbl = 0x000409DAu;                 /* 0x04071A lea.l $409da(pc), a0 */

        d0w = (uint16_t)(d0w - 1u);                 /* 0x040718 subq.w #$1, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        r->a[0] = rd32(m, tbl + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x04071E movea.l (a0, d0.w * 4), a0 */
        r->d[0] = set_word(r->d[0], 0x0050u);       /* 0x040722 move.w #$50, d0 */
        r->d[1] = set_word(r->d[1], 0x0070u);       /* 0x040726 move.w #$70, d1 */
        push_long(m, r, 0x0004072Eu);               /* 0x04072A bsr.w $40888 */
        if ((rc = Pb_040888(m, r)) < 0) {
            return rc;
        }
    }

L_04072E:
    r->pc = 0x0004072Eu;                            /* 0x04072E trap #$5 */
    return 0;

L_040730:
    push_long(m, r, 0x00040736u);                   /* 0x040730 jsr $280e.l */
    if ((rc = sub_00280E(m, r)) < 0) {
        return rc;
    }
    if ((uint8_t)r->d[0] != 0u) {                   /* 0x040736..0x040738 tst.b d0 ; bne.b $40716 */
        goto L_040716;
    }

L_04073A:
    r->pc = rd32(m, r->a[7]);                       /* 0x04073A rts */
    r->a[7] += 4u;
    return 0;
}
