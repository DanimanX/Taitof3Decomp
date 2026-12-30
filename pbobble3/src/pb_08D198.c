/* ROM 0x08D198: advance raster-wave phase A5+0x2F8E by step A5+0x2F92 and fill plane A5+0x2F96 line-scroll rows 0..0xE7 via 0x08C0A6. */
#include "pb_auto.h"

/* ROM 0x08BA14: map plane index D0.w & 3 to dirty-bit word (long entry at 0x08BA22). */
static int sub_08BA14(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)r->d[0] & 3u;          /* 0x08BA14 andi.w #$3, d0 */
    r->d[0] = rd32(m, 0x0008BA22u + (uint32_t)idx * 4u); /* 0x08BA18 move.l $8ba22(pc, d0.w*4), d0 */
    r->a[7] += 4u;                                  /* 0x08BA20 rts */
    return 0;
}

/* ROM 0x08BAEA: compute line-RAM pointer in A0 for plane D0.w & 3 and row D1.w using A5-0x626 base offset. */
static int sub_08BAEA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t idx = (uint16_t)r->d[0] & 3u;          /* 0x08BAEA andi.w #$3, d0 */
    uint32_t a0 = rd32(m, 0x0008BB00u + (uint32_t)idx * 4u); /* 0x08BAEE movea.l $8bb00(pc, d0.w*4), a0 */
    int32_t d1s = (int32_t)(int16_t)r->d[1];

    r->d[0] = set_word(r->d[0], idx);
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x0626u); /* 0x08BAF6 adda.w -$626(a5), a0 */
    a0 += (uint32_t)(d1s * 2);                      /* 0x08BAFA..0x08BAFC adda.w d1, a0 ; adda.w d1, a0 */
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x08BAFE rts */
    return 0;
}

