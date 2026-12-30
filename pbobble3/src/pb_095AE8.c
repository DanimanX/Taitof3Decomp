/* ROM 0x095AE8: draw main mode select title, optional notice text, and bouncing mode icons via 0x0949DA, 0x094A08, and 0x09499C. */
#include "pb_auto.h"

static void fn_09499C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6;
    uint16_t d0, d1;

    push_long(m, r, r->a[6]);                       /* 0x09499C link.w a6, #$0 */
    a6 = r->a[7];
    r->a[6] = a6;

    r->a[7] -= 8u;                                  /* 0x0949A0 movem.l d0-d1, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);

    d0 = (uint16_t)(rd16(m, a6 + 0x0Cu) - rd16(m, a5 + 0x3040u)); /* 0x0949A4..0x0949A8 */
    r->d[0] = set_word(r->d[0], d0);
    d1 = (uint16_t)(rd16(m, a6 + 0x0Eu) - rd16(m, a5 + 0x3044u)); /* 0x0949AC..0x0949B0 */
    r->d[1] = set_word(r->d[1], d1);

    push_word(m, r, rd16(m, a6 + 0x12u));           /* 0x0949B4 move.w $12(a6), -(a7) */
    push_word(m, r, rd16(m, a6 + 0x14u));           /* 0x0949B8 move.w $14(a6), -(a7) */
    push_word(m, r, d1);                            /* 0x0949BC move.w d1, -(a7) */
    push_word(m, r, d0);                            /* 0x0949BE move.w d0, -(a7) */
    push_word(m, r, rd16(m, a6 + 0x10u));           /* 0x0949C0 move.w $10(a6), -(a7) */
    push_long(m, r, rd32(m, a6 + 8u));              /* 0x0949C4 move.l $8(a6), -(a7) */
    push_long(m, r, 0x000949CEu);                   /* 0x0949C8 jsr $2a70.l */
    Pb_002A70(m, r);
    r->a[7] += 0x0Eu;                               /* 0x0949CE lea.l $e(a7), a7 */

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0949D2 movem.l (a7)+, d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    r->a[7] = a6;                                   /* 0x0949D6 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;

    r->a[7] += 4u;                                  /* 0x0949D8 rts */
}

static void fn_0949DA(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0949DA..0x094A06 (no capture reaches it yet, not counted) */
    uint32_t a5 = r->a[5];
    uint32_t a6;
    uint16_t d0, d1;

    push_long(m, r, r->a[6]);
    a6 = r->a[7];
    r->a[6] = a6;

    r->a[7] -= 16u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);

    d0 = (uint16_t)(rd16(m, a6 + 0x0Cu) - rd16(m, a5 + 0x3040u));
    r->d[0] = set_word(r->d[0], d0);
    d1 = (uint16_t)(rd16(m, a6 + 0x0Eu) - rd16(m, a5 + 0x3044u));
    r->d[1] = set_word(r->d[1], d1);
    r->d[2] = set_word(r->d[2], rd16(m, a6 + 0x10u));
    r->a[0] = rd32(m, a6 + 8u);

    push_long(m, r, 0x00094A00u);
    Pb_08A8A8(m, r);

    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;

    r->a[7] = a6;
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;

    r->a[7] += 4u;
}

static void fn_094A08(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6;
    uint16_t d0, d1;

    push_long(m, r, r->a[6]);                       /* 0x094A08 link.w a6, #$0 */
    a6 = r->a[7];
    r->a[6] = a6;

    r->a[7] -= 16u;                                 /* 0x094A0C movem.l d0-d2/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);

    d0 = (uint16_t)(rd16(m, a6 + 0x0Cu) - rd16(m, a5 + 0x3040u)); /* 0x094A10..0x094A14 */
    r->d[0] = set_word(r->d[0], d0);
    d1 = (uint16_t)(rd16(m, a6 + 0x0Eu) - rd16(m, a5 + 0x3044u)); /* 0x094A18..0x094A1C */
    r->d[1] = set_word(r->d[1], d1);
    r->d[2] = set_word(r->d[2], rd16(m, a6 + 0x10u)); /* 0x094A20 move.w $10(a6), d2 */
    r->a[0] = rd32(m, a6 + 8u);                     /* 0x094A24 movea.l $8(a6), a0 */

    push_long(m, r, 0x00094A2Eu);                   /* 0x094A28 jsr $8a8fa.l */
    Pb_08A8FA(m, r);

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x094A2E movem.l (a7)+, d0-d2/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;

    r->a[7] = a6;                                   /* 0x094A32 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;

    r->a[7] += 4u;                                  /* 0x094A34 rts */
}

