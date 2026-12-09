/* ROM 0x07A706: fires the object at A4 as a projectile: counts A4+0x42 down,
 * spawns one 0x180-byte sprite slot (3A3B8) per remaining pass with the
 * scroll phase from 3A790 and colour word in A4+0x40, then re-arms itself at
 * A4+0x04 = 0x07A70A while A4+0x43 still has shots left. */
#include "gl_auto.h"

/* ROM 0x03A790: picks the scroll/phase offset for the sprite list: derives a
 * base from the 16-bit phase word at 0x4000F6 and the offset at 0x405698, then
 * selects one of several 0x7000/0x3000/0x1000 variants depending on the mode
 * byte 0x404B12 and the object x words at 0x404B38 / 0x404C38. Result in D0;
 * D1/D2 are pushed and restored.  Written out here because gl_03A790.c falls
 * through into its 0x3A80E block where the ROM returns at 0x3A7B4/0x3A7B8
 * (mode 0 and the "both far" case, which its own capture never reaches). */
static int sGl_03A790(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t w = rd32(m, 0x405698u);                /* -$2968(a5) */
    uint32_t d0, d1, d2;
    uint8_t b;

    wr32(m, sp - 8u, r->d[1]);                      /* 0x03A790 movem.l d1-d2,-(a7) */
    wr32(m, sp - 4u, r->d[2]);
    r->a[7] = sp - 8u;

    d0 = rd32(m, 0x4000F6u) & 0xFFFFu;              /* 0x03A794..0x03A7AA */
    d1 = d0 >> 3;
    d0 -= d1;
    d0 -= 0x7000u;
    d0 += w;

    b = rd8(m, 0x404B12u);                          /* 0x03A7AE move.b -$34ee(a5),d1 */
    if (b == 0u)                                    /* 0x03A7B2 bne */
        goto ret;
    if (b == 1u) {                                  /* 0x03A7BA cmpi.b #$1 */
        d2 = rd32(m, 0x404B1Cu);
        goto l88C;
    }
    if (b == 2u) {                                  /* 0x03A7C2 cmpi.b #$2 */
        d2 = rd32(m, 0x404C1Cu);
        goto l88C;
    }
    d1 = rd32(m, 0x404B1Cu) - d0 + 0x2A00u;         /* 0x03A7CA..0x03A7D0 */
    if (d1 > 0x5400u) {                             /* 0x03A7D6 bls.b $3a7f2 */
        d1 = rd32(m, 0x404C1Cu) - d0 + 0x2A00u;     /* 0x03A7DE..0x03A7E4 */
        if (d1 > 0x5400u)                           /* 0x03A7F0 bhi.b $3a7b4 */
            goto ret;
    }
    /* 0x03A7F2 */
    if ((int16_t)rd16(m, 0x404B38u) >= 0)           /* 0x03A7F2 tst.w ; bpl */
        goto l806;
    if ((int16_t)rd16(m, 0x404C38u) < 0)            /* 0x03A7FC bmi.w $3a8ca */
        goto l8CA;
    if ((int16_t)rd16(m, 0x404B38u) < 0)            /* 0x03A804 bmi.b $3a80e */
        goto l80E;
l806:
    if ((int16_t)rd16(m, 0x404C38u) >= 0)           /* 0x03A80A bpl.w $3a8aa */
        goto l8AA;
l80E:
    d1 = (uint16_t)(rd16(m, 0x404B38u) + 0x0038u);   /* 0x03A80E..0x03A816 */
    if (d1 <= 0x0070u)                              /* 0x03A81A bls.b $3a84a */
        goto l84A;
    d1 = (uint16_t)(rd16(m, 0x404C38u) + 0x0038u);   /* 0x03A81C..0x03A824 */
    if (d1 <= 0x0070u)                              /* 0x03A828 bls.b $3a84a */
        goto l84A;
    d0 = rd32(m, 0x4000F6u) & 0x7FFFu;              /* 0x03A82A..0x03A840 */
    d1 = d0 >> 2;
    d0 -= d1;
    d0 -= 0x3000u;
    d0 += w;
    goto ret;
l84A:
    d0 = rd32(m, 0x4000F6u) & 0x7FFFu;              /* 0x03A84A..0x03A85A */
    d1 = d0 >> 2;
    d0 -= d1;
    d0 -= 0x3000u;
    if ((int32_t)d0 < 0) {                          /* 0x03A860 bmi.b $3a872 */
        d0 += 0x7000u;                              /* 0x03A872 */
    } else {
        d0 -= 0x7000u;                              /* 0x03A862 */
    }
    d0 += w;                                        /* 0x03A868 / 0x03A878 */
    goto ret;
l88C:
    d1 = d2 - d0 + 0x2A00u;                         /* 0x03A88C..0x03A896 */
    if (d1 > 0x5400u)                               /* 0x03A89C bls.b $3a8a4 */
        goto ret;                                   /* 0x03A89E */
    d2 -= w;                                        /* 0x03A8A4 sub.l -$2968(a5),d2 */
    if ((int32_t)d2 >= 0)                           /* 0x03A8A8 bmi.b $3a8ca */
        goto l8AA;
l8CA:
    d0 = rd32(m, 0x4000F6u) & 0x7FFFu;              /* 0x03A8CA..0x03A8E0 */
    d1 = d0 >> 2;
    d0 -= d1;
    d0 += 0x1000u;
    d0 += w;
    goto ret;
l8AA:
    d0 = rd32(m, 0x4000F6u) & 0x7FFFu;              /* 0x03A8AA..0x03A8C0 */
    d1 = d0 >> 2;
    d0 -= d1;
    d0 -= 0x7000u;
    d0 += w;
ret:
    r->d[0] = d0;
    r->d[1] = rd32(m, sp - 8u);                     /* movem.l (a7)+,d1-d2 */
    r->d[2] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                              /* rts */
    return 0;
}

