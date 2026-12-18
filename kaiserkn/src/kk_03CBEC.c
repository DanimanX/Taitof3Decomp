/* ROM 0x03CBEC: select hit or guard sound effect ID from attack flags D4/D7 and fighter state A3/A6, and trigger it via 0x096D0A. */
#include "kk_auto.h"

/* ROM 0x096C5C: copy length-prefixed command packet from A5+0x76A2 into DPRAM ring buffer (A1 + D1.w & 0x3FF). */
static int sKk_096C5C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a2 = r->a[5] + 0x76A2u;                               /* 0x096C5C lea.l $76a2(a5),a2 */
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d0w = (uint16_t)rd8(m, a2);                           /* 0x096C60..0x096C62 moveq #$0,d0 ; move.b (a2)+,d0 */
    a2 += 1u;

    wr8(m, a1 + (int32_t)(int16_t)d1w, (uint8_t)d0w);              /* 0x096C64 move.b d0,(a1,d1.w) */
    d0w = (uint16_t)(d0w - 1u);                                    /* 0x096C68 subq.w #$1,d0 */
    for (;;) {                                                     /* 0x096C6A bra.b $96c70 */
        d1w = (uint16_t)((d1w + 1u) & 0x03FFu);                    /* 0x096C70..0x096C72 addq.w #$1,d1 ; andi.w #$3ff,d1 */
        d0w = (uint16_t)(d0w - 1u);                                /* 0x096C76 dbra d0,$96c6c */
        if (d0w == 0xFFFFu) {
            break;
        }
        wr8(m, a1 + (int32_t)(int16_t)d1w, rd8(m, a2));            /* 0x096C6C move.b (a2)+,(a1,d1.w) */
        a2 += 1u;
    }

    r->a[2] = a2;
    r->d[0] = 0x0000FFFFu;
    r->d[1] = set_word(r->d[1], d1w);
    r->a[7] += 4u;                                                 /* 0x096C7A rts */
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

/* 0x096D0A..0x096EBA: trigger sound command ID at SP+4 via table A5+0x761C into DPRAM 0xC00000. */
static int sKk_096D0A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int16_t cmd_id;
    uint32_t a0, a1, a2;
    uint16_t d0w, d1w;
    int16_t disp;
    uint32_t target;

    if ((int8_t)rd8(m, a5 + 0x1398u) >= 0 && (rd8(m, a5 + 0x3156u) & 0x40u) == 0u) {
        /* 0x096D18 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }
    if (rd8(m, a5 + 0x13C6u) != 0u) {
        /* 0x096D20 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }

    r->a[7] -= 24u;                                                /* 0x096D22 movem.l d0-d2/a0-a2,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);
    wr32(m, r->a[7] + 20u, r->a[2]);

    if (rd8(m, a5 + 0x7620u) == 0u) {                              /* 0x096D26..0x096D2A tst.b $7620(a5) ; bne.b $96d66 */
        cmd_id = (int16_t)rd16(m, r->a[7] + 0x1Cu);                /* 0x096D2C move.w $1c(a7),d0 */
        r->d[0] = set_word(r->d[0], (uint16_t)cmd_id);
        if (cmd_id >= 0) {                                         /* 0x096D30 bmi.b $96d66 */
            uint16_t max_id = rd16(m, 0x0010DCB8u);                /* 0x096D32 move.w $10dcb8.l,d2 */
            r->d[2] = set_word(r->d[2], max_id);
            if (cmd_id <= (int16_t)max_id) {                       /* 0x096D38..0x096D3A cmp.w d2,d0 ; bgt.b $96d66 */
                a1 = 0x00C00000u;                                  /* 0x096D3C lea.l $c00000.l,a1 */
                r->a[1] = a1;
                d1w = (uint16_t)(rd16(m, a1 + 0x0480u) >> 1);      /* 0x096D42..0x096D46 move.w $480(a1),d1 ; lsr.w #$1,d1 */
                r->d[1] = set_word(r->d[1], d1w);
                a0 = rd32(m, a5 + 0x761Cu);                        /* 0x096D48 movea.l $761c(a5),a0 */
                a0 = rd32(m, a0 + (uint32_t)((int32_t)cmd_id * 4));/* 0x096D4C movea.l (a0,d0.w*4),a0 */
                d0w = (uint16_t)rd8(m, a0);                        /* 0x096D50..0x096D52 moveq #0,d0 ; move.b (a0)+,d0 */
                a0 += 1u;
                r->a[0] = a0;
                disp = (int16_t)rd16(m, 0x00096D6Cu + (uint32_t)d0w * 2u); /* 0x096D54 move.w $96d6c(pc,d0.w*2),d0 */
                r->d[0] = (uint32_t)(uint16_t)disp;
                target = (uint32_t)(0x00096D6Cu + (int32_t)disp);
                push_long(m, r, 0x00096D60u);                      /* 0x096D5C jsr $96d6c(pc,d0.w) */

                if (target == 0x00096D76u) {
                    /* 0x096D76..0x096DE6 (no capture reaches it yet, not counted) */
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
                    /* 0x096DE8..0x096E2A */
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
                    /* 0x096E2C..0x096EBA (no capture reaches it yet, not counted) */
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
                } else if (target == 0x00096EBCu) {
                    /* 0x096EBC..0x096ED0 (no capture reaches it yet, not counted) */
                    uint16_t cnt = (uint16_t)rd8(m, a0);
                    uint16_t cur = (uint16_t)r->d[1];
                    a0 += 1u;
                    for (;;) {
                        cnt = (uint16_t)(cnt - 1u);
                        if (cnt == 0xFFFFu) break;
                        wr8(m, a1 + (int32_t)(int16_t)cur, rd8(m, a0));
                        a0 += 1u;
                        cur = (uint16_t)((cur + 1u) & 0x03FFu);
                    }
                    r->d[1] = set_word(r->d[1], cur);
                    r->a[7] += 4u;
                } else if (target == 0x00096ED2u) {
                    /* 0x096ED2 (no capture reaches it yet, not counted) */
                    r->a[7] += 4u;
                } else {
                    return -1;
                }

                d1w = (uint16_t)((uint16_t)r->d[1] << 1);          /* 0x096D60 add.w d1,d1 */
                wr16(m, a1 + 0x0480u, d1w);                        /* 0x096D62 move.w d1,$480(a1) */
            }
        }
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x096D66 movem.l (a7)+,d0-d2/a0-a2 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[7] += 24u;
    r->a[7] += 4u;                                                 /* 0x096D6A rts */
    return 0;
}

