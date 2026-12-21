/* ROM 0x043D12, 0x043E3C: build one stage line-scroll band table (A4 header: word mode, word row base d6, word
   count-1 d7, then entries {long position, word divisor, word index}): each entry's screen row
   (pos - camera A5+0x45C4) / div + 0x70 is clamped to 0..0xDF and the rows between consecutive entries are
   filled at 0x41A004 (row value), +0x1C4 (ROM table 0x0439F8[index]) and +0x388 (index byte). Two mirror
   variants chosen by A5-0x7EFA: 0x043D1C (rows d6-d3) and 0x043E24 (rows d3-d6). Mode > 0 goes to 0x043F24.
   0x043E3C is Ghidra's bogus entry in the middle of the lea.l $41a004.l,a2 at 0x043E3A (covered here). */
#include "kk_auto.h"

/* divs.w src,dn: 1 = done, 0 = overflow (dn unchanged, V set) */
static int divs_w(uint32_t *dn, uint16_t src)
{
    int32_t a = (int32_t)*dn, b = (int16_t)src, q, rm;

    q = a / b;
    rm = a % b;
    if (q < -32768 || q > 32767)
        return 0;
    *dn = ((uint32_t)(uint16_t)rm << 16) | (uint16_t)q;
    return 1;
}

int Kk_043D12(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1, a2, a3, a4 = r->a[4], a0 = r->a[0], a5 = r->a[5];
    uint32_t d1 = r->d[1];
    uint16_t d0 = (uint16_t)r->d[0], d2 = (uint16_t)r->d[2], d3, d6, d7, w;
    uint32_t d3hi;
    int mirror;                                                    /* 0 = variant 0x043D1C, 1 = variant 0x043E24 */

    w = rd16(m, a4);                                               /* 0x043D12 tst.w (a4) */
    if (w != 0u) {                                                 /* 0x043D14 beq.b $43d1c */
        if ((w & 0x8000u) == 0u)                                   /* 0x043D16 bpl.w $43f24 */
            return -1;                                             /* 0x043F24 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;                                             /* 0x043D1A rts */
        return 0;
    }
    mirror = rd8(m, a5 - 0x7EFAu) != 0u;                           /* 0x043D1C tst.b -$7efa(a5) ; 0x043D20 bne.w $43e24 */
    d6 = rd16(m, a4 + 2u);                                         /* 0x043D24 / 0x043E24 move.w $2(a4),d6 */
    d7 = rd16(m, a4 + 4u);                                         /* 0x043D28 / 0x043E28 move.w $4(a4),d7 */
    a4 += 8u;                                                      /* 0x043D2C / 0x043E2C addq.l #$8,a4 */
    r->d[4] = set_word(r->d[4], 0x0070u);                          /* 0x043D2E / 0x043E2E move.w #$70,d4 */
    r->d[5] = set_word(r->d[5], 0x00E0u);                          /* 0x043D32 / 0x043E32 move.w #$e0,d5 */
    a1 = rd32(m, a5 + 0x45C4u);                                    /* 0x043D36 / 0x043E36 movea.l $45c4(a5),a1 */
    a2 = 0x0041A004u;                                              /* 0x043D3A / 0x043E3A lea.l $41a004.l,a2 */
    a3 = 0x000439F8u;                                              /* 0x043D40 / 0x043E40 lea.l $439f8(pc),a3 */
    d3 = (uint16_t)r->d[3];
    d3hi = r->d[3] & 0xFFFF0000u;

L_first:                                                           /* 0x043D44 / 0x043E44: no row on screen yet */
    d1 = rd32(m, a4) - a1; a4 += 4u;                               /* move.l (a4)+,d1 ; sub.l a1,d1 */
    w = rd16(m, a4); a4 += 2u;
    if (!divs_w(&d1, w))                                           /* divs.w (a4)+,d1 ; bvs.b $43d70 */
        goto L_d70;
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 + 0x70u);    /* add.w d4,d1 */
    if ((uint16_t)d1 >= 0x00E0u)                                   /* cmp.w d5,d1 ; bcc.b $43d7c */
        goto L_d7c;
    d3 = (uint16_t)d1;                                             /* 0x043D52 move.w d1,d3 */
    a4 += 2u;                                                      /* 0x043D54 addq.l #$2,a4 */
    if (--d7 != 0xFFFFu) goto L_main;                              /* 0x043D56 dbra d7,$43db2 */
    goto L_done;

L_off:                                                             /* 0x043D5E / 0x043E5E: previous row was clamped */
    d1 = rd32(m, a4) - a1; a4 += 4u;
    w = rd16(m, a4); a4 += 2u;
    if (!divs_w(&d1, w))                                           /* bvs.b $43d70 */
        goto L_d70;
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 + 0x70u);
    if ((uint16_t)d1 >= 0x00E0u)                                   /* bcc.b $43d7c */
        goto L_d7c;
    d6--;                                                          /* 0x043D6C subq.w #$1,d6 */
    goto L_dc0;                                                    /* 0x043D6E bra.b $43dc0 */

L_d70:
    d6++;                                                          /* 0x043D70 addq.w #$1,d6 */
    a4 += 2u;                                                      /* 0x043D72 addq.l #$2,a4 */
    if (--d7 != 0xFFFFu) goto L_first;                             /* 0x043D74 dbra d7,$43d44 */
    goto L_done;

