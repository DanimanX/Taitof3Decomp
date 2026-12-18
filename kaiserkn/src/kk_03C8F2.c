/* ROM 0x03C8F2: resolve fighter hit/guard outcome, apply hit-stop, SFX, spark/damage or guard chip, knockback/hitstun, and spawn hit-freeze task via 0x000C34. */
#include "kk_auto.h"

/* ROM 0x096C5C: copy length-prefixed command packet from A5+0x76A2 into DPRAM ring buffer (A1 + D1.w & 0x3FF). */
static int sKk_096C5C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a2 = r->a[5] + 0x76A2u;
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d0w = (uint16_t)rd8(m, a2);
    a2 += 1u;

    wr8(m, a1 + (int32_t)(int16_t)d1w, (uint8_t)d0w);
    d0w = (uint16_t)(d0w - 1u);
    for (;;) {
        d1w = (uint16_t)((d1w + 1u) & 0x03FFu);
        d0w = (uint16_t)(d0w - 1u);
        if (d0w == 0xFFFFu) {
            break;
        }
        wr8(m, a1 + (int32_t)(int16_t)d1w, rd8(m, a2));
        a2 += 1u;
    }

    r->a[2] = a2;
    r->d[0] = 0x0000FFFFu;
    r->d[1] = set_word(r->d[1], d1w);
    r->a[7] += 4u;
    return 0;
}

static void sKk_queue_pkt2(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc, uint16_t hdr, uint8_t b0)
{
    uint32_t a2 = r->a[5] + 0x76A2u;
    wr16(m, a2 + 0u, hdr);
    wr8(m, a2 + 2u, b0);
    r->a[2] = a2 + 3u;
    push_long(m, r, ret_pc);
    sKk_096C5C(m, r);
}

static void sKk_queue_pkt3(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc, uint16_t hdr, uint8_t b0, uint8_t b1)
{
    uint32_t a2 = r->a[5] + 0x76A2u;
    wr16(m, a2 + 0u, hdr);
    wr8(m, a2 + 2u, b0);
    wr8(m, a2 + 3u, b1);
    r->a[2] = a2 + 4u;
    push_long(m, r, ret_pc);
    sKk_096C5C(m, r);
}

/* ROM 0x096D0A: trigger sound command ID at SP+4 via table A5+0x761C into DPRAM 0xC00000. */
static int sKk_096D0A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int16_t cmd_id;
    uint32_t a0, a1, a2;
    uint16_t d0w, d1w;
    int16_t disp;
    uint32_t target;

    if ((int8_t)rd8(m, a5 + 0x1398u) >= 0 && (rd8(m, a5 + 0x3156u) & 0x40u) == 0u) {
        r->a[7] += 4u;
        return 0;
    }
    if (rd8(m, a5 + 0x13C6u) != 0u) {
        r->a[7] += 4u;
        return 0;
    }

    r->a[7] -= 24u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);
    wr32(m, r->a[7] + 20u, r->a[2]);

    if (rd8(m, a5 + 0x7620u) == 0u) {
        cmd_id = (int16_t)rd16(m, r->a[7] + 0x1Cu);
        r->d[0] = set_word(r->d[0], (uint16_t)cmd_id);
        if (cmd_id >= 0) {
            uint16_t max_id = rd16(m, 0x0010DCB8u);
            r->d[2] = set_word(r->d[2], max_id);
            if (cmd_id <= (int16_t)max_id) {
                a1 = 0x00C00000u;
                r->a[1] = a1;
                d1w = (uint16_t)(rd16(m, a1 + 0x0480u) >> 1);
                r->d[1] = set_word(r->d[1], d1w);
                a0 = rd32(m, a5 + 0x761Cu);
                a0 = rd32(m, a0 + (uint32_t)((int32_t)cmd_id * 4));
                d0w = (uint16_t)rd8(m, a0);
                a0 += 1u;
                r->a[0] = a0;
                disp = (int16_t)rd16(m, 0x00096D6Cu + (uint32_t)d0w * 2u);
                r->d[0] = (uint32_t)(uint16_t)disp;
                target = (uint32_t)(0x00096D6Cu + (int32_t)disp);
                push_long(m, r, 0x00096D60u);

                if (target == 0x00096D76u) {
                    uint8_t b0 = rd8(m, a0);
                    r->d[0] = (uint32_t)b0;
                    if ((int8_t)b0 >= 0) {
                        a2 = a5 + 0x7622u;
                        wr8(m, a2 + (uint32_t)b0, b0);
                        sKk_queue_pkt2(m, r, 0x00096D92u, 0x0381u, b0);
                        sKk_queue_pkt3(m, r, 0x00096DA4u, 0x0486u, b0, rd8(m, a0 + 1u));
                    } else {
                        uint8_t b0m = (uint8_t)(b0 & 0x7Fu);
                        r->d[0] = (uint32_t)b0m;
                        a2 = a5 + 0x7622u;
                        wr8(m, a2 + (uint32_t)b0m, b0);
                        r->d[2] = (r->d[2] & 0xFFFFFF00u) | b0m;
                        sKk_queue_pkt2(m, r, 0x00096DC2u, 0x0381u, b0);
                        sKk_queue_pkt3(m, r, 0x00096DD4u, 0x0486u, b0, rd8(m, a0 + 1u));
                        sKk_queue_pkt3(m, r, 0x00096DE6u, 0x0486u, b0m, rd8(m, a0 + 1u));
                    }
                    r->a[7] += 4u;
                } else if (target == 0x00096DE8u) {
                    uint8_t b0 = rd8(m, a0);
                    uint8_t b0m = (uint8_t)(b0 & 0x7Fu);
                    r->d[0] = (uint32_t)b0m;
                    a2 = a5 + 0x7622u;
                    wr8(m, a2 + (uint32_t)b0m, b0);
                    sKk_queue_pkt2(m, r, 0x00096E06u, 0x0381u, b0);
                    sKk_queue_pkt3(m, r, 0x00096E18u, 0x0486u, b0, rd8(m, a0 + 1u));
                    sKk_queue_pkt3(m, r, 0x00096E2Au, 0x0488u, b0, rd8(m, a0 + 2u));
                    r->a[7] += 4u;
                } else if (target == 0x00096E2Cu) {
                    uint16_t idx = (uint16_t)((uint16_t)(rd8(m, a0) - 1u) << 3);
                    uint32_t timer_addr, cmd_addr;
                    int16_t t0;
                    idx = (idx & 0xFF00u) | (uint8_t)((idx & 0xFFu) + rd8(m, a0 + 2u));
                    r->d[0] = (uint32_t)idx;
                    timer_addr = a5 + 0x7C0Eu + (uint32_t)((int32_t)(int16_t)idx * 2);
                    push_long(m, r, timer_addr);
                    cmd_addr = a5 + 0x7BFFu + (uint32_t)(int32_t)(int16_t)idx;
                    push_long(m, r, cmd_addr);
                    if (rd16(m, timer_addr) != 0u) {
                        uint8_t cmd = rd8(m, cmd_addr);
                        r->d[0] = (r->d[0] & 0xFFFFFF00u) | cmd;
                        if (cmd != 0u) {
                            uint32_t pkt = a5 + 0x76A2u;
                            wr16(m, pkt + 0u, 0x058Fu);
                            wr8(m, pkt + 2u, rd8(m, a0));
                            wr8(m, pkt + 3u, rd8(m, a0 + 2u));
                            wr8(m, pkt + 4u, cmd);
                            r->a[2] = pkt + 5u;
                            push_long(m, r, 0x00096E6Au);
                            sKk_096C5C(m, r);
                        }
                    }
                    {
                        uint32_t pkt = a5 + 0x76A2u;
                        wr16(m, pkt + 0u, 0x068Du);
                        wr8(m, pkt + 2u, rd8(m, a0));
                        wr8(m, pkt + 3u, rd8(m, a0 + 2u));
                        wr8(m, pkt + 4u, rd8(m, a0 + 3u));
                        wr8(m, pkt + 5u, rd8(m, a0 + 4u));
                        r->a[2] = pkt + 6u;
                        push_long(m, r, 0x00096E84u);
                        sKk_096C5C(m, r);
                        wr16(m, pkt + 0u, 0x068Eu);
                        wr8(m, pkt + 2u, rd8(m, a0));
                        wr8(m, pkt + 3u, rd8(m, a0 + 2u));
                        wr8(m, pkt + 4u, rd8(m, a0 + 5u));
                        wr8(m, pkt + 5u, rd8(m, a0 + 1u));
                        r->a[2] = pkt + 6u;
                        push_long(m, r, 0x00096E9Eu);
                        sKk_096C5C(m, r);
                    }
                    a2 = rd32(m, r->a[7]); r->a[7] += 4u;
                    wr8(m, a2, rd8(m, a0 + 5u));
                    a2 = rd32(m, r->a[7]); r->a[7] += 4u;
                    t0 = (int16_t)(int8_t)rd8(m, a0 + 6u);
                    if (t0 >= 0) {
                        if (t0 == 0) t0 = 1;
                        wr16(m, a2, (uint16_t)(t0 * 0x003C));
                    } else {
                        wr16(m, a2, (uint16_t)t0);
                    }
                    r->a[7] += 4u;
                } else {
                    return -1;
                }

                d1w = (uint16_t)((uint16_t)r->d[1] << 1);
                wr16(m, a1 + 0x0480u, d1w);
            }
        }
    }

    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[7] += 24u;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x03CC62: trigger guard sound effect via 0x096D0A. */
