/* ROM 0x027AF0: allocate slot in -0x30BC(A5) or -0x2FBC(A5) (backwards) and initialize particle/shot */
#include "gl_auto.h"

/* ROM 0x0B562A: sound trigger gate (returns early if sound disabled/gated) */
static int sub_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((int8_t)rd8(m, a5 - 0x5D1Cu) < 0) {        /* 0x0B562A..0x0B562E (no capture reaches it yet, not counted) */
        if ((int8_t)rd8(m, a5 - 0x7F5Cu) < 0) {
            r->a[7] += 4u;
            return 0;
        }
        return -1;
    }
    if (rd8(m, a5 - 0x5D50u) != 0u &&              /* 0x0B5630..0x0B5634 */
        rd8(m, a5 - 0x5CF7u) != 0u) {              /* 0x0B5636..0x0B563A (no capture reaches it yet, not counted) */
        if ((int8_t)rd8(m, a5 - 0x7F5Cu) < 0) {
            r->a[7] += 4u;
            return 0;
        }
        return -1;
    }
    r->a[7] += 4u;                                 /* 0x0B563C rts */
    return 0;
}

int Gl_027AF0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d7 = r->d[7];
    uint32_t a1 = r->a[1];
    uint8_t flg;
    uint16_t d7w;
    uint16_t d2w = (uint16_t)r->d[2];
    uint32_t tbl;
    uint16_t sfx;
    uint32_t ret;

    r->a[7] -= 8u;                                 /* 0x027AF0 movem.l d7/a1,-(a7) */
    wr32(m, r->a[7] + 0u, d7);
    wr32(m, r->a[7] + 4u, a1);

    flg = (uint8_t)(~rd8(m, a5 - 0x30C2u));        /* 0x027AF4 not.b -$30c2(a5) */
    wr8(m, a5 - 0x30C2u, flg);

    if (flg == 0u) {                               /* 0x027AF8 bne.b $27b14 */
        a1 = a5 - 0x30BCu;                         /* 0x027AFA lea.l -$30bc(a5),a1 */
        d7w = 0x000Fu;                             /* 0x027AFE move.w #$f,d7 */
        for (;;) {
            if ((int16_t)rd16(m, a1) < 0) {        /* 0x027B02..0x027B04 tst.w (a1) ; bmi.b $27b2e */
                break;
            }
            a1 += 0x10u;                           /* 0x027B06 lea.l $10(a1),a1 */
            d7w--;                                 /* 0x027B0A dbra d7,$27b02 */
            if (d7w == 0xFFFFu) {                  /* 0x027B0E (no capture reaches it yet, not counted) */
                r->d[7] = rd32(m, r->a[7] + 0u);
                r->a[1] = rd32(m, r->a[7] + 4u);
                r->a[7] += 8u + 4u;
                return 0;
            }
        }
    } else {
        a1 = a5 - 0x2FBCu;                         /* 0x027B14 lea.l -$2fbc(a5),a1 */
        d7w = 0x000Fu;                             /* 0x027B18 move.w #$f,d7 */
        for (;;) {
            a1 -= 0x10u;                           /* 0x027B1C lea.l -$10(a1),a1 */
            if ((int16_t)rd16(m, a1) < 0) {        /* 0x027B20..0x027B22 tst.w (a1) ; bmi.b $27b2e */
                break;
            }
            d7w--;                                 /* 0x027B24 dbra d7,$27b1c */
            if (d7w == 0xFFFFu) {                  /* 0x027B28 (no capture reaches it yet, not counted) */
                r->d[7] = rd32(m, r->a[7] + 0u);
                r->a[1] = rd32(m, r->a[7] + 4u);
                r->a[7] += 8u + 4u;
                return 0;
            }
        }
    }

    wr16(m, a1, 0x000Au);                          /* 0x027B2E move.w #$a,(a1)+ */
    a1 += 2u;
    if ((r->d[2] & 0x4000u) == 0u) {               /* 0x027B32 btst #$e,d2 ; bne.b $27b3c */
        wr16(m, a1, 0u);                           /* 0x027B38 clr.w (a1)+ */
    } else {
        wr16(m, a1, 5u);                           /* 0x027B3C move.w #$5,(a1)+ */
    }
    a1 += 2u;
    wr32(m, a1, r->d[0]);                          /* 0x027B40 move.l d0,(a1)+ */
    a1 += 4u;
    wr32(m, a1, r->d[1]);                          /* 0x027B42 move.l d1,(a1)+ */
    a1 += 4u;

    d7w = (uint16_t)(d2w & 7u);                    /* 0x027B48..0x027B4A / 0x027B66..0x027B68 */
    if ((int16_t)d2w >= 0) {                       /* 0x027B44..0x027B46 tst.w d2 ; bmi.b $27b66 */
        tbl = 0x00027B84u;                         /* 0x027B4E */
        sfx = 0x002Fu;                             /* 0x027B54 */
        ret = 0x00027B5Eu;                         /* 0x027B58 */
    } else {
        tbl = 0x00027BA4u;                         /* 0x027B6C */
        sfx = 0x0018u;                             /* 0x027B72 */
        ret = 0x00027B7Cu;                         /* 0x027B76 */
    }
    wr32(m, a1, rd32(m, tbl + (uint32_t)d7w * 4u)); /* 0x027B4E / 0x027B6C */
    push_word(m, r, sfx);                          /* 0x027B54 / 0x027B72 */
    push_long(m, r, ret);                          /* 0x027B58 / 0x027B76 jsr $b562a.l */
    if (sub_0B562A(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                 /* 0x027B5E / 0x027B7C addq.l #$2,a7 */

    r->d[7] = rd32(m, r->a[7] + 0u);               /* 0x027B60 / 0x027B7E movem.l (a7)+,d7/a1 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u + 4u;                            /* 0x027B64 / 0x027B82 rts */
    return 0;
}
