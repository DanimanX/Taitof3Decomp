/* ROM 0x06A096: initialize boss/object phase 1 (sound 0x4F, child spawn 0x0B via 03BBAA, timer 0x7C), run sub-handler 06A544, and tail-branch to 06A928. */
#include "gl_auto.h"

/* ROM 0x03A3B8: allocate a free 0x180-byte object slot in 0x414208..0x418A07 and initialize type D3, coords D0-D2, param D4. */
static void gl_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t d7w;
    uint8_t tog;

    /* 0x03A3B8 move.l d7, -(a7) */
    push_long(m, r, r->d[7]);

    /* 0x03A3BA not.b $6209(a5) ; 0x03A3BE bmi.b $3a3de */
    tog = (uint8_t)(~rd8(m, a5 + 0x6209u));
    wr8(m, a5 + 0x6209u, tog);

    if ((int8_t)tog >= 0) {
        /* 0x03A3C0 lea.l $414208.l, a1 ; 0x03A3C6 move.w #$2f, d7 */
        a1 = 0x414208u;
        d7w = 0x2Fu;
        while (1) {
            if (rd16(m, a1) == 0u) break;
            a1 += 0x180u;
            d7w = (uint16_t)(d7w - 1u);
            if (d7w == 0xFFFFu) {
                r->d[7] = rd32(m, r->a[7]);
                r->a[7] += 4u;
                r->a[1] = 0u;
                r->a[7] += 4u;
                return;
            }
        }
    } else {
        /* 0x03A3DE lea.l $418a08.l, a1 ; 0x03A3E4 move.w #$2f, d7 */
        a1 = 0x418A08u;
        d7w = 0x2Fu;
        while (1) {
            a1 -= 0x180u;
            if (rd16(m, a1) == 0u) break;
            d7w = (uint16_t)(d7w - 1u);
            if (d7w == 0xFFFFu) {
                r->d[7] = rd32(m, r->a[7]);
                r->a[7] += 4u;
                r->a[1] = 0u;
                r->a[7] += 4u;
                return;
            }
        }
    }

    /* 0x03A3FC move.w d3, (a1) */
    wr16(m, a1, (uint16_t)r->d[3]);
    /* 0x03A3FE move.l $ec4c(pc, d3.w * 4), $4(a1) */
    wr32(m, a1 + 4u, rd32(m, 0x03904Cu + (uint32_t)(int32_t)(int16_t)(r->d[3] & 0xFFFFu) * 4u));
    /* 0x03A406 movem.l d0-d2, $8(a1) */
    wr32(m, a1 + 8u, r->d[0]);
    wr32(m, a1 + 0xCu, r->d[1]);
    wr32(m, a1 + 0x10u, r->d[2]);
    /* 0x03A40C move.l d4, $40(a1) */
    wr32(m, a1 + 0x40u, r->d[4]);
    wr32(m, a1 + 0x3Cu, 0u);
    wr16(m, a1 + 0x34u, 0u);
    wr16(m, a1 + 0x3Au, 0u);
    wr16(m, a1 + 0x24u, 0x07FFu);
    wr16(m, a1 + 0x26u, 0x07FFu);

    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[1] = a1;
    r->a[7] += 4u;
}

/* ROM 0x03BBAA: spawn object type 0x0B attached to A4+0x08 with script pointer A0. */
static void gl_03BBAA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    /* 0x03BBAA move.l $46(a4), d4 ; 0x03BBAE move.w d0, d4 ; 0x03BBB0 moveq #$b, d3 */
    r->d[4] = set_word(rd32(m, a4 + 0x46u), (uint16_t)r->d[0]);
    r->d[3] = 0x0Bu;
    /* 0x03BBB2 jsr $3a3b8.l */
    push_long(m, r, 0x03BBB8u);
    gl_03A3B8(m, r);
    /* 0x03BBB8 beq.b $3bbc6 */
    if (r->a[1] != 0u) {
        /* 0x03BBBA move.l a0, $64(a1) ; 0x03BBBE lea.l $8(a4), a0 ; 0x03BBC2 move.l a0, $60(a1) */
        wr32(m, r->a[1] + 0x64u, r->a[0]);
        r->a[0] = a4 + 8u;
        wr32(m, r->a[1] + 0x60u, r->a[0]);
    }
    /* 0x03BBC6 rts */
    r->a[7] += 4u;
}

