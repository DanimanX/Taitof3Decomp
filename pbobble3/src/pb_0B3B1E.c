/* ROM 0x0B3B1E: check adjacent hex-grid slots around bubble A0 for collision/attachment and play sound 0x12 on hit. */
#include "pb_auto.h"

/* ROM 0x0B4CBE: compute hex-grid cell pointer A1 = A4 + (row * width + col) * 16. */
static int sub_0B4CBE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 4u;
    int16_t d1s, d2s;
    uint16_t width, idx;

    r->a[7] = save_sp;                              /* 0x0B4CBE movem.l d5, -(a7) */
    wr32(m, save_sp, r->d[5]);

    d1s = (int16_t)(int8_t)r->d[1];                 /* 0x0B4CC2 ext.w d1 */
    d2s = (int16_t)(int8_t)r->d[2];                 /* 0x0B4CC4 ext.w d2 */
    width = (uint16_t)rd8(m, 0x0041F828u);          /* 0x0B4CC6..0x0B4CC8 */
    idx = (uint16_t)(((uint16_t)d2s * width) + (uint16_t)d1s); /* 0x0B4CCE..0x0B4CD0 */
    idx = (uint16_t)(idx << 4);                     /* 0x0B4CD2 lsl.w #$4, d2 */

    r->d[1] = set_word(r->d[1], (uint16_t)d1s);
    r->d[2] = set_word(r->d[2], idx);
    r->a[1] = r->a[4] + (uint32_t)(int32_t)(int16_t)idx; /* 0x0B4CD4..0x0B4CD6 */

    r->d[5] = rd32(m, save_sp);                     /* 0x0B4CD8 movem.l (a7)+, d5 */
    r->a[7] = sp + 4u;                              /* 0x0B4CDC rts */
    return 0;
}

/* ROM 0x0B3C00: test pixel distance between bubble A0 (D2.l, D3.l) and grid slot A1 using collision tables 0x104DC4/0x0E09C4. */
static int sub_0B3C00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 36u;
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t d2 = r->d[2];
    uint32_t d3 = r->d[3];
    uint32_t d4, d5, idx, dist_word;
    uint8_t flag_val;

    r->a[7] = save_sp;                              /* 0x0B3C00 movem.l d0-d5/a1-a3, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, d2);
    wr32(m, save_sp + 12u, d3);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[5]);
    wr32(m, save_sp + 24u, a1);
    wr32(m, save_sp + 28u, r->a[2]);
    wr32(m, save_sp + 32u, r->a[3]);

    if ((rd8(m, a1) & 0x80u) == 0u) {               /* 0x0B3C04..0x0B3C08 */
        goto done;
    }
    flag_val = rd8(m, a1 + 2u);                     /* 0x0B3C0C..0x0B3C1C */
    if (flag_val == 0u || flag_val == 0xFFu) {
        goto done;
    }

    d4 = (uint32_t)(int32_t)(int16_t)(rd16(m, a1 + 0x0Cu) + 8u); /* 0x0B3C20..0x0B3C2C */
    d5 = (uint32_t)(int32_t)(int16_t)(rd16(m, a1 + 0x0Eu) + 7u); /* 0x0B3C26..0x0B3C2E */

    if (d4 == d2) {                                 /* 0x0B3C30..0x0B3C4A */
        d4 = 0u;
        wr8(m, 0x0041F82Au, 0u);
    } else if (d4 < d2) {
        wr8(m, 0x0041F82Au, 1u);
        d4 = d2 - d4;
    } else {
        d4 = d4 - d2;
        wr8(m, 0x0041F82Au, 0u);
    }

    if (d5 == d3) {                                 /* 0x0B3C50..0x0B3C6A */
        d5 = 0u;
        wr8(m, 0x0041F82Bu, 0u);
    } else if (d5 < d3) {
        wr8(m, 0x0041F82Bu, 1u);
        d5 = d3 - d5;
    } else {
        d5 = d5 - d3;
        wr8(m, 0x0041F82Bu, 0u);
    }

    wr16(m, 0x0041F7AEu, (uint16_t)d4);             /* 0x0B3C70 */
    wr16(m, 0x0041F7B0u, (uint16_t)d5);             /* 0x0B3C76 */

    idx = (d5 << 8) + (d5 << 6) + d4;               /* 0x0B3C7C..0x0B3C84 */
    flag_val = rd8(m, 0x00104DC4u + idx);           /* 0x0B3C86..0x0B3C8C */
    dist_word = rd32(m, 0x000E09C4u + idx * 2u);    /* 0x0B3C90..0x0B3C96 */
    if ((uint16_t)dist_word <= 0x000Eu) {           /* 0x0B3C9A..0x0B3CA6 */
        wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x01u));  /* 0x0B3CAA */
        wr32(m, 0x0041F680u, a1);                   /* 0x0B3CAE */
        wr16(m, 0x0041F78Cu, (uint16_t)dist_word);  /* 0x0B3CB4 */
        wr8(m, 0x0041F824u, flag_val);              /* 0x0B3CBA */
    }