static int sKk_03CC62(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a6 = r->a[6];
    uint16_t sfx;

    if ((rd8(m, a3 + 1u) & 0x80u) == 0u) {                         /* 0x03CC62..0x03CC68 */
        uint16_t d0w = (uint16_t)(r->d[7] & 3u);                   /* 0x03CC6A..0x03CC6C */
        r->d[0] = set_word(r->d[0], d0w);
        if ((r->d[4] & (1u << 17)) == 0u) {                        /* 0x03CC70..0x03CC74 */
            r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + 4u)); /* 0x03CC76 addq.w #$4,d4 */
        }
        r->d[1] = set_word(r->d[1], rd16(m, a6 + 0x56u));          /* 0x03CC78 move.w $56(a6),d1 */
        sfx = rd16(m, 0x0003CBDCu + (int32_t)(int16_t)d0w * 2);    /* 0x03CC7C */
        push_word(m, r, sfx);
        push_long(m, r, 0x0003CC88u);                              /* 0x03CC82 jsr $96d0a.l */
    } else {
        sfx = ((r->d[4] & (1u << 17)) != 0u) ? 0x00BBu : 0x01ABu;  /* 0x03CC8C..0x03CCA0 */
        push_word(m, r, sfx);
        push_long(m, r, ((r->d[4] & (1u << 17)) != 0u) ? 0x0003CC9Cu : 0x0003CCAAu);
    }
    if (sKk_096D0A(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x03CC88/9C/AA addq.l #2,a7 */
    r->a[7] += 4u;                                                 /* rts */
    return 0;
}

/* ROM 0x03D410: spawn hit/guard spark entry in A5+0x4488 table. */
static int sKk_03D410(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 + 0x4488u;                                    /* 0x03D410 lea.l $4488(a5),a0 */
    uint32_t a1 = r->a[1];
    uint16_t d0w;
    uint16_t d1w = 7u;                                             /* 0x03D414 moveq #$7,d1 */

    for (;;) {
        uint16_t v = (uint16_t)(rd16(m, a0) - 1u);                 /* 0x03D416 subq.w #$1,(a0) */
        wr16(m, a0, v);
        if ((int16_t)v < 0) {                                      /* 0x03D418 bmi.b $3d424 */
            wr16(m, a0, 7u);                                       /* 0x03D424 move.w #$7,(a0) */
            wr16(m, a0 + 2u, (uint16_t)r->d[2]);                   /* 0x03D428 move.w d2,$2(a0) */
            wr16(m, a0 + 4u, (uint16_t)r->d[3]);                   /* 0x03D42C move.w d3,$4(a0) */
            d0w = (uint16_t)r->d[0];
            a1 = rd32(m, 0x0003D376u + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x03D430 */
            wr16(m, a0 + 6u, rd16(m, a1));                         /* 0x03D436 */
            a1 += 2u;
            wr16(m, a0 + 0x0Cu, rd16(m, a1));                      /* 0x03D43A */
            a1 += 2u;
            r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);           /* 0x03D43E swap d0 */
            wr8(m, a0 + 6u, (uint8_t)(rd8(m, a0 + 6u) ^ (uint8_t)r->d[0])); /* 0x03D440 */
            wr32(m, a0 + 8u, a1);                                  /* 0x03D444 */
            wr8(m, a0 + 0x0Eu, 0u);                                /* 0x03D448 */
            for (;;) {                                             /* 0x03D44C bra.b $3d454 */
                a0 += 0x10u;                                       /* 0x03D454 */
                d1w = (uint16_t)(d1w - 1u);                        /* 0x03D458 */
                if (d1w == 0xFFFFu) {
                    break;
                }
                {
                    uint16_t slot = rd16(m, a0);
                    if ((int16_t)slot >= 0) {
                        wr16(m, a0, (uint16_t)(slot - 1u));
                    }
                }
            }
            break;
        }
        a0 += 0x10u;                                               /* 0x03D41A */
        d1w = (uint16_t)(d1w - 1u);                                /* 0x03D41E */
        if (d1w == 0xFFFFu) {
            break;
        }
    }

    r->a[0] = a0;
    r->a[1] = a1;
    r->d[1] = set_word(r->d[1], d1w);
    r->a[7] += 4u;                                                 /* 0x03D422/0x03D45C rts */
    return 0;
}

/* ROM 0x03CCE6: trigger guard spark entry via 0x03D410. */
static int sKk_03CCE6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t d0;
    uint16_t d0w;

    if ((rd8(m, a3 + 1u) & 0x80u) != 0u) {                         /* 0x03CCE6..0x03CCEC */
        r->a[7] += 4u;
        return 0;
    }
    d0 = (uint32_t)(rd8(m, a3 + 0x0Cu) & 1u);                      /* 0x03CCF0..0x03CCF4 */
    d0 = (d0 << 16) | (d0 >> 16);                                  /* 0x03CCF8 swap d0 */
    d0w = (uint16_t)((r->d[7] & 3u) * 2u);                         /* 0x03CCFA..0x03CD00 */
    if ((rd8(m, a2 + 1u) & 0x40u) != 0u) {                         /* 0x03CD02..0x03CD08 */
        d0w = (uint16_t)(d0w + 1u);                                /* 0x03CD0A addq.w #1,d0 */
    }
    r->d[0] = set_word(d0, d0w);
    return sKk_03D410(m, r);                                       /* 0x03CD0C jmp $3d410.l */
}

