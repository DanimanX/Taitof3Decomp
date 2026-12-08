/* ROM 0x0657FE: refreshes the Z offset $c(A4) from $14(A4) against the global
 * -$2964(A5), draws the 0x9C/2-tint sprite through 0x029EDC and the five
 * shrinking shadow copies (D4 0x32..0x0A) through 0x029FF2, draws the overlay
 * with 0x02A4D4, then kills the object when $26(A4) leaves the screen. */
#include "gl_auto.h"

int Gl_0657FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t w;

    r->d[0] = rd32(m, a4 + 0x14u);                                   /* 0x0657FE move.l $14(a4), d0 */
    r->d[0] -= rd32(m, a5 - 0x2964u);                                /* 0x065802 sub.l -$2964(a5), d0 */
    wr32(m, a4 + 0x0Cu, r->d[0]);                                    /* 0x065806 move.l d0, $c(a4) */
    r->d[3] = set_word(r->d[3], 0x009Cu);                            /* 0x06580A move.w #$9c, d3 */
    if ((int16_t)rd16(m, a4 + 0x3Au) < 0) goto L6581C;               /* 0x06580E tst.w $3a(a4) ; 0x065812 bmi.b */
    w = (uint16_t)(rd16(m, a4 + 0x3Au) - 1u);                        /* 0x065814 subq.w #$1, $3a(a4) */
    wr16(m, a4 + 0x3Au, w);
    if ((w & 0x8000u) != 0u) goto L6581C;                            /* 0x065818 bmi.b */
    r->d[3] = 0x00000002u;                                           /* 0x06581A moveq #$2, d3 */

L6581C:
    r->d[0] = rd32(m, a4 + 0x08u);                                   /* 0x06581C movem.l $8(a4), d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[2] -= 0x00006A00u;                                          /* 0x065822 subi.l #$6a00, d2 */
    r->d[5] = 0x00000000u;                                           /* 0x065828 moveq #$0, d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)rd8(m, a4 + 0x68u);  /* 0x06582A move.b $68(a4), d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] >> 3));  /* 0x06582E lsr.w #$3, d5 */
    r->a[0] = 0x000C2D34u;                                           /* 0x065830 lea.l $c2d34.l, a0 */
    push_long(m, r, 0x0006583Cu);                                    /* 0x065836 jsr $29edc.l */
    if (Gl_029EDC(m, r) < 0) return -1;
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);                          /* 0x06583C movem.w d0-d1, $24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));                /* 0x065842 move.w $46(a4), d3 */
    if ((int16_t)rd16(m, a4 + 0x3Au) >= 0) {                         /* 0x065846 tst.w $3a(a4) ; 0x06584A bmi.b */
        r->d[3] = 0x00000002u;                                       /* 0x06584C moveq #$2, d3 */
    }

    {   /* 0x06584E..0x0658D8: five shadow copies at decreasing height */
        static const uint32_t dz[5] = { 0x6900u, 0x5400u, 0x3F00u, 0x2A00u, 0x1500u };
        static const uint32_t dr[5] = { 0x32u, 0x28u, 0x1Eu, 0x14u, 0x0Au };
        int i;

        for (i = 0; i < 5; i++) {
            r->d[0] = rd32(m, a4 + 0x08u);                           /* 0x06584E movem.l $8(a4), d0-d2 */
            r->d[1] = rd32(m, a4 + 0x0Cu);
            r->d[2] = rd32(m, a4 + 0x10u);
            r->d[2] -= dz[i];                                        /* 0x065854 subi.l #$6900, d2 */
            r->d[4] = dr[i];                                         /* 0x06585A moveq #$32, d4 */
            r->d[5] = 0x00000000u;                                   /* 0x06585C moveq #$0, d5 */
            r->a[0] = 0x000C348Au;                                   /* 0x06585E lea.l $c348a.l, a0 */
            push_long(m, r, (uint32_t)(0x0006586Au + (uint32_t)i * 0x1Cu)); /* jsr $29ff2.l */
            if (Gl_029FF2(m, r) < 0) return -1;
        }
    }

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x48u));                /* 0x0658DA movem.w $48(a4), d0-d1 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x4Au));
    r->d[5] = 0x00000001u;                                           /* 0x0658E0 moveq #$1, d5 */
    r->a[0] = 0x000C348Au;                                           /* 0x0658E2 lea.l $c348a.l, a0 */
    push_long(m, r, 0x000658EEu);                                    /* 0x0658E8 jsr $2a4d4.l */
    if (Gl_02A4D4(m, r) < 0) return -1;
    if ((int16_t)rd16(m, a4 + 0x26u) < -0xE0) {                      /* 0x0658EE cmpi.w #$ff20, $26(a4) ; 0x0658F4 bge.b */
        push_long(m, r, 0x000658FCu);                                /* 0x0658F6 jsr $30880.l */
        wr16(m, a4, 0u);                                             /* 0x0658FC clr.w (a4) */
        r->a[7] += 4u;                                               /* 0x0658FE rts */
        return -1;                                                   /* 0x030880 not translated */
    }
    if ((int16_t)rd16(m, a4 + 0x36u) < 0) {                          /* 0x065900 tst.w $36(a4) ; 0x065904 bmi.b */
        r->a[7] += 4u;                                               /* 0x065920 rts */
        return 0;
    }
    r->d[4] = 0x00000000u;                                           /* 0x065906 moveq #$0, d4 */
    r->d[2] = set_word(r->d[2], 0x0004u);                            /* 0x065908 move.w #$4, d2 */
    push_long(m, r, rd32(m, a4 + 0x10u));                            /* 0x06590C move.l $10(a4), -(a7) */
    wr32(m, a4 + 0x10u, rd32(m, a4 + 0x70u));                        /* 0x065910 move.l $70(a4), $10(a4) */
    push_long(m, r, 0x0006591Cu);                                    /* 0x065916 jsr $3058a.l */
    if (Gl_03058A(m, r) < 0) return -1;
    wr32(m, a4 + 0x10u, rd32(m, r->a[7]));                           /* 0x06591C move.l (a7)+, $10(a4) */
    r->a[7] += 4u;
    r->a[7] += 4u;                                                   /* 0x065920 rts */
    return 0;
}