int Kk_03CBEC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a6 = r->a[6];
    uint32_t d4 = r->d[4];
    uint32_t d7 = r->d[7];
    uint16_t d0w, d1w, sfx;

    if ((d7 & (1u << 11)) != 0u) {                                 /* 0x03CBEC..0x03CBF0 btst.l #$b,d7 ; bne.b $3cc2c */
        /* 0x03CC2C..0x03CC46 (no capture reaches it yet, not counted) */
        d0w = rd16(m, a3 + 0x6Au);
        r->d[0] = set_word(r->d[0], d0w);
        if ((int16_t)d0w < 0) {
            r->a[7] += 4u;
            return 0;
        }
        if ((d4 & (1u << 17)) != 0u) {
            d0w = (uint16_t)(d0w + 0x00F0u);
            r->d[0] = set_word(r->d[0], d0w);
        }
        push_word(m, r, d0w);
        push_long(m, r, 0x0003CC44u);
        if (sKk_096D0A(m, r) < 0) {
            return -1;
        }
        r->a[7] += 2u;
        r->a[7] += 4u;
        return 0;
    }

    if ((rd8(m, a3 + 1u) & 0x80u) != 0u) {                         /* 0x03CBF2..0x03CBF8 btst.b #$7,$1(a3) ; bne.b $3cc48 */
        /* 0x03CC48..0x03CC60 (no capture reaches it yet, not counted) */
        d0w = 0x00D3u;
        if ((d4 & (1u << 17)) != 0u) {
            d0w = (uint16_t)(d0w + 0x00F0u);
        }
        r->d[0] = set_word(r->d[0], d0w);
        push_word(m, r, d0w);
        push_long(m, r, 0x0003CC5Eu);
        if (sKk_096D0A(m, r) < 0) {
            return -1;
        }
        r->a[7] += 2u;
        r->a[7] += 4u;
        return 0;
    }

    d0w = (uint16_t)(d7 & 3u);                                     /* 0x03CBFA..0x03CBFC move.w d7,d0 ; andi.w #$3,d0 */
    if ((d4 & (1u << 17)) != 0u) {                                 /* 0x03CC00..0x03CC04 btst.l #$11,d4 ; beq.b $3cc08 */
        d0w = (uint16_t)(d0w + 4u);                                /* 0x03CC06 addq.w #$4,d0 */
    }
    if ((rd8(m, a6) & 2u) == 0u) {                                 /* 0x03CC08..0x03CC0E btst.b #$1,(a6) ; bne.b $3cc12 */
        d0w = (uint16_t)(d0w + 8u);                                /* 0x03CC10 addq.w #$8,d0 */
    }
    d1w = rd16(m, a6 + 0x56u);                                     /* 0x03CC12 move.w $56(a6),d1 */
    r->d[1] = set_word(r->d[1], d1w);
    d0w = (uint16_t)(d0w + rd16(m, 0x0003CB6Cu + (uint32_t)(int32_t)(int16_t)d1w * 2)); /* 0x03CC16 add.w $ff54(pc,d1.w*2),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    sfx = rd16(m, 0x0003CB9Cu + (uint32_t)(int32_t)(int16_t)d0w * 2); /* 0x03CC1C move.w $ff7e(pc,d0.w*2),-(a7) */
    push_word(m, r, sfx);
    push_long(m, r, 0x0003CC28u);                                  /* 0x03CC22 jsr $96d0a.l */
    if (sKk_096D0A(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x03CC28 addq.l #$2,a7 */
    r->a[7] += 4u;                                                 /* 0x03CC2A rts */
    return 0;
}
