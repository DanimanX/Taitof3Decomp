/* ROM 0x04A9A6: iterate null-terminated {long, word, word} entries at A0 and call 0x0030BC for each. */
#include "pb_auto.h"

/* ROM 0x003180: interpolate D2.w palette colors at (A1) between D0 and D1 weighted by luminance table 0x33FA into 0x405CA4. */
static int fn_003180(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a2 = 0x00405CA4u;                      /* 0x003180 lea.l $405ca4.l, a2 */
    uint32_t a3 = 0x000033FAu;                      /* 0x003186 lea.l $33fa.l, a3 */
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t d3 = r->d[3];
    uint32_t d4 = r->d[4];
    uint32_t d5 = r->d[5];
    uint32_t d6 = r->d[6];
    uint32_t d7 = set_word(r->d[7], (uint16_t)((uint16_t)d2 - 1u)); /* 0x00318C..0x00318E */

    for (;;) {
        uint16_t lum;
        d2 = 0u;                                    /* 0x003190 moveq #$0, d2 */
        d3 = 0u;                                    /* 0x003192 moveq #$0, d3 */
        d4 = 0u;                                    /* 0x003194 moveq #$0, d4 */
        d5 = 0u;                                    /* 0x003196 moveq #$0, d5 */

        a1 += 1u;                                   /* 0x003198 addq.w #$1, a1 */
        d3 = (uint32_t)rd8(m, a1++) << 3;           /* 0x00319A,0x0031A0 */
        d4 = (uint32_t)rd8(m, a1++) << 3;           /* 0x00319C,0x0031A2 */
        d5 = (uint32_t)rd8(m, a1++) << 3;           /* 0x00319E,0x0031A4 */

        lum = rd16(m, a3 + d3);                     /* 0x0031A6 move.w (a3, d3.w), d2 */
        lum = (uint16_t)(lum + rd16(m, a3 + 2u + d4)); /* 0x0031AA add.w $2(a3, d4.w), d2 */
        lum = (uint16_t)(lum + rd16(m, a3 + 4u + d5)); /* 0x0031AE add.w $4(a3, d5.w), d2 */
        lum >>= 8;                                  /* 0x0031B2 lsr.w #$8, d2 */
        d2 = lum;

        d5 = (uint32_t)(uint8_t)d1;                 /* 0x0031B4..0x0031B6 */
        d6 = (uint32_t)(uint8_t)d0;                 /* 0x0031B8..0x0031BA */
        d5 = set_word(d5, (uint16_t)((uint16_t)d5 - (uint16_t)d6)); /* 0x0031BC */
        d5 = (uint32_t)((int32_t)(int16_t)d2 * (int32_t)(int16_t)d5); /* 0x0031BE muls.w d2, d5 */
        d5 = set_word(d5, (uint16_t)((int16_t)(uint16_t)d5 >> 8)); /* 0x0031C0 asr.w #$8, d5 */
        d5 = set_word(d5, (uint16_t)((uint16_t)d5 + (uint16_t)d6)); /* 0x0031C2 add.w d6, d5 */

        d4 = set_word(d4, (uint16_t)((uint16_t)d1 >> 8)); /* 0x0031C4..0x0031C6 */
        d6 = set_word(d6, (uint16_t)((uint16_t)d0 >> 8)); /* 0x0031C8..0x0031CA */
        d4 = set_word(d4, (uint16_t)((uint16_t)d4 - (uint16_t)d6)); /* 0x0031CC */
        d4 = (uint32_t)((int32_t)(int16_t)d2 * (int32_t)(int16_t)d4); /* 0x0031CE muls.w d2, d4 */
        d4 = set_word(d4, (uint16_t)((int16_t)(uint16_t)d4 >> 8)); /* 0x0031D0 asr.w #$8, d4 */
        d4 = set_word(d4, (uint16_t)((uint16_t)d4 + (uint16_t)d6)); /* 0x0031D2 add.w d6, d4 */

        d3 = (d1 >> 16) | (d1 << 16);               /* 0x0031D4..0x0031D6 */
        d3 = set_word(d3, (uint16_t)(d3 & 0xFFu));  /* 0x0031D8 */
        d6 = (d0 >> 16) | (d0 << 16);               /* 0x0031DC..0x0031DE */
        d6 = set_word(d6, (uint16_t)(d6 & 0xFFu));  /* 0x0031E0 */
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 - (uint16_t)d6)); /* 0x0031E4 */
        d3 = (uint32_t)((int32_t)(int16_t)d2 * (int32_t)(int16_t)d3); /* 0x0031E6 muls.w d2, d3 */
        d3 = set_word(d3, (uint16_t)((int16_t)(uint16_t)d3 >> 8)); /* 0x0031E8 asr.w #$8, d3 */
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 + (uint16_t)d6)); /* 0x0031EA add.w d6, d3 */

        a2 += 1u;                                   /* 0x0031EC addq.w #$1, a2 */
        wr8(m, a2++, (uint8_t)d3);                  /* 0x0031EE move.b d3, (a2)+ */
        wr8(m, a2++, (uint8_t)d4);                  /* 0x0031F0 move.b d4, (a2)+ */
        wr8(m, a2++, (uint8_t)d5);                  /* 0x0031F2 move.b d5, (a2)+ */

        d7 = set_word(d7, (uint16_t)((uint16_t)d7 - 1u)); /* 0x0031F4 dbra d7, $3190 */
        if ((uint16_t)d7 == 0xFFFFu) {
            break;
        }
    }

    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = d6;
    r->d[7] = d7;
    r->a[7] += 4u;                                  /* 0x0031F8 rts */
    return 0;
}

