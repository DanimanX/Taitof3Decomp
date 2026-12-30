/* ROM 0x08C9F6: render wave distortion to tilemap line scroll via 0x08C0A6, advance phase A4+0x18 by A4+0x1C, and transition to 0x08CA30 when zero. */
#include "pb_auto.h"

/* ROM 0x08BA14: map layer index D0.w & 3 to dirty-bit index via ROM table 0x08BA22. */
static int sub_08BA14(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)(r->d[0] & 3u);        /* 0x08BA14 andi.w #$3, d0 */

    r->d[0] = rd32(m, 0x0008BA22u + (uint32_t)d0w * 4u); /* 0x08BA18 move.l $8ba22(pc, d0.w*4), d0 */
    r->a[7] += 4u;                                  /* 0x08BA20 rts */
    return 0;
}

/* ROM 0x08BAEA: compute line-RAM pointer A0 for layer D0.w & 3, scroll A5-0x626, and row D1.w. */
static int sub_08BAEA(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)(r->d[0] & 3u);        /* 0x08BAEA andi.w #$3, d0 */
    uint32_t a0 = rd32(m, 0x0008BB00u + (uint32_t)d0w * 4u); /* 0x08BAEE movea.l $8bb00(pc, d0.w*4), a0 */
    int16_t d1s = (int16_t)(uint16_t)r->d[1];

    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x0626u); /* 0x08BAF6 adda.w -$626(a5), a0 */
    a0 += (uint32_t)(int32_t)d1s;                   /* 0x08BAFA adda.w d1, a0 */
    a0 += (uint32_t)(int32_t)d1s;                   /* 0x08BAFC adda.w d1, a0 */

    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x08BAFE rts */
    return 0;
}

