/* ROM 0x01252C: fighter air-state handler: run AI/input check 0x01243C when bit 7 of A2+0 is clear, test air-turn input at Y > 0x48, and tail-jump to 0x0058CC or 0x005960. */
#include "kk_auto.h"

/* ROM 0x096C5C: copy a length-prefixed packet from A5+0x76A2 into DPRAM ring A1+D1.w. */
static void sKk_096C5C(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc,
                       uint32_t a1, uint16_t *d1_w)
{
    uint32_t a5 = r->a[5];
    uint32_t a2 = a5 + 0x76A2u;                                    /* 0x096C5C lea.l $76a2(a5),a2 */
    uint16_t cnt;

    push_long(m, r, ret_pc);
    cnt = (uint16_t)rd8(m, a2);                                    /* 0x096C62 move.b (a2)+,d0 */
    a2 += 1u;
    wr8(m, a1 + (uint32_t)(int32_t)(int16_t)(*d1_w), (uint8_t)cnt);/* 0x096C64 move.b d0,(a1,d1.w) */
    cnt = (uint16_t)(cnt - 1u);                                    /* 0x096C68 subq.w #$1,d0 */
    for (;;) {
        *d1_w = (uint16_t)((*d1_w + 1u) & 0x03FFu);                /* 0x096C70..0x096C72 */
        if (cnt == 0u) {                                           /* 0x096C76 dbra d0,$96c6c */
            break;
        }
        cnt -= 1u;
        wr8(m, a1 + (uint32_t)(int32_t)(int16_t)(*d1_w), rd8(m, a2)); /* 0x096C6C move.b (a2)+,(a1,d1.w) */
        a2 += 1u;
    }
    r->a[7] += 4u;                                                 /* 0x096C7A rts */
}

