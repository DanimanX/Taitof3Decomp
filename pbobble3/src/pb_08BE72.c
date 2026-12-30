/* ROM 0x08BE72: fill tilemap attribute high byte (plane 0x628000..0x628600) and interpolated zoom word (plane 0x62A000..0x62A600) across arg1..arg2 with quadratic delta arg5/arg6. */
#include "pb_auto.h"

/* ROM 0x08BA86: compute tilemap address A0 in 0x628000..0x628600 for layer (D0.w & 3) at word offset D1.w plus A5-0x626. */
static int sub_08BA86(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = (uint16_t)(r->d[0] & 3u);         /* 0x08BA86 andi.w #$3, d0 */
    uint32_t a0 = rd32(m, 0x0008BA9Cu + (uint32_t)d0 * 4u); /* 0x08BA8A movea.l $8ba9c(pc, d0.w*4), a0 */
    int32_t d1 = (int32_t)(int16_t)(uint16_t)r->d[1];

    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x0626u); /* 0x08BA92 adda.w -$626(a5), a0 */
    a0 += (uint32_t)d1;                             /* 0x08BA96 adda.w d1, a0 */
    a0 += (uint32_t)d1;                             /* 0x08BA98 adda.w d1, a0 */

    r->d[0] = set_word(r->d[0], d0);
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x08BA9A rts */
    return 0;
}

/* ROM 0x08BAEA: compute tilemap address A0 in 0x62A000..0x62A600 for layer (D0.w & 3) at word offset D1.w plus A5-0x626. */
static int sub_08BAEA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = (uint16_t)(r->d[0] & 3u);         /* 0x08BAEA andi.w #$3, d0 */
    uint32_t a0 = rd32(m, 0x0008BB00u + (uint32_t)d0 * 4u); /* 0x08BAEE movea.l $8bb00(pc, d0.w*4), a0 */
    int32_t d1 = (int32_t)(int16_t)(uint16_t)r->d[1];

    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x0626u); /* 0x08BAF6 adda.w -$626(a5), a0 */
    a0 += (uint32_t)d1;                             /* 0x08BAFA adda.w d1, a0 */
    a0 += (uint32_t)d1;                             /* 0x08BAFC adda.w d1, a0 */

    r->d[0] = set_word(r->d[0], d0);
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x08BAFE rts */
    return 0;
}

/* ROM 0x08BC36: compute reciprocal via Pb_08BC16 then scaled zoom offset via Pb_08BBF2. */
static int sub_08BC36(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0008BC38u);                   /* 0x08BC36 bsr.b $8bc16 */
    if (Pb_08BC16(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x0008BC3Au);                   /* 0x08BC38 bsr.b $8bbf2 */
    if (Pb_08BBF2(m, r) < 0) {
        return -1;
    }
    r->a[7] += 4u;                                  /* 0x08BC3A rts */
    return 0;
}