/* ROM 0x0030BC: post-alloc entry of 0x0030A4; initialize palette fade, call Pb_002F56, and unwind A6 frame. */
static int fn_0030BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (r->a[3] != 0xFFFFFFFFu) {                   /* 0x0030BC..0x0030C2 cmpa.l #$ffffffff, a3 ; beq.b $310c */
        uint16_t d0w, d1w, d5w;
        uint32_t sh;

        r->a[7] -= 12u;                             /* 0x0030C4 movem.l d2/d6/a3, -(a7) */
        wr32(m, r->a[7] + 0u, r->d[2]);
        wr32(m, r->a[7] + 4u, r->d[6]);
        wr32(m, r->a[7] + 8u, r->a[3]);

        wr16(m, r->a[3], (uint16_t)r->d[2]);        /* 0x0030C8 move.w d2, (a3) */
        d0w = (uint16_t)(rd16(m, a6 + 0x10u) << 6); /* 0x0030CA..0x0030CE */
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, r->a[3] + 4u, d0w);                 /* 0x0030D0 move.w d0, $4(a3) */
        r->a[1] = 0x00440000u + (uint32_t)(int32_t)(int16_t)d0w; /* 0x0030D4..0x0030DA */
        r->d[0] = rd32(m, a6 + 8u);                 /* 0x0030DC move.l $8(a6), d0 */
        r->d[1] = rd32(m, a6 + 0x0Cu);              /* 0x0030E0 move.l $c(a6), d1 */

        push_long(m, r, r->a[1]);                   /* 0x0030E4 movem.l a1, -(a7) */
        push_long(m, r, 0x000030ECu);               /* 0x0030E8 jsr $3180(pc) */
        fn_003180(m, r);

        r->a[1] = rd32(m, r->a[7]);                 /* 0x0030EC movem.l (a7)+, a1 */
        r->a[7] += 4u;

        r->d[2] = rd32(m, r->a[7] + 0u);            /* 0x0030F0 movem.l (a7)+, d2/d6/a3 */
        r->d[6] = rd32(m, r->a[7] + 4u);
        r->a[3] = rd32(m, r->a[7] + 8u);
        r->a[7] += 12u;

        d1w = rd16(m, a6 + 0x12u);                  /* 0x0030F4 move.w $12(a6), d1 */
        r->d[1] = set_word(r->d[1], d1w);
        sh = d1w & 63u;                             /* 0x0030F8..0x0030FA */
        d5w = (sh < 16u) ? (uint16_t)(1u << sh) : 0u;
        r->d[5] = d5w;
        wr16(m, r->a[3] + 2u, d5w);                 /* 0x0030FC move.w d5, $2(a3) */

        r->a[0] = r->a[1];                          /* 0x003100 movea.l a1, a0 */
        r->a[1] = 0x00405CA4u;                      /* 0x003102 lea.l $405ca4.l, a1 */
        push_long(m, r, 0x0000310Cu);               /* 0x003108 jsr $2f56(pc) */
        if (Pb_002F56(m, r) < 0) {
            return -1;
        }
    }

    /* 0x00310C movem.l (a7)+, d0-d7/a0-a4 */
    for (int i = 0; i < 8; i++) {
        r->d[i] = rd32(m, r->a[7] + (uint32_t)(i * 4));
    }
    for (int i = 0; i < 5; i++) {
        r->a[i] = rd32(m, r->a[7] + 32u + (uint32_t)(i * 4));
    }
    r->a[7] = a6;                                   /* 0x003110 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->sr &= 0xF0FFu;                               /* 0x003112 andi.w #$f0ff, sr */
    r->a[7] += 4u;                                  /* 0x003116 rts */
    return 0;
}

int Pb_04A9A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 24u;

    r->a[7] = save_sp;                              /* 0x04A9A6 movem.l d0-d4/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->a[0]);

    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]); /* 0x04A9AA move.w d0, d4 */

    for (;;) {
        uint32_t d3 = rd32(m, r->a[0]);             /* 0x04A9AC move.l (a0)+, d3 */
        r->a[0] += 4u;
        r->d[3] = d3;
        if (d3 == 0u) {                             /* 0x04A9AE beq.b $4a9cc */
            break;
        }
        r->d[1] = rd16(m, r->a[0]);                 /* 0x04A9B0,0x04A9B4 moveq #0,d1 ; move.w (a0)+,d1 */
        r->a[0] += 2u;
        r->d[2] = rd16(m, r->a[0]);                 /* 0x04A9B2,0x04A9B6 moveq #0,d2 ; move.w (a0)+,d2 */
        r->a[0] += 2u;

        push_word(m, r, (uint16_t)r->d[2]);         /* 0x04A9B8 move.w d2, -(a7) */
        push_word(m, r, (uint16_t)r->d[4]);         /* 0x04A9BA move.w d4, -(a7) */
        push_word(m, r, (uint16_t)r->d[1]);         /* 0x04A9BC move.w d1, -(a7) */
        push_long(m, r, r->d[3]);                   /* 0x04A9BE move.l d3, -(a7) */
        push_long(m, r, 0x0004A9C6u);               /* 0x04A9C0 jsr $30bc.l */
        if (fn_0030BC(m, r) < 0) {
            return -1;
        }
        r->a[7] += 10u;                             /* 0x04A9C6 lea.l $a(a7), a7 */
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x04A9CC movem.l (a7)+, d0-d4/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->a[0] = rd32(m, save_sp + 20u);
    r->a[7] = sp + 4u;                              /* 0x04A9D0 rts */
    return 0;
}