/* ROM 0x06A544: check the four 0x30-byte sub-slots at A4+0x140 and advance their Z coordinates via Gl_06A8EE. */
static int gl_06A544(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a3;
    uint16_t d0w, d1w, d2w;

    /* 0x06A544 move.l #$6a54c, $60(a4) */
    wr32(m, a4 + 0x60u, 0x06A54Cu);
    /* 0x06A54C lea.l $140(a4), a3 ; 0x06A550 move.w #$3, d0 ; 0x06A554 moveq #0, d1 */
    a3 = a4 + 0x140u;
    d0w = 3u;
    d1w = 0u;
    do {
        /* 0x06A556 move.w (a3), d2 ; beq $6a562 ; cmpi.w #$5, d2 ; beq $6a562 ; addq.w #$1, d1 */
        d2w = rd16(m, a3);
        if (d2w != 0u && d2w != 5u) {
            d1w = (uint16_t)(d1w + 1u);
        }
        /* 0x06A562 adda.w #$30, a3 ; 0x06A566 dbra d0, $6a556 */
        a3 += 0x30u;
        d0w = (uint16_t)(d0w - 1u);
    } while (d0w != 0xFFFFu);

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = d1w;
    r->d[2] = set_word(r->d[2], d2w);
    r->a[3] = a3;

    /* 0x06A56A tst.w d1 ; 0x06A56C beq.w $6a66e */
    if (d1w != 0u) {
        /* 0x06A570 (no capture reaches it yet, not counted) */
        return -1;
    }

    /* 0x06A66E move.w #$1, $6a(a4) ; 0x06A674 move.l #$6a67c, $60(a4) */
    wr16(m, a4 + 0x6Au, 1u);
    wr32(m, a4 + 0x60u, 0x06A67Cu);
    /* 0x06A67C lea.l $140(a4), a3 ; 0x06A680 moveq #0, d7 */
    a3 = a4 + 0x140u;
    uint32_t d7 = 0u;
    do {
        /* 0x06A682 move.l -$294c(a5), d0 ; 0x06A686 add.l d0, $c(a3) */
        uint32_t d0 = rd32(m, a5 - 0x294Cu);
        wr32(m, a3 + 0xCu, rd32(m, a3 + 0xCu) + d0);
        r->d[0] = d0;
        /* 0x06A68A adda.w #$30, a3 ; 0x06A68E addq.w #$1, d7 ; 0x06A690 cmpi.w #$4, d7 ; bne $6a682 */
        a3 += 0x30u;
        d7 = (d7 & 0xFFFF0000u) | (uint16_t)(d7 + 1u);
    } while ((uint16_t)d7 != 4u);

    r->a[3] = a3;
    r->d[7] = d7;
    /* 0x06A698 jsr $6a8ee(pc) */
    push_long(m, r, 0x06A69Cu);
    if (Gl_06A8EE(m, r) < 0) return -1;
    /* 0x06A69C rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x06B314: check sub-slot timer at A3+0x28. */
static int gl_06B314(const f3mem_t *m, f3regs_t *r)
{
    /* 0x06B314 tst.w $28(a3) ; 0x06B318 bpl.w $6b510 */
    if ((int16_t)rd16(m, r->a[3] + 0x28u) < 0) {
        /* 0x06B31C (no capture reaches it yet, not counted) */
        return -1;
    }
    /* 0x06B510 rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x06B806 (no capture reaches it yet, not counted) */
static int gl_06B806(const f3mem_t *m, f3regs_t *r)
{
    (void)m; (void)r;
    return -1;
}

/* ROM 0x06AFEA: iterate over the four sub-slots at A4+0x140 and invoke 06B314 on each. */
static int gl_06AFEA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x06AFEA lea.l $140(a4), a3 ; 0x06AFEE move.w #$0, -(a7) */
    r->a[3] = a4 + 0x140u;
    push_word(m, r, 0u);

    do {
        uint32_t a3 = r->a[3];
        /* 0x06AFF2 tst.w (a3) ; 0x06AFF4 beq.w $6b2fc */
        if (rd16(m, a3) != 0u) {
            /* 0x06AFF8 tst.w $a4(a4) ; 0x06AFFC bne.b $6b050 */
            if (rd16(m, a4 + 0xA4u) == 0u) {
                /* 0x06AFFE (no capture reaches it yet, not counted) */
                return -1;
            }
            /* 0x06B050 move.w #$18, d3 */
            uint16_t d3w = 0x18u;
            /* 0x06B054 tst.w $2(a3) ; bmi $6b062 ; subq.w #$1, $2(a3) ; bmi $6b062 ; moveq #2, d3 */
            if ((int16_t)rd16(m, a3 + 2u) >= 0) {
                uint16_t t = (uint16_t)(rd16(m, a3 + 2u) - 1u);
                wr16(m, a3 + 2u, t);
                if ((int16_t)t >= 0) {
                    d3w = 2u;
                }
            }
            r->d[3] = set_word(r->d[3], d3w);
            /* 0x06B062 lea.l $c3532.l, a0 ; btst.b #0, $1(a7) ; beq $6b076 ; lea.l $c34ba.l, a0 */
            r->a[0] = (rd8(m, r->a[7] + 1u) & 1u) ? 0x000C34BAu : 0x000C3532u;
            /* 0x06B076 move.l $8(a3), d0 ; move.l $c(a3), d1 ; moveq #0, d2 ; move.w $20(a3), d5 */
            r->d[0] = rd32(m, a3 + 8u);
            r->d[1] = rd32(m, a3 + 0xCu);
            r->d[2] = 0u;
            r->d[5] = set_word(r->d[5], rd16(m, a3 + 0x20u));
            /* 0x06B084 jsr $2db44.l */
            push_long(m, r, 0x06B08Au);
            if (Gl_02DB44(m, r) < 0) return -1;

            /* 0x06B08A cmpi.w #$1a, $28(a3) ; 0x06B090 bgt.w $6b2fc */
            if ((int16_t)rd16(m, a3 + 0x28u) <= 0x1A) {
                if (rd16(m, a3 + 0x28u) == 0x19u) {
                    /* 0x06B09C (no capture reaches it yet, not counted) */
                    return -1;
                }
                /* 0x06B0A4 move.w (a7), d7 */
                uint16_t d7w = rd16(m, r->a[7]);
                r->d[7] = set_word(r->d[7], d7w);
                /* 0x06B0A6..0x06B0CC */
                int32_t d0 = (int32_t)(rd32(m, a4 + 8u) + rd32(m, 0x06A6F0u + (uint32_t)(int16_t)d7w * 4u) - rd32(m, a3 + 8u));
                int32_t d1 = (int32_t)(rd32(m, a4 + 0xCu) + rd32(m, 0x06A700u + (uint32_t)(int16_t)d7w * 4u) - rd32(m, a3 + 0xCu));
                d0 = (int32_t)(int16_t)(d0 / 5);
                d1 = (int32_t)(int16_t)(d1 / 5);
                r->d[0] = (uint32_t)d0;
                r->d[1] = (uint32_t)d1;
                /* 0x06B0CE movem.l d0-d1, -(a7) */
                push_long(m, r, (uint32_t)d1);
                push_long(m, r, (uint32_t)d0);
                /* 0x06B0D2 tst.l $10(a4) ; 0x06B0D6 bgt.w $6b1d4 */
                if ((int32_t)rd32(m, a4 + 0x10u) > 0) {
                    /* 0x06B1D4 (no capture reaches it yet, not counted) */
                    return -1;
                }
                /* 0x06B0DA lea.l $c35bc.l, a0 ; movem.l (a7), d0-d1 ; add.l $8(a3),d0 ; add.l $c(a3),d1 */
                r->a[0] = 0x000C35BCu;
                d0 = (int32_t)(rd32(m, r->a[7]) + rd32(m, a3 + 8u));
                d1 = (int32_t)(rd32(m, r->a[7] + 4u) + rd32(m, a3 + 0xCu));
                r->d[0] = (uint32_t)d0;
                r->d[1] = (uint32_t)d1;
                /* 0x06B0EC movem.l d0-d1, -(a7) */
                push_long(m, r, (uint32_t)d1);
                push_long(m, r, (uint32_t)d0);
                /* 0x06B0F0 moveq #0, d2 ; move.w #$58, d3 ; move.w $f61c(pc, d7.w*2), d5 */
                r->d[2] = 0u;
                r->d[3] = set_word(r->d[3], 0x58u);
                r->d[5] = set_word(r->d[5], rd16(m, 0x06A714u + (uint32_t)(int16_t)d7w * 2u));
                if (rd16(m, a3 + 0x28u) == 0x18u) {
                    push_long(m, r, 0x06B108u);
                    if (gl_06B806(m, r) < 0) return -1;
                    r->d[0] = rd32(m, r->a[7]);
                    r->d[1] = rd32(m, r->a[7] + 4u);
                    r->d[2] = rd32(m, r->a[7] + 8u);
                    r->d[3] = rd32(m, r->a[7] + 12u);
                    r->a[7] += 16u;
                    goto next_slot;
                }
                push_long(m, r, 0x06B116u);
                if (Gl_02DA84(m, r) < 0) return -1;
                r->a[0] = 0x000C35AAu;
                d0 = (int32_t)rd32(m, r->a[7]);
                d1 = (int32_t)rd32(m, r->a[7] + 4u);
                r->a[7] += 8u;
                d0 += (int32_t)rd32(m, r->a[7]);
                d1 += (int32_t)rd32(m, r->a[7] + 4u);
                r->d[4] = rd32(m, r->a[7]);
                r->d[5] = rd32(m, r->a[7] + 4u);
                r->d[0] = (uint32_t)d0;
                r->d[1] = (uint32_t)d1;
                push_long(m, r, (uint32_t)d1);
                push_long(m, r, (uint32_t)d0);
                r->d[2] = 0u;
                r->d[3] = set_word(r->d[3], 0x58u);
                r->d[5] = set_word(r->d[5], rd16(m, 0x06A714u + (uint32_t)(int16_t)d7w * 2u));
                if ((int16_t)rd16(m, a3 + 0x28u) > 0x10) {
                    r->d[0] = rd32(m, r->a[7]);
                    r->d[1] = rd32(m, r->a[7] + 4u);
                    r->d[2] = rd32(m, r->a[7] + 8u);
                    r->d[3] = rd32(m, r->a[7] + 12u);
                    r->a[7] += 16u;
                    wr16(m, a3 + 0x28u, (uint16_t)(rd16(m, a3 + 0x28u) + 1u));
                    goto next_slot;
                }
                if (rd16(m, a3 + 0x28u) == 0x10u) {
                    push_long(m, r, 0x06B148u);
                    if (gl_06B806(m, r) < 0) return -1;
                    r->d[0] = rd32(m, r->a[7]);
                    r->d[1] = rd32(m, r->a[7] + 4u);
                    r->d[2] = rd32(m, r->a[7] + 8u);
                    r->d[3] = rd32(m, r->a[7] + 12u);
                    r->a[7] += 16u;
                    goto next_slot;
                }
                push_long(m, r, 0x06B156u);
                if (Gl_02DA84(m, r) < 0) return -1;
                r->a[0] = 0x000C35BCu;
                d0 = (int32_t)rd32(m, r->a[7]);
                d1 = (int32_t)rd32(m, r->a[7] + 4u);
                r->a[7] += 8u;
                d0 += (int32_t)rd32(m, r->a[7]);
                d1 += (int32_t)rd32(m, r->a[7] + 4u);
                r->d[4] = rd32(m, r->a[7]);
                r->d[5] = rd32(m, r->a[7] + 4u);
                r->d[0] = (uint32_t)d0;
                r->d[1] = (uint32_t)d1;
                push_long(m, r, (uint32_t)d1);
                push_long(m, r, (uint32_t)d0);
                r->d[2] = 0u;
                r->d[3] = set_word(r->d[3], 0x58u);
                r->d[5] = set_word(r->d[5], rd16(m, 0x06A714u + (uint32_t)(int16_t)d7w * 2u));
                if ((int16_t)rd16(m, a3 + 0x28u) > 8) {
                    r->d[0] = rd32(m, r->a[7]);
                    r->d[1] = rd32(m, r->a[7] + 4u);
                    r->d[2] = rd32(m, r->a[7] + 8u);
                    r->d[3] = rd32(m, r->a[7] + 12u);
                    r->a[7] += 16u;
                    wr16(m, a3 + 0x28u, (uint16_t)(rd16(m, a3 + 0x28u) + 1u));
                    goto next_slot;
                }
                if (rd16(m, a3 + 0x28u) == 8u) {
                    push_long(m, r, 0x06B188u);
                    if (gl_06B806(m, r) < 0) return -1;
                    r->d[0] = rd32(m, r->a[7]);
                    r->d[1] = rd32(m, r->a[7] + 4u);
                    r->d[2] = rd32(m, r->a[7] + 8u);
                    r->d[3] = rd32(m, r->a[7] + 12u);
                    r->a[7] += 16u;
                    goto next_slot;
                }
                push_long(m, r, 0x06B196u);
                if (Gl_02DA84(m, r) < 0) return -1;
                r->a[0] = 0x000C35AAu;
                d0 = (int32_t)rd32(m, r->a[7]);
                d1 = (int32_t)rd32(m, r->a[7] + 4u);
                r->a[7] += 8u;
                r->d[4] = rd32(m, r->a[7]);
                r->d[5] = rd32(m, r->a[7] + 4u);
                r->a[7] += 8u;
                d0 += (int32_t)r->d[4];
                d1 += (int32_t)r->d[5];
                r->d[0] = (uint32_t)d0;
                r->d[1] = (uint32_t)d1;
                r->d[2] = 0u;
                r->d[3] = set_word(r->d[3], 0x58u);
                r->d[5] = set_word(r->d[5], rd16(m, 0x06A714u + (uint32_t)(int16_t)d7w * 2u));
                if (rd16(m, a3 + 0x28u) == 0u) {
                    if (rd16(m, a4 + 0xA6u) != 0u) {
                        push_long(m, r, 0x06B1C6u);
                        if (gl_06B806(m, r) < 0) return -1;
                        goto next_slot;
                    }
                    push_long(m, r, 0x06B1D0u);
                    if (Gl_02DA84(m, r) < 0) return -1;
                    goto next_slot;
                }
                wr16(m, a3 + 0x28u, (uint16_t)(rd16(m, a3 + 0x28u) + 1u));
            }
        }
    next_slot:
        /* 0x06B2FC move.w (a7), d7 ; 0x06B2FE jsr $6b314(pc) */
        r->d[7] = set_word(r->d[7], rd16(m, r->a[7]));
        push_long(m, r, 0x06B302u);
        if (gl_06B314(m, r) < 0) return -1;
        /* 0x06B302 adda.w #$30, a3 ; 0x06B306 addq.w #$1, (a7) ; 0x06B308 cmpi.w #$4, (a7) */
        r->a[3] += 0x30u;
        wr16(m, r->a[7], (uint16_t)(rd16(m, r->a[7]) + 1u));
    } while (rd16(m, r->a[7]) != 4u);

    /* 0x06B310 move.w (a7)+, d0 ; 0x06B312 rts */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));
    r->a[7] += 2u;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x06A928: update sub-slots via 06AFEA, project and queue boss sprites, and advance Z position. */