/* ROM 0x03A3B8: allocate a free 0x180-byte slot in sprite bank 0x414208
 * (0x30 slots, upward) or 0x418A08 (downward), chosen by flipping the flag
 * A5+0x6209; fill it from D3/D4/D0-D2 and the state table at ROM 0x3904C.
 * Leaves A1 = the slot (0 when the bank is full); D7 is preserved. */
static void sGl_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint8_t b;
    uint16_t i;
    int found = 1;

    push_long(m, r, r->d[7]);                           /* 0x03A3B8 move.l d7,-(a7) */
    b = (uint8_t)~rd8(m, a5 + 0x6209u);                 /* 0x03A3BA not.b $6209(a5) */
    wr8(m, a5 + 0x6209u, b);
    if ((b & 0x80u) != 0u) {                            /* 0x03A3BE bmi.b $3a3de */
        a1 = 0x00418A08u;                               /* 0x03A3DE lea.l $418a08.l,a1 */
        r->a[1] = a1;
        for (i = 0;; i++) {                             /* 0x03A3E4 move.w #$2f,d7 */
            a1 -= 0x180u;                               /* 0x03A3E8 lea.l -$180(a1),a1 */
            r->a[1] = a1;
            if (rd16(m, a1) == 0u)                      /* 0x03A3EC tst.w (a1) */
                break;
            if (i == 0x2Fu) {                           /* 0x03A3F0 dbra d7,$3a3e8 */
                found = 0;
                break;
            }
        }
        if (!found) {
            a1 = 0u;                                    /* 0x03A3F6 suba.l a1,a1 */
            r->a[1] = a1;
        }
    } else {
        a1 = 0x00414208u;                               /* 0x03A3C0 lea.l $414208.l,a1 */
        r->a[1] = a1;
        for (i = 0;; i++) {                             /* 0x03A3C6 move.w #$2f,d7 */
            if (rd16(m, a1) == 0u)                      /* 0x03A3CA tst.w (a1) */
                break;
            a1 += 0x180u;                               /* 0x03A3CE lea.l $180(a1),a1 */
            r->a[1] = a1;
            if (i == 0x2Fu) {                           /* 0x03A3D2 dbra d7,$3a3ca */
                found = 0;
                break;
            }
        }
        if (!found) {
            a1 = 0u;                                    /* 0x03A3D8 suba.l a1,a1 */
            r->a[1] = a1;
        }
    }

    if (found) {
        /* 0x03A3FC move.w d3,(a1) ; move.l $ec4c(a16,d3.w*4),$4(a1) */
        wr16(m, a1, (uint16_t)r->d[3]);
        wr32(m, a1 + 4u,
             rd32(m, 0x0003904Cu + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[3] * 4u));
        wr32(m, a1 + 0x08u, r->d[0]);                   /* 0x03A406 movem.l d0-d2,$8(a1) */
        wr32(m, a1 + 0x0Cu, r->d[1]);
        wr32(m, a1 + 0x10u, r->d[2]);
        wr32(m, a1 + 0x40u, r->d[4]);                   /* 0x03A40C move.l d4,$40(a1) */
        wr32(m, a1 + 0x3Cu, 0u);                        /* 0x03A410 clr.l $3c(a1) */
        wr16(m, a1 + 0x34u, 0u);                        /* 0x03A414 clr.w $34(a1) */
        wr16(m, a1 + 0x3Au, 0u);                        /* 0x03A418 clr.w $3a(a1) */
        wr16(m, a1 + 0x24u, 0x07FFu);                   /* 0x03A41C move.w #$7ff,$24(a1) */
        wr16(m, a1 + 0x26u, 0x07FFu);                   /* 0x03A422 move.w #$7ff,$26(a1) */
    }
    r->d[7] = rd32(m, r->a[7]);                         /* 0x03A428 move.l (a7)+,d7 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                      /* 0x03A42C rts */
}

