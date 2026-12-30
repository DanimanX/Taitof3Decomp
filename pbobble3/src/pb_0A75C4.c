/* ROM 0x0A75C4: initialize both players' bubble grids, state flags, staging buffers, and lookup table at 0x41F090. */
#include "pb_auto.h"

/* ROM 0x0A7752: clear 0x12C0 bytes (0x12C x 16) starting at A0. */
static int sub_0A7752(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0];
    uint16_t d0w = 0x012Bu;                         /* 0x0A7752 move.w #$12b, d0 */

    for (;;) {
        wr32(m, a0 + 0u, 0u);                       /* 0x0A7756..0x0A775C 4x clr.l (a0)+ */
        wr32(m, a0 + 4u, 0u);
        wr32(m, a0 + 8u, 0u);
        wr32(m, a0 + 12u, 0u);
        a0 += 16u;
        if (d0w-- == 0u) break;                     /* 0x0A775E dbra d0, $a7756 */
    }

    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = a0;
    r->a[7] = sp + 4u;                              /* 0x0A7762 rts */
    return 0;
}

/* ROM 0x0A7764: clear 0x3840 bytes (0x384 x 16) starting at A0. */
static int sub_0A7764(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0];
    uint16_t d0w = 0x0383u;                         /* 0x0A7764 move.w #$383, d0 */

    for (;;) {
        wr32(m, a0 + 0u, 0u);                       /* 0x0A7768..0x0A776E 4x clr.l (a0)+ */
        wr32(m, a0 + 4u, 0u);
        wr32(m, a0 + 8u, 0u);
        wr32(m, a0 + 12u, 0u);
        a0 += 16u;
        if (d0w-- == 0u) break;                     /* 0x0A7770 dbra d0, $a7768 */
    }

    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = a0;
    r->a[7] = sp + 4u;                              /* 0x0A7774 rts */
    return 0;
}