/* ROM 0x001FFA: advance secondary RNG word at A5-0x1E40 and return it in D0.w. */
static int sKk_001FFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = rd16(m, a5 - 0x1E40u);
    d0w ^= 0x9630u;
    d0w = (uint16_t)(d0w - 0x6553u);
    d0w = (uint16_t)((d0w << 2) | (d0w >> 14));
    wr16(m, a5 - 0x1E40u, d0w);
    r->d[0] = set_word(r->d[0], d0w);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x03CF60: check if defender A2 can guard the incoming hit (returns D0 = -1 to guard, 0 otherwise). */
static int sKk_03CF60(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t a5 = r->a[5];
    uint32_t d7 = r->d[7];
    uint16_t d0w;
    uint8_t b, d1b;

    if ((rd8(m, a2) & 0x10u) != 0u && (rd8(m, a2 + 1u) & 0x04u) != 0u) { /* 0x03CF60..0x03CF6E */
        r->d[0] = 0xFFFFFFFFu;
        r->a[7] += 4u;
        return 0;
    }
    if ((rd8(m, a2 + 2u) & 0x10u) != 0u) {                         /* 0x03CF70..0x03CF76 */
        r->d[0] = 0u;
        r->a[7] += 4u;
        return 0;
    }
    d0w = rd16(m, a2);                                             /* 0x03CF78 move.w (a2),d0 */
    if ((d7 & (1u << 9)) != 0u) {                                  /* 0x03CF7C..0x03CF82 btst #$9,d7 ; andi.w #$fffb,d0 */
        d0w &= 0xFFFBu;
    }
    d0w &= 0xA004u;                                                /* 0x03CF86 andi.w #$a004,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w != 0u) {                                               /* 0x03CF8A bne.b $3cfc0 */
        r->d[0] = 0u;
        r->a[7] += 4u;
        return 0;
    }

    if ((rd8(m, a5 + 0x3161u) & 0x20u) != 0u) {                    /* 0x03CF8C..0x03CF92 */
        if ((rd8(m, a2 + 0x67u) & 0x10u) == 0u || (rd8(m, a2 + 0x69u) & 0x01u) == 0u) {
            r->d[0] = 0xFFFFFFFFu;
        } else {
            r->d[0] = 0u;
        }
        r->a[7] += 4u;
        return 0;
    }

    if ((int8_t)rd8(m, a3 + 1u) < 0) {                             /* 0x03CFA6..0x03CFAA tst.b $1(a3) ; bpl.b $3cfc4 */
        b = ((rd8(m, a3 + 0x0Cu) & 1u) == 0u) ? 0xFFu : 0x00u;     /* 0x03CFAC..0x03CFB2 btst #0,$c(a3) ; seq d0 */
        b = (uint8_t)(b + 3u);                                     /* 0x03CFB4 addq.b #3,d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
        if ((rd8(m, a2 + 0x67u) & (1u << (b & 7u))) != 0u) {       /* 0x03CFB6..0x03CFBA btst d0,$67(a2) ; bne.b $3cfc0 */
            r->d[0] = 0u;
        } else {
            r->d[0] = 0xFFFFFFFFu;
        }
        r->a[7] += 4u;
        return 0;
    }

    if ((int16_t)(uint16_t)d7 >= 0 && (rd8(m, a3) & 0x80u) != 0u) {/* 0x03CFC4..0x03CFCE tst.w d7 ; btst #7,(a3) */
        d0w = ((rd8(m, a3 + 0x0Cu) & 1u) != 0u) ? 8u : (uint16_t)-8; /* 0x03CFF8..0x03D002 */
        d0w = (uint16_t)(d0w + rd16(m, a3 + 4u) - rd16(m, a2 + 4u)); /* 0x03D004..0x03D008 */
        b = ((d0w & 0x8000u) != 0u) ? 0xFFu : 0x00u;               /* 0x03D00C smi d0 */
        b = (uint8_t)(b + 3u);                                     /* 0x03D00E addq.b #3,d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
        if ((rd8(m, a2 + 0x67u) & (1u << (b & 7u))) != 0u) {       /* 0x03D010..0x03D014 */
            r->d[0] = 0u;
            r->a[7] += 4u;
            return 0;
        }
        d0w = (uint16_t)(((r->d[0] & 0xFFFF0000u) | b) - 2u);      /* 0x03D016 subq.w #2,d0 */
        d1b = ((rd8(m, a3 + 0x0Cu) & 1u) == 0u) ? 0xFFu : 0x00u;   /* 0x03D018..0x03D01E seq d1 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
        b = (uint8_t)((uint8_t)d0w + d1b);                         /* 0x03D020 add.b d1,d0 */
        wr8(m, a5 + 0x4487u, (b == 0u) ? 0xFFu : 0x00u);           /* 0x03D022 seq $4487(a5) */
        r->d[0] = 0xFFFFFFFFu;
        r->a[7] += 4u;
        return 0;
    }

    d0w = (uint16_t)(rd16(m, a3 + 4u) - rd16(m, a2 + 4u));         /* 0x03CFD0..0x03CFD4 */
    if (d0w == 0u) {                                               /* 0x03CFD8 bne.b $3cfea */
        b = (uint8_t)((rd8(m, a2 + 0x67u) | 0xF3u) + 1u);          /* 0x03CFDA..0x03CFE2 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
        r->d[0] = (b == 0u) ? 0u : 0xFFFFFFFFu;
    } else {
        b = ((d0w & 0x8000u) != 0u) ? 0xFFu : 0x00u;               /* 0x03CFEA smi d0 */
        b = (uint8_t)(b + 3u);                                     /* 0x03CFEC addq.b #3,d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
        r->d[0] = ((rd8(m, a2 + 0x67u) & (1u << (b & 7u))) != 0u) ? 0u : 0xFFFFFFFFu;
    }
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x03CDB4: apply guard chip damage from move data (A0) to defender A2, returning D0 = 0xFFFF on KO or 0. */
static int sKk_03CDB4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a2 = r->a[2];
    uint32_t d0, d1;
    uint16_t d0w, d1w, hp;
    uint32_t sum;

    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                /* 0x03CDB4 move.w d0,d1 */
    push_long(m, r, 0x0003CDBAu);                                  /* 0x03CDB6 jsr $1ffa.w */
    sKk_001FFA(m, r);
    d0w = (uint16_t)(r->d[0] & 1u);                                /* 0x03CDBA andi.w #1,d0 */
    push_word(m, r, d0w);                                          /* 0x03CDBE move.w d0,-(a7) */

    d1w = (uint16_t)((uint16_t)rd8(m, a0 + 0x15u) * 2u);           /* 0x03CDC2..0x03CDC8 */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);                /* 0x03CDC0 move.w d1,d0 (already saved) */
    push_long(m, r, 0x0003CDCEu);                                  /* 0x03CDCA jsr $1ffa.w */
    sKk_001FFA(m, r);
    d0 = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)d1w); /* 0x03CDCE muls.w d1,d0 */
    d0 = (d0 << 16) | (d0 >> 16);                                  /* 0x03CDD0 swap d0 */
    d1w = (uint16_t)rd8(m, a0 + 0x14u);                            /* 0x03CDD2..0x03CDD4 */
    d1 = set_word(r->d[1], d1w);
    d0w = (uint16_t)(((uint16_t)d0 + d1w) * 2u);                   /* 0x03CDD8..0x03CDDA add.w d1,d0 ; add.w d0,d0 */
    d0 = set_word(d0, d0w);
    if (d0w == 0u) {                                               /* 0x03CDDC beq $3cdde */
        wr16(m, a2 + 0x90u, rd16(m, a2 + 0x8Eu));
        r->d[0] = 0u;
        r->d[1] = d1;
        r->a[7] += 2u;
        r->a[7] += 4u;
        return 0;
    }

    if ((rd8(m, a0 + 0x12u) & 0x20u) == 0u && (rd8(m, a2 + 1u) & 0x04u) != 0u) { /* 0x03CE40..0x03CE4E */
        d1w = (uint16_t)(rd16(m, a2 + 0x90u) >> 2);
        d1 = set_word(d1, d1w);
        wr16(m, a2 + 0x90u, (uint16_t)(rd16(m, a2 + 0x90u) - d1w));
    } else {
        wr16(m, a2 + 0x90u, rd16(m, a2 + 0x8Eu));                  /* 0x03CE5C move.w $8e(a2),$90(a2) */
    }

    d1w = (uint16_t)~rd16(m, a2 + 0x92u);                          /* 0x03CE62..0x03CE66 */
    d1 = (uint32_t)d1w * (uint32_t)rd16(m, a2 + 0x60u);            /* 0x03CE68 */
    if (d1 / 100u <= 0xFFFFu) {                                    /* 0x03CE6C */
        d1 = ((d1 % 100u) << 16) | (uint16_t)(d1 / 100u);
    }
    sum = (uint32_t)(uint16_t)d1 + (uint32_t)rd16(m, a2 + 0x92u);  /* 0x03CE70 */
    d1 = set_word(d1, (uint16_t)sum);
    if (sum <= 0xFFFFu) {                                          /* 0x03CE74 */
        d1 = (uint32_t)(uint16_t)d1 * (uint32_t)rd16(m, a2 + 0x90u);
        d1 = (d1 << 16) | (d1 >> 16);
        d0 = (uint32_t)(uint16_t)d0 * (uint32_t)(uint16_t)d1;
    } else {
        d0 = (uint32_t)(uint16_t)d0 * (uint32_t)rd16(m, a2 + 0x90u);
    }
    d0 = (d0 << 16) | (d0 >> 16);                                  /* 0x03CE84 swap d0 */
    if ((uint16_t)d0 == 0u) {                                      /* 0x03CE86..0x03CE88 */
        d0 = 1u;
    }
    d0w = (uint16_t)((uint16_t)d0 + rd16(m, r->a[7]));             /* 0x03CE8C add.w (a7)+,d0 */
    r->a[7] += 2u;
    hp = (uint16_t)(rd16(m, a2 + 0x60u) - d0w);                    /* 0x03CE8E sub.w d0,$60(a2) */
    wr16(m, a2 + 0x60u, hp);
    if ((hp & 0x8000u) == 0u) {                                    /* 0x03CE92 bmi.b $3ce98 */
        r->d[0] = 0u;
        r->d[1] = d1;
        r->a[7] += 4u;
        return 0;
    }
    wr8(m, a2 + 2u, (uint8_t)(rd8(m, a2 + 2u) & (uint8_t)~0x10u)); /* 0x03CE98 */
    wr16(m, a2 + 0x60u, 0xFFFFu);                                  /* 0x03CE9E */
    r->d[0] = 0x0000FFFFu;                                         /* 0x03CEA4..0x03CEA6 */
    r->d[1] = d1;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x000C34: spawn task slot (via Kk_000B56) with D1 = 0xFFFFFFFF flag. */
