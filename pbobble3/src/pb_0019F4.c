/* ROM 0x0019F4: format and print bus/address fault vector, SR, PC, and exception frame details. */
#include "pb_auto.h"

/* ROM 0x001B4C: print bus fault read/write, instruction/data fault, and FC2..0 bits from D7.w. */
static int sub_001B4C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d7w = (uint16_t)r->d[7];
    uint16_t d1w = d7w;                         /* 0x001B4C move.w d7, d1 */
    uint32_t a0 = 0x00001DD1u;                  /* 0x001B4E movea.l #$1dd1, a0 */
    int rc;

    d1w &= 0xC000u;                             /* 0x001B54 andi.w #$c000, d1 */
    if (d1w != 0u) {                            /* 0x001B58 beq.w $1b62 */
        a0 = 0x00001DE7u;                       /* 0x001B5C movea.l #$1de7, a0 */
    }
    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = a0;
    push_word(m, r, 0x0005u);                   /* 0x001B62 move.w #$5, -(a7) */
    push_long(m, r, 0x0061C580u);               /* 0x001B66 pea.l $61c580.l */
    push_long(m, r, a0);                        /* 0x001B6C move.l a0, -(a7) */
    push_long(m, r, 0x00001B74u);               /* 0x001B6E jsr $5688.l */
    rc = Pb_005688(m, r);
    if (rc < 0) return rc;
    r->a[7] += 10u;                             /* 0x001B74 lea.l $a(a7), a7 */

    a0 = 0x00001DFDu;                           /* 0x001B78 movea.l #$1dfd, a0 */
    if ((d7w & 0x0100u) != 0u) {                /* 0x001B7E..0x001B82 btst #$8, d7 ; beq.w $1b8c */
        a0 = 0x00001E10u;                       /* 0x001B86 movea.l #$1e10, a0 */
    }
    r->a[0] = a0;
    push_word(m, r, 0x0005u);                   /* 0x001B8C move.w #$5, -(a7) */
    push_long(m, r, 0x0061C680u);               /* 0x001B90 pea.l $61c680.l */
    push_long(m, r, a0);                        /* 0x001B96 move.l a0, -(a7) */
    push_long(m, r, 0x00001B9Eu);               /* 0x001B98 jsr $5688.l */
    rc = Pb_005688(m, r);
    if (rc < 0) return rc;
    r->a[7] += 10u;                             /* 0x001B9E lea.l $a(a7), a7 */

    a0 = 0x00001E2Du;                           /* 0x001BA2 movea.l #$1e2d, a0 */
    if ((d7w & 0x0040u) != 0u) {                /* 0x001BA8..0x001BAC btst #$6, d7 ; beq.w $1bb6 */
        a0 = 0x00001E23u;                       /* 0x001BB0 movea.l #$1e23, a0 */
    }
    r->a[0] = a0;
    push_word(m, r, 0x0008u);                   /* 0x001BB6 move.w #$8, -(a7) */
    push_long(m, r, r->d[0]);                   /* 0x001BBA move.l d0, -(a7) */
    push_long(m, r, a0);                        /* 0x001BBC move.l a0, -(a7) */
    push_long(m, r, 0x00001BC4u);               /* 0x001BBE jsr $5688.l */
    rc = Pb_005688(m, r);
    if (rc < 0) return rc;
    r->a[7] += 10u;                             /* 0x001BC4 lea.l $a(a7), a7 */

    d1w = (uint16_t)((d7w & 0x0030u) >> 4);     /* 0x001BC8..0x001BCE move.w d7, d1 ; andi.w #$30, d1 ; lsr.w #$4, d1 */
    r->d[1] = set_word(r->d[1], d1w);
    push_word(m, r, 0x0008u);                   /* 0x001BD0 move.w #$8, -(a7) */
    push_long(m, r, r->d[0]);                   /* 0x001BD4 move.l d0, -(a7) */
    push_long(m, r, rd32(m, 0x00001BEAu + (uint32_t)(int32_t)(int16_t)d1w * 4u)); /* 0x001BD6 move.l $1bea(pc, d1.w*4), -(a7) */
    push_long(m, r, 0x00001BE4u);               /* 0x001BDE jsr $5688.l */
    rc = Pb_005688(m, r);
    if (rc < 0) return rc;
    r->a[7] += 10u;                             /* 0x001BE4 lea.l $a(a7), a7 */

    r->a[7] += 4u;                              /* 0x001BE8 rts */
    return 0;
}

