/* ROM 0x029792: set D6.w to 0x8900 and dispatch region-specific debug/build text if ROM word 0x1FFFFE is 1 or 2. */
#include "kk_auto.h"

/* ROM 0x0022B2: write null-terminated inline string at (SP) backwards as words to -(A0), align return address. */
static int sKk_0022B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, r->a[7]);                                /* 0x0022B2 movea.l (a7), a1 */
    uint8_t b;
    uint32_t tmp;

    for (;;) {
        b = rd8(m, a1++);                                          /* 0x0022B4 move.b (a1)+, d6 */
        r->d[6] = (r->d[6] & 0xFFFFFF00u) | b;
        if (b == 0u) {                                             /* 0x0022B6 beq.b $22bc */
            break;
        }
        r->a[0] -= 2u;                                             /* 0x0022B8 move.w d6, -(a0) */
        wr16(m, r->a[0], (uint16_t)r->d[6]);
    }                                                              /* 0x0022BA bra.b $22b4 */

    tmp = r->d[6];                                                 /* 0x0022BC exg.l d6, a1 */
    r->d[6] = a1;
    a1 = tmp;
    r->d[6] += 1u;                                                 /* 0x0022BE addq.l #$1, d6 */
    r->d[6] &= ~1u;                                                /* 0x0022C0 bclr.b #$0, d6 */
    wr32(m, r->a[7], r->d[6]);                                     /* 0x0022C4 move.l d6, (a7) */
    tmp = r->d[6];                                                 /* 0x0022C6 exg.l d6, a1 */
    r->d[6] = a1;
    r->a[1] = tmp;
    r->a[7] += 4u;                                                 /* 0x0022C8 rts */
    return 0;
}