static int sKk_000C34(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6 = r->a[6];
    uint32_t d1 = r->d[1];
    uint16_t d0_w;
    uint32_t a0 = r->a[0];
    uint32_t tbl;
    int16_t cnt;

    push_word(m, r, rd16(m, sp + 4u));                             /* 0x000C34 move.w $4(a7),-(a7) */
    push_long(m, r, 0x00000C3Cu);                                  /* 0x000C38 jsr $b56(pc) */
    if (Kk_000B56(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x000C3C addq.l #$2,a7 */
    d0_w = (uint16_t)r->d[0];

    push_long(m, r, a6);                                           /* 0x000C3E move.l a6,-(a7) */
    a6 = 0x00408162u;                                              /* 0x000C40 lea.l $408162.l,a6 */
    push_long(m, r, d1);                                           /* 0x000C46 move.l d1,-(a7) */
    d1 = 0xFFFFFFFFu;                                              /* 0x000C48 moveq #$ff,d1 */

    while (rd16(m, a6) != 0u) {                                    /* 0x000C62..0x000C70 */
        a6 += 0x200u;
        if (a6 >= 0x0040E162u) {
            r->d[1] = rd32(m, r->a[7]);
            r->a[6] = rd32(m, r->a[7] + 4u);
            r->a[7] = sp + 4u;
            return 0;
        }
    }

    push_word(m, r, d0_w);                                         /* 0x000C78 move.w d0,-(a7) */
    d0_w = rd16(m, r->a[7] + 0x0Eu);                               /* 0x000C7A move.w $e(a7),d0 */
    push_long(m, r, a0);                                           /* 0x000C7E move.l a0,-(a7) */

    wr16(m, a6, 0xFF01u);                                          /* 0x000C80 move.w #$ff01,(a6)+ */
    a6 += 2u;
    a0 = a6 + 0x1BAu;                                              /* 0x000C84 lea.l $1ba(a6),a0 */
    wr32(m, a6, a0);                                               /* 0x000C88 move.l a0,(a6)+ */
    a6 += 4u;
    wr16(m, a6, d0_w);                                             /* 0x000C8A move.w d0,(a6)+ */
    a6 += 2u;
    wr32(m, a6, 0u);                                               /* 0x000C8C clr.l (a6) */
    wr16(m, a6 + 6u, (uint16_t)d1);                                /* 0x000C8E move.w d1,$6(a6) */

    tbl = (uint32_t)(0x00000FF6 + (int32_t)(int16_t)d0_w * 4);     /* 0x000C92 lea.l $362(pc,d0.w*4),a6 */
    cnt = 0x000E;                                                  /* 0x000C98 move.w #$e,d0 */
    do {
        wr32(m, a0, 0u);                                           /* 0x000C9C clr.l (a0)+ */
        a0 += 4u;
    } while (--cnt != -1);                                         /* 0x000C9E dbra d0,$c9c */

    wr32(m, a0 - 8u, 0x00410000u);                                 /* 0x000CA2 move.l #$410000,-$8(a0) */
    wr32(m, a0, rd32(m, tbl));                                     /* 0x000CAA move.l (a6),(a0)+ */
    a0 += 4u;
    wr32(m, a0, rd32(m, r->a[7] + 0x14u));                         /* 0x000CAC move.l $14(a7),(a0) */

    r->a[0] = rd32(m, r->a[7]);                                    /* 0x000CB0 movea.l (a7)+,a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7] + 4u));            /* 0x000CB2 move.w (a7)+,d0 */
    r->d[1] = rd32(m, r->a[7] + 6u);                               /* 0x000CB4 move.l (a7)+,d1 */
    r->a[6] = rd32(m, r->a[7] + 10u);                              /* 0x000CB6 movea.l (a7)+,a6 */
    r->a[7] = sp + 4u;                                             /* 0x000CB8 rts */
    return 0;
}

int Kk_03C8F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a6;
    uint32_t d4, d5, d6, d7;
    uint32_t a0, a1, target;
    uint16_t d5w, d6w;

    d4 = (r->d[4] & 0xFFFF0000u) | (uint16_t)r->d[0];              /* 0x03C8F2 move.w d0,d4 */
    d4 = (d4 << 16) | (d4 >> 16);                                  /* 0x03C8F4 swap d4 */
    r->d[4] = d4;

    a6 = rd32(m, a2 + 0x6Cu);                                      /* 0x03C8F6 movea.l $6c(a2),a6 */
    r->a[6] = a6;

    d7 = rd32(m, a4 + 0x10u);                                      /* 0x03C8FA move.l $10(a4),d7 */
    d7 = (d7 << 16) | (d7 >> 16);                                  /* 0x03C8FE swap d7 */
    r->d[7] = d7;

    wr8(m, a5 + 0x4487u, 0u);                                      /* 0x03C900 sf.b $4487(a5) */
    if ((rd8(m, a3 + 1u) & 0x80u) != 0u) {                         /* 0x03C904..0x03C914 */
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) | 0x10u));
    } else {
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & (uint8_t)~0x10u));
    }

    d6 = (d7 >> 2) & 0x1Fu;                                        /* 0x03C91A bfextu d7{25:5},d6 */
    d6w = (uint16_t)d6;
    r->d[6] = d6;

    if ((int8_t)rd8(m, a2) < 0) {                                  /* 0x03C91E..0x03C922 tst.b (a2) ; bmi.b $3c93e */
        if (rd32(m, a2 + 8u) == 0u) {                              /* 0x03C93E..0x03C942 tst.l $8(a2) ; beq.b $3c97c */
            goto lbl_3c97c;
        }
        if ((d7 & (1u << 14)) != 0u || (d7 & (1u << 15)) == 0u) {  /* 0x03C944..0x03C950 */
            goto lbl_3c98c;
        }
        goto lbl_3c994;
    }

    if ((rd8(m, a2 + 0x67u) & 2u) == 0u) {                         /* 0x03C924..0x03C92A btst #1,$67(a2) ; beq.b $3c952 */
        if ((d7 & (1u << 12)) == 0u) {                             /* 0x03C952..0x03C956 btst #$c,d7 ; beq.b $3c984 */
            goto lbl_3c984;
        }
        push_long(m, r, 0x0003C95Cu);                              /* 0x03C958 jsr $3cf60(pc) */
        sKk_03CF60(m, r);
        if (r->d[0] == 0u) {                                       /* 0x03C95C beq.w $3c984 */
            goto lbl_3c984;
        }
        goto lbl_3cab8;                                            /* 0x03C960 bra.w $3cab8 */
    }

    if ((rd8(m, a2 + 0x67u) & 1u) != 0u || (rd8(m, a5 + 0x3160u) & 0x20u) != 0u) { /* 0x03C92C..0x03C93A */
        if ((d7 & (1u << 13)) == 0u) {                             /* 0x03C964..0x03C968 btst #$d,d7 ; beq.b $3c97c */
            goto lbl_3c97c;
        }
        push_long(m, r, 0x0003C96Eu);                              /* 0x03C96A jsr $3cf60(pc) */
        sKk_03CF60(m, r);
        if (r->d[0] == 0u) {                                       /* 0x03C96E beq.w $3c97c */
            goto lbl_3c97c;
        }
        goto lbl_3caae;                                            /* 0x03C972 bra.w $3caae */
    }
    goto lbl_3c97c;                                                /* 0x03C93C bra.b $3c97c */