int Gl_07A706(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t d4;
    uint16_t w;

    wr8(m, a4 + 0x42u, (uint8_t)(rd8(m, a4 + 0x42u) - 1u)); /* 0x07A706 subq.b #$1,$42(a4) */

    for (;;) {
        push_long(m, r, 0x0007A710u);                    /* 0x07A70A jsr $3a790.l */
        sGl_03A790(m, r);

        d4 = rd32(m, a4 + 0x40u) & 0x00FF0000u;          /* 0x07A710 / 0x07A714 andi.l #$ff0000,d4 */
        if (rd8(m, a4 + 0x42u) == 0u) {                  /* 0x07A71A tst.b $42(a4) ; bne $7a728 */
            d4 = (d4 << 8) | (d4 >> 24);                 /* 0x07A720 rol.l #$8,d4 */
            d4 = (d4 & 0xFFFFFF00u) | rd8(m, a4 + 0x40u); /* 0x07A722 move.b $40(a4),d4 */
            d4 = (d4 >> 8) | (d4 << 24);                 /* 0x07A726 ror.l #$8,d4 */
        }
        r->d[4] = d4;

        r->d[1] = 0x0000B000u;                           /* 0x07A728 move.l #$b000,d1 */
        r->d[2] = 0u;                                    /* 0x07A72E moveq #$0,d2 */
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | 0x00C0u;     /* 0x07A730 move.b #$c0,d4 */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0009u;     /* 0x07A734 move.w #$9,d3 */

        push_long(m, r, 0x0007A73Eu);                    /* 0x07A738 jsr $3a3b8.l */
        sGl_03A3B8(m, r);

        wr8(m, a4 + 0x42u, (uint8_t)(rd8(m, a4 + 0x42u) - 1u)); /* 0x07A73E subq.b #$1,$42(a4) */
        if ((int8_t)rd8(m, a4 + 0x42u) < 0) {            /* 0x07A742 bpl.b $7a748 */
            wr16(m, a4, 0u);                             /* 0x07A744 clr.w (a4) */
            r->a[7] = sp + 4u;                           /* 0x07A746 rts */
            return 0;
        }

        r->d[0] = 0u;                                    /* 0x07A748 moveq #$0,d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x43u); /* 0x07A74A move.b $43(a4),d0 */
        w = (uint16_t)((uint16_t)r->d[0] - 1u);          /* 0x07A74E subq.w #$1,d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
        if ((int16_t)w < 0)                              /* 0x07A750 bmi.b $7a70a */
            continue;

        wr16(m, a4 + 0x34u, w);                          /* 0x07A752 move.w d0,$34(a4) */
        wr32(m, a4 + 0x04u, 0x0007A70Au);                /* 0x07A756 move.l #$7a70a,$4(a4) */
        r->a[7] = sp + 4u;                               /* 0x07A75E rts */
        return 0;
    }
}
