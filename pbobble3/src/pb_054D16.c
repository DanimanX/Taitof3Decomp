/* ROM 0x054D16: draw an 8-sprite radial ring around (D0.w, D1.w) using angle A5-0x622 and ROM table 0x054D70 via sub_0558FE. */
#include "pb_auto.h"

/* ROM 0x0558FE: clip sprite bounds against screen (320x232) and camera A5+0x2FDA/0x2FDE before calling 0x12BD1E. */
static int sub_0558FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t save_sp = a6_frame - 28u;
    uint32_t a0;
    uint16_t d0w, d1w, d2w, d3w;

    /* 0x0558FE link.w a6, #$0 */
    wr32(m, a6_frame, r->a[6]);
    r->a[6] = a6_frame;

    /* 0x055902 movem.l d0-d5/a0, -(a7) */
    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[5]);
    wr32(m, save_sp + 24u, r->a[0]);

    a0 = rd32(m, a6_frame + 8u);                    /* 0x055906 movea.l $8(a6), a0 */
    d0w = (uint16_t)(rd16(m, a6_frame + 12u) + 0x00A0u); /* 0x05590A..0x05590E */
    d1w = (uint16_t)(0x0098u - rd16(m, a6_frame + 14u)); /* 0x055912..0x055916 */

    d2w = (uint16_t)(((uint16_t)rd8(m, a0 + 1u) + 1u) << 3); /* 0x05591A..0x055928 */
    d3w = (uint16_t)(((uint16_t)rd8(m, a0) + 1u) << 4);      /* 0x05591C..0x05592A */

    d0w = (uint16_t)(d0w - d2w);                    /* 0x05592C sub.w d2, d0 */
    d1w = (uint16_t)(d1w - d3w);                    /* 0x05592E sub.w d3, d1 */
    d0w = (uint16_t)(d0w - rd16(m, a5 + 0x2FDAu));  /* 0x055930 sub.w $2fda(a5), d0 */
    d1w = (uint16_t)(d1w + rd16(m, a5 + 0x2FDEu));  /* 0x055934 add.w $2fde(a5), d1 */

    if ((int16_t)d0w <= (int16_t)0x0140 &&          /* 0x055938..0x05593C cmpi.w #$140, d0 ; bgt.b $55976 */
        (int16_t)d1w <= (int16_t)0x00E8) {          /* 0x05593E..0x055942 cmpi.w #$e8, d1 ; bgt.b $55976 */
        d2w = (uint16_t)(-(int16_t)(uint16_t)(d2w << 1)); /* 0x055944..0x055946 lsl.w #1, d2 ; neg.w d2 */
        d3w = (uint16_t)(-(int16_t)d3w);            /* 0x055948 neg.w d3 */
        if ((int16_t)d0w > (int16_t)d2w &&          /* 0x05594A..0x05594C cmp.w d2, d0 ; ble.b $55976 */
            (int16_t)d1w > (int16_t)d3w) {          /* 0x05594E..0x055950 cmp.w d3, d1 ; ble.b $55976 */
            /* 0x055952..0x055972 (no capture reaches it yet, not counted; 0x12BD1E is data in pbobble3) */
            r->a[0] = a0;
            r->d[0] = set_word(r->d[0], d0w);
            r->d[1] = set_word(r->d[1], d1w);
            r->d[2] = d2w;
            r->d[3] = d3w;
            d2w = (uint16_t)(-(int16_t)rd16(m, a6_frame + 0x16u)); /* 0x055952..0x055956 */
            r->d[2] = set_word(r->d[2], d2w);
            push_word(m, r, d2w);                   /* 0x055958 move.w d2, -(a7) */
            push_word(m, r, rd16(m, a6_frame + 0x14u)); /* 0x05595A move.w $14(a6), -(a7) */
            push_word(m, r, rd16(m, a6_frame + 0x12u)); /* 0x05595E move.w $12(a6), -(a7) */
            push_word(m, r, rd16(m, a6_frame + 0x10u)); /* 0x055962 move.w $10(a6), -(a7) */
            push_word(m, r, d1w);                   /* 0x055966 move.w d1, -(a7) */
            push_word(m, r, d0w);                   /* 0x055968 move.w d0, -(a7) */
            push_long(m, r, a0);                    /* 0x05596A move.l a0, -(a7) */
            push_long(m, r, 0x00055972u);           /* 0x05596C jsr $12bd1e.l */
            return -1;
        }
    }

    /* 0x055976 movem.l (a7)+, d0-d5/a0 */
    r->d[0] = rd32(m, save_sp + 0u);
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[5] = rd32(m, save_sp + 20u);
    r->a[0] = rd32(m, save_sp + 24u);

    r->a[6] = rd32(m, a6_frame);                    /* 0x05597A unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x05597C rts */
    return 0;
}