/* ROM 0x096D0A: play/enqueue sound effect from A5+0x761C table by word arg. */
static int sKk_096D0A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp;
    int16_t arg_id;
    uint32_t a1, a0, a2;
    uint16_t d1_w, disp;
    uint8_t kind;

    if ((rd8(m, a5 + 0x1398u) & 0x80u) == 0u) {                    /* 0x096D0A..0x096D0E */
        if ((rd8(m, a5 + 0x3156u) & 0x40u) == 0u) {                /* 0x096D10..0x096D16 */
            /* 0x096D18 (not run in this copy, not counted here: validated in another file) */
            r->a[7] += 4u;
            return 0;
        }
    }
    if (rd8(m, a5 + 0x13C6u) != 0u) {                              /* 0x096D1A..0x096D1E */
        /* 0x096D20 (not run in this copy, not counted here: validated in another file) */
        r->a[7] += 4u;
        return 0;
    }

    sp = r->a[7];
    r->a[7] = sp - 24u;                                            /* 0x096D22 movem.l d0-d2/a0-a2,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);
    wr32(m, r->a[7] + 20u, r->a[2]);

    if (rd8(m, a5 + 0x7620u) != 0u) {                              /* 0x096D26..0x096D2A */
        goto done;
    }
    arg_id = (int16_t)rd16(m, r->a[7] + 0x1Cu);                    /* 0x096D2C move.w $1c(a7),d0 */
    if (arg_id < 0 || arg_id > (int16_t)rd16(m, 0x0010DCB8u)) {    /* 0x096D30..0x096D3A */
        goto done;
    }

    a1 = 0x00C00000u;                                              /* 0x096D3C lea.l $c00000.l,a1 */
    d1_w = (uint16_t)(rd16(m, a1 + 0x0480u) >> 1);                 /* 0x096D42..0x096D46 */
    a0 = rd32(m, a5 + 0x761Cu);                                    /* 0x096D48 movea.l $761c(a5),a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)arg_id * 4));            /* 0x096D4C movea.l (a0,d0.w*4),a0 */
    kind = rd8(m, a0);                                             /* 0x096D52 move.b (a0)+,d0 */
    a0 += 1u;
    disp = rd16(m, 0x00096D6Cu + (uint32_t)kind * 2u);             /* 0x096D54 move.w $96d6c(pc,d0.w*2),d0 */

    push_long(m, r, 0x00096D60u);                                  /* 0x096D5C jsr $96d6c(pc,d0.w) */
    switch ((uint32_t)(0x00096D6Cu + (int32_t)(int16_t)disp)) {
    case 0x00096D76u: {
        /* 0x096D76 (not run in this copy, not counted here: validated in another file) */
        uint8_t b0 = rd8(m, a0);
        if ((b0 & 0x80u) == 0u) {
            wr8(m, a5 + 0x7622u + (uint32_t)b0, b0);
            a2 = a5 + 0x76A2u;
            wr16(m, a2, 0x0381u);
            wr8(m, a2 + 2u, b0);
            sKk_096C5C(m, r, 0x00096D92u, a1, &d1_w);
            a2 = a5 + 0x76A2u;
            wr16(m, a2, 0x0486u);
            wr8(m, a2 + 2u, b0);
            wr8(m, a2 + 3u, rd8(m, a0 + 1u));
            sKk_096C5C(m, r, 0x00096DA4u, a1, &d1_w);
        } else {
            uint8_t ch = (uint8_t)(b0 & 0x7Fu);
            wr8(m, a5 + 0x7622u + (uint32_t)ch, b0);
            a2 = a5 + 0x76A2u;
            wr16(m, a2, 0x0381u);
            wr8(m, a2 + 2u, b0);
            sKk_096C5C(m, r, 0x00096DC2u, a1, &d1_w);
            a2 = a5 + 0x76A2u;
            wr16(m, a2, 0x0486u);
            wr8(m, a2 + 2u, b0);
            wr8(m, a2 + 3u, rd8(m, a0 + 1u));
            sKk_096C5C(m, r, 0x00096DD4u, a1, &d1_w);
            a2 = a5 + 0x76A2u;
            wr16(m, a2, 0x0486u);
            wr8(m, a2 + 2u, ch);
            wr8(m, a2 + 3u, rd8(m, a0 + 1u));
            sKk_096C5C(m, r, 0x00096DE6u, a1, &d1_w);
        }
        break;
    }
    case 0x00096DE8u: {
        /* 0x096DE8 (not run in this copy, not counted here: validated in another file) */
        uint8_t b0 = rd8(m, a0);
        uint8_t ch = (uint8_t)(b0 & 0x7Fu);
        wr8(m, a5 + 0x7622u + (uint32_t)ch, b0);
        a2 = a5 + 0x76A2u;
        wr16(m, a2, 0x0381u);
        wr8(m, a2 + 2u, b0);
        sKk_096C5C(m, r, 0x00096E06u, a1, &d1_w);
        a2 = a5 + 0x76A2u;
        wr16(m, a2, 0x0486u);
        wr8(m, a2 + 2u, b0);
        wr8(m, a2 + 3u, rd8(m, a0 + 1u));
        sKk_096C5C(m, r, 0x00096E18u, a1, &d1_w);
        a2 = a5 + 0x76A2u;
        wr16(m, a2, 0x0488u);
        wr8(m, a2 + 2u, b0);
        wr8(m, a2 + 3u, rd8(m, a0 + 2u));
        sKk_096C5C(m, r, 0x00096E2Au, a1, &d1_w);
        break;
    }
    case 0x00096E2Cu: {
        uint16_t idx = (uint16_t)((((uint16_t)rd8(m, a0) - 1u) << 3) & 0xFFFFu);
        uint8_t lo = (uint8_t)((idx & 0xFFu) + rd8(m, a0 + 2u));
        int16_t sidx = (int16_t)((idx & 0xFF00u) | lo);
        uint32_t ptr_t = a5 + 0x7C0Eu + (uint32_t)(sidx * 2);
        uint32_t ptr_v = a5 + 0x7BFFu + (uint32_t)sidx;
        int16_t dur;

        push_long(m, r, ptr_t);
        push_long(m, r, ptr_v);
        if (rd16(m, ptr_t) != 0u) {
            uint8_t val = rd8(m, ptr_v);
            if (val != 0u) {
                a2 = a5 + 0x76A2u;
                wr16(m, a2, 0x058Fu);
                wr8(m, a2 + 2u, rd8(m, a0));
                wr8(m, a2 + 3u, rd8(m, a0 + 2u));
                wr8(m, a2 + 4u, val);
                sKk_096C5C(m, r, 0x00096E6Au, a1, &d1_w);
            }
        }
        a2 = a5 + 0x76A2u;
        wr16(m, a2, 0x068Du);
        wr8(m, a2 + 2u, rd8(m, a0));
        wr8(m, a2 + 3u, rd8(m, a0 + 2u));
        wr8(m, a2 + 4u, rd8(m, a0 + 3u));
        wr8(m, a2 + 5u, rd8(m, a0 + 4u));
        sKk_096C5C(m, r, 0x00096E84u, a1, &d1_w);

        a2 = a5 + 0x76A2u;
        wr16(m, a2, 0x068Eu);
        wr8(m, a2 + 2u, rd8(m, a0));
        wr8(m, a2 + 3u, rd8(m, a0 + 2u));
        wr8(m, a2 + 4u, rd8(m, a0 + 5u));
        wr8(m, a2 + 5u, rd8(m, a0 + 1u));
        sKk_096C5C(m, r, 0x00096E9Eu, a1, &d1_w);

        a2 = rd32(m, r->a[7]);
        r->a[7] += 4u;
        wr8(m, a2, rd8(m, a0 + 5u));
        a2 = rd32(m, r->a[7]);
        r->a[7] += 4u;
        dur = (int16_t)(int8_t)rd8(m, a0 + 6u);
        if (dur >= 0) {
            if (dur == 0) {
                dur = 1;
            }
            dur = (int16_t)(dur * 0x3C);
        }
        wr16(m, a2, (uint16_t)dur);
        break;
    }
    case 0x00096EBCu: {
        /* 0x096EBC (not run in this copy, not counted here: validated in another file) */
        uint16_t cnt = (uint16_t)rd8(m, a0);
        a0 += 1u;
        for (;;) {
            if (cnt == 0u) {
                break;
            }
            cnt -= 1u;
            wr8(m, a1 + (uint32_t)(int32_t)(int16_t)d1_w, rd8(m, a0));
            a0 += 1u;
            d1_w = (uint16_t)((d1_w + 1u) & 0x03FFu);
        }
        break;
    }
    default:
        /* 0x096ED2 (not run in this copy, not counted here: validated in another file) */
        break;
    }
    r->a[7] += 4u;

    d1_w = (uint16_t)(d1_w + d1_w);                                /* 0x096D60 add.w d1,d1 */
    wr16(m, a1 + 0x0480u, d1_w);                                   /* 0x096D62 move.w d1,$480(a1) */