done:
    r->d[0] = rd32(m, save_sp + 0u);                /* 0x0B3CC0 movem.l (a7)+, d0-d5/a1-a3 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[5] = rd32(m, save_sp + 20u);
    r->a[1] = rd32(m, save_sp + 24u);
    r->a[2] = rd32(m, save_sp + 28u);
    r->a[3] = rd32(m, save_sp + 32u);
    r->a[7] = sp + 4u;                              /* 0x0B3CC4 rts */
    return 0;
}

int Pb_0B3B1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a2;
    uint16_t d4w = (uint16_t)r->d[4];
    int rc;

    /* Dead-code entry behind btst #$0, $5.w (ROM 0x000005 is 0x00, so Z=1 always). */
    switch (r->pc) {
    case 0x000B3B48u:
        goto L_0B3B48;
    default:
        break;
    }

    push_long(m, r, 0x000B3B22u);                   /* 0x0B3B1E bsr.w $b4cde */
    rc = Pb_0B4CDE(m, r);
    if (rc < 0) {
        return rc;
    }

    r->d[2] = (uint32_t)(int32_t)(int16_t)(rd16(m, a0 + 0x0Cu) + 8u); /* 0x0B3B22..0x0B3B2E */
    r->d[3] = (uint32_t)(int32_t)(int16_t)(rd16(m, a0 + 0x0Eu) + 7u); /* 0x0B3B28..0x0B3B30 */
    d4w = 0u;                                       /* 0x0B3B32 clr.w d4 */
    r->d[4] = set_word(r->d[4], d4w);

    if ((rd8(m, 0x0041F838u) & 0x02u) == 0u) {      /* 0x0B3B34 btst.b #$1, $41f838.l ; 0x0B3B3C bne.b $b3b4c */
        if ((rd8(m, 5u) & 0x01u) == 0u) {           /* 0x0B3B3E btst.b #$0, $5.w ; 0x0B3B44 beq.w $b3b56 */
            a2 = 0x000B3BE8u;                       /* 0x0B3B56 lea.l $b3be8.l, a2 */
            goto L_0B3B66;                          /* 0x0B3B5C bra.w $b3b66 */
        }
L_0B3B48:
        a2 = 0x000B3BD0u;                           /* 0x0B3B48 bra.w $b3b60 (dead in ROM; 0x5 is 0) */
        goto L_0B3B60;
    }
    if ((rd8(m, 5u) & 0x01u) == 0u) {               /* 0x0B3B4C btst.b #$0, $5.w ; 0x0B3B52 beq.w $b3b60 */
L_0B3B60:
        a2 = 0x000B3BD0u;                           /* 0x0B3B60 lea.l $b3bd0.l, a2 */
    } else {
        a2 = 0x000B3BE8u;
    }
