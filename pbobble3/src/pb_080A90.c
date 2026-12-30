/* ROM 0x080A90: clear flag A5-0x442, call checksum helper at [A5-0x464] (0x605000), and store result != 0 mask in A5-0x448. */
#include "pb_auto.h"

static int sPb_60503A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint32_t a1 = r->a[1];

    d0 = (d0 << 16) | (d0 >> 16);                   /* 0x60503A swap d0 */
    wr32(m, a1, d0);                                /* 0x60503C move.l d0, (a1) */
    d0 = rd32(m, a1);                               /* 0x60503E move.l (a1), d0 */
    d0 ^= 0xFF000000u;                              /* 0x605040 eori.l #$ff000000, d0 */
    d0 = (uint32_t)(-(int32_t)d0);                  /* 0x605046 neg.l d0 */

    r->d[0] = d0;
    r->a[7] += 4u;                                  /* 0x605048 rts */
    return 0;
}

static int sPb_605000(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = 0x004403E0u;                      /* 0x605000 lea.l $4403e0.l, a1 */
    uint32_t a2 = rd32(m, a1);                      /* 0x605006 movea.l (a1)+, a2 */
    uint32_t a3 = rd32(m, a1 + 4u);                 /* 0x605008 movea.l (a1)+, a3 */
    uint32_t d4;
    uint16_t d5w, d6w, d7w;

    a1 += 8u;
    r->a[1] = a1;
    r->a[2] = a2 + 4u;
    r->d[0] = rd32(m, a2);                          /* 0x60500A move.l (a2)+, d0 */
    push_long(m, r, 0x00605010u);                   /* 0x60500C bsr.w $60503a */
    sPb_60503A(m, r);
    r->d[7] = r->d[0];                              /* 0x605010 move.l d0, d7 */

    r->a[3] = a3 + 4u;
    r->d[0] = rd32(m, a3);                          /* 0x605012 move.l (a3)+, d0 */
    push_long(m, r, 0x00605018u);                   /* 0x605014 bsr.w $60503a */
    sPb_60503A(m, r);
    r->d[6] = r->d[0];                              /* 0x605018 move.l d0, d6 */

    d4 = 0u;                                        /* 0x60501A moveq #$0, d4 */
    d6w = (uint16_t)r->d[6];
    d7w = (uint16_t)r->d[7];

    do {
        r->d[0] = rd32(m, r->a[2]);                 /* 0x60501C move.l (a2)+, d0 */
        r->a[2] += 4u;
        push_long(m, r, 0x00605022u);               /* 0x60501E bsr.w $60503a */
        sPb_60503A(m, r);
        r->a[0] = r->d[0];                          /* 0x605022 movea.l d0, a0 */
        d5w = d6w;                                  /* 0x605024 move.w d6, d5 */
        r->d[5] = set_word(r->d[5], d5w);

        do {
            uint32_t v0 = rd32(m, r->a[0]);         /* 0x605026 move.l (a0)+, d0 */
            uint32_t v1 = rd32(m, r->a[3]);         /* 0x605028 move.l (a3)+, d1 */
            r->a[0] += 4u;
            r->a[3] += 4u;
            v1 ^= v0;                               /* 0x60502A eor.l d0, d1 */
            d4 |= v1;                               /* 0x60502C or.l d1, d4 */
            r->d[0] = v0;
            r->d[1] = v1;
            d5w = (uint16_t)(d5w - 1u);             /* 0x60502E dbra d5, $605026 */
            r->d[5] = set_word(r->d[5], d5w);
        } while (d5w != 0xFFFFu);

        d7w = (uint16_t)(d7w - 1u);                 /* 0x605032 dbra d7, $60501c */
        r->d[7] = set_word(r->d[7], d7w);
    } while (d7w != 0xFFFFu);

    r->d[4] = d4;
    r->d[0] = d4;                                   /* 0x605036 move.l d4, d0 */
    r->a[7] += 4u;                                  /* 0x605038 rts */
    return 0;
}

int Pb_080A90(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t target;
    uint8_t d0b;

    wr8(m, a5 - 0x0442u, 0u);                       /* 0x080A90 sf.b -$442(a5) */
    target = rd32(m, a5 - 0x0464u);                 /* 0x080A94 jsr ([$fb9c, a5]) */
    if (target != 0x00605000u || rd32(m, 0x00605000u) != 0x43F90044u) {
        return -1;
    }
    push_long(m, r, 0x00080A9Au);
    sPb_605000(m, r);

    d0b = (r->d[0] != 0u) ? 0xFFu : 0x00u;          /* 0x080A9A sne.b d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(int16_t)(int8_t)d0b; /* 0x080A9C ext.w d0 */
    wr16(m, a5 - 0x0448u, (uint16_t)r->d[0]);       /* 0x080A9E move.w d0, -$448(a5) */
    r->a[7] += 4u;                                  /* 0x080AA2 rts */
    return 0;
}