done:
    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x096D66 movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[7] = sp + 4u;                                             /* 0x096D6A rts */
    return 0;
}

/* ROM 0x005B2A: look up recovery sound ID in table 0x005B52[A2+0x56] and play via 0x096D0A if >= 0. */
static void sKk_005B2A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a0 = 0x00005B52u;                                     /* 0x005B2A lea.l $5b52(pc),a0 */
    int16_t idx = (int16_t)rd16(m, a2 + 0x56u);                    /* 0x005B2E move.w $56(a2),d0 */
    uint16_t d0w = (uint16_t)(idx + idx);                          /* 0x005B32 add.w d0,d0 */
    uint16_t d1w;

    r->a[0] = a0;
    d0w = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d0w);           /* 0x005B34 move.w (a0,d0.w),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if ((int16_t)d0w < 0) {                                        /* 0x005B38 bmi.b $5b50 */
        r->a[7] += 4u;                                             /* 0x005B50 rts */
        return;
    }

    d1w = (uint16_t)(rd16(m, a2 + 0x14u) - 6u);                    /* 0x005B3A..0x005B3E move.w $14(a2),d1 ; subq.w #$6,d1 */
    r->d[1] = set_word(r->d[1], d1w);
    if (d1w != 0u) {                                               /* 0x005B40 beq.b $5b46 */
        d0w = (uint16_t)(d0w + 0x00F0u);                           /* 0x005B42 addi.w #$f0,d0 */
        r->d[0] = set_word(r->d[0], d0w);
    }
    push_word(m, r, d0w);                                          /* 0x005B46 move.w d0,-(a7) */
    push_long(m, r, 0x00005B4Eu);                                  /* 0x005B48 jsr $96d0a.l */
    sKk_096D0A(m, r);
    r->a[7] += 2u;                                                 /* 0x005B4E addq.l #$2,a7 */
    r->a[7] += 4u;                                                 /* 0x005B50 rts */
}

