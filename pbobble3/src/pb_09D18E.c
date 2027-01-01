/* ROM 0x09D18E: draw player HUD portraits, text tiles, and center emblem in steady state, then loop via 09D186 (includes dead branch at 0x09D1C0 behind region == 1 check). */
#include "pb_auto.h"

/* partial 0x09D20C (not counted): draw player character portraits for bits in D1. */
static int sub_09D20C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d7w;
    int rc;

    r->a[7] -= 4u;
    wr32(m, r->a[7], r->a[4]);
    if (rd8(m, a5 + 0x3104u) != 0u) {
        goto done;
    }
    if (rd8(m, a5 + 0x30FEu) != 0u) {
        d7w = (uint16_t)r->d[7];
        goto next_iter;
    }

    r->a[0] = 0x0009D272u;
    r->a[1] = 0x0009D26Eu;
    r->a[2] = 0x0009D27Au;
    r->a[3] = 0x0009D29Au;
    d7w = 0u;
    r->d[7] = 0u;

    for (;;) {
        uint32_t a4 = rd32(m, r->a[0]);
        r->a[0] += 4u;
        r->a[4] = a4;
        if ((r->d[1] & (1u << (d7w & 31u))) != 0u) {
            int16_t d0w = (int16_t)(int8_t)rd8(m, a4);
            r->d[0] = set_word(r->d[0], (uint16_t)d0w);
            push_word(m, r, 0u);
            push_word(m, r, rd16(m, r->a[3] + (uint32_t)((int32_t)(int16_t)d7w * 2)));
            push_word(m, r, d7w);
            push_word(m, r, 0u);
            push_word(m, r, 0x0050u);
            push_word(m, r, rd16(m, r->a[1] + (uint32_t)((int32_t)(int16_t)d7w * 2)));
            push_long(m, r, rd32(m, r->a[2] + (uint32_t)((int32_t)d0w * 4)));
            push_long(m, r, 0x0009D25Cu);
            if ((rc = Pb_08A5E2(m, r)) < 0) {
                return rc;
            }
            r->a[7] += 16u;
        }
next_iter:
        d7w = (uint16_t)(d7w + 1u);
        r->d[7] = set_word(r->d[7], d7w);
        if ((int16_t)d7w >= 2) {
            break;
        }
    }

done:
    r->a[4] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Pb_09D18E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;
    int rc;

    /* Dead-code entry behind cmpi.w #$1, $1ffffe.l (ROM 0x1FFFFE is 0x0003). */
    switch (r->pc) {
    case 0x0009D1C0u:
        goto L_09D1C0;
    default:
        break;
    }

    r->d[1] = 3u;                                   /* 0x09D18E moveq #$3, d1 */
    push_long(m, r, 0x0009D194u);                   /* 0x09D190 bsr.w $9d20c */
    if ((rc = sub_09D20C(m, r)) < 0) {
        return rc;
    }
    push_long(m, r, 0x0009D198u);                   /* 0x09D194 bsr.w $9d324 */
    if ((rc = Pb_09D324(m, r)) < 0) {
        return rc;
    }
    r->d[1] = set_word(r->d[1], 0x01A4u);           /* 0x09D198 move.w #$1a4, d1 */
    r->d[2] = set_word(r->d[2], 0x01A2u);           /* 0x09D19C move.w #$1a2, d2 */
    r->d[3] = set_word(r->d[3], 1u);                /* 0x09D1A0 move.w #$1, d3 */
    push_long(m, r, 0x0009D1A8u);                   /* 0x09D1A4 bsr.w $9d29e */
    if ((rc = Pb_09D29E(m, r)) < 0) {
        return rc;
    }

    if (rd8(m, a5 + 0x3104u) != 0u) {               /* 0x09D1A8 tst.b $3104(a5) */
        goto L_09D1EC;                                /* 0x09D1AC bne.b $9d1ec */
    }
    if (rd8(m, a5 + 0x30FEu) != 0u) {               /* 0x09D1AE tst.b $30fe(a5) */
        goto L_09D1EC;                                /* 0x09D1B2 bne.b $9d1ec */
    }

    r->d[0] = 0u;                                   /* 0x09D1B4 moveq #$0, d0 */
    if (rd16(m, 0x001FFFFEu) == 1u) {               /* 0x09D1B6 cmpi.w #$1, $1ffffe.l ; 0x09D1BE bne.b $9d1c2 */
L_09D1C0:
        r->d[0] = 3u;                               /* 0x09D1C0 moveq #$3, d0 */
    }
    d0w = (uint16_t)((uint16_t)r->d[0] + 0x0057u);  /* 0x09D1C2 addi.w #$57, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    push_word(m, r, 2u);                            /* 0x09D1C6 move.w #$2, -(a7) */
    push_word(m, r, 0x01A2u);                       /* 0x09D1CA move.w #$1a2, -(a7) */
    push_word(m, r, 0u);                            /* 0x09D1CE move.w #$0, -(a7) */
    push_word(m, r, 0u);                            /* 0x09D1D2 move.w #$0, -(a7) */
    push_word(m, r, 0x0068u);                       /* 0x09D1D6 move.w #$68, -(a7) */
    push_word(m, r, d0w);                           /* 0x09D1DA move.w d0, -(a7) */
    push_long(m, r, 0x0001226Cu);                   /* 0x09D1DC move.l #$1226c, -(a7) */
    push_long(m, r, 0x0009D1E8u);                   /* 0x09D1E2 jsr $8a5e2.l */
    if ((rc = Pb_08A5E2(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 16u;                                 /* 0x09D1E8 lea.l $10(a7), a7 */

L_09D1EC:
    r->pc = 0x0009D186u;                            /* 0x09D1EC bra.b $9d186 */
    return 0;
}
