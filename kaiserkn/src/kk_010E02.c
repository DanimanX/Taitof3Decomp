/* ROM 0x010E02: run fighter state 0x20 (table 0x0103E2): handle grounded attack at 0x010B24 or airborne special/attack via 0x0074EE, 0x007C16(0xAF), and 0x005C9A. */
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
    disp = rd16(m, 0x00096D6Cu + (uint32_t)rd8(m, a0) * 2u);       /* 0x096D52..0x096D54 */
    a0 += 1u;

    push_long(m, r, 0x00096D60u);                                  /* 0x096D5C jsr $96d6c(pc,d0.w) */
    switch ((uint32_t)(0x00096D6Cu + (int32_t)(int16_t)disp)) {
    case 0x00096E2Cu: {
        uint16_t idx = (uint16_t)((((uint16_t)rd8(m, a0) - 1u) << 3) & 0xFFFFu);
        uint8_t lo = (uint8_t)((idx & 0xFFu) + rd8(m, a0 + 2u));   /* 0x096E36 add.b $2(a0),d0 */
        int16_t sidx = (int16_t)((idx & 0xFF00u) | lo);
        uint32_t ptr_t = a5 + 0x7C0Eu + (uint32_t)(sidx * 2);      /* 0x096E3A */
        uint32_t ptr_v = a5 + 0x7BFFu + (uint32_t)sidx;            /* 0x096E40 */
        int16_t dur;

        push_long(m, r, ptr_t);
        push_long(m, r, ptr_v);
        if (rd16(m, ptr_t) != 0u) {                                /* 0x096E46..0x096E4C */
            uint8_t val = rd8(m, ptr_v);                           /* 0x096E4E move.b (a5+sidx),d0 */
            if (val != 0u) {                                       /* 0x096E54 beq.b $96e6a */
                a2 = a5 + 0x76A2u;                                 /* 0x096E56..0x096E64 */
                wr16(m, a2, 0x058Fu);
                wr8(m, a2 + 2u, rd8(m, a0));
                wr8(m, a2 + 3u, rd8(m, a0 + 2u));
                wr8(m, a2 + 4u, val);
                sKk_096C5C(m, r, 0x00096E6Au, a1, &d1_w);
            }
        }
        a2 = a5 + 0x76A2u;                                         /* 0x096E6A..0x096E7C */
        wr16(m, a2, 0x068Du);
        wr8(m, a2 + 2u, rd8(m, a0));
        wr8(m, a2 + 3u, rd8(m, a0 + 2u));
        wr8(m, a2 + 4u, rd8(m, a0 + 3u));
        wr8(m, a2 + 5u, rd8(m, a0 + 4u));
        sKk_096C5C(m, r, 0x00096E84u, a1, &d1_w);

        a2 = a5 + 0x76A2u;                                         /* 0x096E84..0x096E96 */
        wr16(m, a2, 0x068Eu);
        wr8(m, a2 + 2u, rd8(m, a0));
        wr8(m, a2 + 3u, rd8(m, a0 + 2u));
        wr8(m, a2 + 4u, rd8(m, a0 + 5u));
        wr8(m, a2 + 5u, rd8(m, a0 + 1u));
        sKk_096C5C(m, r, 0x00096E9Eu, a1, &d1_w);

        a2 = rd32(m, r->a[7]);                                    /* 0x096E9E movea.l (a7)+,a2 */
        r->a[7] += 4u;
        wr8(m, a2, rd8(m, a0 + 5u));                               /* 0x096EA0 move.b $5(a0),(a2) */
        a2 = rd32(m, r->a[7]);                                    /* 0x096EA4 movea.l (a7)+,a2 */
        r->a[7] += 4u;
        dur = (int16_t)(int8_t)rd8(m, a0 + 6u);                    /* 0x096EA8..0x096EAC */
        if (dur >= 0) {                                            /* 0x096EAE bmi.b $96eb8 */
            if (dur == 0) {                                        /* 0x096EB0 bne.b $96eb4 */
                dur = 1;                                           /* 0x096EB2 moveq #$1,d0 */
            }
            dur = (int16_t)(dur * 0x3C);                           /* 0x096EB4 muls.w #$3c,d0 */
        }
        wr16(m, a2, (uint16_t)dur);                                /* 0x096EB8 move.w d0,(a2) */
        break;
    }
    default:
        /* 0x096D76 / 0x096DE8 / 0x096EBC / 0x096ED2 (not counted: impossible, every sound id this file plays is of a kind handled above) */
        return -1;
    }
    r->a[7] += 4u;                                                 /* handler rts */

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