/* ROM 0x08C0A6: mark plane dirty bit in A5+0x2E18 and write sine-wave scroll table into line RAM rows y0..y1. */
static int sub_08C0A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t save_sp = a6_frame - 40u;
    uint16_t arg_plane, arg_y0, arg_y1, d7w, d3w;
    int16_t d6w;
    uint32_t d0, d1, d2, a0, a1;
    int i;

    wr32(m, a6_frame, r->a[6]);                     /* 0x08C0A6 link.w a6, #$0 */
    r->a[6] = a6_frame;

    r->a[7] = save_sp;                              /* 0x08C0AA movem.l d0-d7/a0-a1, -(a7) */
    for (i = 0; i < 8; i++) {
        wr32(m, save_sp + (uint32_t)(i * 4), r->d[i]);
    }
    wr32(m, save_sp + 32u, r->a[0]);
    wr32(m, save_sp + 36u, r->a[1]);

    arg_plane = rd16(m, a6_frame + 8u);             /* 0x08C0AE move.w $8(a6), d0 */
    r->d[0] = set_word(r->d[0], arg_plane);
    push_long(m, r, 0x0008C0B6u);                   /* 0x08C0B2 bsr.w $8ba14 */
    sub_08BA14(m, r);

    r->a[7] -= 12u;                                 /* 0x08C0B6 movem.l d0-d1/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);

    r->a[0] = a5 + 0x2E18u;                         /* 0x08C0BA lea.l $2e18(a5), a0 */
    push_word(m, r, (uint16_t)r->d[0]);             /* 0x08C0BE move.w d0, -(a7) */
    r->a[7] += 2u;                                  /* 0x08C0C0 move.w (a7)+, d0 */
    {
        uint16_t bit_w = (uint16_t)r->d[0];
        uint16_t byte_off = (uint16_t)(bit_w >> 3); /* 0x08C0C2..0x08C0C4 move.w d0, d1 ; lsr.w #$3, d1 */
        uint32_t ptr = r->a[0] + (uint32_t)(int32_t)(int16_t)byte_off; /* 0x08C0C6 adda.w d1, a0 */
        uint8_t bit_mask = (uint8_t)(1u << (bit_w & 7u)); /* 0x08C0C8..0x08C0CC andi.w #$7, d0 ; bset.b d0, (a0) */
        wr8(m, ptr, (uint8_t)(rd8(m, ptr) | bit_mask));
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x08C0CE movem.l (a7)+, d0-d1/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;

    arg_y0 = rd16(m, a6_frame + 10u);
    r->d[0] = set_word(r->d[0], arg_plane);         /* 0x08C0D2 move.w $8(a6), d0 */
    r->d[1] = set_word(r->d[1], arg_y0);            /* 0x08C0D6 move.w $a(a6), d1 */
    push_long(m, r, 0x0008C0DEu);                   /* 0x08C0DA bsr.w $8baea */
    sub_08BAEA(m, r);
    a0 = r->a[0];

    arg_y1 = rd16(m, a6_frame + 12u);               /* 0x08C0DE move.w $c(a6), d7 */
    d6w = 2;                                        /* 0x08C0E2 moveq #$2, d6 */
    d7w = (uint16_t)(arg_y1 - arg_y0);              /* 0x08C0E4 sub.w d1, d7 */
    if ((int16_t)d7w < 0) {                         /* 0x08C0E6 bpl.b $8c0ec */
        d7w = (uint16_t)(-(int16_t)d7w);            /* 0x08C0E8 (no capture reaches it yet, not counted) */
        d6w = -2;                                   /* 0x08C0EA (no capture reaches it yet, not counted) */
    }

    d0 = rd32(m, a6_frame + 16u);                   /* 0x08C0EC move.l $10(a6), d0 */
    d1 = rd32(m, a6_frame + 20u);                   /* 0x08C0F0 move.l $14(a6), d1 */
    d2 = rd32(m, a6_frame + 24u);                   /* 0x08C0F4 move.l $18(a6), d2 */
    d3w = rd16(m, a6_frame + 14u);                  /* 0x08C0F8 move.w $e(a6), d3 */
    a1 = 0x0000C9F6u;                               /* 0x08C0FC lea.l $c9f6.l, a1 */

    for (;;) {
        uint16_t idx = (uint16_t)((d0 >> 16) & 0xFFu); /* 0x08C102..0x08C106 */
        uint32_t d4 = (uint32_t)(int32_t)(int16_t)rd16(m, a1 + (uint32_t)idx * 2u); /* 0x08C10A..0x08C10E */
        uint32_t sh = d3w & 63u;
        int32_t shifted = (sh >= 32u) ? 0 : (int32_t)(d4 << sh); /* 0x08C110 asl.l d3, d4 */
        uint16_t out = (uint16_t)((uint16_t)(shifted >> 8) ^ 0x003Fu); /* 0x08C112..0x08C114 asr.l #8, d4 ; eori.w #$3f, d4 */

        wr16(m, a0, out);                           /* 0x08C118 move.w d4, (a0) */
        d0 += d1;                                   /* 0x08C11A add.l d1, d0 */
        d1 += d2;                                   /* 0x08C11C add.l d2, d1 */
        a0 += (uint32_t)(int32_t)d6w;               /* 0x08C11E adda.w d6, a0 */
        if (d7w == 0u) {                            /* 0x08C120 dbra d7, $8c102 */
            break;
        }
        d7w--;
    }

    for (i = 0; i < 8; i++) {                       /* 0x08C124 movem.l (a7)+, d0-d7/a0-a1 */
        r->d[i] = rd32(m, save_sp + (uint32_t)(i * 4));
    }
    r->a[0] = rd32(m, save_sp + 32u);
    r->a[1] = rd32(m, save_sp + 36u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x08C128 unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x08C12A rts */
    return 0;
}

int Pb_08D198(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t step = rd32(m, a5 + 0x2F92u);          /* 0x08D19C move.l $2f92(a5), d0 */

    push_long(m, r, r->d[0]);                       /* 0x08D198 movem.l d0, -(a7) */
    wr32(m, a5 + 0x2F8Eu, rd32(m, a5 + 0x2F8Eu) + step); /* 0x08D1A0 add.l d0, $2f8e(a5) */

    push_long(m, r, 0u);                            /* 0x08D1A4 move.l #$0, -(a7) */
    push_long(m, r, rd32(m, a5 + 0x2F92u));         /* 0x08D1AA move.l $2f92(a5), -(a7) */
    push_long(m, r, rd32(m, a5 + 0x2F8Eu));         /* 0x08D1AE move.l $2f8e(a5), -(a7) */
    push_word(m, r, rd16(m, a5 + 0x2F88u));         /* 0x08D1B2 move.w $2f88(a5), -(a7) */
    push_word(m, r, 0x00E7u);                       /* 0x08D1B6 move.w #$e7, -(a7) */
    push_word(m, r, 0u);                            /* 0x08D1BA move.w #$0, -(a7) */
    push_word(m, r, rd16(m, a5 + 0x2F96u));         /* 0x08D1BE move.w $2f96(a5), -(a7) */

    r->d[0] = step;
    push_long(m, r, 0x0008D1C8u);                   /* 0x08D1C2 jsr $8c0a6.l */
    sub_08C0A6(m, r);
    r->a[7] += 20u;                                 /* 0x08D1C8 lea.l $14(a7), a7 */

    r->d[0] = rd32(m, sp - 4u);                     /* 0x08D1CC movem.l (a7)+, d0 */
    r->a[7] = sp + 4u;                              /* 0x08D1D0 rts */
    return 0;
}
