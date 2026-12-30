/* ROM 0x0AC604: advance next-bubble animation on player object A0 (from A0+0x11) and return palette/sprite ID in D2.w and frame pointer in A1. */
#include "pb_auto.h"

/* ROM 0x000F1E: advance LCG RNG at A5-0x250A and return high word in D0.w. */
static int sub_000F1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x250Au;
    uint32_t d0 = (uint32_t)((int32_t)rd32(m, addr) * 7) + 5u; /* 0x000F1E..0x000F2A */
    wr32(m, addr, d0);                                  /* 0x000F2C */
    r->d[0] = (d0 >> 16) | (d0 << 16);                  /* 0x000F30 swap d0 */
    r->a[7] += 4u;                                      /* 0x000F32 rts */
    return 0;
}

/* ROM 0x0AE0E8: advance animation timer/frame on object A0 for table entry D2.w -> A1/D2.w. */
static int sub_0AE0E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1;
    uint16_t d2w;
    uint8_t d0b, d1b;

    r->a[7] -= 8u;                                      /* 0x0AE0E8 movem.l d0-d1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);

    wr8(m, a0, (uint8_t)(rd8(m, a0) & ~0x04u));         /* 0x0AE0EC bclr.b #$2,(a0) */
    a1 = rd32(m, 0x000C80DCu + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[2] * 4)); /* 0x0AE0F0..0x0AE0F6 */
    d2w = rd16(m, a1);                                  /* 0x0AE0FA move.w (a1)+,d2 */
    a1 += 2u;
    if (d2w == 0xFFFFu) {                               /* 0x0AE0FC..0x0AE10C (no capture reaches it yet, not counted) */
        r->d[2] = (uint32_t)(uint16_t)((uint16_t)rd8(m, a0 + 2u) - 1u + 0x0108u);
    } else {
        r->d[2] = set_word(r->d[2], d2w);
    }

    d0b = rd8(m, a1++);                                 /* 0x0AE110 move.b (a1)+,d0 */
    if (d0b == 0u) {                                    /* 0x0AE112 (no capture reaches it yet, not counted) */
        r->d[2] = set_word(r->d[2], 0xFFFFu);
    } else {
        d1b = rd8(m, a1++);                             /* 0x0AE114 move.b (a1)+,d1 */
        if (d1b == 0u || d1b <= rd8(m, a0 + 7u)) {      /* 0x0AE116..0x0AE11E */
            wr8(m, a0 + 7u, 0u);                        /* 0x0AE128 */
            wr8(m, a0 + 6u, (uint8_t)(rd8(m, a0 + 6u) + 1u)); /* 0x0AE12C */
        } else {
            wr8(m, a0 + 7u, (uint8_t)(rd8(m, a0 + 7u) + 1u)); /* 0x0AE120 */
        }
        if (d0b <= rd8(m, a0 + 6u)) {                   /* 0x0AE132..0x0AE138 */
            wr8(m, a0 + 7u, 0u);                        /* 0x0AE13A */
            wr8(m, a0 + 6u, 0u);                        /* 0x0AE13E */
            wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x04u));  /* 0x0AE142 */
        }
        a1 = rd32(m, a1 + (uint32_t)rd8(m, a0 + 6u) * 4u); /* 0x0AE146..0x0AE14C */
    }

    r->a[1] = a1;
    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x0AE156 movem.l (a7)+,d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                      /* 0x0AE15A rts */
    return 0;
}