L_0B3B66:
    r->a[2] = a2;

    for (;;) {
        uint32_t loop_sp = r->a[7] - 12u;           /* 0x0B3B66 movem.l d0-d1/a2, -(a7) */
        uint8_t col_b, row_b;

        r->a[7] = loop_sp;
        wr32(m, loop_sp + 0u, r->d[0]);
        wr32(m, loop_sp + 4u, r->d[1]);
        wr32(m, loop_sp + 8u, r->a[2]);

        col_b = (uint8_t)((uint8_t)r->d[0] + rd8(m, a2 + (uint32_t)d4w * 2u)); /* 0x0B3B6A */
        row_b = (uint8_t)((uint8_t)r->d[1] + rd8(m, a2 + 1u + (uint32_t)d4w * 2u)); /* 0x0B3B6E */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | col_b;
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | row_b;

        if (row_b >= 0x0Eu) {                       /* 0x0B3B72 cmpi.b #$e, d1 ; 0x0B3B76 bcc.w $b3bc0 */
            goto L_0B3BC0;
        }
        /* 0x0B3B7A cmpi.b #$0, d1 ; 0x0B3B7E bcs.w $b3bc0 (unsigned < 0, never branches) */
        if ((int8_t)col_b < 0) {                    /* 0x0B3B82 tst.b d0 ; 0x0B3B84 bmi.w $b3bc0 */
            goto L_0B3BC0;
        }
        if (col_b >= rd8(m, 0x0041F828u)) {         /* 0x0B3B88 cmp.b $41f828.l, d0 ; 0x0B3B8E bcc.w $b3bc0 */
            goto L_0B3BC0;
        }
        {
            uint32_t d2_sp = r->a[7] - 4u;          /* 0x0B3B92 movem.l d2, -(a7) */
            r->a[7] = d2_sp;
            wr32(m, d2_sp, r->d[2]);

            r->d[2] = (r->d[2] & 0xFFFFFF00u) | row_b; /* 0x0B3B96 move.b d1, d2 */
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | col_b; /* 0x0B3B98 move.b d0, d1 */
            push_long(m, r, 0x000B3B9Eu);           /* 0x0B3B9A bsr.w $b4cbe */
            rc = sub_0B4CBE(m, r);
            if (rc < 0) {
                return rc;
            }
            r->d[2] = rd32(m, d2_sp);               /* 0x0B3B9E movem.l (a7)+, d2 */
            r->a[7] = d2_sp + 4u;

            push_long(m, r, 0x000B3BA6u);           /* 0x0B3BA2 bsr.w $b3c00 */
            rc = sub_0B3C00(m, r);
            if (rc < 0) {
                return rc;
            }
            if ((rd8(m, a0) & 0x01u) != 0u) {       /* 0x0B3BA6..0x0B3BAA */
                push_word(m, r, 0x0012u);           /* 0x0B3BAC move.w #$12, -(a7) */
                push_long(m, r, 0x000B3BB6u);       /* 0x0B3BB0 jsr $3c72.l */
                rc = Pb_003C72(m, r);
                if (rc < 0) {
                    return rc;
                }
                r->a[7] += 2u;                      /* 0x0B3BB6 lea.l $2(a7), a7 */
                r->d[0] = rd32(m, loop_sp + 0u);    /* 0x0B3BBA movem.l (a7)+, d0-d1/a2 */
                r->d[1] = rd32(m, loop_sp + 4u);
                r->a[2] = rd32(m, loop_sp + 8u);
                r->pc = rd32(m, loop_sp + 12u);
                r->a[7] = loop_sp + 12u + 4u;       /* 0x0B3BBE rts */
                return 0;
            }
        }

L_0B3BC0:
        r->d[0] = rd32(m, loop_sp + 0u);            /* 0x0B3BC0 movem.l (a7)+, d0-d1/a2 */
        r->d[1] = rd32(m, loop_sp + 4u);
        r->a[2] = rd32(m, loop_sp + 8u);
        r->a[7] = loop_sp + 12u;

        d4w = (uint16_t)(d4w + 1u);                 /* 0x0B3BC4 addi.w #$1, d4 */
        r->d[4] = set_word(r->d[4], d4w);
        if (d4w >= 0x000Bu) {                       /* 0x0B3BC8..0x0B3BCC */
            break;
        }
    }

    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;                                  /* 0x0B3BCE rts */
    return 0;
}
