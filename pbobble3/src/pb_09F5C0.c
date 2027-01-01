/* ROM 0x09F5C0: spawn 6 objects via 0x09F91E, 4 objects (09F866/09F814/09F7C0/09F624) via 0x08A49C, and advance -$3DA(A5) to 0x0009F606. */
#include "pb_auto.h"

/* ROM 0x09F9A0: initialize spawned object fields from D0, D1, table 0x09FAB0[D2], script 0x09FB08 via Pb_08A414, and set handler 0x0009F9CC. */
static int sub_09F9A0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int16_t d2w = (int16_t)(uint16_t)r->d[2];
    int rc;

    wr16(m, a4 + 0x08u, (uint16_t)r->d[0]);         /* 0x09F9A0 move.w d0, $8(a4) */
    wr16(m, a4 + 0x0Cu, (uint16_t)r->d[1]);         /* 0x09F9A4 move.w d1, $c(a4) */
    r->a[0] = 0x0009FAB0u;                          /* 0x09F9A8 lea.l $9fab0.l, a0 */
    wr16(m, a4 + 0x10u, rd16(m, r->a[0] + (uint32_t)((int32_t)d2w * 2))); /* 0x09F9AE move.w (a0, d2.w * 2), $10(a4) */
    push_long(m, r, a4);                            /* 0x09F9B4 move.l a4, -(a7) */
    push_long(m, r, 0x0009FB08u);                   /* 0x09F9B6 move.l #$9fb08, -(a7) */
    push_long(m, r, 0x0009F9C2u);                   /* 0x09F9BC jsr $8a414.l */
    if ((rc = Pb_08A414(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 8u;                                  /* 0x09F9C2 addq.w #$8, a7 */
    wr32(m, r->a[6], 0x0009F9CCu);                  /* 0x09F9C4 move.l #$9f9cc, (a6) */
    r->a[7] += 4u;                                  /* 0x09F9CA rts */
    return 0;
}

/* Local helper for Pb_08A49C supporting 0x09F9A0, 0x09F866, 0x09F814, 0x09F7C0, and 0x09F624 (not counted here). */
static int sub_08A49C_09F(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t fn = rd32(m, r->a[7] + 4u);

    if (fn != 0x0009F9A0u && fn != 0x0009F866u && fn != 0x0009F814u &&
        fn != 0x0009F7C0u && fn != 0x0009F624u) {
        return Pb_08A49C(m, r);
    }

    wr32(m, a5 + 0x2410u, fn);
    push_word(m, r, rd16(m, a5 + 0x2414u));

    r->a[7] -= 8u;
    wr32(m, r->a[7] + 0u, r->a[4]);
    wr32(m, r->a[7] + 4u, r->a[6]);

    r->a[6] = a5 + 0x0A10u;
    r->a[4] = a5 + 0x0C10u;
    wr16(m, a5 + 0x2414u, 0u);

    while ((int16_t)rd16(m, a5 + 0x2414u) < 0x0080) {
        if (rd32(m, r->a[6]) == 0u) {
            int rc = 0;
            wr32(m, r->a[6], fn);
            push_long(m, r, 0x0008A4C4u);
            switch (fn) {
            case 0x0009F9A0u: rc = sub_09F9A0(m, r); break;
            case 0x0009F866u: wr32(m, r->a[6], 0x0009F86Eu); r->a[7] += 4u; break;
            case 0x0009F814u: wr32(m, r->a[6], 0x0009F81Cu); r->a[7] += 4u; break;
            case 0x0009F7C0u: wr32(m, r->a[6], 0x0009F7C8u); r->a[7] += 4u; break;
            case 0x0009F624u: wr32(m, r->a[6], 0x0009F62Cu); r->a[7] += 4u; break;
            default: rc = -1; break;
            }
            if (rc < 0) {
                return rc;
            }
            break;
        }
        r->a[6] += 4u;
        r->a[4] += 0x30u;
        wr16(m, a5 + 0x2414u, (uint16_t)(rd16(m, a5 + 0x2414u) + 1u));
    }

    r->a[4] = rd32(m, r->a[7] + 0u);
    r->a[6] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    wr16(m, a5 + 0x2414u, rd16(m, r->a[7]));
    r->a[7] += 2u;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x09F91E: spawn 6 objects (0x09F9A0) from descriptor list 0x09F950[A5+0x30FA]. */
static int sub_09F91E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int16_t side;
    uint32_t a0;
    uint16_t d7w;
    int rc;

    a0 = 0x0009F950u;                               /* 0x09F91E lea.l $9f950.l, a0 */
    side = (int16_t)rd16(m, a5 + 0x30FAu);          /* 0x09F924 move.w $30fa(a5), d0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)side * 4)); /* 0x09F928 movea.l (a0, d0.w * 4), a0 */
    d7w = 5u;                                       /* 0x09F92C moveq #$5, d7 */
    r->d[7] = 5u;

    for (;;) {
        r->d[0] = set_word(r->d[0], rd16(m, a0));   /* 0x09F92E move.w (a0)+, d0 */
        a0 += 2u;
        r->d[1] = set_word(r->d[1], rd16(m, a0));   /* 0x09F930 move.w (a0)+, d1 */
        a0 += 2u;
        r->d[2] = set_word(r->d[2], rd16(m, a0));   /* 0x09F932 move.w (a0)+, d2 */
        a0 += 2u;

        push_long(m, r, a0);                        /* 0x09F934 movem.l a0, -(a7) */
        push_long(m, r, 0x0009F9A0u);               /* 0x09F938 move.l #$9f9a0, -(a7) */
        push_long(m, r, 0x0009F944u);               /* 0x09F93E jsr $8a49c.l */
        if ((rc = sub_08A49C_09F(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 4u;                              /* 0x09F944 addq.w #$4, a7 */
        a0 = rd32(m, r->a[7]);                      /* 0x09F946 movem.l (a7)+, a0 */
        r->a[7] += 4u;
        r->a[0] = a0;

        d7w = (uint16_t)(d7w - 1u);                 /* 0x09F94A dbra d7, $9f92e */
        r->d[7] = set_word(r->d[7], d7w);
        if (d7w == 0xFFFFu) {
            break;
        }
    }

    r->a[7] += 4u;                                  /* 0x09F94E rts */
    return 0;
}

int Pb_09F5C0(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x0009F5C4u);                   /* 0x09F5C0 bsr.w $9f91e */
    if ((rc = sub_09F91E(m, r)) < 0) {
        return rc;
    }

    push_long(m, r, 0x0009F866u);                   /* 0x09F5C4 move.l #$9f866, -(a7) */
    push_long(m, r, 0x0009F5D0u);                   /* 0x09F5CA jsr $8a49c.l */
    if ((rc = sub_08A49C_09F(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 4u;                                  /* 0x09F5D0 addq.w #$4, a7 */

    push_long(m, r, 0x0009F814u);                   /* 0x09F5D2 move.l #$9f814, -(a7) */
    push_long(m, r, 0x0009F5DEu);                   /* 0x09F5D8 jsr $8a49c.l */
    if ((rc = sub_08A49C_09F(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 4u;                                  /* 0x09F5DE addq.w #$4, a7 */

    push_long(m, r, 0x0009F7C0u);                   /* 0x09F5E0 move.l #$9f7c0, -(a7) */
    push_long(m, r, 0x0009F5ECu);                   /* 0x09F5E6 jsr $8a49c.l */
    if ((rc = sub_08A49C_09F(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 4u;                                  /* 0x09F5EC addq.w #$4, a7 */

    push_long(m, r, 0x0009F624u);                   /* 0x09F5EE move.l #$9f624, -(a7) */
    push_long(m, r, 0x0009F5FAu);                   /* 0x09F5F4 jsr $8a49c.l */
    if ((rc = sub_08A49C_09F(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 4u;                                  /* 0x09F5FA addq.w #$4, a7 */

    wr32(m, r->a[5] - 0x03DAu, 0x0009F606u);        /* 0x09F5FC move.l #$9f606, -$3da(a5) */
    r->a[7] += 4u;                                  /* 0x09F604 rts */
    return 0;
}
