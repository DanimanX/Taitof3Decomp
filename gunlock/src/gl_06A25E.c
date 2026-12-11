/* ROM 0x06A25E: transition the boss/enemy object into its main active phase,
 * reset its hitboxes, deploy its 4 sub-slots via 0x06A544, and run the
 * 0x06A928 tick body. */
#include "gl_auto.h"

/* ROM 0x005938: mark screen-shake/palette-flash mode active (-1). */
static void sub_005938(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[5] - 0x5CF2u, 0xFFFFu);           /* 0x005938 move.w #$ffff,-$5cf2(a5) */
    r->a[7] += 4u;                                  /* 0x00593E rts */
}

/* ROM 0x06A544: advance the 4 sub-slots at A4+0x140 or finish deployment. */
static int sub_06A544(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a3;
    uint16_t d0w, d1w, d2w;

    wr32(m, a4 + 0x60u, 0x0006A54Cu);               /* 0x06A544 move.l #$6a54c,$60(a4) */

    a3 = a4 + 0x140u;                               /* 0x06A54C */
    d0w = 3u;                                       /* 0x06A550 */
    d1w = 0u;                                       /* 0x06A554 */
    for (int i = 0; i < 4; i++) {
        d2w = rd16(m, a3);                          /* 0x06A556 */
        if (d2w != 0u && d2w != 5u)
            d1w = (uint16_t)(d1w + 1u);             /* 0x06A560 */
        a3 += 0x30u;                                /* 0x06A562 */
        d0w = (uint16_t)(d0w - 1u);                 /* 0x06A566 */
    }
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->a[3] = a3;

    if (d1w == 0u) {                                /* 0x06A56A..0x06A56C */
        wr16(m, a4 + 0x6Au, 1u);                    /* 0x06A66E */
        wr32(m, a4 + 0x60u, 0x0006A67Cu);           /* 0x06A674 */
        a3 = a4 + 0x140u;                           /* 0x06A67C */
        r->d[7] = 0u;                               /* 0x06A680 */
        for (int i = 0; i < 4; i++) {
            r->d[0] = rd32(m, a5 - 0x294Cu);        /* 0x06A682 */
            wr32(m, a3 + 0xCu, rd32(m, a3 + 0xCu) + r->d[0]); /* 0x06A686 */
            a3 += 0x30u;                            /* 0x06A68A */
            r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] + 1u));
        }
        r->a[3] = a3;
        push_long(m, r, 0x0006A69Cu);               /* 0x06A698 jsr $6a8ee(pc) */
        Gl_06A8EE(m, r);
        r->a[7] = sp + 4u;                          /* 0x06A69C rts */
        return 0;
    }

    /* 0x06A570..0x06A66C (no capture reaches it yet, not counted) */
    return -1;
}

