/* ROM 0x0ADFBA: track target object *(A4+0x2C) position while timer A4+0x26
 * counts down (animating via 0x0431AE); when timer expires and target +0x3E
 * != 0, switch target to mode 4 via 0x0179C6, spawn sparkle 0x134 via 0x0AFC24
 * (+0x2C = 9 if allocated), and clear (A4). */
#include "bb_auto.h"

/* ROM 0x019852: queue a 32-word palette DMA copy to 0x445000 + (pal << 8)
 * from 0x01988C + (bank << 7) via Line-A 0xA01F (0x0EA2BC -> 0x0ED85C). */
static int h_019852(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1];
    uint32_t sv_a0 = r->a[0], sv_a6 = r->a[6];
    uint32_t sp0 = r->a[7];
    uint16_t d0 = (uint16_t)(rd16(m, sp0 + 6u) << 8);  /* 0x019856-0x01985A */
    uint16_t d1 = (uint16_t)(rd16(m, sp0 + 4u) << 7);  /* 0x01985C-0x019860 */
    uint32_t frame_a6;

    r->a[7] = sp0 - 8u;                                /* 0x019852 movem.l d0-d1,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_d1);

    push_long(m, r, 0x0001988Cu + (uint32_t)(int32_t)(int16_t)d1); /* 0x019862 */
    push_long(m, r, 0x00445000u + (uint32_t)(int32_t)(int16_t)d0); /* 0x019866 */
    push_word(m, r, 0x0020u);                          /* 0x01986E */
    push_word(m, r, 4u);                               /* 0x019872 */
    push_word(m, r, 4u);                               /* 0x019876 */
    push_word(m, r, 4u);                               /* 0x01987A */

    /* 0x01987E dc.w $a01f -> 0x0EA2BC Line-A handler */
    r->a[7] -= 8u;
    wr16(m, r->a[7] + 0u, (uint16_t)r->sr);
    wr32(m, r->a[7] + 2u, 0x00019882u);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                            /* 0x0EA2BC link.w a6,#0 */
    frame_a6 = r->a[7];
    r->a[6] = frame_a6;
    r->a[7] -= 8u;                                     /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, set_word(sv_d0, d0));
    wr32(m, r->a[7] + 4u, sv_a0);
    r->d[0] = 0x0000001Fu;                             /* 0x0EA2C8-0x0EA2D0 */
    push_long(m, r, 0x000EA2DAu);                      /* 0x0EA2D4 jsr 0x0ED85C */
    if (Bb_0ED85C(m, r) < 0)
        return -1;

    r->a[0] = sv_a0;                                   /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[6] = rd32(m, frame_a6);                       /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->a[7] = sp0 - 8u;                                /* 0x019882 adda.w #$10,a7 */
    r->d[0] = rd32(m, r->a[7] + 0u);                   /* 0x019886 movem.l (a7)+,d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp0 + 4u;                                /* 0x01988A rts */
    return 0;
}

/* ROM 0x0179C6: switch player/object SP+4 to form (+0x6E + +0x66) via
 * 0x01BE54, 0x01B308, and palette DMA 0x019852. */