/* ROM 0x005A76: enter recovery animation state 8 on fighter A2 (caller sets D7) and exit via jmp ($78(A2)). */
static int sKk_005A76(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    wr16(m, a2 + 0x5Au, 0x0008u);                                  /* 0x005A76 move.w #$8,$5a(a2) */
    push_long(m, r, 0x00005A80u);                                  /* 0x005A7C jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x00005A84u);                                  /* 0x005A80 jsr $5b2a(pc) */
    sKk_005B2A(m, r);

    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x86u));          /* 0x005A84..0x005A90 bclr #1/#2/#7,$3(a2) */
    wr32(m, a2 + 8u, 0u);                                          /* 0x005A96 clr.l $8(a2) */
    wr32(m, a2 + 0x34u, 0u);                                       /* 0x005A9A clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x005A9E clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x005AA2 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x005AA6 clr.l $40(a2) */
    wr16(m, a2 + 0x96u, 0u);                                       /* 0x005AAA clr.w $96(a2) */
    wr16(m, a2 + 0x98u, 0u);                                       /* 0x005AAE clr.w $98(a2) */
    wr16(m, a2 + 0x9Cu, 0u);                                       /* 0x005AB2 clr.w $9c(a2) */
    wr16(m, a2 + 0xA0u, 0u);                                       /* 0x005AB6 clr.w $a0(a2) */
    wr16(m, a2 + 0xA2u, 0u);                                       /* 0x005ABA clr.w $a2(a2) */
    wr16(m, a2 + 0xA4u, 0u);                                       /* 0x005ABE clr.w $a4(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x005AC2 clr.w $62(a2) */
    wr16(m, a2 + 0x58u, 0u);                                       /* 0x005AC6 clr.w $58(a2) */
    wr16(m, a2 + 0x5Cu, 0u);                                       /* 0x005ACA clr.w $5c(a2) */
    wr16(m, a2 + 0x1Cu, rd16(m, a2 + 0xBCu));                      /* 0x005ACE move.w $bc(a2),$1c(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                      /* 0x005AD4 move.w $20(a2),$1e(a2) */
    wr16(m, a2 + 0xA8u, 0u);                                       /* 0x005ADA clr.w $a8(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                  /* 0x005ADE move.w #$a,$10(a2) */

    if (rd16(m, a2 + 0x5Eu) != 0u) {                               /* 0x005AE4..0x005AE8 tst.w $5e(a2) ; beq.b $5b06 */
        wr8(m, a2, (uint8_t)(rd8(m, a2) & ~0x80u));                /* 0x005AF6 bclr.b #$7,$0(a2) */
        wr16(m, a2 + 0x5Eu, 0u);                                   /* 0x005AFC clr.w $5e(a2) */
        r->a[0] = rd32(m, a2 + 0x78u);                             /* 0x005B00 movea.l $78(a2),a0 */
        { r->pc = r->a[0]; return 0; }                          /* 0x005B04 jmp (a0) (stack untouched) */
    }

    wr8(m, a2 + 0x67u, (uint8_t)(rd8(m, a2 + 0x67u) | 0x0Fu));     /* 0x005B06 ori.b #$f, $67(a2) */
    push_long(m, r, 0x00005B10u);                                  /* 0x005B0C jsr $66de(pc) */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                              /* yielded: the task resumes at 0x005B10 */
    r->pc = 0x005B10u;
    return Kk_005A74(m, r);                                        /* its entry 0x005B10 */
}

