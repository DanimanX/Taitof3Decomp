/* ROM 0x01B4A4: start fighter move 0x5C (vel 0x60000/-0x2000, lookup script A4, face target, SFX 0x47, optional SFX 0x96D0A, advance 0x0066DE until yield at 0x000A86). */
#include "kk_auto.h"

/* 0x03C558 keeps D0 as a long; Kk_0066DE's static copy truncates it to a word, so redo the high
 * halves of the hitbox entries and of D0 (same fix as kk_01113E). hi = D0's high word before. */
static void s_fix_03c558(const f3mem_t *m, f3regs_t *r, uint32_t hi)
{
    uint32_t a2 = r->a[2], hb, e, n, i;
    if (rd8(m, a2) & 0x04u) return;                                /* 0x0068DE: not called */
    hb = rd32(m, r->a[4] + 8u);
    if (hb == 0u) return;                                          /* 0x03C56C */
    if (!(rd8(m, a2 + 0x0Cu) & 0x01u)) {                           /* 0x03C5A8..0x03C5BC */
        n = (uint32_t)rd16(m, hb) + 1u;
        e = rd32(m, r->a[5] + 0x40F8u) - n * 8u;
        for (i = 0; i < n; i++) {
            uint16_t x = (uint16_t)(rd16(m, a2 + 4u) - rd16(m, hb + 2u + i * 8u) - rd16(m, hb + 4u + i * 8u));
            wr16(m, e + i * 8u, x);
            hi = (uint32_t)x << 16;
        }
    }
    r->d[0] = hi | (r->d[0] & 0xFFFFu);
}

/* ROM 0x096C5C: copy a length-prefixed packet from A5+0x76A2 into DPRAM ring A1+D1.w. */
static void s_096c5c(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc,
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
static int s_096d0a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp;
    int16_t arg_id;
    uint32_t a1, a0, a2;
    uint16_t d1_w, disp;
    uint8_t kind;

    if ((rd8(m, a5 + 0x1398u) & 0x80u) == 0u &&                    /* 0x096D0A..0x096D0E tst.b $1398(a5) ; bmi.b $96d1a */
        (rd8(m, a5 + 0x3156u) & 0x40u) == 0u) {                    /* 0x096D10..0x096D16 btst.b #$6, $3156(a5) ; bne.b $96d1a */
        r->a[7] += 4u;                                             /* 0x096D18 rts */
        return 0;
    }
    if (rd8(m, a5 + 0x13C6u) != 0u) {                              /* 0x096D1A..0x096D1E tst.b $13c6(a5) ; beq.b $96d22 */
        r->a[7] += 4u;                                             /* 0x096D20 rts */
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
                s_096c5c(m, r, 0x00096E6Au, a1, &d1_w);
            }
        }
        a2 = a5 + 0x76A2u;
        wr16(m, a2, 0x068Du);
        wr8(m, a2 + 2u, rd8(m, a0));
        wr8(m, a2 + 3u, rd8(m, a0 + 2u));
        wr8(m, a2 + 4u, rd8(m, a0 + 3u));
        wr8(m, a2 + 5u, rd8(m, a0 + 4u));
        s_096c5c(m, r, 0x00096E84u, a1, &d1_w);

        a2 = a5 + 0x76A2u;
        wr16(m, a2, 0x068Eu);
        wr8(m, a2 + 2u, rd8(m, a0));
        wr8(m, a2 + 3u, rd8(m, a0 + 2u));
        wr8(m, a2 + 4u, rd8(m, a0 + 5u));
        wr8(m, a2 + 5u, rd8(m, a0 + 1u));
        s_096c5c(m, r, 0x00096E9Eu, a1, &d1_w);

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
    default:
        r->a[7] += 4u;
        return -1;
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

