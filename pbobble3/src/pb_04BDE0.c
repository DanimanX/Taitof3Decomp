/* ROM 0x04BDE0: mark plane bit in A5+0x2DA4 and write sine-table wave values (0xC868) with quadratic phase into line RAM [arg1..arg2] via 0x04B74E/0x04B824. */
#include "pb_auto.h"

/* ROM 0x04B74E: look up long bit-index pair for plane (D0 & 3) from ROM table 0x04B75C. */
static int sub_04B74E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)(r->d[0] & 3u);        /* 0x04B74E andi.w #$3, d0 */

    r->d[0] = rd32(m, 0x0004B75Cu + (uint32_t)d0w * 4u); /* 0x04B752 move.l $4b75c(pc, d0.w*4), d0 */
    r->a[7] += 4u;                                  /* 0x04B75A rts */
    return 0;
}

/* ROM 0x04B824: compute line RAM pointer A0 for plane (D0 & 3) at offset (A5-0x626) + 2*D1.w. */
static int sub_04B824(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)(r->d[0] & 3u);        /* 0x04B824 andi.w #$3, d0 */
    uint32_t a0 = rd32(m, 0x0004B83Au + (uint32_t)d0w * 4u); /* 0x04B828 movea.l $4b83a(pc, d0.w*4), a0 */
    uint32_t d1_ext = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1];

    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x0626u); /* 0x04B830 adda.w -$626(a5), a0 */
    a0 += d1_ext;                                   /* 0x04B834 adda.w d1, a0 */
    a0 += d1_ext;                                   /* 0x04B836 adda.w d1, a0 */

    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x04B838 rts */
    return 0;
}

int Pb_04BDE0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;                    /* 0x04BDE0 link.w a6, #$0 */
    uint32_t save_sp = a6_frame - 40u;
    uint32_t inner_sp;
    uint16_t d0w, d1w, d6w, d7w, sh;
    uint32_t d0, d1, d2, a0;

    wr32(m, a6_frame, r->a[6]);
    r->a[6] = a6_frame;
    r->a[7] = save_sp;                              /* 0x04BDE4 movem.l d0-d7/a0-a1, -(a7) */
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

    r->d[0] = set_word(r->d[0], rd16(m, a6_frame + 8u)); /* 0x04BDE8 move.w $8(a6), d0 */
    push_long(m, r, 0x0004BDF0u);                   /* 0x04BDEC bsr.w $4b74e */
    sub_04B74E(m, r);

    inner_sp = save_sp - 12u;                       /* 0x04BDF0 movem.l d0-d1/a0, -(a7) */
    r->a[7] = inner_sp;
    wr32(m, inner_sp + 0u, r->d[0]);
    wr32(m, inner_sp + 4u, r->d[1]);
    wr32(m, inner_sp + 8u, r->a[0]);

    a0 = a5 + 0x2DA4u;                              /* 0x04BDF4 lea.l $2da4(a5), a0 */
    d0w = (uint16_t)r->d[0];                        /* 0x04BDF8..0x04BDFA move.w d0,-(a7) ; move.w (a7)+,d0 */
    wr16(m, inner_sp - 2u, d0w);
    d1w = (uint16_t)(d0w >> 3);                     /* 0x04BDFC..0x04BDFE move.w d0, d1 ; lsr.w #$3, d1 */
    a0 += (uint32_t)(int32_t)(int16_t)d1w;          /* 0x04BE00 adda.w d1, a0 */
    d0w &= 0x0007u;                                 /* 0x04BE02 andi.w #$7, d0 */
    wr8(m, a0, (uint8_t)(rd8(m, a0) | (uint8_t)(1u << d0w))); /* 0x04BE06 bset.b d0, (a0) */

    r->d[0] = rd32(m, inner_sp + 0u);               /* 0x04BE08 movem.l (a7)+, d0-d1/a0 */
    r->d[1] = rd32(m, inner_sp + 4u);
    r->a[0] = rd32(m, inner_sp + 8u);
    r->a[7] = save_sp;

    d0w = rd16(m, a6_frame + 8u);                   /* 0x04BE0C move.w $8(a6), d0 */
    d1w = rd16(m, a6_frame + 0x0Au);                /* 0x04BE10 move.w $a(a6), d1 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    push_long(m, r, 0x0004BE18u);                   /* 0x04BE14 bsr.w $4b824 */
    sub_04B824(m, r);
    a0 = r->a[0];

    d7w = rd16(m, a6_frame + 0x0Cu);                /* 0x04BE18 move.w $c(a6), d7 */
    d6w = 2u;                                       /* 0x04BE1C moveq #$2, d6 */
    d7w = (uint16_t)(d7w - (uint16_t)r->d[1]);      /* 0x04BE1E sub.w d1, d7 */
    if ((d7w & 0x8000u) != 0u) {                    /* 0x04BE20 bpl.b $4be26 */
        d7w = (uint16_t)(-(int16_t)d7w);            /* 0x04BE22 neg.w d7 */
        d6w = (uint16_t)(-(int16_t)d6w);            /* 0x04BE24 neg.w d6 */
    }

    d0 = rd32(m, a6_frame + 0x10u);                 /* 0x04BE26 move.l $10(a6), d0 */
    d1 = rd32(m, a6_frame + 0x14u);                 /* 0x04BE2A move.l $14(a6), d1 */
    d2 = rd32(m, a6_frame + 0x18u);                 /* 0x04BE2E move.l $18(a6), d2 */
    sh = (uint16_t)(rd16(m, a6_frame + 0x0Eu) & 63u); /* 0x04BE32 move.w $e(a6), d3 */

    for (;;) {
        uint16_t idx = (uint16_t)((d0 >> 16) & 0xFFu); /* 0x04BE3C..0x04BE40 */
        uint32_t d4 = (uint32_t)(int32_t)(int16_t)rd16(m, 0x0000C868u + (uint32_t)idx * 2u); /* 0x04BE44..0x04BE48 */

        d4 = (sh >= 32u) ? 0u : (d4 << sh);         /* 0x04BE4A asl.l d3, d4 */
        d4 = (uint32_t)((int32_t)d4 >> 8);          /* 0x04BE4C asr.l #$8, d4 */
        wr16(m, a0, (uint16_t)(d4 ^ 0x003Fu));      /* 0x04BE4E..0x04BE52 eori.w #$3f, d4 ; move.w d4, (a0) */
        d0 += d1;                                   /* 0x04BE54 add.l d1, d0 */
        d1 += d2;                                   /* 0x04BE56 add.l d2, d1 */
        a0 += (uint32_t)(int32_t)(int16_t)d6w;      /* 0x04BE58 adda.w d6, a0 */
        d7w = (uint16_t)(d7w - 1u);                 /* 0x04BE5A dbra d7, $4be3c */
        if (d7w == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x04BE5E movem.l (a7)+, d0-d7/a0-a1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[5] = rd32(m, save_sp + 20u);
    r->d[6] = rd32(m, save_sp + 24u);
    r->d[7] = rd32(m, save_sp + 28u);
    r->a[0] = rd32(m, save_sp + 32u);
    r->a[1] = rd32(m, save_sp + 36u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x04BE62 unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x04BE64 rts */
    return 0;
}