/* ROM 0x01243C: initialize fighter air attack state 0x47 and check AI/input cancel (D0=0) or anim end (D0=-1). */
static int sKk_01243C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) | 0x04u));           /* 0x01243C bset.b #$2,$3(a2) */
    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x02u));          /* 0x012442 bclr.b #$1,$3(a2) */
    wr32(m, a2 + 0x34u, 0u);                                       /* 0x012448 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x01244C clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x012450 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x012454 clr.l $40(a2) */
    wr16(m, a2 + 0x96u, 0u);                                       /* 0x012458 clr.w $96(a2) */
    wr16(m, a2 + 0x98u, 0u);                                       /* 0x01245C clr.w $98(a2) */
    wr16(m, a2 + 0x9Cu, 0u);                                       /* 0x012460 clr.w $9c(a2) */
    wr16(m, a2 + 0xA0u, 0u);                                       /* 0x012464 clr.w $a0(a2) */
    wr16(m, a2 + 0xA2u, 0u);                                       /* 0x012468 clr.w $a2(a2) */
    wr16(m, a2 + 0xA4u, 0u);                                       /* 0x01246C clr.w $a4(a2) */
    wr16(m, a2 + 0x5Au, 0x0047u);                                  /* 0x012470 move.w #$47,$5a(a2) */

    push_long(m, r, 0x0001247Au);                                  /* 0x012476 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    wr16(m, a2 + 0x62u, 0u);                                       /* 0x01247A clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                  /* 0x01247E move.w #$a,$10(a2) */
    push_long(m, r, 0x00012488u);                                  /* 0x012484 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    for (;;) {
        wr8(m, a2, (uint8_t)(rd8(m, a2) & ~0x80u));                /* 0x012488 bclr.b #$7,$0(a2) */
        push_long(m, r, 0x00012492u);                              /* 0x01248E jsr $6a32.w */
        if (Kk_006A32(m, r) < 0) {
            return -1;
        }
        wr8(m, a2, (uint8_t)(rd8(m, a2) | 0x80u));                 /* 0x012492 bset.b #$7,$0(a2) */

        if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                     /* 0x012498..0x01249E btst.b #$5,$1(a2) ; beq.b $124b0 */
            wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));  /* 0x0124A0 bclr.b #$5,$1(a2) */
            wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x04u));  /* 0x0124A6 bclr.b #$2,$3(a2) */
            r->d[0] = 0u;                                          /* 0x0124AC moveq #$0,d0 */
            r->a[7] += 4u;                                         /* 0x0124AE rts */
            return 0;
        }

        if (rd16(m, a2 + 0x5Eu) != 0u) {                           /* 0x0124B0..0x0124B4 tst.w $5e(a2) ; beq.b $124c4 */
            wr8(m, a2, (uint8_t)(rd8(m, a2) & ~0x80u));            /* 0x0124B6 bclr.b #$7,$0(a2) */
            wr16(m, a2 + 0x5Eu, 0u);                               /* 0x0124BC clr.w $5e(a2) */
            r->d[0] = 0xFFFFFFFFu;                                 /* 0x0124C0 moveq #$ff,d0 */
            r->a[7] += 4u;                                         /* 0x0124C2 rts */
            return 0;
        }

        /* 0x0124C4 */
        wr8(m, a2 + 0x67u, (uint8_t)(rd8(m, a2 + 0x67u) | 0x0Fu));
        push_long(m, r, 0x000124CEu);
        r->pc = 0x0066DEu;
        if (Kk_0066DE(m, r) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;                          /* yielded */
    }
}