static int gl_06A928(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    /* 0x06A928 jsr $6afea(pc) */
    push_long(m, r, 0x06A92Cu);
    if (gl_06AFEA(m, r) < 0) return -1;

    /* 0x06A92C cmpi.w #$3, $a4(a4) ; 0x06A932 beq.w $6aeba */
    if (rd16(m, a4 + 0xA4u) != 3u) {
        /* 0x06A936 tst.l $10(a4) ; 0x06A93A bgt.w $6ac9a */
        if ((int32_t)rd32(m, a4 + 0x10u) > 0) {
            /* 0x06AC9A (no capture reaches it yet, not counted) */
            return -1;
        }
        /* 0x06A93E tst.w $a4(a4) ; 0x06A942 bne.w $6abb2 */
        if (rd16(m, a4 + 0xA4u) == 0u) {
            /* 0x06A946 (no capture reaches it yet, not counted) */
            return -1;
        }

        /* 0x06ABB2 move.w $46(a4), d3 */
        uint16_t d3w = rd16(m, a4 + 0x46u);
        /* 0x06ABB6 tst.w $3a(a4) ; bmi $6abc4 ; subq.w #$1, $3a(a4) ; bmi $6abc4 ; moveq #2, d3 */
        if ((int16_t)rd16(m, a4 + 0x3Au) >= 0) {
            uint16_t t = (uint16_t)(rd16(m, a4 + 0x3Au) - 1u);
            wr16(m, a4 + 0x3Au, t);
            if ((int16_t)t >= 0) {
                d3w = 2u;
            }
        }
        /* 0x06ABC4 move.w d3, $96(a4) */
        wr16(m, a4 + 0x96u, d3w);
        r->d[3] = set_word(r->d[3], d3w);
        /* 0x06ABC8 lea.l $c349e.l, a0 */
        r->a[0] = 0x000C349Eu;
        /* 0x06ABCE movem.l $8(a4), d0-d2 ; 0x06ABD4 movem.l d0-d2, -(a7) */
        r->d[0] = rd32(m, a4 + 8u);
        r->d[1] = rd32(m, a4 + 0xCu);
        r->d[2] = rd32(m, a4 + 0x10u);
        push_long(m, r, r->d[2]);
        push_long(m, r, r->d[1]);
        push_long(m, r, r->d[0]);
        /* 0x06ABD8 move.w $88(a4), d5 ; 0x06ABDC jsr $2da84.l */
        r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x88u));
        push_long(m, r, 0x06ABE2u);
        if (Gl_02DA84(m, r) < 0) return -1;

        /* 0x06ABE2 tst.w $88(a4) ; bne $6abec ; move.w #$58, d3 */
        if (rd16(m, a4 + 0x88u) == 0u) {
            r->d[3] = set_word(r->d[3], 0x58u);
        }
        /* 0x06ABEC lea.l $c3498.l, a0 ; 0x06ABF2 movem.l (a7), d0-d2 */
        r->a[0] = 0x000C3498u;
        r->d[0] = rd32(m, r->a[7]);
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->d[2] = rd32(m, r->a[7] + 8u);
        /* 0x06ABF6 jsr $2dc04.l */
        push_long(m, r, 0x06ABFCu);
        if (Gl_02DC04(m, r) < 0) return -1;

        /* 0x06ABFC move.w d0, $24(a4) ; move.w d1, $26(a4) ; move.w d4, $44(a4) */
        wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);
        wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
        wr16(m, a4 + 0x44u, (uint16_t)r->d[4]);
        /* 0x06AC08 lea.l $c34a8.l, a0 ; 0x06AC0E movem.l (a7)+, d0-d2 */
        r->a[0] = 0x000C34A8u;
        r->d[0] = rd32(m, r->a[7]);
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->d[2] = rd32(m, r->a[7] + 8u);
        r->a[7] += 12u;

        /* 0x06AC12 move.w $96(a4), d3 */
        d3w = rd16(m, a4 + 0x96u);
        /* 0x06AC16 tst.w $3a(a4) ; bpl $6ac2a ; tst.w $76(a4) ; bmi $6ac2a ; subq.w #$1, $76(a4) ; bmi $6ac2a ; moveq #2, d3 */
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0 && (int16_t)rd16(m, a4 + 0x76u) >= 0) {
            uint16_t t = (uint16_t)(rd16(m, a4 + 0x76u) - 1u);
            wr16(m, a4 + 0x76u, t);
            if ((int16_t)t >= 0) {
                d3w = 2u;
            }
        }
        r->d[3] = set_word(r->d[3], d3w);

        /* 0x06AC2A moveq #$3, d5 ; 0x06AC2C tst.w $6e(a4) ; bne $6ac36 ; move.b $6c(a4), d5 */
        r->d[5] = 3u;
        if (rd16(m, a4 + 0x6Eu) == 0u) {
            r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x6Cu);
        }
        /* 0x06AC36 jsr $2da84.l */
        push_long(m, r, 0x06AC3Cu);
        if (Gl_02DA84(m, r) < 0) return -1;

        /* 0x06AC3C move.w d0, $70(a4) ; move.w d1, $72(a4) ; move.w #$0, $74(a4) */
        wr16(m, a4 + 0x70u, (uint16_t)r->d[0]);
        wr16(m, a4 + 0x72u, (uint16_t)r->d[1]);
        wr16(m, a4 + 0x74u, 0u);
        /* 0x06AC4A tst.w $a4(a4) ; 0x06AC4E bne.w $6aeba */
        if (rd16(m, a4 + 0xA4u) == 0u) {
            /* 0x06AC52 (no capture reaches it yet, not counted) */
            return -1;
        }
    }

    /* 0x06AEBA cmpi.w #$2, -$5ce4(a5) ; 0x06AEC0 beq.w $6af50 */
    if (rd16(m, a5 - 0x5CE4u) == 2u) {
        /* 0x06AF50 (no capture reaches it yet, not counted) */
        return -1;
    }

    /* 0x06AEC4 tst.w $ac(a4) ; 0x06AEC8 ble.b $6aedc */
    if ((int16_t)rd16(m, a4 + 0xACu) > 0) {
        /* 0x06AECA addi.w #$40, $6c(a4) ; cmpi.b #$3, $6c(a4) ; bne $6aedc ; clr.w $6c(a4) */
        wr16(m, a4 + 0x6Cu, (uint16_t)(rd16(m, a4 + 0x6Cu) + 0x40u));
        if (rd8(m, a4 + 0x6Cu) == 3u) {
            wr16(m, a4 + 0x6Cu, 0u);
        }
    }

    /* 0x06AEDC moveq #0, d0 ; 0x06AEDE tst.w $6a(a4) ; bne $6aee8 ; move.l $1c(a4), d0 */
    uint32_t d0 = 0u;
    if (rd16(m, a4 + 0x6Au) == 0u) {
        d0 = rd32(m, a4 + 0x1Cu);
    }
    /* 0x06AEE8 add.l -$294c(a5), d0 ; 0x06AEEC add.l d0, $c(a4) */
    d0 += rd32(m, a5 - 0x294Cu);
    wr32(m, a4 + 0xCu, rd32(m, a4 + 0xCu) + d0);
    r->d[0] = d0;

    /* 0x06AEF0 tst.w $ac(a4) ; 0x06AEF4 beq.b $6af32 */
    if (rd16(m, a4 + 0xACu) != 0u) {
        /* 0x06AEF6 (no capture reaches it yet, not counted) */
        return -1;
    }

    /* 0x06AF32 rts */
    r->a[7] += 4u;
    return 0;
}