int Kk_029792(const f3mem_t *m, f3regs_t *r)
{
    uint16_t flag;

    if (r->pc == 0x000297B0u) goto L_0297B0;                       /* region word 1 or 2 only (Japan, USA): entered here by the captures */
    if (r->pc == 0x00029988u) goto L_029988;

    r->d[6] = set_word(r->d[6], 0x8900u);                          /* 0x029792 move.w #$8900,d6 */
    flag = rd16(m, 0x001FFFFEu);                                   /* 0x029796 cmpi.w #$1,$1ffffe.l */
    if (flag == 1u) {                                              /* 0x02979E beq.w $297b0 */
L_0297B0:
        r->a[0] = 0x0061CC50u;                                     /* 0x0297B0 lea.l $61cc50.l,a0 */
        push_long(m, r, 0x000297BAu);                              /* 0x0297B6 jsr $22b2.w */
        sKk_0022B2(m, r);
        /* DATA 0x0297BA-0x0297E3: inline string of that jsr $22b2 ("NOTICE"), 0x0022B2 returns behind it */
        r->a[0] = 0x0061CAD0u;                                     /* 0x0297E4 lea.l $61cad0.l,a0 */
        push_long(m, r, 0x000297EEu);                              /* 0x0297EA jsr $22b2.w */
        sKk_0022B2(m, r);
        /* DATA 0x0297EE-0x029817: inline string of that jsr $22b2 ("THIS COPYRIGHT VIDEO GAME IS FOR"), 0x0022B2 returns behind it */
        r->a[0] = 0x0061C9D0u;                                     /* 0x029818 lea.l $61c9d0.l,a0 */
        push_long(m, r, 0x00029822u);                              /* 0x02981E jsr $22b2.w */
        sKk_0022B2(m, r);
        /* DATA 0x029822-0x02984B: inline string of that jsr $22b2 ("USE IN JAPAN ONLY."), 0x0022B2 returns behind it */
        r->a[0] = 0x0061C8D0u;                                     /* 0x02984C lea.l $61c8d0.l,a0 */
        push_long(m, r, 0x00029856u);                              /* 0x029852 jsr $22b2.w */
        sKk_0022B2(m, r);
        /* DATA 0x029856-0x02987F: inline string of that jsr $22b2 ("SALES,EXPORTS,OR OPERATION"), 0x0022B2 returns behind it */
        r->a[0] = 0x0061C7D0u;                                     /* 0x029880 lea.l $61c7d0.l,a0 */
        push_long(m, r, 0x0002988Au);                              /* 0x029886 jsr $22b2.w */
        sKk_0022B2(m, r);
        /* DATA 0x02988A-0x0298B3: inline string of that jsr $22b2 ("OUTSIDE THIS TERRITORY"), 0x0022B2 returns behind it */
        r->a[0] = 0x0061C6D0u;                                     /* 0x0298B4 lea.l $61c6d0.l,a0 */
        push_long(m, r, 0x000298BEu);                              /* 0x0298BA jsr $22b2.w */
        sKk_0022B2(m, r);
        /* DATA 0x0298BE-0x0298E7: inline string of that jsr $22b2 ("MAY VIOLATE INTERNATIONAL"), 0x0022B2 returns behind it */
        r->a[0] = 0x0061C5D0u;                                     /* 0x0298E8 lea.l $61c5d0.l,a0 */
        push_long(m, r, 0x000298F2u);                              /* 0x0298EE jsr $22b2.w */
        sKk_0022B2(m, r);
        /* DATA 0x0298F2-0x02991B: inline string of that jsr $22b2 ("COPYRIGHT AND TRADEMARK"), 0x0022B2 returns behind it */
        r->a[0] = 0x0061C4D0u;                                     /* 0x02991C lea.l $61c4d0.l,a0 */
        push_long(m, r, 0x00029926u);                              /* 0x029922 jsr $22b2.w */
        sKk_0022B2(m, r);
        /* DATA 0x029926-0x02994F: inline string of that jsr $22b2 ("LAWS SUBJECT"), 0x0022B2 returns behind it */
        r->a[0] = 0x0061C3D0u;                                     /* 0x029950 lea.l $61c3d0.l,a0 */
        push_long(m, r, 0x0002995Au);                              /* 0x029956 jsr $22b2.w */
        sKk_0022B2(m, r);
        /* DATA 0x02995A-0x029983: inline string of that jsr $22b2 ("THE VIOLATOR TO SEVERE PENALTIES."), 0x0022B2 returns behind it */
        r->pc = 0x00029B90u;                                       /* 0x029984 bra.w $29b90: wait 0xF0 frames */
        return 0;
    }
    if (flag == 2u) {                                              /* 0x0297A2..0x0297AA cmpi.w #$2,$1ffffe.l ; beq.w $29988 */
L_029988:
        r->a[0] = 0x0061CCD0u;                                     /* 0x029988 lea.l $61ccd0.l,a0 */
        push_long(m, r, 0x00029992u);                              /* 0x02998E jsr $22b2.w */
        sKk_0022B2(m, r);
        /* DATA 0x029992-0x0299BB: inline string of that jsr $22b2 ("NOTICE"), 0x0022B2 returns behind it */
        r->a[0] = 0x0061CB50u;                                     /* 0x0299BC lea.l $61cb50.l,a0 */
        push_long(m, r, 0x000299C6u);                              /* 0x0299C2 jsr $22b2.w */
        sKk_0022B2(m, r);
        /* DATA 0x0299C6-0x0299EF: inline string of that jsr $22b2 ("THIS COPYRIGHT VIDEO GAME IS FOR"), 0x0022B2 returns behind it */
        r->a[0] = 0x0061CA50u;                                     /* 0x0299F0 lea.l $61ca50.l,a0 */
        push_long(m, r, 0x000299FAu);                              /* 0x0299F6 jsr $22b2.w */
        sKk_0022B2(m, r);
        /* DATA 0x0299FA-0x029A23: inline string of that jsr $22b2 ("USE IN THE UNITED STATES OF AMERICA,"), 0x0022B2 returns behind it */
        r->a[0] = 0x0061C950u;                                     /* 0x029A24 lea.l $61c950.l,a0 */
        push_long(m, r, 0x00029A2Eu);                              /* 0x029A2A jsr $22b2.w */
        sKk_0022B2(m, r);
        /* DATA 0x029A2E-0x029A57: inline string of that jsr $22b2 ("CANADA,AND MEXICO ONLY."), 0x0022B2 returns behind it */
        r->a[0] = 0x0061C850u;                                     /* 0x029A58 lea.l $61c850.l,a0 */
        push_long(m, r, 0x00029A62u);                              /* 0x029A5E jsr $22b2.w */
        sKk_0022B2(m, r);
        /* DATA 0x029A62-0x029A8B: inline string of that jsr $22b2 ("SALES,EXPORTS,OR OPERATION"), 0x0022B2 returns behind it */
        r->a[0] = 0x0061C750u;                                     /* 0x029A8C lea.l $61c750.l,a0 */
        push_long(m, r, 0x00029A96u);                              /* 0x029A92 jsr $22b2.w */
        sKk_0022B2(m, r);
        /* DATA 0x029A96-0x029ABF: inline string of that jsr $22b2 ("OUTSIDE THESE TERRITORIES"), 0x0022B2 returns behind it */
        r->a[0] = 0x0061C650u;                                     /* 0x029AC0 lea.l $61c650.l,a0 */
        push_long(m, r, 0x00029ACAu);                              /* 0x029AC6 jsr $22b2.w */
        sKk_0022B2(m, r);
        /* DATA 0x029ACA-0x029AF3: inline string of that jsr $22b2 ("MAY VIOLATE INTERNATIONAL"), 0x0022B2 returns behind it */
        r->a[0] = 0x0061C550u;                                     /* 0x029AF4 lea.l $61c550.l,a0 */
        push_long(m, r, 0x00029AFEu);                              /* 0x029AFA jsr $22b2.w */
        sKk_0022B2(m, r);
        /* DATA 0x029AFE-0x029B27: inline string of that jsr $22b2 ("COPYRIGHT AND TRADEMARK"), 0x0022B2 returns behind it */
        r->a[0] = 0x0061C450u;                                     /* 0x029B28 lea.l $61c450.l,a0 */
        push_long(m, r, 0x00029B32u);                              /* 0x029B2E jsr $22b2.w */
        sKk_0022B2(m, r);
        /* DATA 0x029B32-0x029B5B: inline string of that jsr $22b2 ("LAWS SUBJECT"), 0x0022B2 returns behind it */
        r->a[0] = 0x0061C350u;                                     /* 0x029B5C lea.l $61c350.l,a0 */
        push_long(m, r, 0x00029B66u);                              /* 0x029B62 jsr $22b2.w */
        sKk_0022B2(m, r);
        /* DATA 0x029B66-0x029B8F: inline string of that jsr $22b2 ("THE VIOLATOR TO SEVERE PENALTIES."), 0x0022B2 returns behind it */
        r->pc = 0x00029B90u;                                       /* 0x029B90: wait 0xF0 frames */
        return 0;
    }
    r->a[7] += 4u;                                                 /* 0x0297AE rts */
    return 0;
}