/* ROM 0x0058CC: run backward jump / air-fall state 7 or land to recovery 0x005A70. */
static int sKk_0058CC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    int32_t d0l;

    if ((rd8(m, a2) & 0x80u) == 0u) {                              /* 0x0058CC..0x0058D2 btst.b #$7,$0(a2) ; bne.b $5922 */
        wr16(m, a2 + 0x5Au, 7u);                                   /* 0x0058D4 move.w #$7,$5a(a2) */
        d0l = -(int32_t)rd32(m, a2 + 0x48u);                       /* 0x0058DA..0x0058DE move.l $48(a2),d0 ; neg.l d0 */
        if ((rd8(m, a2 + 0x0Cu) & 1u) != 0u) {                     /* 0x0058E0..0x0058E6 btst.b #$0,$c(a2) ; beq.b $58ea */
            d0l = -d0l;                                            /* 0x0058E8 neg.l d0 */
        }
        r->d[0] = (uint32_t)d0l;
        wr32(m, a2 + 0x34u, (uint32_t)d0l);                        /* 0x0058EA move.l d0,$34(a2) */
        push_long(m, r, 0x000058F2u);                              /* 0x0058EE jsr $66d0(pc) */
        if (Kk_0066D0(m, r) < 0) {
            return -1;
        }
        wr8(m, a2 + 3u, (uint8_t)((rd8(m, a2 + 3u) & ~0x02u) | 0x04u)); /* 0x0058F2..0x0058F8 */
        wr32(m, a2 + 0x38u, 0u);                                   /* 0x0058FE clr.l $38(a2) */
        wr32(m, a2 + 0x3Cu, rd32(m, a2 + 0x4Cu));                  /* 0x005902 move.l $4c(a2),$3c(a2) */
        wr32(m, a2 + 0x40u, rd32(m, a2 + 0x50u));                  /* 0x005908 move.l $50(a2),$40(a2) */
        wr16(m, a2 + 0x10u, 0x000Au);                              /* 0x00590E move.w #$a,$10(a2) */
        wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                  /* 0x005914 move.w $20(a2),$1e(a2) */
        wr16(m, a2 + 0xA8u, 0x0030u);                              /* 0x00591A move.w #$30,$a8(a2) */
    } else if ((int32_t)rd32(m, a2 + 8u) <= 0) {                   /* 0x005922..0x005926 tst.l $8(a2) ; bgt.b $5930 */
        wr32(m, a2 + 8u, 0u);                                      /* 0x005928 clr.l $8(a2) */
        r->d[7] = 0u;                                              /* 0x00592C bra.w $5a70 -> moveq #$0,d7 */
        return sKk_005A76(m, r);
    }

    wr16(m, a2 + 0x62u, rd16(m, a2 + 0xA2u));                      /* 0x005930 move.w $a2(a2),$62(a2) */
    push_long(m, r, 0x0000593Au);                                  /* 0x005936 jsr $66de(pc) */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* yielded */
    wr16(m, a2 + 0xA2u, rd16(m, a2 + 0x62u));                      /* 0x00593A move.w $62(a2),$a2(a2) */
    r->a[0] = rd32(m, a2 + 0x78u);                                 /* 0x005940 movea.l $78(a2),a0 */
    { r->pc = r->a[0]; return 0; }                              /* 0x005944 jmp (a0) (stack untouched) */
}

/* ROM 0x005960: run forward jump state 6 / air-turn tick, exiting via 0x005A0C or landing to 0x005A70. */
static int sKk_005960(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if ((rd8(m, a2 + 3u) & 2u) == 0u) {                            /* 0x005960..0x005966 btst.b #$1,$3(a2) ; bne.w $59e4 */
        /* 0x00596A (not counted: impossible, bit 1 of $3(a2) was just tested or set) */
        return -1;
    }

    if ((int32_t)rd32(m, a2 + 8u) <= 0) {                          /* 0x0059E4..0x0059E8 tst.l $8(a2) ; bgt.b $59f8 */
        /* 0x0059EA (not run in this copy, not counted here: validated in another file) */
        wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x02u));
        wr32(m, a2 + 8u, 0u);
        r->d[7] = 0u;
        return sKk_005A76(m, r);
    }

    wr16(m, a2 + 0x62u, rd16(m, a2 + 0xA2u));                      /* 0x0059F8 move.w $a2(a2),$62(a2) */
    push_long(m, r, 0x00005A02u);                                  /* 0x0059FE jsr $66de(pc) */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* yielded */
    wr16(m, a2 + 0xA2u, rd16(m, a2 + 0x62u));                      /* 0x005A02 move.w $62(a2),$a2(a2) */
    r->a[0] = rd32(m, a2 + 0x78u);                                 /* 0x005A08 movea.l $78(a2),a0 */
    { r->pc = r->a[0]; return 0; }                              /* 0x005A0C jmp (a0) (stack untouched) */
}