int Pb_0019F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w, d1w;
    uint32_t a0, a1;
    int rc;

    d1w = rd16(m, a5 - 0x24BAu);                /* 0x0019F8 move.w -$24ba(a5), d1 */
    r->d[1] = set_word(r->d[1], d1w);
    a0 = rd32(m, 0x00001D2Cu + (uint32_t)(int32_t)(int16_t)d1w); /* 0x0019F4..0x0019FC lea $1d2c(pc), a0 ; movea.l (a0, d1.w), a0 */
    r->a[0] = a0;

    push_word(m, r, 0x0008u);                   /* 0x001A00 move.w #$8, -(a7) */
    push_long(m, r, 0x0061C400u);               /* 0x001A04 pea.l $61c400.l */
    push_long(m, r, a0);                        /* 0x001A0A move.l a0, -(a7) */
    push_long(m, r, 0x00001A12u);               /* 0x001A0C jsr $5688.l */
    rc = Pb_005688(m, r);
    if (rc < 0) return rc;
    r->a[7] += 10u;                             /* 0x001A12 lea.l $a(a7), a7 */

    push_word(m, r, 0x0008u);                   /* 0x001A16 move.w #$8, -(a7) */
    push_long(m, r, 0x0061C4A4u);               /* 0x001A1A pea.l $61c4a4.l */
    push_long(m, r, 0x00001D8Cu);               /* 0x001A20 move.l #$1d8c, -(a7) */
    push_long(m, r, 0x00001A2Cu);               /* 0x001A26 jsr $5688.l */
    rc = Pb_005688(m, r);
    if (rc < 0) return rc;
    r->a[7] += 10u;                             /* 0x001A2C lea.l $a(a7), a7 */

    push_word(m, r, 0x0008u);                   /* 0x001A30 move.w #$8, -(a7) */
    push_long(m, r, r->d[0]);                   /* 0x001A34 move.l d0, -(a7) */
    push_word(m, r, 0x0002u);                   /* 0x001A36 move.w #$2, -(a7) */
    push_long(m, r, r->d[1]);                   /* 0x001A3A move.l d1, -(a7) */
    push_long(m, r, 0x00001A42u);               /* 0x001A3C jsr $56b2.l */
    rc = Pb_0056B2(m, r);
    if (rc < 0) return rc;
    r->a[7] += 12u;                             /* 0x001A42 lea.l $c(a7), a7 */

    push_word(m, r, 0x0008u);                   /* 0x001A46 move.w #$8, -(a7) */
    push_long(m, r, r->d[0]);                   /* 0x001A4A move.l d0, -(a7) */
    push_long(m, r, 0x00001D8Eu);               /* 0x001A4C move.l #$1d8e, -(a7) */
    push_long(m, r, 0x00001A58u);               /* 0x001A52 jsr $5688.l */
    rc = Pb_005688(m, r);
    if (rc < 0) return rc;
    r->a[7] += 10u;                             /* 0x001A58 lea.l $a(a7), a7 */

    a1 = rd32(m, a5 - 0x24B6u);                 /* 0x001A5C movea.l -$24b6(a5), a1 */
    r->a[1] = a1;
    d0w = rd16(m, a5 - 0x24B8u);                /* 0x001A60 move.w -$24b8(a5), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    a0 = rd32(m, 0x00001A6Eu + (uint32_t)(int32_t)(int16_t)d0w * 4u); /* 0x001A64 movea.l $1a6e(pc, d0.w*4), a0 */
    r->a[0] = a0;

    switch (a0) {                               /* 0x001A6C jmp (a0) */
    case 0x00001AAEu:                           /* 0x001AAE rts */
    case 0x00001AB0u:                           /* 0x001AB0 rts */
    case 0x00001B4Au:                           /* 0x001B4A rts */
        r->a[7] += 4u;
        return 0;

    case 0x00001AB2u:                           /* 0x001AB2..0x001AE4 */
    case 0x00001B02u:                           /* 0x001B02..0x001B34 */
        push_word(m, r, 0x0005u);
        push_long(m, r, 0x0061C580u);
        push_long(m, r, 0x00001D90u);
        push_long(m, r, (a0 == 0x00001AB2u) ? 0x00001AC8u : 0x00001B18u);
        rc = Pb_005688(m, r);
        if (rc < 0) return rc;
        r->a[7] += 10u;

        push_word(m, r, 0x0008u);
        push_long(m, r, r->d[0]);
        push_word(m, r, 0x0008u);
        push_long(m, r, rd32(m, a1 + 8u));
        push_long(m, r, (a0 == 0x00001AB2u) ? 0x00001AE0u : 0x00001B30u);
        rc = Pb_0056B2(m, r);
        if (rc < 0) return rc;
        r->a[7] += 12u;
        r->a[7] += 4u;                          /* rts */
        return 0;

    case 0x00001AE6u:                           /* 0x001AE6..0x001B00 */
        push_word(m, r, 0x0005u);
        push_long(m, r, 0x0061C580u);
        push_long(m, r, 0x00001DA8u);
        push_long(m, r, 0x00001AFCu);
        rc = Pb_005688(m, r);
        if (rc < 0) return rc;
        r->a[7] += 10u;
        r->a[7] += 4u;                          /* rts */
        return 0;

    case 0x00001B36u:                           /* 0x001B36..0x001B3E */
    case 0x00001B40u:                           /* 0x001B40..0x001B48 */
        r->d[7] = set_word(r->d[7], rd16(m, a1 + 0x0Au)); /* move.w $a(a1), d7 */
        push_long(m, r, (a0 == 0x00001B36u) ? 0x00001B3Eu : 0x00001B48u); /* bsr.w $1b4c */
        rc = sub_001B4C(m, r);
        if (rc < 0) return rc;
        r->a[7] += 4u;                          /* rts */
        return 0;

    default:
        return -1;
    }
}