int Pb_0A75C4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0;
    uint16_t d0w;
    uint8_t d1b;
    uint16_t i;
    int rc;

    wr8(m, 0x0041F845u, 0u);                        /* 0x0A75C4 clr.b $41f845.l */
    wr8(m, 0x0041F836u, 0u);                        /* 0x0A75CA clr.b $41f836.l */
    wr8(m, 0x0041F839u, 0u);                        /* 0x0A75D0 clr.b $41f839.l */
    wr8(m, 0x0041F83Cu, 0u);                        /* 0x0A75D6 clr.b $41f83c.l */
    wr8(m, 0x0041F83Fu, 0u);                        /* 0x0A75DC clr.b $41f83f.l */
    wr8(m, 0x0041F842u, 0u);                        /* 0x0A75E2 clr.b $41f842.l */

    a0 = 0x00413410u;                               /* 0x0A75E8 lea.l $413410.l, a0 */
    d0w = 0x003Fu;                                  /* 0x0A75EE move.w #$3f, d0 */
    for (;;) {
        wr32(m, a0, 0u);                            /* 0x0A75F2 clr.l (a0)+ */
        a0 += 4u;
        if (d0w-- == 0u) break;                     /* 0x0A75F4 dbra d0, $a75f2 */
    }
    a0 = 0x00413410u;                               /* 0x0A75F8 lea.l $413410.l, a0 */
    wr8(m, a0 + 0x18u, 3u);                         /* 0x0A75FE move.b #$3, $18(a0) */

    wr8(m, 0x0041F846u, 0u);                        /* 0x0A7604 clr.b $41f846.l */
    wr8(m, 0x0041F837u, 0u);                        /* 0x0A760A clr.b $41f837.l */
    wr8(m, 0x0041F83Au, 0u);                        /* 0x0A7610 clr.b $41f83a.l */
    wr8(m, 0x0041F83Du, 0u);                        /* 0x0A7616 clr.b $41f83d.l */
    wr8(m, 0x0041F840u, 0u);                        /* 0x0A761C clr.b $41f840.l */
    wr8(m, 0x0041F843u, 0u);                        /* 0x0A7622 clr.b $41f843.l */

    a0 = 0x00413510u;                               /* 0x0A7628 lea.l $413510.l, a0 */
    d0w = 0x003Fu;                                  /* 0x0A762E move.w #$3f, d0 */
    for (;;) {
        wr32(m, a0, 0u);                            /* 0x0A7632 clr.l (a0)+ */
        a0 += 4u;
        if (d0w-- == 0u) break;                     /* 0x0A7634 dbra d0, $a7632 */
    }
    a0 = 0x00413510u;                               /* 0x0A7638 lea.l $413510.l, a0 */
    wr8(m, a0 + 0x18u, 3u);                         /* 0x0A763E move.b #$3, $18(a0) */

    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = 0x00413610u;                          /* 0x0A7644 lea.l $413610.l, a0 */
    push_long(m, r, 0x000A764Eu);                   /* 0x0A764A bsr.w $a7752 */
    if ((rc = sub_0A7752(m, r)) < 0) return rc;

    r->a[0] = 0x004148D0u;                          /* 0x0A764E lea.l $4148d0.l, a0 */
    push_long(m, r, 0x000A7658u);                   /* 0x0A7654 bsr.w $a7752 */
    if ((rc = sub_0A7752(m, r)) < 0) return rc;

    r->a[0] = 0x00415B90u;                          /* 0x0A7658 lea.l $415b90.l, a0 */
    push_long(m, r, 0x000A7662u);                   /* 0x0A765E bsr.w $a7764 */
    if ((rc = sub_0A7764(m, r)) < 0) return rc;

    r->a[0] = 0x004193D0u;                          /* 0x0A7662 lea.l $4193d0.l, a0 */
    push_long(m, r, 0x000A766Cu);                   /* 0x0A7668 bsr.w $a7764 */
    if ((rc = sub_0A7764(m, r)) < 0) return rc;

    for (i = 0u; i < 16u; i++) {                    /* 0x0A766C..0x0A7690 clear 0x41F6CC..0x41F70B */
        wr32(m, 0x0041F6CCu + (uint32_t)i * 4u, 0u);
    }
    for (i = 0u; i < 16u; i++) {                    /* 0x0A7692..0x0A76B6 clear 0x41F6CC..0x41F70B */
        wr32(m, 0x0041F6CCu + (uint32_t)i * 4u, 0u);
    }
    for (i = 0u; i < 16u; i++) {                    /* 0x0A76B8..0x0A76DC clear 0x41F6CC..0x41F70B */
        wr32(m, 0x0041F6CCu + (uint32_t)i * 4u, 0u);
    }
    for (i = 0u; i < 16u; i++) {                    /* 0x0A76DE..0x0A7702 clear 0x41F70C..0x41F74B */
        wr32(m, 0x0041F70Cu + (uint32_t)i * 4u, 0u);
    }

    a0 = 0x0041F510u;                               /* 0x0A7704 lea.l $41f510.l, a0 */
    d0w = 0x0007u;                                  /* 0x0A770A move.w #$7, d0 */
    d1b = 0u;                                       /* 0x0A770E clr.b d1 */
    for (;;) {
        wr8(m, a0 + 0u, 0u);                        /* 0x0A7710 clr.b (a0)+ */
        wr8(m, a0 + 1u, 0u);                        /* 0x0A7712 clr.b (a0)+ */
        wr8(m, a0 + 2u, d1b);                       /* 0x0A7714 move.b d1, (a0)+ */
        wr8(m, a0 + 3u, 0u);                        /* 0x0A7716 clr.b (a0)+ */
        wr32(m, a0 + 4u, 0u);                       /* 0x0A7718 clr.l (a0)+ */
        a0 += 8u;
        d1b = (uint8_t)(d1b + 1u);                  /* 0x0A771A addi.b #$1, d1 */
        if (d1b >= 3u) {                            /* 0x0A771E..0x0A7722 cmpi.b #$3, d1 ; bcs.b $a7726 */
            d1b = 0u;                               /* 0x0A7724 clr.b d1 */
        }
        if (d0w-- == 0u) break;                     /* 0x0A7726 dbra d0, $a7710 */
    }

    wr32(m, 0x0041CDC8u, 0u);                       /* 0x0A772A..0x0A7732 clr.l (a0)+ x2 */
    wr32(m, 0x0041CDCCu, 0u);

    a0 = 0x0041F560u;                               /* 0x0A7734 lea.l $41f560.l, a0 */
    wr32(m, a0 + 0u, 0u);                           /* 0x0A773A..0x0A7740 clr.l (a0)+ x4 */
    wr32(m, a0 + 4u, 0u);
    wr32(m, a0 + 8u, 0u);
    wr32(m, a0 + 12u, 0u);
    a0 += 16u;

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
    r->a[0] = a0;

    push_long(m, r, 0x000A7748u);                   /* 0x0A7742 jsr $ad802.l */
    if ((rc = Pb_0AD802(m, r)) < 0) return rc;

    wr8(m, 0x0041F879u, 0xE0u);                     /* 0x0A7748 move.b #$e0, $41f879.l */
    r->a[7] = sp + 4u;                              /* 0x0A7750 rts */
    return 0;
}
