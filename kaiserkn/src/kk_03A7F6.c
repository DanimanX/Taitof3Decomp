/* ROM 0x03A7F6: input-to-action mapping: translates a button/state query into a
 * result code (D0=0 success / -1 fail, D1=action code) based on D2 (button mask)
 * and fields at A3+0x5C (state) and A3+0x58 (sub-state). */
#include "kk_auto.h"

int Kk_03A7F6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2], a3 = r->a[3];
    uint32_t d0, d2, d6;
    int16_t  v5c, v58, v62;
    uint32_t sp;

    /* 0x03A7F6: pea.l $3A9A4(PC) — push return address for potential jsr */
    sp = r->a[7];
    push_long(m, r, 0x0003A9A4u);

    /* 0x03A7FA: tst.w $11E(A2) */
    /* 0x03A7FE: bne.w $3A950 */
    if (rd16(m, a2 + 0x011Eu) != 0)
        goto call_sub;

    /* 0x03A802: cmpi.w #$1, $5C(A3) */
    v5c = (int16_t)rd16(m, a3 + 0x005Cu);
    if (v5c == 1) {
        /* 0x03A80C: cmpi.w #$28, $62(A3) */
        v62 = (int16_t)rd16(m, a3 + 0x0062u);
        /* 0x03A812: bcc.w $3A81C — unsigned >= */
        if ((uint16_t)v62 < 0x0028u) {
            /* 0x03A816: moveq #$0, D1 ; moveq #$0, D0 ; rts */
            r->d[1] = 0;
            r->d[0] = 0;
            r->a[7] = sp + 4u;
            return 0;
        }
    }

    /* 0x03A81C: cmpi.w #$6, $5C(A3) */
    if (v5c == 6) {
        r->d[1] = (uint32_t)(int32_t)(int8_t)0xF7;  /* 0x03A824: moveq #$F7,D1 */
        r->d[0] = 0;
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x03A82A: cmpi.w #$7, $5C(A3) */
    if (v5c == 7) {
        r->d[1] = (uint32_t)(int32_t)(int8_t)0xF7;  /* 0x03A832 */
        r->d[0] = 0;
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x03A838: cmpi.w #$8, $5C(A3) */
    if (v5c == 8) {
        d2 = r->d[2];
        /* 0x03A840: cmpi.w #$68, D2 ; bhi.b $3A84C — unsigned > */
        if ((uint16_t)d2 <= 0x0068u) {
            r->d[1] = (uint32_t)(int32_t)(int8_t)0xF7;  /* 0x03A846 */
            r->d[0] = 0;
            r->a[7] = sp + 4u;
            return 0;
        }
    }

    /* 0x03A84C: cmpi.w #$A0, D2 ; bhi.b $3A860 */
    d2 = r->d[2];
    if ((uint16_t)d2 <= 0x00A0u && v5c == 3) {
        r->d[1] = (uint32_t)(int32_t)(int8_t)0xFC;  /* 0x03A85A */
        r->d[0] = 0;
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x03A860: cmpi.w #$A0, D2 ; bhi.b $3A87C */
    if ((uint16_t)d2 <= 0x00A0u) {
        v58 = (int16_t)rd16(m, a3 + 0x0058u);
        /* 0x03A86C: blt.b $3A87C — signed < */
        /* 0x03A874: bgt.b $3A87C — signed > */
        if (v58 >= 0x001C && v58 <= 0x001F) {
            r->d[1] = (uint32_t)(int32_t)(int8_t)0xFB;  /* 0x03A876 */
            r->d[0] = 0;
            r->a[7] = sp + 4u;
            return 0;
        }
    }

    /* 0x03A87C: cmpi.w #$4, $5C(A3) */
    if (v5c == 4) {
        r->d[1] = (uint32_t)(int32_t)(int8_t)0xFA;  /* 0x03A88C */
        r->d[0] = 0;
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x03A892: cmpi.w #$9, $5C(A3) */
    if (v5c == 9) {
        d2 = r->d[2];
        /* 0x03A89A: cmpi.w #$C8, D2 ; bhi.b — unsigned > */
        /* 0x03A8A0: cmpi.w #$50, D2 ; bcs.b — unsigned < */
        if ((uint16_t)d2 <= 0x00C8u && (uint16_t)d2 >= 0x0050u) {
            r->d[1] = (uint32_t)(int32_t)(int8_t)0xF6;  /* 0x03A8A6 */
            r->d[0] = 0;
            r->a[7] = sp + 4u;
            return 0;
        }
    }

    /* 0x03A8AC: cmpi.w #$A, $5C(A3) */
    if (v5c == 10) {
        d2 = r->d[2];
        /* 0x03A8B4: cmpi.w #$9C, D2 ; bhi.b — unsigned > */
        /* 0x03A8BA: cmpi.w #$46, D2 ; bcs.b — unsigned < */
        if ((uint16_t)d2 <= 0x009Cu && (uint16_t)d2 >= 0x0046u) {
            r->d[1] = (uint32_t)(int32_t)(int8_t)0xF5;  /* 0x03A8C0 */
            r->d[0] = 0;
            r->a[7] = sp + 4u;
            return 0;
        }
    }

    /* 0x03A8C6: cmpi.w #$C, $5C(A3) */
    if (v5c == 12) {
        d2 = r->d[2];
        /* 0x03A8CE: cmpi.w #$C8, D2 ; bhi.b — unsigned > */
        /* 0x03A8D4: cmpi.w #$50, D2 ; bcs.b — unsigned < */
        if ((uint16_t)d2 <= 0x00C8u && (uint16_t)d2 >= 0x0050u) {
            r->d[1] = (uint32_t)(int32_t)(int8_t)0xF6;  /* 0x03A8DA */
            r->d[0] = 0;
            r->a[7] = sp + 4u;
            return 0;
        }
    }

    /* 0x03A8E0: cmpi.w #$80, D2 ; bhi.b $3A8F6 */
    d2 = r->d[2];
    if ((uint16_t)d2 <= 0x0080u && v5c == 13) {
        r->d[1] = 0xFFF2u;  /* 0x03A8EE: move.w #$FFF2,D1 */
        r->d[0] = 0;
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x03A8F6: tst.w D2 ; bmi.b $3A908 */
    if ((int16_t)(uint16_t)d2 >= 0) {
        /* 0x03A8FA: cmpi.w #$44, D2 ; bhi.b $3A908 */
        if ((uint16_t)d2 <= 0x0044u) {
            r->d[1] = 0xFFF4u;  /* 0x03A900: move.w #$FFF4,D1 */
            r->d[0] = 0;
            r->a[7] = sp + 4u;
            return 0;
        }
    }

    /* 0x03A908: cmpi.w #$E, $5C(A3) */
    if (v5c == 14) {
        r->d[1] = 0xFFF1u;  /* 0x03A910: move.w #$FFF1,D1 */
        r->d[0] = 0;
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x03A918: cmpi.w #$F, $5C(A3) */
    if (v5c == 15) {
        d2 = r->d[2];
        /* 0x03A920: cmpi.w #$B0, D2 ; bhi.b — unsigned > */
        if ((uint16_t)d2 <= 0x00B0u) {
            r->d[1] = 0xFFF0u;  /* 0x03A926: move.w #$FFF0,D1 */
            r->d[0] = 0;
            r->a[7] = sp + 4u;
            return 0;
        }
    }

    /* 0x03A92E: cmpi.w #$2, $5C(A3) */
    if (v5c == 2) {
        d2 = r->d[2];
        /* 0x03A936: cmpi.w #$A0, D2 ; bhi.b — unsigned > */
        if ((uint16_t)d2 <= 0x00A0u) {
            r->d[1] = (uint32_t)(int32_t)(int8_t)0xFE;  /* 0x03A93C */
            r->d[0] = 0;
            r->a[7] = sp + 4u;
            return 0;
        }
    }

    /* 0x03A942: cmpi.w #$5, $5C(A3) */
    if (v5c == 5) {
        r->d[1] = (uint32_t)(int32_t)(int8_t)0xF9;  /* 0x03A94A */
        r->d[0] = 0;
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x03A950: move.l D1,-(A7) ; jsr $2ACB4 */
call_sub:
    push_long(m, r, r->d[1]);
    push_long(m, r, 0x0003A958u);
    Kk_02ACB4(m, r);
    r->d[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;

    /* 0x03A95A: tst.w D0 ; bmi.b $3A96C */
    d0 = r->d[0];
    if ((int16_t)(uint16_t)d0 >= 0) {
        /* 0x03A95E: cmpi.w #$A0, D0 ; bgt.w $3A96C — signed > */
        if ((int16_t)(uint16_t)d0 <= 0x00A0) {
            r->d[1] = (uint32_t)(int32_t)(int8_t)0xFF;  /* 0x03A966 */
            r->d[0] = 0;
            r->a[7] = sp + 4u;
            return 0;
        }
    }

    /* 0x03A96C: btst.b #$1A, D6 */
    d6 = r->d[6];
    if ((d6 >> 26) & 1u)
        goto fail;

    /* 0x03A972: btst.b #$1F, D6 ; beq.b $3A99A */
    if (!((d6 >> 31) & 1u))
        goto fail;

    /* 0x03A978: tst.l $34(A3) ; beq.b $3A98E */
    if (rd32(m, a3 + 0x0034u) != 0) {
        v58 = (int16_t)rd16(m, a3 + 0x0058u);
        /* 0x03A97E: cmpi.w #$6, $58(A3) ; beq.b $3A98E */
        if (v58 != 6) {
            d2 = r->d[2];
            /* 0x03A986: cmpi.w #$98, D2 ; bhi.b $3A99A — unsigned > */
            if ((uint16_t)d2 <= 0x0098u)
                goto match_fd;
            goto fail;
        }
    }
    /* 0x03A98E: cmpi.w #$68, D2 ; bhi.b $3A99A */
    d2 = r->d[2];
    if ((uint16_t)d2 <= 0x0068u) {
match_fd:
        r->d[1] = (uint32_t)(int32_t)(int8_t)0xFD;  /* 0x03A994 */
        r->d[0] = 0;
        r->a[7] = sp + 4u;
        return 0;
    }

fail:
    /* 0x03A99A: addq.l #$4, A7 ; moveq #$FF, D0 ; rts */
    r->a[7] = sp + 4u;
    r->d[0] = (uint32_t)(int32_t)(int8_t)0xFF;
    return 0;
}