static int h_0179C6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_d2 = r->d[2], sv_a4 = r->a[4], sv_a6 = r->a[6];
    uint32_t a6 = rd32(m, sp0 + 4u), a4;
    uint16_t d2, d0;

    r->a[7] = sp0 - 16u;                               /* 0x0179C6 movem.l d0/d2/a4/a6,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_d2);
    wr32(m, r->a[7] + 8u, sv_a4);
    wr32(m, r->a[7] + 12u, sv_a6);
    d2 = (uint16_t)(rd16(m, a6 + 0x6Eu) + rd16(m, a6 + 0x66u)); /* 0x0179CE-0x0179D2 */
    d0 = rd16(m, a6 + 0x7Au);                          /* 0x0179D6 */
    wr8(m, a6 + 0x0Eu, (uint8_t)d0);                   /* 0x0179DA */
    a4 = rd32(m, 0x0001773Cu + (int32_t)(int16_t)d2 * 8); /* 0x0179DE */
    wr32(m, a6 + 0x22u, rd32(m, 0x00017740u + (int32_t)(int16_t)d2 * 8)); /* 0x0179E4 */
    a4 += 4u;                                          /* 0x0179EC */
    wr32(m, a6 + 0x32u, a4);                           /* 0x0179F0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    r->a[4] = a4; r->a[6] = a6;
    push_long(m, r, a6);                               /* 0x0179F4 pea (a6) */
    push_word(m, r, 1u);                               /* 0x0179F6 */
    push_long(m, r, 0x00017A00u);                      /* 0x0179FA jsr $1be54 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                     /* 0x017A00 */
    push_long(m, r, a6);                               /* 0x017A04 pea (a6) */
    push_word(m, r, 0u);                               /* 0x017A06 */
    push_long(m, r, 0x00017A10u);                      /* 0x017A0A jsr $1b308 */
    if (Bb_01B308(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                     /* 0x017A10 */
    push_word(m, r, d0);                               /* 0x017A14 */
    push_word(m, r, d2);                               /* 0x017A16 */
    push_long(m, r, 0x00017A1Cu);                      /* 0x017A18 bsr.w $19852 */
    if (h_019852(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                     /* 0x017A1C */
    r->d[0] = sv_d0; r->d[2] = sv_d2;                  /* 0x017A20 movem.l (a7)+ */
    r->a[4] = sv_a4; r->a[6] = sv_a6;
    r->a[7] = sp0 + 4u;                                /* 0x017A24 rts */
    return 0;
}

int Bb_0ADFBA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a0 = rd32(m, a4 + 0x2Cu);   /* 0x0ADFBA */
    uint16_t t, d0;

    r->a[0] = a0;
    wr32(m, a4 + 6u, rd32(m, a0 + 6u));                /* 0x0ADFBE */
    wr32(m, a4 + 0x0Au, rd32(m, a0 + 0x0Au));          /* 0x0ADFC4 */
    t = rd16(m, a4 + 0x26u);
    wr16(m, a4 + 0x26u, (uint16_t)(t - 1u));           /* 0x0ADFCA subq.w #1,$26(a4) */
    if (t != 0u) {                                     /* 0x0ADFCE bcs.b $adfde */
        r->a[7] -= 4u; wr32(m, r->a[7], a4);           /* 0x0ADFD0 pea (a4) */
        push_long(m, r, 0x000ADFD8u);                  /* 0x0ADFD2 jsr $431ae */
        if (Bb_0431AE(m, r) < 0)
            return -1;
        r->a[7] += 4u;                                 /* 0x0ADFD8 */
        r->a[7] += 4u;                                 /* 0x0ADFDC rts */
        return 0;
    }
    wr16(m, a4 + 0x26u, 0u);                           /* 0x0ADFDE clr.w $26(a4) */
    if (rd16(m, a0 + 0x3Eu) != 0u) {                   /* 0x0ADFE2 cmpi.w #0,$3e(a0) ; beq */
        wr16(m, a0 + 0x66u, 4u);                       /* 0x0ADFEA move.w #4,$66(a0) */
        push_long(m, r, a0);                           /* 0x0ADFF0 pea (a0) */
        push_long(m, r, 0x000ADFF8u);                  /* 0x0ADFF2 jsr $179c6 */
        if (h_0179C6(m, r) < 0)
            return -1;
        r->a[7] += 4u;                                 /* 0x0ADFF8 */
        d0 = (uint16_t)(rd16(m, a4 + 0x0Au) - 0x10u);  /* 0x0ADFFA-0x0ADFFE */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        push_word(m, r, 0x0134u);                      /* 0x0AE002 */
        push_word(m, r, rd16(m, a4 + 6u));             /* 0x0AE006 */
        push_word(m, r, d0);                           /* 0x0AE00A */
        push_long(m, r, 0x000AE012u);                  /* 0x0AE00C jsr $afc24 */
        if (Bb_0AFC24(m, r) < 0)
            return -1;
        r->a[7] += 6u;                                 /* 0x0AE012 */
        if (!(r->sr & 1u))                             /* 0x0AE016 bcs.b $ae01e */
            wr16(m, r->a[3] + 0x2Cu, 9u);              /* 0x0AE018 move.w #9,$2c(a3) */
        wr32(m, a4, 0u);                               /* 0x0AE01E clr.l (a4) */
    }
    r->a[7] += 4u;                                     /* 0x0AE020 rts */
    return 0;
}
