/* ROM 0x08BE10: fill tilemap attribute high byte (plane 0x628000..0x628600) and scale word (plane 0x62A000..0x62A600) across arg1..arg2. */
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

int Pb_08BE10(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;                    /* 0x08BE10 link.w a6, #$0 */
    uint32_t save_sp = a6_frame - 32u;
    uint16_t arg0, arg1, arg2, arg3;
    uint32_t arg4, d2, a0, a1;
    uint16_t d3w, d4w, d5w, d0w;

    wr32(m, a6_frame, r->a[6]);
    r->a[6] = a6_frame;
    r->a[7] = save_sp;                              /* 0x08BE14 movem.l d0-d5/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[5]);
    wr32(m, save_sp + 24u, r->a[0]);
    wr32(m, save_sp + 28u, r->a[1]);

    arg0 = rd16(m, a6_frame + 8u);                  /* 0x08BE18 move.w $8(a6), d0 */
    arg1 = rd16(m, a6_frame + 0x0Au);               /* 0x08BE1C move.w $a(a6), d1 */
    r->d[0] = set_word(r->d[0], arg0);
    r->d[1] = set_word(r->d[1], arg1);
    push_long(m, r, 0x0008BE24u);                   /* 0x08BE20 bsr.w $8baea */
    sub_08BAEA(m, r);
    a1 = r->a[0];                                   /* 0x08BE24 movea.l a0, a1 */

    push_long(m, r, 0x0008BE2Au);                   /* 0x08BE26 bsr.w $8ba86 */
    sub_08BA86(m, r);
    a0 = r->a[0];

    arg3 = rd16(m, a6_frame + 0x0Eu);               /* 0x08BE2A move.w $e(a6), d2 */
    d2 = (uint32_t)(int32_t)(int16_t)(arg3 + 0x0017u); /* 0x08BE2E..0x08BE32 addi.w #$17, d2 ; ext.l d2 */
    arg4 = rd32(m, a6_frame + 0x10u);               /* 0x08BE34 move.l $10(a6), d0 */

    r->d[0] = arg4;
    r->d[2] = d2;
    push_long(m, r, 0x0008BE3Cu);                   /* 0x08BE38 bsr.w $8bbd8 */
    if (Pb_08BBD8(m, r) < 0) {
        return -1;
    }
    d3w = (uint16_t)r->d[0];                        /* 0x08BE3C move.w d0, d3 */

    r->d[3] = set_word(r->d[3], d3w);
    r->d[1] = set_word(r->d[1], arg0);              /* 0x08BE3E move.w $8(a6), d1 */
    push_long(m, r, 0x0008BE46u);                   /* 0x08BE42 bsr.w $8bc36 */
    if (sub_08BC36(m, r) < 0) {
        return -1;
    }
    d0w = (uint16_t)r->d[0];

    d4w = 2u;                                       /* 0x08BE46 move.w #$2, d4 */
    arg2 = rd16(m, a6_frame + 0x0Cu);               /* 0x08BE4A move.w $c(a6), d5 */
    d5w = (uint16_t)(arg2 - arg1);                  /* 0x08BE4E sub.w $a(a6), d5 */
    if ((d5w & 0x8000u) != 0u) {                    /* 0x08BE52 bpl.b $8be58 */
        d4w = (uint16_t)(-(int16_t)d4w);            /* 0x08BE54 neg.w d4 */
        d5w = (uint16_t)(-(int16_t)d5w);            /* 0x08BE56 neg.w d5 */
    }

    for (;;) {                                      /* 0x08BE58..0x08BE66 */
        uint16_t w = rd16(m, a0);                   /* 0x08BE58 move.w (a0), d2 */
        w = (uint16_t)((w & 0x00FFu) | ((d3w & 0x00FFu) << 8)); /* 0x08BE5A bfins d3, d2{16:8} */
        wr16(m, a0, w);                             /* 0x08BE5E move.w d2, (a0) */
        wr16(m, a1, d0w);                           /* 0x08BE60 move.w d0, (a1) */
        a0 += (uint32_t)(int32_t)(int16_t)d4w;      /* 0x08BE62 adda.w d4, a0 */
        a1 += (uint32_t)(int32_t)(int16_t)d4w;      /* 0x08BE64 adda.w d4, a1 */
        if (d5w == 0u) {                            /* 0x08BE66 dbra d5, $8be58 */
            break;
        }
        d5w--;
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08BE6A movem.l (a7)+, d0-d5/a0-a1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[5] = rd32(m, save_sp + 20u);
    r->a[0] = rd32(m, save_sp + 24u);
    r->a[1] = rd32(m, save_sp + 28u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x08BE6E unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x08BE70 rts */
    return 0;
}