int Gl_06A096(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    /* 0x06A096 move.w #$4f, -(a7) ; 0x06A09A jsr $b57d2.l ; 0x06A0A0 addq.l #$2, a7 */
    push_word(m, r, 0x004Fu);
    push_long(m, r, 0x06A0A0u);
    if (Gl_0B57D2(m, r) < 0) return -1;
    r->a[7] += 2u;

    /* 0x06A0A2 move.w #$1, -$5ce2(a5) */
    wr16(m, a5 - 0x5CE2u, 1u);
    /* 0x06A0A8 move.l #$6a544, $60(a4) ; 0x06A0B0 move.w #$1, $a4(a4) */
    wr32(m, a4 + 0x60u, 0x0006A544u);
    wr16(m, a4 + 0xA4u, 1u);

    /* 0x06A0B6 clr.w d0 ; 0x06A0B8 lea.l $6c4a0(pc), a0 ; 0x06A0BE jsr $3bbaa.l */
    r->d[0] = set_word(r->d[0], 0u);
    r->a[0] = 0x0006C4A0u;
    push_long(m, r, 0x06A0C4u);
    gl_03BBAA(m, r);

    /* 0x06A0C4 move.w #$7c, $130(a4) ; 0x06A0CA move.l #$6a0d2, $4(a4) */
    wr16(m, a4 + 0x130u, 0x007Cu);
    wr32(m, a4 + 4u, 0x0006A0D2u);

    /* 0x06A0D2 tst.w $130(a4) ; 0x06A0D6 beq.w $6a1f0 */
    if (rd16(m, a4 + 0x130u) == 0u) {
        /* 0x06A1F0 (no capture reaches it yet, not counted) */
        return -1;
    }

    /* 0x06A0DA movea.l $60(a4), a0 ; 0x06A0DE jsr (a0) */
    r->a[0] = rd32(m, a4 + 0x60u);
    push_long(m, r, 0x06A0E0u);
    if (r->a[0] == 0x0006A544u) {
        if (gl_06A544(m, r) < 0) return -1;
    } else {
        return -1;
    }

    /* 0x06A0E0 subq.w #$1, $130(a4) ; 0x06A0E4 bne.w $6a928 */
    wr16(m, a4 + 0x130u, (uint16_t)(rd16(m, a4 + 0x130u) - 1u));
    if (rd16(m, a4 + 0x130u) == 0u) {
        /* 0x06A0E8 move.w #$1, $a6(a4) */
        wr16(m, a4 + 0xA6u, 1u);
    }

    /* 0x06A0E4/06A0EE bra.w $6a928 */
    return gl_06A928(m, r);
}
