/* ROM 0x006658: palette/tile viewer debug task loop (entry loop at 006658, yields via trap #5 at 006682, spawns RGB editor 00687A on button 4, exits on button 5). */
#include "pb_auto.h"

int Pb_006658(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x006658u: goto L_006658;
    case 0x006684u: goto L_006684;
    default: return -1;
    }

L_006658:
    {
        uint32_t a0 = rd32(m, a5 - 0x562u);              /* 0x006658 movea.l -$562(a5), a0 */
        uint16_t d1w, d2w;

        r->a[0] = a0;
        push_long(m, r, a0);                            /* 0x00665C move.l a0, -(a7) */
        push_word(m, r, 0x0006u);                       /* 0x00665E move.w #$6, -(a7) */
        push_word(m, r, 0x0009u);                       /* 0x006662 move.w #$9, -(a7) */
        push_word(m, r, 0x0012u);                       /* 0x006666 move.w #$12, -(a7) */
        push_long(m, r, 0x00006670u);                   /* 0x00666A jsr $5f96.l */
        if (Pb_005F96(m, r) < 0) return -1;
        r->a[7] += 10u;                                 /* 0x006670 lea.l $a(a7), a7 */

        d1w = (uint16_t)(rd16(m, a0) + 1u);             /* 0x006674..0x006676 */
        d2w = (uint16_t)(rd16(m, a0 + 2u) + 2u);        /* 0x006678..0x00667C */
        r->d[1] = set_word(r->d[1], d1w);
        r->d[2] = set_word(r->d[2], d2w);
        push_long(m, r, 0x00006682u);                   /* 0x00667E bsr.w $6556 */
        if (Pb_006556(m, r) < 0) return -1;
        r->pc = 0x00006682u;                            /* 0x006682 trap #$5 */
        return 0;
    }