/* ROM 0x06AFEA: render and update the 4 sub-slots at A4+0x140. */
static int sub_06AFEA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a3 = a4 + 0x140u;                      /* 0x06AFEA lea.l $140(a4),a3 */
    uint16_t idx = 0u;

    push_word(m, r, 0u);                            /* 0x06AFEE move.w #$0,-(a7) */
    for (;;) {
        if (rd16(m, a3) != 0u) {                    /* 0x06AFF2 tst.w (a3) */
            if (rd16(m, a4 + 0xA4u) == 0u) {        /* 0x06AFF8 tst.w $a4(a4) */
                /* 0x06AFFE (no capture reaches it yet, not counted) */
                return -1;
            }
            /* 0x06B050..0x06B084 */
            uint16_t d3w = 0x0018u;
            int16_t f2 = (int16_t)rd16(m, a3 + 2u);
            if (f2 >= 0) {
                f2 = (int16_t)(f2 - 1);
                wr16(m, a3 + 2u, (uint16_t)f2);
                if (f2 >= 0)
                    d3w = 2u;
            }
            r->d[3] = set_word(r->d[3], d3w);
            r->a[0] = ((idx & 1u) != 0u) ? 0x000C34BAu : 0x000C3532u;
            r->d[0] = rd32(m, a3 + 8u);
            r->d[1] = rd32(m, a3 + 0xCu);
            r->d[2] = 0u;
            r->d[5] = set_word(r->d[5], rd16(m, a3 + 0x20u));
            push_long(m, r, 0x0006B08Au);           /* 0x06B084 jsr $2db44.l */
            Gl_02DB44(m, r);

            /* 0x06B08A..0x06B0A0 */
            int16_t s28 = (int16_t)rd16(m, a3 + 0x28u);
            if (s28 <= 0x1A) {
                if (s28 == 0x19) {
                    /* 0x06B09C (no capture reaches it yet, not counted) */
                    return -1;
                }
                /* 0x06B0A4..0x06B0D2 */
                uint16_t d7w = rd16(m, r->a[7]);
                r->d[7] = set_word(r->d[7], d7w);
                uint32_t d0 = rd32(m, a4 + 8u) + rd32(m, 0x0006A6F0u + (uint32_t)(int16_t)d7w * 4u) - rd32(m, a3 + 8u);
                uint32_t d1 = rd32(m, a4 + 0xCu) + rd32(m, 0x0006A700u + (uint32_t)(int16_t)d7w * 4u) - rd32(m, a3 + 0xCu);
                int32_t q0 = (int32_t)d0 / 5;
                int32_t rem0 = (int32_t)d0 % 5;
                if (q0 >= -32768 && q0 <= 32767)
                    d0 = ((uint32_t)(uint16_t)rem0 << 16) | (uint16_t)q0;
                int32_t q1 = (int32_t)d1 / 5;
                int32_t rem1 = (int32_t)d1 % 5;
                if (q1 >= -32768 && q1 <= 32767)
                    d1 = ((uint32_t)(uint16_t)rem1 << 16) | (uint16_t)q1;
                d0 = (uint32_t)(int32_t)(int16_t)(d0 & 0xFFFFu);
                d1 = (uint32_t)(int32_t)(int16_t)(d1 & 0xFFFFu);
                push_long(m, r, d1);                /* 0x06B0CE movem.l d0-d1,-(a7) */
                push_long(m, r, d0);

                if ((int32_t)rd32(m, a4 + 0x10u) > 0) {
                    /* 0x06B1D4 (no capture reaches it yet, not counted) */
                    return -1;
                }

                static const uint32_t tbl_a0[4] = {0x000C35BCu, 0x000C35AAu, 0x000C35BCu, 0x000C35AAu};
                uint32_t bx = d0 + rd32(m, a3 + 8u);
                uint32_t by = d1 + rd32(m, a3 + 0xCu);
                for (int k = 0; k < 4; k++) {
                    r->a[0] = tbl_a0[k];
                    r->d[0] = bx;
                    r->d[1] = by;
                    if (k < 3) {
                        push_long(m, r, by);
                        push_long(m, r, bx);
                    }
                    r->d[2] = 0u;
                    r->d[3] = set_word(r->d[3], 0x0058u);
                    r->d[5] = set_word(r->d[5], rd16(m, 0x0006A714u + (uint32_t)(int16_t)d7w * 2u));
                    s28 = (int16_t)rd16(m, a3 + 0x28u);
                    if ((k == 0 && s28 == 0x18) ||
                        (k == 1 && s28 >= 0x10) ||
                        (k == 2 && s28 >= 8) ||
                        (k == 3 && (s28 != 0 || rd16(m, a4 + 0xA6u) != 0u))) {
                        /* (no capture reaches it yet, not counted) */
                        return -1;
                    }
                    static const uint32_t ret_pcs[4] = {0x0006B116u, 0x0006B156u, 0x0006B196u, 0x0006B1D0u};
                    push_long(m, r, ret_pcs[k]);
                    Gl_02DA84(m, r);
                    if (k < 3) {
                        bx = rd32(m, r->a[7] + 0u);
                        by = rd32(m, r->a[7] + 4u);
                        r->a[7] += 8u;
                        r->d[4] = rd32(m, r->a[7] + 0u);
                        r->d[5] = rd32(m, r->a[7] + 4u);
                        if (k == 2)
                            r->a[7] += 8u;          /* 0x06B1A0 movem.l (a7)+,d4-d5 */
                        bx += r->d[4];
                        by += r->d[5];
                    }
                }
            }
        }
        /* 0x06B2FC */
        r->d[7] = set_word(r->d[7], rd16(m, r->a[7]));
        push_long(m, r, 0x0006B302u);               /* 0x06B2FE jsr $6b314(pc) */
        if ((int16_t)rd16(m, a3 + 0x28u) >= 0) {   /* 0x06B314..0x06B510 */
            r->a[7] += 4u;
        } else {
            /* 0x06B31C (no capture reaches it yet, not counted) */
            return -1;
        }
        a3 += 0x30u;                                /* 0x06B302 */
        idx = (uint16_t)(idx + 1u);                 /* 0x06B306 */
        wr16(m, r->a[7], idx);
        if (idx == 4u)                              /* 0x06B308..0x06B30C */
            break;
    }
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));  /* 0x06B310 move.w (a7)+,d0 */
    r->a[7] += 2u;
    r->a[3] = a3;
    r->a[7] += 4u;                                  /* 0x06B312 rts */
    return 0;
}

