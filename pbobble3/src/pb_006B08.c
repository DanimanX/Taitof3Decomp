/* ROM 0x006B08: rotate 0x624000 playfield line/scroll buffers between offsets, update sprite/scroll registers via 0x002864 and Pb_001760. */
#include "pb_auto.h"

/* ROM 0x002864: reset sprite RAM buffers 0x600000/0x608000 and 0x603FF0/0x60BFF0 based on A5-0x628. */
static int sub_002864(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 28u;
    uint32_t a5 = r->a[5];
    uint32_t a0, a1, a2;
    uint16_t d0w, d3w;
    uint32_t d1, d2;
    int rc;

    r->a[7] = save_sp;                                  /* 0x002864 movem.l d0-d3/a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->a[0]);
    wr32(m, save_sp + 20u, r->a[1]);
    wr32(m, save_sp + 24u, r->a[2]);

    wr16(m, a5 - 0x23F6u, 0u);                          /* 0x002868 clr.w -$23f6(a5) */
    push_long(m, r, 0x00002870u);                       /* 0x00286C bsr.w $291e */
    rc = Pb_00291E(m, r);
    if (rc < 0) {
        return rc;
    }

    a0 = 0x00600000u;                                   /* 0x002870 lea.l $600000.l, a0 */
    a1 = 0x00600010u;                                   /* 0x002876 lea.l $600010.l, a1 */
    a2 = 0x00600020u;                                   /* 0x00287C lea.l $600020.l, a2 */

    d0w = rd16(m, a5 - 0x0628u) & 1u;                   /* 0x002882..0x002886 */
    d1 = rd32(m, 0x00002916u + (uint32_t)d0w * 4u);     /* 0x00288A move.l $8a(pc, d0.w*4), d1 */
    d0w = (uint16_t)((d0w >> 3) | (d0w << 13));         /* 0x002892 ror.w #$3, d0 */
    wr16(m, a5 - 0x2400u, d0w);                         /* 0x002898 move.w d0, -$2400(a5) */

    d3w = 1u;                                           /* 0x00289C move.w #$1, d3 */
    do {
        wr16(m, a0 + 2u, 0xFFFFu);                      /* 0x0028A0 move.w #$ffff, $2(a0) */
        wr16(m, a0 + 6u, 0x8000u);                      /* 0x0028A6 move.w #$8000, $6(a0) */
        wr16(m, a0 + 0x0Au, d0w);                       /* 0x0028AC move.w d0, $a(a0) */
        wr16(m, a1 + 2u, 0xFFFFu);                      /* 0x0028B0 move.w #$ffff, $2(a1) */
        d1 |= 0xA0000000u;                              /* 0x0028B6 ori.l #$a0000000, d1 */
        wr32(m, a1 + 4u, d1);                           /* 0x0028BC move.l d1, $4(a1) */
        wr16(m, a2 + 2u, 0xFFFFu);                      /* 0x0028C0 move.w #$ffff, $2(a2) */
        d2 = 0x50000000u;                               /* 0x0028C6 move.l #$50000000, d2 */
        wr32(m, a2 + 4u, d2);                           /* 0x0028CC move.l d2, $4(a2) */
        a0 += 0x8000u;                                  /* 0x0028D0 lea.l $8000(a0), a0 */
        a1 += 0x8000u;                                  /* 0x0028D8 lea.l $8000(a1), a1 */
        a2 += 0x8000u;                                  /* 0x0028E0 lea.l $8000(a2), a2 */
        d3w = (uint16_t)(d3w - 1u);                     /* 0x0028E8 dbra d3, $28a0 */
    } while (d3w != 0xFFFFu);

    a0 = 0x00603FF0u;                                   /* 0x0028EC lea.l $603ff0.l, a0 */
    wr32(m, a0 + 0u, 0u);                               /* 0x0028F2..0x0028F6 */
    wr32(m, a0 + 4u, 0u);
    wr32(m, a0 + 8u, 0u);
    wr16(m, a0 + 12u, 0x83FFu);                         /* 0x0028F8 move.w #$83ff, (a0)+ */
    wr16(m, a0 + 14u, 0u);                              /* 0x0028FC clr.w (a0) */

    a0 = 0x0060BFF0u;                                   /* 0x0028FE lea.l $60bff0.l, a0 */
    wr32(m, a0 + 0u, 0u);                               /* 0x002904..0x002908 */
    wr32(m, a0 + 4u, 0u);
    wr32(m, a0 + 8u, 0u);
    wr16(m, a0 + 12u, 0x8BFFu);                         /* 0x00290A move.w #$8bff, (a0)+ */
    wr16(m, a0 + 14u, 0u);                              /* 0x00290E clr.w (a0) */

    r->d[0] = rd32(m, save_sp + 0u);                    /* 0x002910 movem.l (a7)+, d0-d3/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->a[0] = rd32(m, save_sp + 16u);
    r->a[1] = rd32(m, save_sp + 20u);
    r->a[2] = rd32(m, save_sp + 24u);
    r->a[7] = sp + 4u;                                  /* 0x002914 rts */
    return 0;
}