L_006684:
    {
        uint32_t a0 = r->a[0];
        uint32_t a1 = 0x0061C000u;                      /* 0x006684 lea.l $61c000.l, a1 */
        uint16_t d0w, d1w, d2w, d3w, idx;
        uint8_t inp;

        d0w = (uint16_t)(rd16(m, a0) + 1u);             /* 0x00668A..0x00668C */
        a1 += (uint32_t)((int32_t)(int16_t)d0w * 2);    /* 0x00668E lea.l (a1, d0.w * 2), a1 */
        d0w = (uint16_t)((rd16(m, a0 + 2u) + 3u) << 7); /* 0x006692..0x006698 */
        a1 += (uint32_t)(int32_t)(int16_t)d0w;          /* 0x00669A adda.w d0, a1 */
        r->d[0] = set_word(r->d[0], d0w);
        r->a[1] = a1;
        r->d[1] = set_word(r->d[1], 0u);                /* 0x00669C move.w #$0, d1 */
        push_long(m, r, 0x000066A4u);                   /* 0x0066A0 bsr.w $6858 */
        if (Pb_006858(m, r) < 0) return -1;

        inp = rd8(m, a5 - 0x6ABu);
        if ((inp & 0x04u) != 0u) {                      /* 0x0066A4..0x0066AA btst.b #$2, -$6ab(a5) */
            wr16(m, a5 - 0x586u, (uint16_t)(rd16(m, a5 - 0x586u) - 1u)); /* 0x0066AE */
        }
        if ((inp & 0x08u) != 0u) {                      /* 0x0066B2..0x0066B8 btst.b #$3, -$6ab(a5) */
            wr16(m, a5 - 0x586u, (uint16_t)(rd16(m, a5 - 0x586u) + 1u)); /* 0x0066BC */
        }
        idx = rd16(m, a5 - 0x586u);
        if ((int16_t)idx < 0) {                         /* 0x0066C0..0x0066C6 */
            idx = (uint16_t)(idx + 0x0020u);            /* 0x0066CA..0x0066D6 */
            wr16(m, a5 - 0x586u, idx);
        }
        if ((int16_t)idx > 0x001F) {                    /* 0x0066DA..0x0066E0 */
            idx = (uint16_t)(idx - 0x0020u);            /* 0x0066E4..0x0066F0 */
            wr16(m, a5 - 0x586u, idx);
        }

        r->d[1] = set_word(r->d[1], 0x0A0Bu);           /* 0x0066F4..0x0066FC */
        push_long(m, r, 0x00006704u);                   /* 0x006700 bsr.w $6858 */
        if (Pb_006858(m, r) < 0) return -1;

        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, a5 - 0x6ACu) << 2); /* 0x006704..0x006708 */
        wr16(m, a5 - 0x588u, (uint16_t)(rd16(m, a5 - 0x588u) + 2u)); /* 0x00670A */
        push_long(m, r, r->d[0]);                       /* 0x00670E movem.l d0, -(a7) */
        push_long(m, r, a0);                            /* 0x006712 movem.l a0, -(a7) */

        push_word(m, r, 0x0002u);                       /* 0x006716 move.w #$2, -(a7) */
        push_word(m, r, 0x0202u);                       /* 0x00671A move.w #$202, -(a7) */
        push_word(m, r, 0x0000u);                       /* 0x00671E move.w #$0, -(a7) */
        push_word(m, r, rd16(m, a5 - 0x588u));          /* 0x006722 move.w -$588(a5), -(a7) */
        d0w = (uint16_t)(int16_t)(int8_t)(uint8_t)r->d[0]; /* 0x006726..0x006728 */
        r->d[0] = set_word(r->d[0], d0w);
        push_word(m, r, d0w);                           /* 0x00672A move.w d0, -(a7) */
        push_long(m, r, 0x00006732u);                   /* 0x00672C jsr $a154.l */
        if (Pb_00A154(m, r) < 0) return -1;
        r->a[7] += 10u;                                 /* 0x006732 lea.l $a(a7), a7 */

        a0 = rd32(m, r->a[7]);                          /* 0x006736 movem.l (a7)+, a0 */
        r->a[0] = a0;
        r->a[7] += 4u;
        wr16(m, a5 - 0x588u, (uint16_t)r->d[0]);        /* 0x00673A move.w d0, -$588(a5) */
        r->d[0] = rd32(m, r->a[7]);                     /* 0x00673E movem.l (a7)+, d0 */
        r->a[7] += 4u;
        wr16(m, a5 - 0x588u, (uint16_t)((rd16(m, a5 - 0x588u) - 2u) & 0x01FFu)); /* 0x006742..0x006746 */

        d1w = (uint16_t)(rd16(m, a0) + 2u);             /* 0x00674C..0x00674E */
        d2w = (uint16_t)(rd16(m, a0 + 2u) + 1u);        /* 0x006750..0x006754 */
        r->d[1] = set_word(r->d[1], d1w);
        r->d[2] = set_word(r->d[2], d2w);
        r->a[7] -= 8u;                                  /* 0x006756 movem.l d1-d2, -(a7) */
        wr32(m, r->a[7] + 0u, r->d[1]);
        wr32(m, r->a[7] + 4u, r->d[2]);

        push_word(m, r, 0x0005u);                       /* 0x00675A move.w #$5, -(a7) */
        d2w <<= 7;                                      /* 0x00675E lsl.w #$7, d2 */
        d1w = (uint16_t)(d1w + d1w + d2w);              /* 0x006760..0x006762 */
        r->d[2] = set_word(r->d[2], d2w);
        r->d[1] = (uint32_t)(int32_t)(int16_t)d1w + 0x0061C000u; /* 0x006764..0x006766 */
        push_long(m, r, r->d[1]);                       /* 0x00676C move.l d1, -(a7) */
        push_long(m, r, 0x00006844u);                   /* 0x00676E move.l #$6844, -(a7) */
        push_long(m, r, 0x0000677Au);                   /* 0x006774 jsr $5688.l */
        if (Pb_005688(m, r) < 0) return -1;
        r->a[7] += 10u;                                 /* 0x00677A lea.l $a(a7), a7 */
        r->d[1] = rd32(m, r->a[7] + 0u);                /* 0x00677E movem.l (a7)+, d1-d2 */
        r->d[2] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;

        d3w = rd16(m, a5 - 0x588u);                     /* 0x006782 move.w -$588(a5), d3 */
        r->d[3] = set_word(r->d[3], d3w);
        push_word(m, r, 0x0008u);                       /* 0x006786 move.w #$8, -(a7) */
        push_long(m, r, r->d[0]);                       /* 0x00678A move.l d0, -(a7) */
        push_word(m, r, 0x0002u);                       /* 0x00678C move.w #$2, -(a7) */
        push_long(m, r, r->d[3]);                       /* 0x006790 move.l d3, -(a7) */
        push_long(m, r, 0x00006798u);                   /* 0x006792 jsr $56b2.l */
        if (Pb_0056B2(m, r) < 0) return -1;
        r->a[7] += 12u;                                 /* 0x006798 lea.l $c(a7), a7 */

        d3w &= 0xFF00u;                                 /* 0x00679C andi.w #$ff00, d3 */
        r->d[3] = set_word(r->d[3], d3w);
        if (d3w == 0u) {                                /* 0x0067A0 bne.w $67be */
            push_word(m, r, 0x0003u);                   /* 0x0067A4 move.w #$3, -(a7) */
            push_long(m, r, r->d[0]);                   /* 0x0067A8 move.l d0, -(a7) */
            push_long(m, r, 0x0000684Au);               /* 0x0067AA move.l #$684a, -(a7) */
            push_long(m, r, 0x000067B6u);               /* 0x0067B0 jsr $5688.l */
            if (Pb_005688(m, r) < 0) return -1;
            r->a[7] += 10u;                             /* 0x0067B6 lea.l $a(a7), a7 */
        } else {
            push_word(m, r, 0x0002u);                   /* 0x0067BE move.w #$2, -(a7) */
            push_long(m, r, r->d[0]);                   /* 0x0067C2 move.l d0, -(a7) */
            push_long(m, r, 0x00006851u);               /* 0x0067C4 move.l #$6851, -(a7) */
            push_long(m, r, 0x000067D0u);               /* 0x0067CA jsr $5688.l */
            if (Pb_005688(m, r) < 0) return -1;
            r->a[7] += 10u;                             /* 0x0067D0 lea.l $a(a7), a7 */
        }

        d0w = (uint16_t)(rd16(m, a5 - 0x588u) << 6);    /* 0x0067DA..0x0067DE */
        r->d[0] = set_word(r->d[0], d0w);
        r->a[1] = 0x00440000u + (uint32_t)(int32_t)(int16_t)d0w; /* 0x0067D4..0x0067E0 */
        push_long(m, r, 0x000067E6u);                   /* 0x0067E2 bsr.w $662c */
        if (Pb_00662C(m, r) < 0) return -1;

        if ((rd8(m, a5 - 0x6ABu) & 0x20u) != 0u) {      /* 0x0067E6..0x0067EC btst.b #$5, -$6ab(a5) */
            push_long(m, r, a0);                        /* 0x00682A move.l a0, -(a7) */
            push_word(m, r, 0x0009u);                   /* 0x00682C move.w #$9, -(a7) */
            push_word(m, r, 0x0012u);                   /* 0x006830 move.w #$12, -(a7) */
            push_long(m, r, 0x0000683Au);               /* 0x006834 jsr $604a.l */
            if (Pb_00604A(m, r) < 0) return -1;
            r->a[7] += 8u;                              /* 0x00683A lea.l $8(a7), a7 */
            r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x00683E movem.l (a7)+, d0-d2/a0-a2 */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[0] = rd32(m, r->a[7] + 12u);
            r->a[1] = rd32(m, r->a[7] + 16u);
            r->a[2] = rd32(m, r->a[7] + 20u);
            r->a[7] += 24u;
            r->pc = 0x00006842u;                        /* 0x006842 rts */
            return 0;
        }

        if ((rd8(m, a5 - 0x6ABu) & 0x10u) == 0u) {      /* 0x0067F0..0x0067F6 btst.b #$4, -$6ab(a5) */
            r->pc = 0x00006682u;                        /* 0x006682 trap #$5 */
            return 0;
        }

        wr32(m, a0 + 4u, rd32(m, a0));                  /* 0x0067FA move.l (a0), $4(a0) */
        a0 += 4u;                                       /* 0x0067FE addq.l #$4, a0 */
        r->a[0] = a0;
        d0w = rd16(m, a5 - 0x586u);                     /* 0x006800 move.w -$586(a5), d0 */
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = (r->d[0] >> 4) & 1u;                  /* 0x006804 bfextu d0{27:1}, d1 */
        d0w = (uint16_t)((d0w & 0x000Fu) - 1u);         /* 0x006808..0x00680C */
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, a0, (uint16_t)(rd16(m, a0) + d0w));     /* 0x00680E add.w d0, (a0) */
        d1w = (uint16_t)((int16_t)(uint16_t)r->d[1] * 3 + 4); /* 0x006810..0x006814 */
        r->d[1] = set_word(r->d[1], d1w);
        wr16(m, a0 + 2u, (uint16_t)(rd16(m, a0 + 2u) + d1w)); /* 0x006816 add.w d1, $2(a0) */
        wr32(m, a5 - 0x562u, rd32(m, a5 - 0x562u) + 4u); /* 0x00681A addq.l #$4, -$562(a5) */

        push_long(m, r, 0x00006822u);                   /* 0x00681E bsr.w $687a */
        r->pc = 0x0000687Au;
        if (Pb_00687A(m, r) < 0) return -1;
        if (r->pc == 0x000068D8u) {                     /* trap #$5 inside Pb_00687A -> 0x001108 */
            uint32_t sp = r->a[7];
            r->sr &= ~0x001Fu;                          /* Pb_005688 leaves X=0 (00569C add.w), N=Z=V=C=0 (0056A8 move.l a1,d0) */
            wr16(m, sp - 2u, 0x0094u);
            wr32(m, sp - 6u, 0x000068DAu);
            wr16(m, sp - 8u, r->sr);
            r->a[7] = sp - 8u;
            r->sr = (r->sr & 0x3FFFu) | 0x2000u;
            r->pc = 0x00001108u;
            return 0;
        }
        /* 0x006822 (no capture reaches it yet, not counted) */
        wr32(m, a5 - 0x562u, rd32(m, a5 - 0x562u) - 4u);
        goto L_006658;
    }
}