int Kk_01252C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    int32_t d0l;

    if (r->pc == 0x012538u) goto L_012538;                           /* back from the call, which yielded */
    if ((rd8(m, a2) & 0x80u) == 0u) {                              /* 0x01252C..0x012532 btst.b #$7,$0(a2) ; bne.b $12544 */
        push_long(m, r, 0x00012538u);                              /* 0x012534 jsr $1243c(pc) */
        if (sKk_01243C(m, r) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;                          /* yielded inside */
L_012538:
        if ((int16_t)(uint16_t)r->d[0] >= 0) {                     /* 0x012538..0x01253A tst.w d0 ; bpl.w $12384 */
            { r->pc = 0x012384u; return 0; }                                              /* exits to 0x012384 (stack untouched) */
        }
        wr16(m, a2 + 0x58u, 6u);                                   /* 0x01253E move.w #$6,$58(a2) */
    }

    if ((int16_t)rd16(m, a2 + 8u) <= 0x0048) {                     /* 0x012544..0x01254A cmpi.w #$48,$8(a2) ; ble.b $12568 */
        return sKk_0058CC(m, r);                                   /* 0x012568 jmp $58cc.w */
    }

    {
        uint8_t d0b = (uint8_t)(rd8(m, a2 + 1u) & 3u);             /* 0x01254C..0x012550 move.b $1(a2),d0 ; andi.b #$3,d0 */
        uint8_t d1b;
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        if (d0b == 0u) {                                           /* 0x012554 beq.b $12568 */
            return sKk_0058CC(m, r);
        }
        d1b = (uint8_t)(((int8_t)(uint8_t)(~rd8(m, a2 + 0x67u)) >> 2) & 3); /* 0x012556..0x01255E */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
        if (d1b == 0u) {                                           /* 0x012562 beq.b $12568 */
            return sKk_0058CC(m, r);
        }
        d1b &= d0b;                                                /* 0x012564 and.b d0,d1 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
        if (d1b == 0u) {                                           /* 0x012566 bne.b $12572 */
            return sKk_0058CC(m, r);
        }
    }

    if ((rd8(m, a2 + 3u) & 2u) != 0u) {                            /* 0x012572..0x012578 btst.b #$1,$3(a2) ; bne.b $125ec */
        return sKk_005960(m, r);                                   /* 0x0125EC jmp $5960.w */
    }

    wr16(m, a2 + 0x58u, 0x0048u);                                  /* 0x01257A move.w #$48,$58(a2) */
    wr16(m, a2 + 0x5Au, 0x0063u);                                  /* 0x012580 move.w #$63,$5a(a2) */
    push_long(m, r, 0x0001258Au);                                  /* 0x012586 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    wr32(m, a2 + 0x34u, 0u);                                       /* 0x01258A clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x01258E clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x012592 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x012596 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x01259A clr.w $62(a2) */

    while (rd8(m, r->a[4] + 6u) == 0u) {                           /* 0x01259E..0x0125A2 tst.b $6(a4) ; bne.b $125aa */
        /* 0x0125A4 (not run in this copy, not counted here: validated in another file) */
        push_long(m, r, 0x000125A8u);
        r->pc = 0x0066DEu;
        if (Kk_0066DE(m, r) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;                          /* yielded */
    }

    wr16(m, a2 + 0xA2u, 0u);                                       /* 0x0125AA clr.w $a2(a2) */
    d0l = (int32_t)rd32(m, a2 + 0x48u);                            /* 0x0125AE move.l $48(a2),d0 */
    if ((rd8(m, a2 + 0x0Cu) & 1u) != 0u) {                         /* 0x0125B2..0x0125B8 btst.b #$0,$c(a2) ; beq.b $125bc */
        d0l = -d0l;                                                /* 0x0125BA neg.l d0 */
    }
    r->d[0] = (uint32_t)d0l;
    wr32(m, a2 + 0x34u, (uint32_t)d0l);                            /* 0x0125BC move.l d0,$34(a2) */
    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) | 0x02u));           /* 0x0125C0 bset.b #$1,$3(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x0125C6 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, rd32(m, a2 + 0x4Cu));                      /* 0x0125CA move.l $4c(a2),$3c(a2) */
    wr16(m, a2 + 0x3Cu, (uint16_t)(rd16(m, a2 + 0x3Cu) - 1u));     /* 0x0125D0 subq.w #$1,$3c(a2) */
    wr32(m, a2 + 0x40u, rd32(m, a2 + 0x50u));                      /* 0x0125D4 move.l $50(a2),$40(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                  /* 0x0125DA move.w #$a,$10(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                      /* 0x0125E0 move.w $20(a2),$1e(a2) */
    wr16(m, a2 + 0xA8u, 0x0030u);                                  /* 0x0125E6 move.w #$30,$a8(a2) */
    return sKk_005960(m, r);                                       /* 0x0125EC jmp $5960.w */
}