int Pb_006B08(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 32u;
    uint32_t a5 = r->a[5];
    uint16_t d0w, d1w, d2w, d3w, d4w, d5w;
    uint32_t a0, a1;
    int rc;

    r->a[7] = save_sp;                                  /* 0x006B08 movem.l d0-d5/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[5]);
    wr32(m, save_sp + 24u, r->a[0]);
    wr32(m, save_sp + 28u, r->a[1]);

    d0w = rd16(m, a5 - 0x0626u);                        /* 0x006B0C move.w -$626(a5), d0 */
    d1w = (rd16(m, a5 - 0x0628u) == 0u) ? 0x0030u : 0x0000u; /* 0x006B32..0x006B3A */
    wr16(m, a5 - 0x0626u, d1w);                         /* 0x006B3E move.w d1, -$626(a5) */
    d2w = (uint16_t)(0x01CEu - d1w);                    /* 0x006B42..0x006B46 */
    wr16(m, a5 - 0x0624u, d2w);                         /* 0x006B48 move.w d2, -$624(a5) */

    a0 = 0x00624000u;                                   /* 0x006B4C lea.l $624000.l, a0 */
    d2w = 7u;                                           /* 0x006B52 move.w #$7, d2 */
    do {
        d3w = 3u;                                       /* 0x006B56 move.w #$3, d3 */
        do {
            a1 = 0x00624000u;                           /* 0x006B5A lea.l $624000.l, a1 */
            d5w = d0w;                                  /* 0x006B60 move.w d0, d5 */
            d4w = 0x00FFu;                              /* 0x006B62 move.w #$ff, d4 */
            do {
                wr16(m, a1, rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d5w)); /* 0x006B66 */
                a1 += 2u;
                d5w = (uint16_t)((d5w + 2u) & 0x01FEu); /* 0x006B6A..0x006B6C */
                d4w = (uint16_t)(d4w - 1u);             /* 0x006B70 dbra d4, $6b66 */
            } while (d4w != 0xFFFFu);

            a1 = 0x00624000u;                           /* 0x006B74 lea.l $624000.l, a1 */
            d5w = d1w;                                  /* 0x006B7A move.w d1, d5 */
            d4w = 0x00FFu;                              /* 0x006B7C move.w #$ff, d4 */
            do {
                wr16(m, a0 + (uint32_t)(int32_t)(int16_t)d5w, rd16(m, a1)); /* 0x006B80 */
                a1 += 2u;
                d5w = (uint16_t)((d5w + 2u) & 0x01FEu); /* 0x006B84..0x006B86 */
                d4w = (uint16_t)(d4w - 1u);             /* 0x006B8A dbra d4, $6b80 */
            } while (d4w != 0xFFFFu);

            a0 += 0x0200u;                              /* 0x006B8E lea.l $200(a0), a0 */
            d3w = (uint16_t)(d3w - 1u);                 /* 0x006B92 dbra d3, $6b5a */
        } while (d3w != 0xFFFFu);
        a0 += 0x0800u;                                  /* 0x006B96 lea.l $800(a0), a0 */
        d2w = (uint16_t)(d2w - 1u);                     /* 0x006B9A dbra d2, $6b56 */
    } while (d2w != 0xFFFFu);

    if (rd16(m, a5 - 0x0628u) == 0u) {                  /* 0x006B9E..0x006BA2 */
        wr16(m, 0x00626000u, 0x0800u);                  /* 0x006BA6 */
        wr16(m, 0x0062602Eu, 0x0000u);                  /* 0x006BAE */
    } else {
        /* 0x006BBA..0x006BC2 (no capture reaches it yet, not counted) */
        wr16(m, 0x006261FEu, 0x0800u);
        wr16(m, 0x006261D0u, 0x0000u);
    }

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);
    r->d[4] = set_word(r->d[4], d4w);
    r->d[5] = set_word(r->d[5], d5w);
    r->a[0] = a0;
    r->a[1] = a1;

    push_long(m, r, 0x00006BD0u);                       /* 0x006BCA jsr $2864.l */
    rc = sub_002864(m, r);
    if (rc < 0) {
        return rc;
    }

    push_long(m, r, 0x00006BD6u);                       /* 0x006BD0 jsr $1760.l */
    rc = Pb_001760(m, r);
    if (rc < 0) {
        return rc;
    }

    r->d[0] = rd32(m, save_sp + 0u);                    /* 0x006BD6 movem.l (a7)+, d0-d5/a0-a1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[5] = rd32(m, save_sp + 20u);
    r->a[0] = rd32(m, save_sp + 24u);
    r->a[1] = rd32(m, save_sp + 28u);
    r->a[7] = sp + 4u;                                  /* 0x006BDA rts */
    return 0;
}