/* ROM 0x06A928: shared main-phase tick entered via bra.w from 0x06A25E. */
static int sub_06A928_tail(const f3mem_t *m, f3regs_t *r, uint32_t entry_sp)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    push_long(m, r, 0x0006A92Cu);                   /* 0x06A928 jsr $6afea(pc) */
    if (sub_06AFEA(m, r) < 0)
        return -1;

    if (rd16(m, a4 + 0xA4u) == 3u)                  /* 0x06A92C (no capture reaches it yet, not counted) */
        return -1;
    if ((int32_t)rd32(m, a4 + 0x10u) > 0)           /* 0x06A936 (no capture reaches it yet, not counted) */
        return -1;
    if (rd16(m, a4 + 0xA4u) == 0u)                  /* 0x06A93E (no capture reaches it yet, not counted) */
        return -1;

    /* 0x06ABB2..0x06ABC8 */
    uint16_t d3w = rd16(m, a4 + 0x46u);
    int16_t f3a = (int16_t)rd16(m, a4 + 0x3Au);
    if (f3a >= 0) {
        f3a = (int16_t)(f3a - 1);
        wr16(m, a4 + 0x3Au, (uint16_t)f3a);
        if (f3a >= 0)
            d3w = 2u;
    }
    wr16(m, a4 + 0x96u, d3w);
    r->d[3] = set_word(r->d[3], d3w);
    r->a[0] = 0x000C349Eu;                          /* 0x06ABC8 */
    r->d[0] = rd32(m, a4 + 8u);                     /* 0x06ABCE movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0xCu);
    r->d[2] = rd32(m, a4 + 0x10u);
    push_long(m, r, r->d[2]);                       /* 0x06ABD4 movem.l d0-d2,-(a7) */
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x88u)); /* 0x06ABD8 */
    push_long(m, r, 0x0006ABE2u);                   /* 0x06ABDC jsr $2da84.l */
    Gl_02DA84(m, r);

    if (rd16(m, a4 + 0x88u) == 0u)                  /* 0x06ABE2..0x06ABE8 */
        r->d[3] = set_word(r->d[3], 0x0058u);
    r->a[0] = 0x000C3498u;                          /* 0x06ABEC */
    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x06ABF2 movem.l (a7),d0-d2 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    push_long(m, r, 0x0006ABFCu);                   /* 0x06ABF6 jsr $2dc04.l */
    Gl_02DC04(m, r);

    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);         /* 0x06ABFC */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);         /* 0x06AC00 */
    wr16(m, a4 + 0x44u, (uint16_t)r->d[4]);         /* 0x06AC04 */
    r->a[0] = 0x000C34A8u;                          /* 0x06AC08 */
    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x06AC0E movem.l (a7)+,d0-d2 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;

    d3w = rd16(m, a4 + 0x96u);                      /* 0x06AC12 */
    if ((int16_t)rd16(m, a4 + 0x3Au) < 0) {         /* 0x06AC16 */
        int16_t f76 = (int16_t)rd16(m, a4 + 0x76u); /* 0x06AC1C */
        if (f76 >= 0) {
            f76 = (int16_t)(f76 - 1);
            wr16(m, a4 + 0x76u, (uint16_t)f76);
            if (f76 >= 0)
                d3w = 2u;
        }
    }
    r->d[3] = set_word(r->d[3], d3w);
    r->d[5] = 3u;                                   /* 0x06AC2A */
    if (rd16(m, a4 + 0x6Eu) == 0u)                  /* 0x06AC2C */
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x6Cu);
    push_long(m, r, 0x0006AC3Cu);                   /* 0x06AC36 jsr $2da84.l */
    Gl_02DA84(m, r);

    wr16(m, a4 + 0x70u, (uint16_t)r->d[0]);         /* 0x06AC3C */
    wr16(m, a4 + 0x72u, (uint16_t)r->d[1]);         /* 0x06AC40 */
    wr16(m, a4 + 0x74u, 0u);                        /* 0x06AC44 */
    if (rd16(m, a4 + 0xA4u) == 0u)                  /* 0x06AC4A (no capture reaches it yet, not counted) */
        return -1;

    /* 0x06AEBA */
    if (rd16(m, a5 - 0x5CE4u) == 2u)                /* 0x06AEBA (no capture reaches it yet, not counted) */
        return -1;
    if ((int16_t)rd16(m, a4 + 0xACu) > 0)           /* 0x06AEC4 (no capture reaches it yet, not counted) */
        return -1;
    r->d[0] = 0u;                                   /* 0x06AEDC moveq #0,d0 */
    if (rd16(m, a4 + 0x6Au) == 0u)                  /* 0x06AEDE */
        r->d[0] = rd32(m, a4 + 0x1Cu);
    r->d[0] += rd32(m, a5 - 0x294Cu);               /* 0x06AEE8 */
    wr32(m, a4 + 0xCu, rd32(m, a4 + 0xCu) + r->d[0]); /* 0x06AEEC */
    if (rd16(m, a4 + 0xACu) != 0u)                  /* 0x06AEF0 (no capture reaches it yet, not counted) */
        return -1;

    r->a[7] = entry_sp + 4u;                        /* 0x06AF32 rts */
    return 0;
}