L_d7c:
    d6++;                                                          /* 0x043D7C addq.w #$1,d6 */
    w = (uint16_t)((uint16_t)d1 - 0x70u);                          /* 0x043D7E sub.w d4,d1 */
    d1 = (d1 & 0xFFFF0000u) | w;
    if (w & 0x8000u) {                                             /* 0x043D80 bmi.b $43d90 */
        d3 = 0u; d3hi = 0u;                                        /* 0x043D90 moveq #$0,d3 */
    } else {
        d3 = 0x00DFu;                                              /* 0x043D82 move.w #$df,d3 */
    }
    a4 += 2u;                                                      /* 0x043D86 / 0x043D92 addq.l #$2,a4 */
    if (--d7 != 0xFFFFu) goto L_off;                               /* dbra d7,$43d5e */
    goto L_done;

L_main:                                                            /* 0x043DB2 / 0x043EB2 */
    d1 = rd32(m, a4) - a1; a4 += 4u;
    w = rd16(m, a4); a4 += 2u;
    if (!divs_w(&d1, w))                                           /* bvs.b $43dae -> bra.w $43e22 */
        goto L_done;
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 + 0x70u);
    if ((uint16_t)d1 >= 0x00E0u) {                                 /* bcc.b $43d9c */
        if ((int16_t)(uint16_t)d1 > 0x70)                          /* 0x043D9C cmp.w d4,d1 ; ble.b $43da8 */
            d1 = (d1 & 0xFFFF0000u) | 0x00E0u;                     /* 0x043DA0 move.w #$e0,d1 */
        else
            d1 = 0xFFFFFFFFu;                                      /* 0x043DA8 moveq #$ff,d1 */
    }

L_dc0:
    if ((uint16_t)d1 == d3) {                                      /* 0x043DC0 cmp.w d3,d1 ; beq.b $43e16 */
        d6++;                                                      /* 0x043E16 addq.w #$1,d6 */
        a4 += 2u;                                                  /* 0x043E18 addq.l #$2,a4 */
    } else if ((int16_t)(uint16_t)d1 > (int16_t)d3) {              /* 0x043DC4 blt.b $43dee */
        d2 = rd16(m, a4); a4 += 2u;                                /* 0x043DC6 move.w (a4)+,d2 */
        d0 = mirror ? (uint16_t)(d3 - d6) : (uint16_t)(d6 - d3);   /* 0x043DC8 move.w d6,d0 ; sub.w d3,d0 (0x043EC8: d3-d6) */
        a0 = a2 + (uint32_t)(int32_t)(int16_t)d3 * 2u;             /* 0x043DCC lea.l (a2,d3.w*2),a0 */
        do {
            wr8(m, a0 + 0x388u, (uint8_t)d2);                      /* 0x043DD0 move.b d2,$388(a0) */
            wr16(m, a0 + 0x1C4u, rd16(m, a3 + (uint32_t)(int32_t)(int16_t)d2 * 2u)); /* 0x043DD4 move.w (a3,d2.w*2),$1c4(a0) */
            wr16(m, a0, d0); a0 += 2u;                             /* 0x043DDA move.w d0,(a0)+ */
            d0 = mirror ? (uint16_t)(d0 + 1u) : (uint16_t)(d0 - 1u); /* 0x043DDC subq.w #$1,d0 (0x043EDC addq) */
            d3++;                                                  /* 0x043DDE addq.w #$1,d3 */
        } while (d3 != (uint16_t)d1);                              /* 0x043DE0 cmp.w d1,d3 ; bne.b $43dd0 */
        d6++;                                                      /* 0x043DE4 addq.w #$1,d6 */
    } else {
        d2 = rd16(m, a4); a4 += 2u;                                /* 0x043DEE move.w (a4)+,d2 */
        d0 = mirror ? (uint16_t)(d3 - d6) : (uint16_t)(d6 - d3);   /* 0x043DF0 move.w d6,d0 ; sub.w d3,d0 (0x043EF0: d3-d6) */
        a0 = a2 + 2u + (uint32_t)(int32_t)(int16_t)d3 * 2u;        /* 0x043DF4 lea.l $2(a2,d3.w*2),a0 */
        do {
            a0 -= 2u; wr16(m, a0, d0);                             /* 0x043DF8 move.w d0,-(a0) */
            d0 = mirror ? (uint16_t)(d0 - 1u) : (uint16_t)(d0 + 1u); /* 0x043DFA addq.w #$1,d0 (0x043EFA subq) */
            wr8(m, a0 + 0x388u, (uint8_t)d2);                      /* 0x043DFC move.b d2,$388(a0) */
            wr16(m, a0 + 0x1C4u, rd16(m, a3 + (uint32_t)(int32_t)(int16_t)d2 * 2u)); /* 0x043E00 move.w (a3,d2.w*2),$1c4(a0) */
            d3--;                                                  /* 0x043E06 subq.w #$1,d3 */
        } while (d3 != (uint16_t)d1);                              /* 0x043E08 cmp.w d1,d3 ; bne.b $43df8 */
        d6++;                                                      /* 0x043E0C addq.w #$1,d6 */
    }
    if (--d7 != 0xFFFFu) goto L_main;                              /* dbra d7,$43db2 */

L_done:
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = d1;
    r->d[2] = set_word(r->d[2], d2);
    r->d[3] = d3hi | d3;
    r->d[6] = set_word(r->d[6], d6);
    r->d[7] = set_word(r->d[7], d7);
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;
    r->a[4] = a4;
    r->a[7] += 4u;                                                 /* 0x043E22 / 0x043F22 rts */
    return 0;
}