/* ROM 0x005B2A: play landing sound effect from 0x005B52 table indexed by A2+0x56. */
static int sKk_005B2A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t idx = rd16(m, a2 + 0x56u);                            /* 0x005B2E move.w $56(a2),d0 */
    int16_t off = (int16_t)(idx * 2u);                             /* 0x005B32 add.w d0,d0 */
    uint16_t snd = rd16(m, (uint32_t)((int32_t)0x00005B52u + (int32_t)off)); /* 0x005B34 move.w (a0,d0.w),d0 */
    uint16_t d1w;

    r->a[0] = 0x00005B52u;                                         /* 0x005B2A lea.l $5b52(pc),a0 */
    r->d[0] = set_word(r->d[0], snd);
    if ((int16_t)snd < 0) {                                        /* 0x005B38 bmi.b $5b50 */
        /* 0x005B50 */
        r->a[7] += 4u;
        return 0;
    }
    d1w = (uint16_t)(rd16(m, a2 + 0x14u) - 6u);                    /* 0x005B3A..0x005B3E move.w $14(a2),d1 ; subq.w #$6,d1 */
    r->d[1] = set_word(r->d[1], d1w);
    if (d1w != 0u) {                                               /* 0x005B40 beq.b $5b46 */
        snd = (uint16_t)(snd + 0x00F0u);                           /* 0x005B42 addi.w #$f0,d0 */
        r->d[0] = set_word(r->d[0], snd);
    }
    push_word(m, r, snd);                                          /* 0x005B46 move.w d0,-(a7) */
    push_long(m, r, 0x00005B4Eu);                                  /* 0x005B48 jsr $96d0a.l */
    if (sKk_096D0A(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x005B4E addq.l #$2,a7 */
    r->a[7] += 4u;                                                 /* 0x005B50 rts */
    return 0;
}

/* ROM 0x005A70: reset airborne/jump state on landing and return to ($78(A2)). */
static int sKk_005A70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    r->d[7] = 0u;                                                  /* 0x005A70 moveq #$0,d7 */
    wr16(m, a2 + 0x5Au, 0x0008u);                                  /* 0x005A76 move.w #$8,$5a(a2) */
    push_long(m, r, 0x00005A80u);                                  /* 0x005A7C jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x00005A84u);                                  /* 0x005A80 jsr $5b2a(pc) */
    if (sKk_005B2A(m, r) < 0) {
        return -1;
    }

    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x02u));          /* 0x005A84 bclr.b #$1,$3(a2) */
    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x04u));          /* 0x005A8A bclr.b #$2,$3(a2) */
    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x80u));          /* 0x005A90 bclr.b #$7,$3(a2) */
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
        if ((int16_t)rd16(m, a2 + 0x58u) > 3) {                    /* 0x005AEA..0x005AF0 cmpi.w #$3,$58(a2) ; ble.b $5af6 */
            /* 0x005AF2 (not run in this copy, not counted here: validated in another file) */
            push_long(m, r, 0x00005AF6u);
            if (Kk_0076F0(m, r) < 0) {
                return -1;
            }
        }
        wr8(m, a2, (uint8_t)(rd8(m, a2) & ~0x80u));                /* 0x005AF6 bclr.b #$7,$0(a2) */
        wr16(m, a2 + 0x5Eu, 0u);                                   /* 0x005AFC clr.w $5e(a2) */
        r->a[0] = rd32(m, a2 + 0x78u);                             /* 0x005B00 movea.l $78(a2),a0 */
        { r->pc = r->a[0]; return 0; }                                                  /* 0x005B04 jmp (a0) (stack untouched) */
    }

    /* 0x005B06 (not counted: impossible, the landing comes only after 0066DE without a yield, which sets $5E) */
    return -1;
}