/* Swap (A0+6, A0+7) with next-bubble anim state (A0+0x12, A0+0x13) around sub_0AE0E8. */
static void tick_next_anim(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t a0 = r->a[0];
    uint8_t saved6 = rd8(m, a0 + 6u);
    uint8_t saved7 = rd8(m, a0 + 7u);

    r->a[7] -= 8u;                                      /* movem.l d0-d1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | saved6;         /* move.b $6(a0),d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | saved7;         /* move.b $7(a0),d1 */
    wr8(m, a0 + 6u, rd8(m, a0 + 0x12u));                /* move.b $12(a0),$6(a0) */
    wr8(m, a0 + 7u, rd8(m, a0 + 0x13u));                /* move.b $13(a0),$7(a0) */

    push_long(m, r, ret_pc);                            /* jsr $ae0e8 */
    sub_0AE0E8(m, r);

    wr8(m, a0 + 0x12u, rd8(m, a0 + 6u));                /* move.b $6(a0),$12(a0) */
    wr8(m, a0 + 0x13u, rd8(m, a0 + 7u));                /* move.b $7(a0),$13(a0) */
    wr8(m, a0 + 6u, saved6);                            /* move.b d0,$6(a0) */
    wr8(m, a0 + 7u, saved7);                            /* move.b d1,$7(a0) */

    r->d[0] = rd32(m, r->a[7] + 0u);                    /* movem.l (a7)+,d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
}

int Pb_0AC604(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint8_t d2b = rd8(m, a0 + 0x11u);                   /* 0x0AC604..0x0AC606 */

    r->d[2] = (uint32_t)d2b;
    if (d2b < 9u) {                                     /* 0x0AC60A..0x0AC60E */
        uint32_t a2 = 0x000AC720u;                      /* 0x0AC612 */
        uint16_t d0w, d2w, d4w;

        if (rd16(m, 0x0041F76Eu) == 2u) {               /* 0x0AC618..0x0AC620 */
            d0w = (uint16_t)((rd16(m, 0x0041F804u) & 1u) + 1u); /* 0x0AC632..0x0AC63C */
        } else if (rd16(m, 0x0041F76Cu) == 1u) {        /* 0x0AC622..0x0AC62A */
            d0w = 0u;                                   /* 0x0AC62C */
        } else {
            d0w = (uint16_t)((rd16(m, 0x0041F806u) & 1u) + 1u); /* 0x0AC642..0x0AC64C */
        }
        r->d[0] = set_word(r->d[0], d0w);

        a2 = rd32(m, a2 + (uint32_t)(int32_t)(int16_t)d0w * 4u); /* 0x0AC650 */
        d2w = (uint16_t)(((uint16_t)d2b - 1u) << 3);    /* 0x0AC654..0x0AC658 */
        a2 += (uint32_t)(int32_t)(int16_t)d2w;          /* 0x0AC65A */
        r->a[2] = a2;

        if ((rd8(m, a0 + 0xDFu) & 0x08u) != 0u) {       /* 0x0AC65C..0x0AC662 */
            wr8(m, a0 + 0xDFu, (uint8_t)(rd8(m, a0 + 0xDFu) & ~0x08u)); /* 0x0AC664 */
            push_long(m, r, 0x000AC670u);               /* 0x0AC66A jsr $f1e */
            sub_000F1E(m, r);
            d4w = (uint16_t)(r->d[0] & 3u);             /* 0x0AC670..0x0AC672 */
            if (d4w == 3u) {                            /* 0x0AC676..0x0AC67A */
                d4w = 2u;                               /* 0x0AC67C */
            }
            r->d[4] = set_word(r->d[4], d4w);
            wr8(m, a0 + 0xDCu, (uint8_t)d4w);           /* 0x0AC680 */
        }

        d4w = rd8(m, a0 + 0xDCu);                       /* 0x0AC684..0x0AC686 */
        r->d[4] = (uint32_t)d4w;
        d2w = rd16(m, a2 + (uint32_t)(int32_t)(int16_t)d4w * 2u); /* 0x0AC68A */
        r->d[2] = set_word(r->d[2], d2w);

        push_long(m, r, a2);                            /* 0x0AC68E movem.l a2,-(a7) */
        tick_next_anim(m, r, 0x000AC6B0u);              /* 0x0AC692..0x0AC6C4 */
        a2 = rd32(m, r->a[7]);                          /* 0x0AC6C8 movem.l (a7)+,a2 */
        r->a[7] += 4u;
        r->a[2] = a2;
        r->d[2] = set_word(r->d[2], rd16(m, a2 + 6u));  /* 0x0AC6CC move.w $6(a2),d2 */
    } else {
        if (d2b >= 0x25u) {                             /* 0x0AC6D2..0x0AC6D6 */
            d2b = (uint8_t)((uint8_t)(d2b - 0x25u) + 0xD8u); /* 0x0AC6D8..0x0AC6DC */
            r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;
        } else {
            uint16_t d2w = (uint16_t)((uint16_t)d2b - 0x0018u); /* 0x0AC6E2 */
            r->d[2] = set_word(r->d[2], d2w);
        }
        tick_next_anim(m, r, 0x000AC704u);              /* 0x0AC6E6..0x0AC718 */
    }

    r->a[7] += 4u;                                      /* 0x0AC71C rts */
    return 0;
}