int Pb_095AE8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t d2w, d3w, d5w, d6w, d7w;

    r->d[4] = 0x01A401A5u;                          /* 0x095AE8 move.l #$1a401a5, d4 */
    if (rd8(m, a5 + 0x2FD0u) != 0u) {               /* 0x095AEE..0x095AF2 tst.b $2fd0(a5) ; beq.b $95b12 */
        /* 0x095AF4..0x095B0E (no capture reaches it yet, not counted) */
        uint16_t d0w = (uint16_t)(rd16(m, a5 + 0x3030u) - 4u);
        r->d[0] = set_word(r->d[0], d0w);
        push_word(m, r, 0x01B8u);
        push_word(m, r, 0x00D0u);
        push_word(m, r, d0w);
        push_long(m, r, 0x00096217u);
        push_long(m, r, 0x00095B0Eu);
        fn_0949DA(m, r);
        r->a[7] += 0x0Au;
    }

    a0 = 0x00095BD8u;                               /* 0x095B12 lea.l $95bd8(pc), a0 */
    r->a[0] = a0;
    if (rd16(m, 0x001FFFFEu) != 1u) {               /* 0x095B16..0x095B1E cmpi.w #$1, $1ffffe.l ; beq.b $95b3e */
        push_word(m, r, 0x01A3u);                   /* 0x095B20 move.w #$1a3, -(a7) */
        push_word(m, r, 0x0010u);                   /* 0x095B24 move.w #$10, -(a7) */
        push_word(m, r, 0x0048u);                   /* 0x095B28 move.w #$48, -(a7) */
        push_long(m, r, 0x000961D1u);               /* 0x095B2C move.l #$961d1, -(a7) */
        push_long(m, r, 0x00095B36u);               /* 0x095B32 bsr.w $94a08 */
        fn_094A08(m, r);
        r->a[7] += 0x0Au;                           /* 0x095B36 lea.l $a(a7), a7 */
        a0 = 0x00095BF0u;                           /* 0x095B3A lea.l $95bf0(pc), a0 */
        r->a[0] = a0;
    }

    wr8(m, a5 + 0x302Eu, (uint8_t)(rd8(m, a5 + 0x302Eu) + 2u)); /* 0x095B3E addq.b #$2, $302e(a5) */
    wr8(m, a5 + 0x302Fu, (uint8_t)(rd8(m, a5 + 0x302Fu) + 4u)); /* 0x095B42 addq.b #$4, $302f(a5) */
    d2w = (uint16_t)(((uint16_t)r->d[2] & 0xFF00u) | rd8(m, a5 + 0x302Eu)); /* 0x095B46 move.b $302e(a5), d2 */
    d3w = (uint16_t)(((uint16_t)r->d[3] & 0xFF00u) | rd8(m, a5 + 0x302Fu)); /* 0x095B4A move.b $302f(a5), d3 */
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);

    d5w = rd16(m, a5 + 0x3030u);                    /* 0x095B4E move.w $3030(a5), d5 */
    d6w = rd16(m, a5 + 0x3032u);                    /* 0x095B52 move.w $3032(a5), d6 */
    r->d[5] = set_word(r->d[5], d5w);
    r->d[6] = set_word(r->d[6], d6w);
    d7w = 0u;                                       /* 0x095B56 moveq #$0, d7 */
    r->d[7] = 0u;

    do {
        uint32_t sx, sy, s0, s1;
        uint16_t xw, yw;
        int16_t sin_idx, cos_idx;

        push_long(m, r, r->d[4]);                   /* 0x095B58 movem.l d4, -(a7) */
        if (d7w == rd16(m, a5 + 0x3038u)) {         /* 0x095B5C..0x095B60 cmp.w $3038(a5), d7 ; bne.b $95b64 */
            r->d[4] = (r->d[4] >> 16) | (r->d[4] << 16); /* 0x095B62 swap d4 */
        }

        sin_idx = (int16_t)(int8_t)(uint8_t)d2w;    /* 0x095B64..0x095B6A */
        r->a[1] = 0x0000A65Cu;                      /* 0x095B6C lea.l $a65c.l, a1 */
        sx = rd32(m, r->a[1] + (uint32_t)((int32_t)sin_idx * 4)); /* 0x095B72 move.l (a1, d0.w), d0 */
        sx <<= 1;                                   /* 0x095B76 lsl.l #$1, d0 */
        s0 = (sx >> 16) | (sx << 16);               /* 0x095B78 swap d0 */
        xw = (uint16_t)((uint16_t)s0 + d5w);        /* 0x095B7A add.w d5, d0 */
        s0 = (s0 & 0xFFFF0000u) | xw;
        r->d[0] = s0;

        cos_idx = (int16_t)(int8_t)(uint8_t)d3w;    /* 0x095B7C..0x095B82 */
        r->a[1] = 0x0000A55Cu;                      /* 0x095B84 lea.l $a55c.l, a1 */
        sy = rd32(m, r->a[1] + (uint32_t)((int32_t)cos_idx * 4)); /* 0x095B8A move.l (a1, d1.w), d1 */
        sy <<= 1;                                   /* 0x095B8E lsl.l #$1, d1 */
        s1 = (sy >> 16) | (sy << 16);               /* 0x095B90 swap d1 */
        yw = (uint16_t)((uint16_t)s1 + d6w);        /* 0x095B92 add.w d6, d1 */
        s1 = (s1 & 0xFFFF0000u) | yw;
        r->d[1] = s1;

        r->a[7] -= 8u;                              /* 0x095B94 movem.l d0-d1, -(a7) */
        wr32(m, r->a[7] + 0u, s0);
        wr32(m, r->a[7] + 4u, s1);

        xw = (uint16_t)(xw + rd16(m, a0));          /* 0x095B98 add.w (a0), d0 */
        yw = (uint16_t)(yw + rd16(m, a0 + 2u));     /* 0x095B9A add.w $2(a0), d1 */
        r->d[0] = set_word(r->d[0], xw);
        r->d[1] = set_word(r->d[1], yw);

        push_word(m, r, (uint16_t)r->d[4]);         /* 0x095B9E move.w d4, -(a7) */
        push_word(m, r, 0u);                        /* 0x095BA0 move.w #$0, -(a7) */
        push_word(m, r, 0u);                        /* 0x095BA4 move.w #$0, -(a7) */
        push_word(m, r, yw);                        /* 0x095BA8 move.w d1, -(a7) */
        push_word(m, r, xw);                        /* 0x095BAA move.w d0, -(a7) */
        push_long(m, r, rd32(m, a0 + 4u));          /* 0x095BAC move.l $4(a0), -(a7) */
        push_long(m, r, 0x00095BB4u);               /* 0x095BB0 bsr.w $9499c */
        fn_09499C(m, r);
        r->a[7] += 0x0Eu;                           /* 0x095BB4 lea.l $e(a7), a7 */

        r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x095BB8 movem.l (a7)+, d0-d1 */
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        r->d[4] = rd32(m, r->a[7]);                /* 0x095BBC movem.l (a7)+, d4 */
        r->a[7] += 4u;

        d2w = (uint16_t)(d2w + 0x40u);              /* 0x095BC0 addi.w #$40, d2 */
        d3w = (uint16_t)(d3w + 0x40u);              /* 0x095BC4 addi.w #$40, d3 */
        r->d[2] = set_word(r->d[2], d2w);
        r->d[3] = set_word(r->d[3], d3w);
        a0 += 8u;                                   /* 0x095BC8 addq.w #$8, a0 */
        r->a[0] = a0;
        d5w = (uint16_t)(d5w + rd16(m, a5 + 0x3034u)); /* 0x095BCA add.w $3034(a5), d5 */
        r->d[5] = set_word(r->d[5], d5w);
        d7w = (uint16_t)(d7w + 1u);                 /* 0x095BCE addq.w #$1, d7 */
        r->d[7] = set_word(r->d[7], d7w);
    } while ((int16_t)d7w <= (int16_t)rd16(m, a5 + 0x3036u)); /* 0x095BD0..0x095BD4 cmp.w $3036(a5), d7 ; ble.b $95b58 */

    r->a[7] += 4u;                                  /* 0x095BD6 rts */
    return 0;
}