int Pb_054D16(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 32u;
    uint16_t base_x = (uint16_t)r->d[0];
    uint16_t base_y = (uint16_t)r->d[1];
    uint16_t d6w, d7w;

    /* 0x054D16 movem.l d0-d7, -(a7) */
    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[5]);
    wr32(m, save_sp + 24u, r->d[6]);
    wr32(m, save_sp + 28u, r->d[7]);

    d6w = (uint16_t)(-(int16_t)rd16(m, a5 - 0x0622u)) & 0x00FFu; /* 0x054D1A..0x054D20 */
    d7w = 7u;                                       /* 0x054D24 move.w #$7, d7 */

    for (;;) {
        int32_t off = (int32_t)(int16_t)d6w * 4;
        uint16_t d5w = rd16(m, (uint32_t)(0x00054D72u + off)); /* 0x054D28 (d8, pc, d6.w*4) */
        uint16_t d4w = rd16(m, (uint32_t)(0x00054D70u + off)); /* 0x054D30 (d8, pc, d6.w*4) */
        uint32_t d3;

        d3 = (uint32_t)d6w << 9;                   /* 0x054D38..0x054D3E moveq #0,d3 ; move.w d6,d3 ; lsl.l #8,d3 ; lsl.l #1,d3 */
        d3 = (d3 >> 16) | (d3 << 16);               /* 0x054D40 swap d3 */
        d3 ^= 0x00000001u;                          /* 0x054D42 eori.w #$1, d3 */

        d4w = (uint16_t)(d4w + base_x);             /* 0x054D46 add.w d0, d4 */
        d5w = (uint16_t)(d5w + base_y);             /* 0x054D48 add.w d1, d5 */

        r->d[3] = d3;
        r->d[4] = set_word(r->d[4], d4w);
        r->d[5] = set_word(r->d[5], d5w);
        r->d[6] = set_word(r->d[6], d6w);
        r->d[7] = set_word(r->d[7], d7w);

        push_word(m, r, d5w);                       /* 0x054D4A move.w d5, -(a7) */
        push_word(m, r, (uint16_t)r->d[2]);         /* 0x054D4C move.w d2, -(a7) */
        push_word(m, r, (uint16_t)d3);              /* 0x054D4E move.w d3, -(a7) */
        push_word(m, r, 0x0000u);                   /* 0x054D50 move.w #$0, -(a7) */
        push_word(m, r, d5w);                       /* 0x054D54 move.w d5, -(a7) */
        push_word(m, r, d4w);                       /* 0x054D56 move.w d4, -(a7) */
        push_long(m, r, r->a[0]);                   /* 0x054D58 move.l a0, -(a7) */
        push_long(m, r, 0x00054D5Eu);               /* 0x054D5A bsr.w $558fe */
        if (sub_0558FE(m, r) < 0) {
            return -1;
        }
        r->a[7] += 16u;                             /* 0x054D5E lea.l $10(a7), a7 */

        d6w = (d6w & 0xFF00u) | (uint8_t)(d6w + 0x20u); /* 0x054D62 addi.b #$20, d6 */
        if (d7w == 0u) {                            /* 0x054D66 dbra d7, $54d28 */
            break;
        }
        d7w--;
    }

    /* 0x054D6A movem.l (a7)+, d0-d7 */
    r->d[0] = rd32(m, save_sp + 0u);
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[5] = rd32(m, save_sp + 20u);
    r->d[6] = rd32(m, save_sp + 24u);
    r->d[7] = rd32(m, save_sp + 28u);
    r->a[7] = sp + 4u;                              /* 0x054D6E rts */
    return 0;
}