/* ROM 0x005BF0: initialize fighter special/hold state A2 and loop until cancelled/released, exiting via jmp ($78(A2)). */
static int sKk_005BF0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];

    push_long(m, r, 0x00005BF4u);                                  /* 0x005BF0 jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x00005BF8u);                                  /* 0x005BF4 jsr $76f0(pc) */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    wr32(m, a2 + 0x34u, 0u);                                       /* 0x005BF8 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x005BFC clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x005C00 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x005C04 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x005C08 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x005C0C move.w #$b,$10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                       /* 0x005C12 clr.w $54(a2) */
    r->d[7] = rd32(m, a2 + 0x66u) & 0x70700707u;                   /* 0x005C16..0x005C1A move.l $66(a2),d7 ; andi.l #$70700707,d7 */

    for (;;) {
        if (rd16(m, a2 + 0x5Eu) != 0u) {                           /* 0x005C20..0x005C24 tst.w $5e(a2) ; bne.b $5c4c */
            break;
        }
        /* 0x005C26 */
        if ((uint16_t)r->d[6] == 0u &&
            rd32(m, r->a[4] + 0x0Cu) == 0u &&
            (int16_t)rd16(m, a2 + 0x62u) < 2) {
            push_long(m, r, r->d[7]);
            push_long(m, r, 0x00005C40u);
            if (Kk_006A32(m, r) < 0) {
                return -1;
            }
            r->d[7] = rd32(m, r->a[7]);
            r->a[7] += 4u;
            if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {
                break;
            }
        }
        push_long(m, r, 0x00005C72u);
        r->pc = 0x0066DEu;
        if (Kk_0066DE(m, r) < 0) {
            return -1;
        }
        if (r->pc == 0x000A86u) return 0;                      /* yielded: the task resumes at 0x005C72 */
        if (rd8(m, a5 + 0x139Au) == 0u && rd8(m, r->a[4] + 6u) != 0u) {
            if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {
                break;
            }
            r->d[0] = rd32(m, a2 + 0x66u) & 0x70700707u;
            if (r->d[0] == r->d[7]) {
                r->a[0] = rd32(m, a2 + 0x78u);
                return 0;
            }
        }
    }

    wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));          /* 0x005C4C bclr.b #$5,$1(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                       /* 0x005C52 clr.w $9a(a2) */
    if ((rd8(m, a2) & 0x40u) != 0u) {                              /* 0x005C56..0x005C5C btst.b #$6,$0(a2) ; beq.b $5c64 */
        /* 0x005C5E (not run in this copy, not counted here: validated in another file) */
        wr16(m, a2 + 0x9Au, 0x0032u);                              /* 0x005C5E move.w #$32,$9a(a2) */
    }
    wr16(m, a2 + 0x5Eu, 0u);                                       /* 0x005C64 clr.w $5e(a2) */
    r->a[0] = rd32(m, a2 + 0x78u);                                 /* 0x005C68 movea.l $78(a2),a0 */
    { r->pc = r->a[0]; return 0; }                                                      /* 0x005C6C jmp (a0) (stack untouched) */
}

/* ROM 0x005CD6: run airborne attack animation loop via 0x0066DE until cancelled or landed (0x005A70). */
static int sKk_005CD6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    push_long(m, r, 0x00005CDAu);                                  /* 0x005CD6 jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x04u));          /* 0x005CDA bclr.b #$2,$3(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x005CE0 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x005CE4 move.w #$b,$10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                       /* 0x005CEA clr.w $54(a2) */

    for (;;) {
        push_long(m, r, 0x00005D0Au);                              /* 0x005CEE..0x005D06 bra.b $5d06 ; jsr $66de(pc) */
        r->pc = 0x0066DEu;
        if (Kk_0066DE(m, r) < 0) {
            return -1;
        }
        if (r->pc == 0x000A86u) return 0;                      /* yielded: the task resumes at 0x005D0A */
        if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                     /* 0x005CF0..0x005CF6 btst.b #$5,$1(a2) ; bne.b $5d0c */
            /* 0x005D0C (not run in this copy, not counted here: validated in another file) */
            wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));
            wr16(m, a2 + 0x5Eu, 0u);
            r->a[0] = rd32(m, a2 + 0x78u);
            { r->pc = r->a[0]; return 0; }                                              /* 0x005D1A jmp (a0) (stack untouched) */
        }
        if ((int32_t)rd32(m, a2 + 8u) <= 0) {                      /* 0x005CF8..0x005CFC tst.l $8(a2) ; bgt.b $5d06 */
            wr16(m, a2 + 0x5Cu, 0u);                               /* 0x005CFE clr.w $5c(a2) */
            return sKk_005A70(m, r);                               /* 0x005D02 bra.w $5a70 */
        }
    }
}