int Gl_06A25E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t d0w;
    uint8_t d0b;

    /* 0x06A25E..0x06A268 move.w #$4f,-(a7) ; jsr $b57d2.l ; addq.l #2,a7 */
    push_word(m, r, 0x004Fu);
    push_long(m, r, 0x0006A268u);
    Gl_0B57D2(m, r);
    r->a[7] += 2u;

    /* 0x06A26A..0x06A27C */
    wr16(m, a4 + 0x8Cu, 0x005Au);
    wr16(m, a4 + 0xA4u, 1u);
    push_long(m, r, 0x0006A27Cu);                   /* 0x06A276 jsr $5938.l */
    sub_005938(m, r);

    r->a[0] = a4 + 0x3Cu;                           /* 0x06A27C jsr $30880.l */
    push_long(m, r, 0x0006A282u);
    Gl_030884(m, r);

    r->a[0] = a4 + 0x78u;                           /* 0x06A282 lea.l $78(a4),a0 */
    push_long(m, r, 0x0006A28Cu);                   /* 0x06A286 jsr $30884.l */
    Gl_030884(m, r);

    /* 0x06A28C..0x06A2BA */
    d0w = rd16(m, a4 + 0x94u);
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w != 0u) {
        uint32_t ptr = rd32(m, a4 + (uint32_t)(int32_t)(int16_t)d0w);
        if (rd8(m, ptr + 0x43u) != 0u)              /* 0x06A292..0x06A29A */
            wr8(m, ptr + 0x43u, 7u);
        if ((int32_t)rd32(m, a4 + 0x7Cu) >= 0) {    /* 0x06A2A2..0x06A2B2 */
            wr8(m, rd32(m, a4 + 0x7Cu) + 0x41u, 1u);
            wr32(m, a4 + 0x7Cu, 0xFFFFFFFFu);
        }
    }

    /* 0x06A2BA..0x06A2CE */
    wr32(m, a4 + 0x60u, 0x0006A544u);
    wr32(m, a4 + 0x04u, 0x0006A2CAu);
    r->a[0] = rd32(m, a4 + 0x60u);
    push_long(m, r, 0x0006A2D0u);
    if (r->a[0] != 0x0006A544u)
        return -1;
    if (sub_06A544(m, r) < 0)
        return -1;

    /* 0x06A2D0..0x06A2EA */
    d0b = (uint8_t)(rd8(m, a5 - 0x34EFu) & 3u);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    if (d0b != 0u) {
        uint16_t cnt = (uint16_t)(rd16(m, a4 + 0x8Cu) - 1u);
        wr16(m, a4 + 0x8Cu, cnt);
        if (cnt == 0u)
            wr16(m, a4 + 0xACu, 0xFFFFu);
    }

    /* 0x06A2D8/0x06A2E0/0x06A2EA bra.w $6a928 */
    return sub_06A928_tail(m, r, sp);
}