int Kk_01B4A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t sp, hi;

    wr16(m, a2 + 0x5Au, 0x005Cu);                                  /* 0x01B4A4 move.w #$5c, $5a(a2) */
    wr32(m, a2 + 0x34u, 0x00060000u);                              /* 0x01B4AA move.l #$60000, $34(a2) */

    push_long(m, r, 0x0001B4B6u);                                  /* 0x01B4B2 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;

    push_long(m, r, 0x0001B4BAu);                                  /* 0x01B4B6 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;

    push_long(m, r, r->d[0]);                                      /* 0x01B4BA movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x0047u);                          /* 0x01B4BE move.w #$47, d0 */
    push_long(m, r, 0x0001B4C8u);                                  /* 0x01B4C2 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x01B4C8 movem.l (a7)+, d0 */
    r->a[7] += 4u;

    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & ~0x04u));    /* 0x01B4CC bclr.b #$2, $3(a2) */
    wr16(m, a2 + 0x5Cu, 0x000Eu);                                  /* 0x01B4D2 move.w #$e, $5c(a2) */
    wr32(m, a2 + 0x38u, 0xFFFFE000u);                              /* 0x01B4D8 move.l #$ffffe000, $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x01B4E0 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x01B4E4 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x01B4E8 clr.w $62(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                       /* 0x01B4EC clr.w $9a(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x01B4F0 move.w #$b, $10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                       /* 0x01B4F6 clr.w $54(a2) */
    wr16(m, a2 + 0x6Au, 0x00A3u);                                  /* 0x01B4FA move.w #$a3, $6a(a2) */
    r->d[7] = 0u;                                                  /* 0x01B500 moveq #$0, d7 */

    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) {                      /* 0x01B502..0x01B508 btst.b #$0, $c(a2) ; beq.b $1b512 */
        wr32(m, a2 + 0x34u, (uint32_t)(-(int32_t)rd32(m, a2 + 0x34u))); /* 0x01B50A neg.l $34(a2) */
        wr32(m, a2 + 0x38u, (uint32_t)(-(int32_t)rd32(m, a2 + 0x38u))); /* 0x01B50E neg.l $38(a2) */
    }

    if (rd16(m, a2 + 0x5Eu) != 0u) {                               /* 0x01B512..0x01B516 tst.w $5e(a2) ; bne.b $1b58c (no capture reaches it yet) */
        wr16(m, a2 + 0x5Eu, 0u);                                   /* 0x01B58C */
        wr16(m, a2 + 0x5Cu, 0u);                                   /* 0x01B590 */
        r->pc = 0x0001A0EAu;                                       /* 0x01B594 bra.w $1a0ea */
        return 0;
    }

    if (rd32(m, a2 + 0x38u) != 0u && rd32(m, a2 + 0x34u) == 0u) {  /* 0x01B518..0x01B524 */
        wr32(m, a2 + 0x38u, 0u);
    }

    if (rd8(m, r->a[4] + 0x06u) == 1u) {                           /* 0x01B528..0x01B52E cmpi.b #$1, $6(a4) ; bne.b $1b552 */
        if ((rd8(m, a2 + 0x03u) & 0x08u) == 0u) {                  /* 0x01B530..0x01B536 btst.b #$3, $3(a2) ; bne.b $1b558 */
            push_long(m, r, r->d[0]);                              /* 0x01B538 movem.l d0, -(a7) */
            r->d[0] = set_word(r->d[0], 0x009Fu);                  /* 0x01B53C move.w #$9f, d0 */
            push_long(m, r, 0x0001B546u);                          /* 0x01B540 jsr $7c16.l */
            if (Kk_007C16(m, r) < 0) return -1;
            r->d[0] = rd32(m, r->a[7]);                            /* 0x01B546 movem.l (a7)+, d0 */
            r->a[7] += 4u;
            wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) | 0x08u)); /* 0x01B54A bset.b #$3, $3(a2) */
        }
    } else {
        wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & ~0x08u)); /* 0x01B552 bclr.b #$3, $3(a2) */
    }

    if (rd8(m, r->a[4] + 0x06u) != 2u) {                           /* 0x01B558..0x01B55E cmpi.b #$2, $6(a4) ; beq.b $1b586 */
        uint16_t d0w = rd16(m, a2 + 0x62u);                        /* 0x01B560 move.w $62(a2), d0 */
        d0w &= 0x0007u;                                            /* 0x01B564 andi.w #$7, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == 0u) {                                           /* 0x01B568 bne.b $1b586 */
            d0w = (uint16_t)(0x0096u + (uint16_t)r->d[7]);         /* 0x01B56A..0x01B56E move.w #$96, d0 ; add.w d7, d0 */
            if (rd16(m, a2 + 0x14u) != 6u) {                       /* 0x01B570..0x01B576 cmpi.w #$6, $14(a2) ; beq.b $1b57c */
                d0w = (uint16_t)(d0w + 0x00F0u);                   /* 0x01B578 addi.w #$f0, d0 */
            }
            r->d[0] = set_word(r->d[0], d0w);
            push_word(m, r, d0w);                                  /* 0x01B57C move.w d0, -(a7) */
            push_long(m, r, 0x0001B584u);                          /* 0x01B57E jsr $96d0a.l */
            if (s_096d0a(m, r) < 0) return -1;
            r->a[7] += 2u;                                         /* 0x01B584 addq.l #$2, a7 */
        }
    }

    sp = r->a[7];
    hi = r->d[0] & 0xFFFF0000u;
    push_long(m, r, 0x0001B58Au);                                  /* 0x01B586 jsr $66de.w */
    if (Kk_0066DE(m, r) < 0) {
        if (r->a[7] != sp - 4u) return -1;
        s_fix_03c558(m, r, hi);
        push_word(m, r, 1u);                                       /* 0x006902 move.w #$1, -(a7) */
        push_long(m, r, 0x0000690Au);                              /* 0x006906 jsr $a86.w */
        r->pc = 0x000A86u;
        return 0;
    }

    /* 0x01B512..0x01B594 (post-yield loop; no capture reaches it yet, not counted) */
    return -1;
}