int Pb_08BE72(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;                    /* 0x08BE72 link.w a6, #$0 */
    uint32_t save_sp = a6_frame - 44u;
    uint16_t arg0, arg1, arg2, arg3;
    uint16_t d6w, d7w;

    wr32(m, a6_frame, r->a[6]);
    r->a[6] = a6_frame;
    r->a[7] = save_sp;                              /* 0x08BE76 movem.l d0-d7/a0-a2, -(a7) */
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
    wr32(m, save_sp + 40u, r->a[2]);

    arg0 = rd16(m, a6_frame + 8u);                  /* 0x08BE7A move.w $8(a6), d0 */
    arg1 = rd16(m, a6_frame + 0x0Au);               /* 0x08BE7E move.w $a(a6), d1 */
    r->d[0] = set_word(r->d[0], arg0);
    r->d[1] = set_word(r->d[1], arg1);
    push_long(m, r, 0x0008BE86u);                   /* 0x08BE82 bsr.w $8baea */
    sub_08BAEA(m, r);
    r->a[1] = r->a[0];                              /* 0x08BE86 movea.l a0, a1 */

    push_long(m, r, 0x0008BE8Cu);                   /* 0x08BE88 bsr.w $8ba86 */
    sub_08BA86(m, r);

    r->d[3] = rd32(m, a6_frame + 0x10u);            /* 0x08BE8C move.l $10(a6), d3 */
    r->d[4] = rd32(m, a6_frame + 0x14u);            /* 0x08BE90 move.l $14(a6), d4 */
    r->d[5] = rd32(m, a6_frame + 0x18u);            /* 0x08BE94 move.l $18(a6), d5 */
    r->d[6] = 2u;                                   /* 0x08BE98 moveq #$2, d6 */
    arg2 = rd16(m, a6_frame + 0x0Cu);               /* 0x08BE9A move.w $c(a6), d7 */
    d6w = 2u;
    d7w = (uint16_t)(arg2 - (uint16_t)r->d[1]);     /* 0x08BE9E sub.w d1, d7 */
    if ((d7w & 0x8000u) != 0u) {                    /* 0x08BEA0 bpl.b $8bea6 */
        d6w = (uint16_t)(-(int16_t)d6w);            /* 0x08BEA2 neg.w d6 */
        d7w = (uint16_t)(-(int16_t)d7w);            /* 0x08BEA4 neg.w d7 */
    }
    r->d[6] = set_word(r->d[6], d6w);
    r->d[7] = set_word(r->d[7], d7w);

    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]); /* 0x08BEA6 move.w d0, d1 */
    arg3 = rd16(m, a6_frame + 0x0Eu);               /* 0x08BEA8 move.w $e(a6), d2 */
    r->d[2] = (uint32_t)(int32_t)(int16_t)(arg3 + 0x0017u); /* 0x08BEAC..0x08BEB0 addi.w #$17, d2 ; ext.l d2 */

    for (;;) {                                      /* 0x08BEB2..0x08BEDA */
        uint32_t d1_swapped;
        uint16_t w;

        r->d[0] = r->d[3];                          /* 0x08BEB2 move.l d3, d0 */
        push_long(m, r, 0x0008BEB8u);               /* 0x08BEB4 bsr.w $8bbd8 */
        if (Pb_08BBD8(m, r) < 0) {
            return -1;
        }
        r->a[7] -= 4u;                              /* 0x08BEB8 movem.l d0, -(a7) */
        wr32(m, r->a[7], r->d[0]);

        d1_swapped = (r->d[1] >> 16) | (r->d[1] << 16); /* 0x08BEBC swap d1 */
        w = rd16(m, r->a[0]);                       /* 0x08BEBE move.w (a0), d1 */
        w = (uint16_t)((w & 0x00FFu) | ((r->d[0] & 0x00FFu) << 8)); /* 0x08BEC0 bfins d0, d1{16:8} */
        wr16(m, r->a[0], w);                        /* 0x08BEC4 move.w d1, (a0) */
        r->d[1] = ((uint32_t)w << 16) | (d1_swapped >> 16); /* 0x08BEC6 swap d1 */

        r->d[0] = rd32(m, r->a[7]);                 /* 0x08BEC8 movem.l (a7)+, d0 */
        r->a[7] += 4u;

        push_long(m, r, 0x0008BED0u);               /* 0x08BECC bsr.w $8bc36 */
        if (sub_08BC36(m, r) < 0) {
            return -1;
        }
        wr16(m, r->a[1], (uint16_t)r->d[0]);        /* 0x08BED0 move.w d0, (a1) */

        r->d[3] += r->d[4];                         /* 0x08BED2 add.l d4, d3 */
        r->d[4] += r->d[5];                         /* 0x08BED4 add.l d5, d4 */
        r->a[0] += (uint32_t)(int32_t)(int16_t)d6w; /* 0x08BED6 adda.w d6, a0 */
        r->a[1] += (uint32_t)(int32_t)(int16_t)d6w; /* 0x08BED8 adda.w d6, a1 */
        if (d7w == 0u) {                            /* 0x08BEDA dbra d7, $8beb2 */
            break;
        }
        d7w--;
        r->d[7] = set_word(r->d[7], d7w);
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08BEDE movem.l (a7)+, d0-d7/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[5] = rd32(m, save_sp + 20u);
    r->d[6] = rd32(m, save_sp + 24u);
    r->d[7] = rd32(m, save_sp + 28u);
    r->a[0] = rd32(m, save_sp + 32u);
    r->a[1] = rd32(m, save_sp + 36u);
    r->a[2] = rd32(m, save_sp + 40u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x08BEE2 unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x08BEE4 rts */
    return 0;
}