/* ROM 0x08C0A6: fill tilemap line-scroll rows [arg1..arg2] with sine-table 0x00C9F6 wave using shift arg3, phase arg4, step arg5, accel arg6. */
static int sub_08C0A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6;
    uint32_t save_sp;
    uint32_t inner_sp;
    uint16_t d0w, d1w, d3w, d4w, d6w, d7w;
    uint32_t d0, d1, d2, a0, a1;
    uint32_t bit_off;

    push_long(m, r, r->a[6]);                       /* 0x08C0A6 link.w a6, #$0 */
    a6 = r->a[7];
    r->a[6] = a6;

    save_sp = a6 - 40u;                             /* 0x08C0AA movem.l d0-d7/a0-a1, -(a7) */
    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[5]);
    wr32(m, save_sp + 24u, r->d[6]);
    wr32(m, save_sp + 28u, r->d[7]);
    wr32(m, save_sp + 32u, r->a[0]);
    wr32(m, save_sp + 36u, r->a[1]);

    r->d[0] = set_word(r->d[0], rd16(m, a6 + 8u));  /* 0x08C0AE move.w $8(a6), d0 */
    push_long(m, r, 0x0008C0B6u);                   /* 0x08C0B2 bsr.w $8ba14 */
    sub_08BA14(m, r);

    inner_sp = r->a[7] - 12u;                       /* 0x08C0B6 movem.l d0-d1/a0, -(a7) */
    r->a[7] = inner_sp;
    wr32(m, inner_sp + 0u, r->d[0]);
    wr32(m, inner_sp + 4u, r->d[1]);
    wr32(m, inner_sp + 8u, r->a[0]);

    a0 = a5 + 0x2E18u;                              /* 0x08C0BA lea.l $2e18(a5), a0 */
    d0w = (uint16_t)r->d[0];
    push_word(m, r, d0w);                           /* 0x08C0BE move.w d0, -(a7) */
    d0w = rd16(m, r->a[7]);                         /* 0x08C0C0 move.w (a7)+, d0 */
    r->a[7] += 2u;
    d1w = (uint16_t)(d0w >> 3);                     /* 0x08C0C2..0x08C0C4 move.w d0, d1 ; lsr.w #$3, d1 */
    a0 += (uint32_t)(int32_t)(int16_t)d1w;          /* 0x08C0C6 adda.w d1, a0 */
    bit_off = (uint32_t)(d0w & 7u);                 /* 0x08C0C8 andi.w #$7, d0 */
    wr8(m, a0, rd8(m, a0) | (uint8_t)(1u << bit_off)); /* 0x08C0CC bset.b d0, (a0) */

    r->d[0] = rd32(m, inner_sp + 0u);               /* 0x08C0CE movem.l (a7)+, d0-d1/a0 */
    r->d[1] = rd32(m, inner_sp + 4u);
    r->a[0] = rd32(m, inner_sp + 8u);
    r->a[7] = inner_sp + 12u;

    r->d[0] = set_word(r->d[0], rd16(m, a6 + 8u));  /* 0x08C0D2 move.w $8(a6), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a6 + 10u)); /* 0x08C0D6 move.w $a(a6), d1 */
    push_long(m, r, 0x0008C0DEu);                   /* 0x08C0DA bsr.w $8baea */
    sub_08BAEA(m, r);

    a0 = r->a[0];
    d7w = rd16(m, a6 + 12u);                        /* 0x08C0DE move.w $c(a6), d7 */
    d6w = 2u;                                       /* 0x08C0E2 moveq #$2, d6 */
    d7w = (uint16_t)(d7w - (uint16_t)r->d[1]);      /* 0x08C0E4 sub.w d1, d7 */
    if ((int16_t)d7w < 0) {                         /* 0x08C0E6 bpl.b $8c0ec */
        d7w = (uint16_t)(-(int16_t)d7w);            /* 0x08C0E8 neg.w d7 */
        d6w = (uint16_t)(-(int16_t)d6w);            /* 0x08C0EA neg.w d6 */
    }

    d0 = rd32(m, a6 + 16u);                         /* 0x08C0EC move.l $10(a6), d0 */
    d1 = rd32(m, a6 + 20u);                         /* 0x08C0F0 move.l $14(a6), d1 */
    d2 = rd32(m, a6 + 24u);                         /* 0x08C0F4 move.l $18(a6), d2 */
    d3w = rd16(m, a6 + 14u);                        /* 0x08C0F8 move.w $e(a6), d3 */
    a1 = 0x0000C9F6u;                               /* 0x08C0FC lea.l $c9f6.l, a1 */

    for (;;) {
        uint32_t d4;
        uint32_t sh;

        d4w = (uint16_t)((d0 >> 16) & 0x00FFu);     /* 0x08C102..0x08C106 move.l d0, d4 ; swap d4 ; andi.w #$ff, d4 */
        d4 = (uint32_t)(int32_t)(int16_t)rd16(m, a1 + (uint32_t)d4w * 2u); /* 0x08C10A..0x08C10E */
        sh = (uint32_t)(d3w & 63u);                 /* 0x08C110 asl.l d3, d4 */
        d4 = (sh >= 32u) ? 0u : (d4 << sh);
        d4 = ((d4 & 0x80000000u) != 0u) ? ~((~d4) >> 8) : (d4 >> 8); /* 0x08C112 asr.l #$8, d4 */
        d4w = (uint16_t)((uint16_t)d4 ^ 0x003Fu);   /* 0x08C114 eori.w #$3f, d4 */
        wr16(m, a0, d4w);                           /* 0x08C118 move.w d4, (a0) */
        d0 += d1;                                   /* 0x08C11A add.l d1, d0 */
        d1 += d2;                                   /* 0x08C11C add.l d2, d1 */
        a0 += (uint32_t)(int32_t)(int16_t)d6w;      /* 0x08C11E adda.w d6, a0 */
        d7w--;                                      /* 0x08C120 dbra d7, $8c102 */
        if (d7w == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08C124 movem.l (a7)+, d0-d7/a0-a1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[5] = rd32(m, save_sp + 20u);
    r->d[6] = rd32(m, save_sp + 24u);
    r->d[7] = rd32(m, save_sp + 28u);
    r->a[0] = rd32(m, save_sp + 32u);
    r->a[1] = rd32(m, save_sp + 36u);
    r->a[7] = a6;                                   /* 0x08C128 unlk a6 */
    r->a[6] = rd32(m, a6);
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x08C12A rts */
    return 0;
}

int Pb_08C9F6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;
    uint32_t v;

    push_long(m, r, 0u);                            /* 0x08C9F6 move.l #$0, -(a7) */
    push_long(m, r, rd32(m, a4 + 0x18u));           /* 0x08C9FC move.l $18(a4), -(a7) */
    push_long(m, r, rd32(m, a4 + 0x14u));           /* 0x08CA00 move.l $14(a4), -(a7) */
    push_word(m, r, rd16(m, a4 + 0x24u));           /* 0x08CA04 move.w $24(a4), -(a7) */
    push_word(m, r, rd16(m, a4 + 0x08u));           /* 0x08CA08 move.w $8(a4), -(a7) */
    push_word(m, r, rd16(m, a4 + 0x04u));           /* 0x08CA0C move.w $4(a4), -(a7) */
    push_word(m, r, rd16(m, a4 + 0x2Cu));           /* 0x08CA10 move.w $2c(a4), -(a7) */
    push_long(m, r, 0x0008CA1Au);                   /* 0x08CA14 jsr $8c0a6.l */
    sub_08C0A6(m, r);
    r->a[7] += 20u;                                 /* 0x08CA1A lea.l $14(a7), a7 */

    d0 = rd32(m, a4 + 0x1Cu);                       /* 0x08CA1E move.l $1c(a4), d0 */
    r->d[0] = d0;
    v = rd32(m, a4 + 0x18u) + d0;                   /* 0x08CA22 add.l d0, $18(a4) */
    wr32(m, a4 + 0x18u, v);

    if (v != 0u) {                                  /* 0x08CA26 bne.b $8c9ee */
        wr32(m, a4, 0x0008C9F6u);                   /* 0x08C9EE move.l #$8c9f6, (a4) */
    } else {
        wr32(m, a4, 0x0008CA30u);                   /* 0x08CA28 move.l #$8ca30, (a4) */
    }
    r->a[7] += 4u;                                  /* 0x08C9F4 / 0x08CA2E rts */
    return 0;
}
