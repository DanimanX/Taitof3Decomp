/* ROM 0x00B2F4: task segment; end-of-round/bonus tilemap spinner using Kk_00B3D4/Kk_00B3D2/Kk_00B402 and sound 0x096D0A. */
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
            r->a[7] += 4u;                                         /* 0x096D18 rts */
            return 0;
        }
    }
    if (rd8(m, a5 + 0x13C6u) != 0u) {                              /* 0x096D1A..0x096D1E */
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
    case 0x00096D76u: {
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
        break;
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

static void sKk_00B2F4_sfx(const f3mem_t *m, f3regs_t *r, uint16_t id, uint32_t ret_pc)
{
    push_word(m, r, id);
    push_long(m, r, ret_pc);
    sKk_096D0A(m, r);
    r->a[7] += 2u;
}

int Kk_00B2F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w, d6w, d7w, d5w;

    switch (r->pc) {
    case 0x00B2F4u:
        goto L_00B2F4;
    case 0x00B346u:
        goto L_00B346;
    case 0x00B368u:
        goto L_00B368;
    case 0x00B376u:
        goto L_00B376;
    case 0x00B390u:
        goto L_00B390;
    case 0x00B3CCu:
        goto L_00B3CC;
    case 0x00B39Eu:
        goto L_00B39E;
    case 0x00B3B2u:
        goto L_00B3B2;
    case 0x00B3CAu:
        goto L_00B3CA;
    default:
        return -1;
    }

L_00B2F4:
    r->a[7] -= 20u;                                                /* 0x00B2F4 movem.l d4-d7/a4,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[4]);
    wr32(m, r->a[7] + 4u, r->d[5]);
    wr32(m, r->a[7] + 8u, r->d[6]);
    wr32(m, r->a[7] + 12u, r->d[7]);
    wr32(m, r->a[7] + 16u, r->a[4]);
    r->a[4] = 0x006101C4u;                                         /* 0x00B2F8 lea.l $6101c4.l,a4 */
    if ((int16_t)rd16(m, r->a[3] + 0x60u) < 0) {                   /* 0x00B2FE..0x00B302 tst.w $60(a3) ; bpl.b $b30a */
        r->d[4] = 0u;                                              /* 0x00B304 moveq #$0,d4 */
        r->d[5] = 0x10u;                                           /* 0x00B306 moveq #$10,d5 ; 0x00B308 bra.b $b30e */
    } else {
        r->d[4] = 0x10u;                                           /* 0x00B30A moveq #$10,d4 */
        r->d[5] = 0x04u;                                           /* 0x00B30C moveq #$4,d5 */
    }
    r->a[0] = 0x0000B27Cu + (uint32_t)((int32_t)(int16_t)r->d[4] * 2); /* 0x00B30E lea.l $b27c(pc,d4.w*2),a0 */
    d0w = rd16(m, r->a[3] + 0xEAu);                                /* 0x00B314 move.w $ea(a3),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[6] = 0xFFFFFFFFu;                                         /* 0x00B318 moveq #$ff,d6 */
    d6w = 0xFFFFu;
    do {
        d6w = (uint16_t)(d6w + 1u);                                /* 0x00B31A addq.w #$1,d6 */
    } while (d0w > rd16(m, r->a[0] + (uint32_t)((int32_t)(int16_t)d6w * 2))); /* 0x00B31C..0x00B320 cmp.w (a0,d6.w*2),d0 ; bhi.b $b31a */
    r->d[6] = set_word(r->d[6], d6w);
    sKk_00B2F4_sfx(m, r, 0x01E8u, 0x0000B32Cu);                    /* 0x00B322..0x00B32C move.w #$1e8,-(a7) ; jsr $96d0a.l ; addq.l #2,a7 */
    r->d[7] = 0x18u;                                               /* 0x00B32E moveq #$18,d7 */

L_00B330:
    d5w = (uint16_t)r->d[5];
    d0w = (uint16_t)((uint16_t)r->d[6] + (uint16_t)r->d[7]);       /* 0x00B330..0x00B334 moveq #0,d0 ; move.w d6,d0 ; add.w d7,d0 */
    {
        uint32_t q = (uint32_t)d0w / (uint32_t)d5w;                /* 0x00B336 divu.w d5,d0 */
        uint32_t rem = (uint32_t)d0w % (uint32_t)d5w;
        r->d[0] = (q << 16) | rem;                                 /* 0x00B338 swap d0 */
    }
    push_long(m, r, 0x0000B33Eu);                                  /* 0x00B33A jsr $b3d4(pc) */
    if (Kk_00B3D4(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 2u);                                           /* 0x00B33E move.w #$2,-(a7) */
    push_long(m, r, 0x0000B346u);                                  /* 0x00B342 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_00B346:
    /* 0x00B346..0x00B364 */
    r->a[7] += 2u;                                                 /* 0x00B346 addq.l #$2,a7 */
    d7w = (uint16_t)((uint16_t)r->d[7] - 1u);                      /* 0x00B348 dbra d7,$b330 */
    r->d[7] = set_word(r->d[7], d7w);
    if (d7w != 0xFFFFu) {
        goto L_00B330;
    }
    wr16(m, a5 + 0x3144u, (uint16_t)r->d[4]);                      /* 0x00B34C move.w d4,$3144(a5) */
    wr16(m, a5 + 0x3144u, (uint16_t)(rd16(m, a5 + 0x3144u) + (uint16_t)r->d[6])); /* 0x00B350 add.w d6,$3144(a5) */
    sKk_00B2F4_sfx(m, r, 0x01E9u, 0x0000B35Eu);                    /* 0x00B354..0x00B35E */
    push_word(m, r, 0x14u);                                        /* 0x00B360 move.w #$14,-(a7) */
    push_long(m, r, 0x0000B368u);                                  /* 0x00B364 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_00B368:
    /* 0x00B368..0x00B372 */
    r->a[7] += 2u;                                                 /* 0x00B368 addq.l #$2,a7 */
    push_long(m, r, 0x0000B36Eu);                                  /* 0x00B36A jsr $b402(pc) */
    if (Kk_00B402(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 0x0Au);                                        /* 0x00B36E move.w #$a,-(a7) */
    push_long(m, r, 0x0000B376u);                                  /* 0x00B372 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_00B376:
    /* 0x00B376..0x00B38C */
    r->a[7] += 2u;                                                 /* 0x00B376 addq.l #$2,a7 */
    sKk_00B2F4_sfx(m, r, 0x01E9u, 0x0000B382u);                    /* 0x00B378..0x00B382 */
    push_long(m, r, 0x0000B388u);                                  /* 0x00B384 jsr $b3d2(pc) */
    if (Kk_00B3D2(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 0x14u);                                        /* 0x00B388 move.w #$14,-(a7) */
    push_long(m, r, 0x0000B390u);                                  /* 0x00B38C jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_00B390:
    /* 0x00B390..0x00B39A */
    r->a[7] += 2u;                                                 /* 0x00B390 addq.l #$2,a7 */
    push_long(m, r, 0x0000B396u);                                  /* 0x00B392 jsr $b402(pc) */
    if (Kk_00B402(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 0x0Au);                                        /* 0x00B396 move.w #$a,-(a7) */
    push_long(m, r, 0x0000B39Eu);                                  /* 0x00B39A jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_00B39E:
    r->a[7] += 2u;                                                 /* 0x00B39E addq.l #$2,a7 */
    sKk_00B2F4_sfx(m, r, 0x01E9u, 0x0000B3AAu);                    /* 0x00B3A0..0x00B3AA */
    push_long(m, r, 0x0000B3B0u);                                  /* 0x00B3AC jsr $b3d2(pc) ; 0x00B3B0 bra.b $b3cc */
    if (Kk_00B3D2(m, r) < 0) {
        return -1;
    }
    goto L_00B3CC;

L_00B3B2:   /* another ending, that nothing in the ROM jumps to (it lies behind the bra.b at 0x00B3B0) */
    sKk_00B2F4_sfx(m, r, 0x01E9u, 0x0000B3BCu);                    /* 0x00B3B2 move.w #$1e9,-(a7) ; 0x00B3B6 jsr $96d0a.l ; 0x00B3BC addq.l #$2,a7 */
    push_long(m, r, 0x0000B3C2u);                                  /* 0x00B3BE jsr $b3d2(pc) */
    if (Kk_00B3D2(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 0x50u);                                        /* 0x00B3C2 move.w #$50,-(a7) */
    push_long(m, r, 0x0000B3CAu);                                  /* 0x00B3C6 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_00B3CA:
    r->a[7] += 2u;                                                 /* 0x00B3CA addq.l #$2,a7 */
L_00B3CC:
    r->d[4] = rd32(m, r->a[7] + 0u);                               /* 0x00B3CC movem.l (a7)+,d4-d7/a4 */
    r->d[5] = rd32(m, r->a[7] + 4u);
    r->d[6] = rd32(m, r->a[7] + 8u);
    r->d[7] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->pc = rd32(m, r->a[7]);                                      /* 0x00B3D0 rts */
    r->a[7] += 4u;
    return 0;
}