lbl_3c97c:
    d5w = rd16(m, 0x0003C70Cu + (int32_t)(int16_t)d6w * 2);        /* 0x03C97C move.w ($3c70c,pc,d6.w*2),d5 */
    r->d[5] = set_word(r->d[5], d5w);
    goto lbl_3c99a;

lbl_3c984:
    d5w = rd16(m, 0x0003C732u + (int32_t)(int16_t)d6w * 2);        /* 0x03C984 move.w ($3c732,pc,d6.w*2),d5 */
    r->d[5] = set_word(r->d[5], d5w);
    goto lbl_3c99a;

lbl_3c98c:
    d5w = rd16(m, 0x0003C758u + (int32_t)(int16_t)d6w * 2);        /* 0x03C98C move.w ($3c758,pc,d6.w*2),d5 */
    r->d[5] = set_word(r->d[5], d5w);
    goto lbl_3c99a;

lbl_3c994:
    d5w = rd16(m, 0x0003C77Eu + (int32_t)(int16_t)d6w * 2);        /* 0x03C994 move.w ($3c77e,pc,d6.w*2),d5 */
    r->d[5] = set_word(r->d[5], d5w);

lbl_3c99a:
    push_long(m, r, 0x0003C99Eu);                                  /* 0x03C99A jsr $3cd12(pc) */
    if (Kk_03CD12(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x0003C9A2u);                                  /* 0x03C99E jsr $3cbec(pc) */
    if (Kk_03CBEC(m, r) < 0) {
        return -1;
    }
    if (rd8(m, a5 + 0x139Au) == 0u) {                              /* 0x03C9A2..0x03C9A6 tst.b $139a(a5) ; bne.b $3c9d8 */
        push_long(m, r, 0x0003C9ACu);                              /* 0x03C9A8 jsr $3ccb8(pc) */
        if (Kk_03CCB8(m, r) < 0) {
            return -1;
        }
        r->a[0] = a4;                                              /* 0x03C9AC movea.l a4,a0 */
        r->a[1] = a6;                                              /* 0x03C9AE movea.l a6,a1 */
        push_long(m, r, 0x0003C9B4u);                              /* 0x03C9B0 jsr $3cf1a(pc) */
        if (Kk_03CF1A(m, r) < 0) {
            return -1;
        }
        push_long(m, r, 0x0003C9B8u);                              /* 0x03C9B4 jsr $3cdea(pc) */
        if (Kk_03CDEA(m, r) < 0) {
            return -1;
        }
        if (r->d[0] != 0u) {                                       /* 0x03C9B8 bcs.w $3c9c8 */
            goto lbl_3c9c8;
        }
        push_long(m, r, 0x0003C9C0u);                              /* 0x03C9BC jsr $3ceaa(pc) */
        if (Kk_03CEAA(m, r) < 0) {
            return -1;
        }
        if (r->d[0] != 0u) {                                       /* 0x03C9C0 bcs.w $3c9d2 */
            goto lbl_3c9d2;
        }
    }
    goto lbl_3c9d8;

lbl_3caae:
    d5w = rd16(m, 0x0003C70Cu + (int32_t)(int16_t)d6w * 2);        /* 0x03CAAE move.w ($3c70c,pc,d6.w*2),d5 */
    r->d[5] = set_word(r->d[5], d5w);
    d6 = 0x12u;                                                    /* 0x03CAB4 moveq #$12,d6 */
    d6w = 0x12u;
    r->d[6] = d6;
    goto lbl_3cac0;

lbl_3cab8:
    d5w = rd16(m, 0x0003C732u + (int32_t)(int16_t)d6w * 2);        /* 0x03CAB8 move.w ($3c732,pc,d6.w*2),d5 */
    r->d[5] = set_word(r->d[5], d5w);
    d6 = 0x16u;                                                    /* 0x03CABE moveq #$16,d6 */
    d6w = 0x16u;
    r->d[6] = d6;

lbl_3cac0:
    if ((d7 & (1u << 15)) == 0u) {                                 /* 0x03CAC0..0x03CAC4 btst #$f,d7 ; bne.b $3cad0 */
        /* 0x03CAC6..0x03CACE (no capture reaches it yet, not counted) */
        return -1;
    }
    if (rd8(m, a5 + 0x139Au) == 0u) {                              /* 0x03CAD0..0x03CAD4 tst.b $139a(a5) ; bne.b $3cae0 */
        r->a[0] = a4;                                              /* 0x03CAD6 movea.l a4,a0 */
        r->a[1] = a6;                                              /* 0x03CAD8 movea.l a6,a1 */
        push_long(m, r, 0x0003CADEu);                              /* 0x03CADA jsr $3cdb4(pc) */
        sKk_03CDB4(m, r);
        if (r->d[0] != 0u) {                                       /* 0x03CADE bcs.b $3caea */
            push_long(m, r, 0x0003CAEEu);                          /* 0x03CAEA jsr $3cf1a(pc) */
            if (Kk_03CF1A(m, r) < 0) {
                return -1;
            }
            push_long(m, r, 0x0003CAF2u);                          /* 0x03CAEE jsr $3cbec(pc) */
            if (Kk_03CBEC(m, r) < 0) {
                return -1;
            }
            push_long(m, r, 0x0003CAF6u);                          /* 0x03CAF2 jsr $3cd12(pc) */
            if (Kk_03CD12(m, r) < 0) {
                return -1;
            }
            push_long(m, r, 0x0003CAFAu);                          /* 0x03CAF6 jsr $3ccb8(pc) */
            if (Kk_03CCB8(m, r) < 0) {
                return -1;
            }
            d6 = (d7 >> 2) & 0x1Fu;                                /* 0x03CAFA bfextu d7{25:5},d6 */
            d6w = (uint16_t)d6;
            r->d[6] = d6;
            goto lbl_3c9c8;                                        /* 0x03CAFE bra.w $3c9c8 */
        }
    }
    push_long(m, r, 0x0003CAE4u);                                  /* 0x03CAE0 jsr $3cc62(pc) */
    if (sKk_03CC62(m, r) < 0) {
        return -1;
    }
    d4 = r->d[4];
    push_long(m, r, 0x0003CAE8u);                                  /* 0x03CAE4 jsr $3cce6(pc) */
    if (sKk_03CCE6(m, r) < 0) {
        return -1;
    }

    /* 0x03CB02..0x03CB68 */
    d5w = (uint16_t)r->d[5];
    a1 = 0x0003C7F0u + (int32_t)(int16_t)d5w;                      /* 0x03CB02 lea.l ($3c7f0,pc,d5.w),a1 */
    r->a[1] = a1;
    if (rd16(m, a1) > 0x11u && (rd8(m, a1 + 9u) & 1u) != 0u) {     /* 0x03CB08..0x03CB14 */
        /* 0x03CB16..0x03CB36 (no capture reaches it yet, not counted) */
        d5 = 0u;
        d5 = (d5 & 0xFFFFFF00u) | ((uint8_t)d7 & rd8(m, a1 + 4u));
        d5 = (d5 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d5 + rd8(m, a1 + 5u));
        d5 = (d5 << 16) | (d5 >> 16);
        d5 = (d5 & 0xFFFFFF00u) | ((uint8_t)d7 & rd8(m, a1 + 2u));
        d5 = (d5 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d5 + rd8(m, a1 + 3u));
        {
            uint16_t d0w = (uint16_t)(d7 & 3u);
            r->d[0] = set_word(r->d[0], d0w);
            d6w = (uint16_t)(d6w + d0w);
            d6 = set_word(d6, d6w);
        }
    } else {
        uint16_t d0w = (uint16_t)(d7 & 3u);                        /* 0x03CB3E..0x03CB5A */
        r->d[0] = set_word(r->d[0], d0w);
        d6w = (uint16_t)(d6w + d0w);
        d6 = set_word(d6, d6w);
        if (rd8(m, a5 + 0x4487u) != 0u) {                          /* 0x03CB38..0x03CB3C tst.b $4487(a5) ; beq.b $3cb4e */
            /* 0x03CB3E (no capture reaches it yet, not counted) */
            d5 = ((uint32_t)d0w << 16);
        } else {
            d5 = ((uint32_t)d0w << 16) | d0w;
        }
    }
    r->d[5] = d5;
    r->d[6] = d6;
    push_long(m, r, 0x0003CB60u);                                  /* 0x03CB5C jsr $3cd7a(pc) */
    if (Kk_03CD7A(m, r) < 0) {
        return -1;
    }
    wr8(m, a2 + 0x0Cu, (uint8_t)r->d[0]);                          /* 0x03CB60 move.b d0,$c(a2) */
    wr8(m, a2 + 0x84u, (uint8_t)r->d[0]);                          /* 0x03CB64 move.b d0,$84(a2) */
    goto lbl_3ca50;                                                /* 0x03CB68 bra.w $3ca50 */

lbl_3c9c8:
    d5w = rd16(m, 0x0003C7A4u + (int32_t)(int16_t)d6w * 2);        /* 0x03C9C8 move.w ($3c7a4,pc,d6.w*2),d5 */
    r->d[5] = set_word(r->d[5], d5w);
    goto lbl_3c9d8;

lbl_3c9d2:
    d5w = rd16(m, 0x0003C7CAu + (int32_t)(int16_t)d6w * 2);        /* 0x03C9D2 move.w ($3c7ca,pc,d6.w*2),d5 */
    r->d[5] = set_word(r->d[5], d5w);

lbl_3c9d8:
    d5w = (uint16_t)r->d[5];
    a1 = 0x0003C7F0u + (int32_t)(int16_t)d5w;                      /* 0x03C9D8 lea.l ($3c7f0,pc,d5.w),a1 */
    r->a[1] = a1;
    d6w = rd16(m, a1);                                             /* 0x03C9DE move.w (a1),d6 */
    d6 = set_word(r->d[6], d6w);
    r->d[6] = d6;

    d5 = 0u;                                                       /* 0x03C9E0 moveq #$0,d5 */
    d5 = (d5 & 0xFFFFFF00u) | ((uint8_t)d7 & rd8(m, a1 + 4u));     /* 0x03C9E2..0x03C9E4 */
    d5 = (d5 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d5 + rd8(m, a1 + 5u)); /* 0x03C9E8 */
    d5 = (d5 << 16) | (d5 >> 16);                                  /* 0x03C9EC swap d5 */
    d5 = (d5 & 0xFFFFFF00u) | ((uint8_t)d7 & rd8(m, a1 + 2u));     /* 0x03C9EE..0x03C9F0 */
    d5 = (d5 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d5 + rd8(m, a1 + 3u)); /* 0x03C9F4 */
    r->d[5] = d5;

    a0 = a1 + 6u;                                                  /* 0x03C9F8 lea.l $6(a1),a0 */
    a0 += (int32_t)(int16_t)rd16(m, a0);                           /* 0x03C9FC adda.w (a0),a0 */
    r->a[0] = a0;
    target = a0;

    if (target == 0x0003CA00u) {                                   /* 0x03C9FE jmp (a0) */
        push_long(m, r, 0x0003CA04u);                              /* 0x03CA00 jsr $3cd7a(pc) */
        if (Kk_03CD7A(m, r) < 0) {
            return -1;
        }
        wr8(m, a2 + 0x0Cu, (uint8_t)r->d[0]);                      /* 0x03CA04 move.b d0,$c(a2) */
        wr8(m, a2 + 0x84u, (uint8_t)r->d[0]);                      /* 0x03CA08 move.b d0,$84(a2) */
        if ((d7 & 0x80u) == 0u && (int8_t)rd8(m, a3) < 0) {        /* 0x03CA0C..0x03CA16 */
            d6 = 0x1Fu;                                            /* 0x03CA18 moveq #$1f,d6 */
            d5 = 0u;                                               /* 0x03CA1A moveq #$0,d5 */
            if ((rd8(m, a2) & 0x40u) != 0u) {                      /* 0x03CA1C..0x03CA22 */
                d6 += 1u;                                          /* 0x03CA24 addq.w #1,d6 */
            }
            d6w = (uint16_t)d6;
        } else {
            d6w = (uint16_t)(d6w + (uint16_t)d5);                  /* 0x03CA28 add.w d5,d6 */
            d6 = set_word(d6, d6w);
        }
        r->d[5] = d5;
        r->d[6] = d6;
    } else if (target == 0x0003CA2Cu || target == 0x0003CA44u) {
        push_long(m, r, target + 4u);                              /* 0x03CA2C/0x03CA44 jsr $3cd7a(pc) */
        if (Kk_03CD7A(m, r) < 0) {
            return -1;
        }
        wr8(m, a2 + 0x0Cu, (uint8_t)r->d[0]);                      /* 0x03CA30/0x03CA48 move.b d0,$c(a2) */
        wr8(m, a2 + 0x84u, (uint8_t)r->d[0]);                      /* 0x03CA34/0x03CA4C move.b d0,$84(a2) */
    } else if (target == 0x0003CA3Au) {
        push_long(m, r, 0x0003CA3Eu);                              /* 0x03CA3A jsr $3cd7a(pc) */
        if (Kk_03CD7A(m, r) < 0) {
            return -1;
        }
        wr8(m, a2 + 0x84u, (uint8_t)r->d[0]);                      /* 0x03CA3E move.b d0,$84(a2) */
    } else {
        return -1;
    }

lbl_3ca50:
    if ((int8_t)(uint8_t)d5 >= 0) {                                /* 0x03CA50..0x03CA52 tst.b d5 ; bmi.b $3ca70 */
        uint32_t d2 = rd32(m, 0x0003C8BAu + (int32_t)(int16_t)d5 * 8); /* 0x03CA54 move.l ($3c8ba,pc,d5.w*8),d2 */
        uint32_t d3 = rd32(m, 0x0003C8BEu + (int32_t)(int16_t)d5 * 8); /* 0x03CA5A move.l ($3c8be,pc,d5.w*8),d3 */
        uint8_t d0b = (uint8_t)((uint8_t)r->d[0] - 3u);            /* 0x03CA60 subq.b #$3,d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        if (d0b != 0u) {                                           /* 0x03CA62 beq.b $3ca68 */
            d2 = (uint32_t)(-(int32_t)d2);                         /* 0x03CA64 neg.l d2 */
            d3 = (uint32_t)(-(int32_t)d3);                         /* 0x03CA66 neg.l d3 */
        }
        r->d[2] = d2;
        r->d[3] = d3;
        wr32(m, a2 + 0x7Cu, d2);                                   /* 0x03CA68 move.l d2,$7c(a2) */
        wr32(m, a2 + 0x80u, d3);                                   /* 0x03CA6C move.l d3,$80(a2) */
    }

    if (d6w <= 0x0011u) {                                          /* 0x03CA70..0x03CA74 cmpi.w #$11,d6 ; bhi.b $3ca84 */
        uint8_t d1b = rd8(m, a2) & rd8(m, a3);                     /* 0x03CA76..0x03CA7A move.b (a2),d1 ; and.b (a3),d1 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
        if ((int8_t)d1b < 0) {                                     /* 0x03CA7E bpl.b $3ca84 */
            d5 = 0x00010000u;                                      /* 0x03CA80..0x03CA82 moveq #1,d5 ; swap d5 */
        }
    }
    d5 = (d5 << 16) | (d5 >> 16);                                  /* 0x03CA84 swap d5 */
    r->d[5] = d5;
    if ((int8_t)(uint8_t)d5 >= 0) {                                /* 0x03CA86..0x03CA88 tst.b d5 ; bmi.b $3ca9a */
        uint32_t d1 = rd32(m, 0x0003C8DAu + (int32_t)(int16_t)d5 * 4); /* 0x03CA8A move.l ($3c8da,pc,d5.w*4),d1 */
        wr16(m, a2 + 0x64u, (uint16_t)d1);                         /* 0x03CA90 move.w d1,$64(a2) */
        d1 = (d1 << 16) | (d1 >> 16);                              /* 0x03CA94 swap d1 */
        wr16(m, a3 + 0x64u, (uint16_t)d1);                         /* 0x03CA96 move.w d1,$64(a3) */
        r->d[1] = d1;
    }

    d6w = (uint16_t)(d6w + 1u);                                    /* 0x03CA9A addq.w #1,d6 */
    r->d[6] = set_word(d6, d6w);
    wr16(m, a2 + 0x1Au, d6w);                                      /* 0x03CA9C move.w d6,$1a(a2) */

    push_long(m, r, a2);                                           /* 0x03CAA0 move.l a2,-(a7) */
    push_word(m, r, rd16(m, a2 + 0x14u));                          /* 0x03CAA2 move.w $14(a2),-(a7) */
    push_long(m, r, 0x0003CAAAu);                                  /* 0x03CAA6 jsr $c34.w */
    if (sKk_000C34(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;                                                 /* 0x03CAAA addq.l #$6,a7 */
    r->a[7] += 4u;                                                 /* 0x03CAAC rts */
    return 0;
}