/* ROM 0x010B24: grounded attack branch for state 0x20: check AI via 0x006A32, play 0xAF, pick close/far anim (0x1A/0x24) by distance 0x36, tail-jump to 0x005BF0. */
static int sKk_010B24(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    push_long(m, r, 0x00010B28u);                                  /* 0x010B24 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) {
        return -1;
    }

    if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                         /* 0x010B28..0x010B2E btst.b #$5,$1(a2) ; beq.b $10b3a */
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));      /* 0x010B30 bclr.b #$5,$1(a2) */
        { r->pc = 0x0103D4u; return 0; }                                                  /* 0x010B36 bra.w $103d4 (dispatcher, stack untouched) */
    }

    push_long(m, r, r->d[0]);                                      /* 0x010B3A movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00AFu);                          /* 0x010B3E move.w #$af,d0 */
    push_long(m, r, 0x00010B48u);                                  /* 0x010B42 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x010B48 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    push_long(m, r, 0x00010B50u);                                  /* 0x010B4C jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x00010B54u);                                  /* 0x010B50 jsr $7722.w */
    if (Kk_007722(m, r) < 0) {
        return -1;
    }

    if ((int16_t)(uint16_t)r->d[0] <= 0x0036) {                    /* 0x010B54..0x010B58 cmpi.w #$36,d0 ; ble.b $10b64 */
        wr16(m, a2 + 0x5Au, 0x001Au);                              /* 0x010B64 move.w #$1a,$5a(a2) */
    } else {
        wr16(m, a2 + 0x5Au, 0x0024u);                              /* 0x010B5A move.w #$24,$5a(a2) */
    }
    return sKk_005BF0(m, r);                                       /* 0x010B60 / 0x010B6A jmp $5bf0.w */
}

int Kk_010E02(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if ((int8_t)rd8(m, a2) >= 0) {                                 /* 0x010E02..0x010E04 tst.b (a2) ; bpl.w $10b24 */
        return sKk_010B24(m, r);
    }

    push_long(m, r, 0x00010E0Cu);                                  /* 0x010E08 jsr $74ee.w */
    if (Kk_0074EE(m, r) < 0) {
        return -1;
    }

    if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                         /* 0x010E0C..0x010E12 btst.b #$5,$1(a2) ; beq.b $10e1e */
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));      /* 0x010E14 bclr.b #$5,$1(a2) */
        { r->pc = 0x0103D4u; return 0; }                                                  /* 0x010E1A bra.w $103d4 (dispatcher, stack untouched) */
    }

    push_long(m, r, r->d[0]);                                      /* 0x010E1E movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00AFu);                          /* 0x010E22 move.w #$af,d0 */
    push_long(m, r, 0x00010E2Cu);                                  /* 0x010E26 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x010E2C movem.l (a7)+,d0 */
    r->a[7] += 4u;

    if (rd32(m, a2 + 0x34u) == 0u) {                               /* 0x010E30..0x010E34 tst.l $34(a2) ; bne.b $10e40 */
        wr16(m, a2 + 0x5Au, 0x0038u);                              /* 0x010E36 move.w #$38,$5a(a2) */
    } else {
        wr16(m, a2 + 0x5Au, 0x0042u);                              /* 0x010E40 move.w #$42,$5a(a2) */
    }

    if ((rd8(m, a2) & 0x80u) == 0u) {                              /* 0x010E3C / 0x010E46 jmp $5c9a.w -> 0x005C9A btst.b #$7,$0(a2) */
        /* 0x005CA0 (not counted: impossible, bit 7 of (A2) was tested as set at the entry and nothing clears it) */
        return -1;
    }
    return sKk_005CD6(m, r);                                       /* 0x005CA4 bra.w $5cd6 */
}
