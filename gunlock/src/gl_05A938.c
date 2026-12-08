/* ROM 0x05A938: spawner init for the "seed/bomb" object: copies the player
 * angle A4+0x41 into A4+0x7C/A4+0x7E, seeds the animation record and the two
 * screen anchors A4+0x60/A4+0x64, then falls straight into the state-1 tick
 * 0x05A9C6 (which in turn may fall into 0x05AA3A). */
#include "gl_auto.h"

static void sub_009E4E(const f3mem_t *m, f3regs_t *r);
static void sub_009E5E(const f3mem_t *m, f3regs_t *r);
static int sub_047DEA(const f3mem_t *m, f3regs_t *r);
static int sub_047E10(const f3mem_t *m, f3regs_t *r);
static int sub_5B1AA(const f3mem_t *m, f3regs_t *r);
static int sub_5AF64(const f3mem_t *m, f3regs_t *r);
static int sub_05ABA0(const f3mem_t *m, f3regs_t *r);
static int sub_05AAE4(const f3mem_t *m, f3regs_t *r);
static int sub_05AA3A(const f3mem_t *m, f3regs_t *r);
static int sub_05A9C6(const f3mem_t *m, f3regs_t *r);
static void sub_0308A4(const f3mem_t *m, f3regs_t *r);
static int sub_030880(const f3mem_t *m, f3regs_t *r);
static int sub_025B6A_bne(const f3mem_t *m, f3regs_t *r);

/* 0x009E4E: lea.l $9EF6(pc),A0 ; D0 = ext.l(table1[D0 & 0xFF]) ; rts */
static void sub_009E4E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t idx = r->d[0] & 0xFFu;
    int16_t v = (int16_t)rd16(m, 0x009EF6u + idx * 2u);

    r->a[0] = 0x009EF6u;
    r->d[0] = (uint32_t)(int32_t)v;
    r->a[7] += 4u;
}

/* 0x009E5E: lea.l $9F76(pc),A0 ; D0 = ext.l(table2[D0 & 0xFF]) ; rts */
static void sub_009E5E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t idx = r->d[0] & 0xFFu;
    int16_t v = (int16_t)rd16(m, 0x009F76u + idx * 2u);

    r->a[0] = 0x009F76u;
    r->d[0] = (uint32_t)(int32_t)v;
    r->a[7] += 4u;
}

/* 0x047DEA: initialise the 0x170(A4) animation record: frame counter -1,
 * script handler from the long table at 0x47ECC (D1.w), animation data
 * pointer from 0x47EEC (D0.w). */
static int sub_047DEA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3], a0;

    wr16(m, a3, 0xFFFFu);                   /* 0x047DEA move.w #$ffff,(a3) */
    wr32(m, a3 + 0x0Cu, rd32(m, 0x0047ECCu
           + (uint32_t)(int32_t)(int16_t)(r->d[1] & 0xFFFFu) * 4u)); /* 0x047DEE */
    a0 = rd32(m, 0x0047EECu
           + (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu) * 4u);  /* 0x047DF6 */
    r->a[0] = a0;
    wr32(m, a3 + 8u, rd32(m, a0));          /* 0x047DFC move.l (a0)+,$8(a3) */
    a0 += 4u;
    wr16(m, a3 + 2u, rd16(m, a0));          /* 0x047E00 move.w (a0)+,$2(a3) */
    a0 += 2u;
    wr32(m, a3 + 4u, a0);                   /* 0x047E04 move.l a0,$4(a3) */
    r->a[0] = a0;
    r->a[7] += 4u;                          /* 0x047E08 rts */
    return 0;
}

/* 0x047E10: draw the object's sprite: X/Y from (A4+8/A4+C) + D0/D1, depth
 * A4+0x10, priority A4+0x46, walk the animation script at A3 (0x170(A4))
 * and tail-jump to the script's handler (0x29BD8 for this object type). */
static int sub_047E10(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a3 = r->a[3], a0;
    uint32_t tgt;
    uint16_t w;

    /* 0x047E10 add.l $8(a4),d0 ; 0x047E14 add.l $c(a4),d1
     * 0x047E18 move.l $10(a4),d2 ; 0x047E1C move.w $46(a4),d3
     * 0x047E20 bra.b $47e32 */
    r->d[0] += rd32(m, a4 + 8u);
    r->d[1] += rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);
    /* 0x047E32 addi.l #$100,d2 */
    r->d[2] += 0x00000100u;
    /* 0x047E38 movea.l $4(a3),a0 ; 0x047E3C addq.w #$1,(a3) ; 0x047E3E move.w (a3),d6 */
    a0 = rd32(m, a3 + 4u);
    r->a[0] = a0;
    w = (uint16_t)(rd16(m, a3) + 1u);
    wr16(m, a3, w);
    r->d[6] = (r->d[6] & 0xFFFF0000u) | w;
    /* 0x047E40 move.w (a0,d6.w*2),d6 */
    w = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)w * 2u);
    r->d[6] = (r->d[6] & 0xFFFF0000u) | w;
    if ((int16_t)w < 0) {                   /* 0x047E44 bpl.b $47e4a */
        r->d[6] = 0u;                       /* 0x047E46 moveq #$0,d6 */
        wr16(m, a3, 0u);                    /* 0x047E48 clr.w (a3) */
    }
    /* 0x047E4A swap d3 ; 0x047E4C move.w $2(a3),d3 ; 0x047E50 jmp ([$47e56,pc,d3.w*4]) */
    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a3 + 2u);
    tgt = rd32(m, 0x0047E56u
          + (uint32_t)(int32_t)(int16_t)(r->d[3] & 0xFFFFu) * 4u);

    switch (tgt) {
    case 0x00047E6Au:                       /* 0x047E6A */
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((r->d[6] & 0xFFFFu) << 5);
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((r->d[5] & 0xFFFFu) + 4u);
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (r->d[5] & 0x00FFu);
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((r->d[5] & 0xFFFFu) >> 3);
        break;
    case 0x00047E76u:                       /* 0x047E76 */
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((r->d[6] & 0xFFFFu) << 4);
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((r->d[5] & 0xFFFFu) + 8u);
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (r->d[5] & 0x00FFu);
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((r->d[5] & 0xFFFFu) >> 4);
        break;
    case 0x00047E82u:                       /* 0x047E82 */
        w = (uint16_t)r->d[6];
        r->d[3] = (r->d[3] & 0xFFFF0000u) | w;
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((r->d[6] & 0xFFFFu) << 3);
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((r->d[6] & 0xFFFFu) - w);
        break;
    case 0x00047E8Au:                       /* 0x047E8A */
        w = (uint16_t)r->d[6];
        r->d[3] = (r->d[3] & 0xFFFF0000u) | w;
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((r->d[6] & 0xFFFFu) << 3);
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((r->d[6] & 0xFFFFu) - w);
        w = (uint16_t)r->d[5];
        r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(w >> 8);
        r->d[3] = (r->d[3] & 0xFFFF0000u) | ((r->d[3] & 0xFFFFu) & 0x00F0u);
        r->d[5] = (r->d[5] & 0xFFFF0000u) | ((r->d[5] & 0xFFFFu) & 0x000Fu);
        r->d[5] = (r->d[5] << 16) | (r->d[5] >> 16);
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (r->d[3] & 0xFFFFu);
        r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((r->d[3] & 0xFFFFu) >> 3);
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((r->d[5] & 0xFFFFu) - (r->d[3] & 0xFFFFu));
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((r->d[6] & 0xFFFFu) + (r->d[5] & 0xFFFFu));
        r->d[5] = (r->d[5] << 16) | (r->d[5] >> 16);
        break;
    case 0x00047EAAu:                       /* 0x047EAA exg.l d5,d6 ; add.w d6,d6 */
        w = (uint16_t)r->d[5];
        r->d[5] = r->d[6];
        r->d[6] = (r->d[6] & 0xFFFF0000u) | w;
        r->d[5] = (r->d[5] & 0xFFFF0000u) | w;
        {
            uint32_t t = r->d[5];
            r->d[5] = r->d[6];
            r->d[6] = t;
        }
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((r->d[6] & 0xFFFFu) + (r->d[6] & 0xFFFFu));
        break;
    default:
        return -1;
    }

    /* 0x047EAE move.w d6,d3 ; 0x047EB0 lsl.w #$2,d6 ; 0x047EB2 add.w d3,d3
     * 0x047EB4 add.w d3,d6 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (r->d[6] & 0xFFFFu);
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((r->d[6] & 0xFFFFu) << 2);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((r->d[3] & 0xFFFFu) + (r->d[3] & 0xFFFFu));
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((r->d[6] & 0xFFFFu) + (r->d[3] & 0xFFFFu));
    /* 0x047EB6 swap d3 ; 0x047EB8 andi.w #$c0,d3 ; 0x047EBC addi.w #$12,d3 */
    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | ((r->d[3] & 0xFFFFu) & 0x00C0u);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((r->d[3] & 0xFFFFu) + 0x12u);
    /* 0x047EC0 movea.l $8(a3),a0 ; 0x047EC4 adda.w d6,a0
     * 0x047EC6 movea.l $c(a3),a3 ; 0x047ECA jmp (a3) */
    a0 = rd32(m, a3 + 8u) + (uint32_t)(int32_t)(int16_t)(r->d[6] & 0xFFFFu);
    r->a[0] = a0;
    r->a[3] = rd32(m, a3 + 0x0Cu);
    if (r->a[3] == 0x00029BD8u)
        return Gl_029BD8(m, r);
    return -1;
}

/* 0x0308A4: set the sprite slot byte of every bit in D0 (D2 slots, stride 0x1C0). */
static void sub_0308A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint16_t d1 = 0;
    uint16_t d2 = (uint16_t)r->d[2];

    for (;;) {
        if (((r->d[0] >> (d1 & 31u)) & 1u) != 0u)   /* 0x0308A6 btst.l d1,d0 */
            wr8(m, a1, 0xFFu);                      /* 0x0308AA st.b (a1) */
        a1 += 0x1C0u;                               /* 0x0308AC lea.l $1c0(a1),a1 */
        d1 = (uint16_t)(d1 + 1u);                   /* 0x0308B0 addq.w #$1,d1 */
        if (d1 >= d2)                               /* 0x0308B2 cmp.w d2,d1 ; bcs */
            break;
    }
    r->a[1] = a1;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->a[7] += 4u;                                  /* 0x0308B6 rts */
}

/* 0x030880: release the object's collision layers and zero A4+0x3C. */
static int sub_030880(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[4] + 0x3Cu;
    uint8_t d0;

    r->a[0] = a0;                                   /* 0x030880 lea.l $3c(a4),a0 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 8u;         /* 0x030884 moveq #$8,d2 */
    d0 = rd8(m, a0);                                /* 0x030886 move.b (a0),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
    if (d0 != 0u) {
        r->a[1] = a5 + 0x464Au;                     /* 0x03088A lea.l $464a(a5),a1 */
        push_long(m, r, 0x030892u);                 /* 0x03088E jsr $308a4(pc) */
        sub_0308A4(m, r);
    }
    d0 = rd8(m, a0 + 2u);                           /* 0x030892 move.b $2(a0),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
    if (d0 != 0u) {
        r->a[1] = a5 + 0x544Au;                     /* 0x030898 lea.l $544a(a5),a1 */
        push_long(m, r, 0x0308A0u);                 /* 0x03089C jsr $308a4(pc) */
        sub_0308A4(m, r);
    }
    wr32(m, a0, 0u);                                /* 0x0308A0 clr.l (a0) */
    r->a[7] += 4u;                                  /* 0x0308A2 rts */
    return 0;
}

/* 0x025B6A: probe the 2x2 tilemap cells at 0x616000 for (D0,D1). Returns
 * non-zero when the final probe hits a solid tile (the Z flag of the ROM's
 * closing tst.w), which is what the caller's bne tests. */
static int sub_025B6A_bne(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t scale_b;
    uint16_t d0w, d1w, d2w;
    int nz;

    scale_b = rd8(m, a5 - 0x7F2Eu);                 /* 0x025B6A move.b -$7f2e(a5),d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | scale_b;
    if (scale_b != 0u) {                            /* 0x025B6C beq.b $25b82 */
        int16_t f = (int16_t)(0x100 - (int16_t)scale_b);
        r->d[2] = set_word(r->d[2], (uint16_t)f);
        r->d[0] = (uint32_t)(((int32_t)(int16_t)r->d[0] * (int32_t)f) >> 8);
        r->d[1] = (uint32_t)(((int32_t)(int16_t)r->d[1] * (int32_t)f) >> 8);
    }

    d0w = (uint16_t)r->d[0] + 0x68u;                /* 0x025B82..0x025B92 */
    d1w = (uint16_t)r->d[1] + 0x98u;
    d0w = (uint16_t)(((d0w + rd16(m, a5 - 0x40F2u)) << 4) & 0x1F00u);
    d1w = (uint16_t)((((int16_t)(d1w + rd16(m, a5 - 0x40F0u))) >> 2) & 0x00FCu);

    r->a[2] = 0x616000u;                            /* 0x025B9E lea.l $616000.l,a2 */

    d2w = (uint16_t)(d0w + d1w);                    /* 0x025BA6 add.w d1,d2 */
    if (rd16(m, r->a[2] + 2u + (int32_t)(int16_t)d2w) == 0u)
        goto done;                                  /* 0x025BAC beq.b $25bdc */
    d1w = (uint16_t)((d1w + 4u) & 0x00FCu);         /* 0x025BAE..0x025BB4 */
    d2w = (uint16_t)(d0w + d1w);
    if (rd16(m, r->a[2] + 2u + (int32_t)(int16_t)d2w) == 0u)
        goto done;
    d0w = (uint16_t)((d0w + 0x100u) & 0x1F00u);     /* 0x025BBE..0x025BC6 */
    d2w = (uint16_t)(d0w + d1w);
    if (rd16(m, r->a[2] + 2u + (int32_t)(int16_t)d2w) == 0u)
        goto done;
    d1w = (uint16_t)((d1w - 4u) & 0x00FCu);         /* 0x025BD0..0x025BD6 */
    d0w = (uint16_t)(d0w + d1w);
    /* 0x025BD8 tst.w $2(a2,d0.w) */
    if (rd16(m, r->a[2] + 2u + (int32_t)(int16_t)d0w) != 0u) {
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], d1w);
        r->d[2] = set_word(r->d[2], d2w);
        r->a[7] += 4u;                              /* 0x025BDC rts */
        return 1;
    }
done:
    nz = 0;
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->a[7] += 4u;                                  /* 0x025BDC rts */
    return nz;
}

/* 0x05B1AA: draw the object through the 0x47E0A entry: D5 = tile byte from
 * A4+0x7E/A4+0x7C, then the 0x4B65C scale + the 0x47E10 sprite emit. */
static int sub_5B1AA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    /* 0x05B1AA move.b $7e(a4),d0 ; 0x05B1AE moveq #$0,d1 ; 0x05B1B0 move.b $7c(a4),d1
     * 0x05B1B4 addq.b #$8,d1 ; 0x05B1B6 lsr.w #$4,d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x7Eu);
    r->d[1] = 0u;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a4 + 0x7Cu);
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((r->d[1] & 0xFFu) + 8u);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((r->d[1] & 0xFFFFu) >> 4);
    /* 0x05B1B8 move.w $5b1ea(pc,d1.w),d1 (base 0x05B1EA) ; 0x05B1BC nop */
    w = rd16(m, 0x0005B1EAu + (uint32_t)(int32_t)(int16_t)(r->d[1] & 0xFFFFu) * 2u);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | w;

    /* 0x05B1BE move.b $7e(a4),d5 ; 0x05B1C2 addq.b #$8,d5
     * 0x05B1C4 andi.w #$f0,d5 ; 0x05B1C8 lsl.w #$8,d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x7Eu);
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((r->d[5] & 0xFFu) + 8u);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | ((r->d[5] & 0xFFFFu) & 0x00F0u);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((r->d[5] & 0xFFFFu) << 8);
    /* 0x05B1CA moveq #$0,d6 ; 0x05B1CC move.b $7c(a4),d6 ; 0x05B1D0 addq.b #$8,d6
     * 0x05B1D2 lsr.w #$4,d6 ; 0x05B1D4 move.b d6,d7
     * 0x05B1D6 add.b d6,d6 ; 0x05B1D8 add.b d7,d6 ; 0x05B1DA asr.b #$2,d6
     * 0x05B1DC move.b d6,d5 */
    r->d[6] = 0u;
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | rd8(m, a4 + 0x7Cu);
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | (uint8_t)((r->d[6] & 0xFFu) + 8u);
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((r->d[6] & 0xFFFFu) >> 4);
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | (r->d[6] & 0xFFu);
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | (uint8_t)((r->d[6] & 0xFFu) + (r->d[6] & 0xFFu));
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | (uint8_t)((r->d[6] & 0xFFu) + (r->d[7] & 0xFFu));
    r->d[6] = (r->d[6] & 0xFFFFFF00u)
            | (uint8_t)((int8_t)(r->d[6] & 0xFFu) >> 2);
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (r->d[6] & 0xFFu);

    /* 0x05B1DE lea.l $170(a4),a3 ; 0x05B1E2 jsr $47e0a.l */
    r->a[3] = a4 + 0x170u;
    push_long(m, r, 0x05B1E8u);
    push_long(m, r, 0x047E10u);             /* 0x047E0A jsr $4b65c.l */
    Gl_04B65C(m, r);
    if (sub_047E10(m, r) != 0)
        return -1;
    /* 0x05B1E8 rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x05AF64: shared movement/draw tail of the 05A9xx object family (entry
 * point inside 0x05AC92): height/priority, sprite draw at 0xC24F2, out-of-world
 * test, lock-on and teardown. */
static int sub_5AF64(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    /* 0x05AF64 move.w #$34,d0 ; 0x05AF68 cmpi.l #$10000,$10(a4) ; ble.b $5af76
     * 0x05AF72 addi.w #$80,d0 ; 0x05AF76 move.w d0,$46(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x34u;
    if ((int32_t)rd32(m, a4 + 0x10u) > 0x00010000)
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((r->d[0] & 0xFFFFu) + 0x80u);
    wr16(m, a4 + 0x46u, (uint16_t)r->d[0]);

    push_long(m, r, 0x05AF80u);             /* 0x05AF7A jsr $30798.l */
    Gl_030798(m, r);
    if ((r->d[1] & 0xFFFFu) != 0u) {        /* 0x05AF80 tst.w d1 ; beq.b $5af9e */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | ((r->d[0] & 0xFFFFu) & 0x3FFFu);
        w = (uint16_t)(rd16(m, a4 + 0x36u) - (r->d[0] & 0xFFFFu));
        wr16(m, a4 + 0x36u, w);
        if ((int16_t)w < 0)                 /* 0x05AF8E bmi.w $5b06a */
            return -1;                      /* teardown (0x308B8/0x3B150) not modelled */
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0)   /* 0x05AF92 tst.w $3a(a4) ; bpl */
            wr16(m, a4 + 0x3Au, 1u);            /* 0x05AF98 move.w #$1,$3a(a4) */
    }

    /* 0x05AF9E lea.l $c24f2.l,a0 ; 0x05AFA4 move.w $46(a4),d3
     * 0x05AFA8 movem.l $8(a4),d0-d2 ; 0x05AFAE..0x05AFC4 D4/D5 */
    r->a[0] = 0x000C24F2u;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);
    r->d[0] = rd32(m, a4 + 8u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[4] = 0u;
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x7Cu);
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)((r->d[4] & 0xFFu) + 8u);
    r->d[4] = (r->d[4] & 0xFFFF0000u) | ((r->d[4] & 0xFFFFu) & 0x00F0u);
    r->d[5] = 0u;
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x7Eu);
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((r->d[5] & 0xFFu) + 8u);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((r->d[5] & 0xFFFFu) >> 4);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((r->d[5] & 0xFFFFu) + (r->d[4] & 0xFFFFu));
    push_long(m, r, 0x05AFCCu);             /* 0x05AFC6 jsr $2b310.l */
    Gl_02B310(m, r);

    /* 0x05AFCC move.w $46(a4),d3 ; 0x05AFD0 tst.w $3a(a4) ; bmi.b $5afde
     * 0x05AFD6 subq.w #$1,$3a(a4) ; bmi ; 0x05AFDC moveq #$2,d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);
    if ((int16_t)rd16(m, a4 + 0x3Au) >= 0) {
        w = (uint16_t)(rd16(m, a4 + 0x3Au) - 1u);
        wr16(m, a4 + 0x3Au, w);
        if ((int16_t)w >= 0)
            r->d[3] = 2u;
    }
    /* 0x05AFDE lea.l $c24f2.l,a0 ; 0x05AFE4 movem.l $8(a4),d0-d2
     * 0x05AFEA..0x05B000 D4/D5 */
    r->a[0] = 0x000C24F2u;
    r->d[0] = rd32(m, a4 + 8u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[4] = 0u;
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x7Cu);
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)((r->d[4] & 0xFFu) + 8u);
    r->d[4] = (r->d[4] & 0xFFFF0000u) | ((r->d[4] & 0xFFFFu) & 0x00F0u);
    r->d[5] = 0u;
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x7Eu);
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((r->d[5] & 0xFFu) + 8u);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((r->d[5] & 0xFFFFu) >> 4);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((r->d[5] & 0xFFFFu) + (r->d[4] & 0xFFFFu));
    push_long(m, r, 0x05B008u);             /* 0x05B002 jsr $29bd8.l */
    Gl_029BD8(m, r);

    /* 0x05B008 move.w d0,$24(a4) ; 0x05B00C move.w d1,$26(a4) ; 0x05B010 move.w d4,$44(a4) */
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    wr16(m, a4 + 0x44u, (uint16_t)r->d[4]);
    /* 0x05B014 move.l $8(a4),d0 ; 0x05B018 move.l $c(a4),d1 ; 0x05B01C jsr $5b18a(pc) */
    r->d[0] = rd32(m, a4 + 8u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    push_long(m, r, 0x05B020u);
    Gl_05B18A(m, r);
    if ((r->d[0] & 0xFFFFu) != 0u) {        /* 0x05B020 bne.w $5b082 */
        push_long(m, r, 0x05B088u);         /* 0x05B082 jsr $30880.l */
        sub_030880(m, r);
        wr16(m, a4, 0u);                    /* 0x05B088 clr.w (a4) */
        r->a[7] += 4u;                      /* 0x05B08A rts */
        return 0;
    }

    /* 0x05B024 cmpi.l #$10000,$10(a4) ; ble.b $5b03e */
    if ((int32_t)rd32(m, a4 + 0x10u) > 0x00010000) {
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x24u);
        r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x26u);
        push_long(m, r, 0x05B03Cu);         /* 0x05B036 jsr $25b6a.l */
        if (sub_025B6A_bne(m, r) != 0) {    /* 0x05B03C bne.b $5b068 */
            r->a[7] += 4u;
            return 0;
        }
    }

    /* 0x05B03E move.w $24(a4),d0 ; 0x05B042 move.w $26(a4),d1
     * 0x05B046 move.w #$4,d2 ; 0x05B04A move.w $44(a4),d4 ; 0x05B04E jsr $3058a.l */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x24u);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x26u);
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 4u;
    r->d[4] = (r->d[4] & 0xFFFF0000u) | rd16(m, a4 + 0x44u);
    push_long(m, r, 0x05B054u);
    Gl_03058A(m, r);
    /* 0x05B054 move.l $3c(a4),d0 ; 0x05B058 andi.l #$ff00ff00,d0 ; 0x05B05E tst.l d0 */
    r->d[0] = rd32(m, a4 + 0x3Cu) & 0xFF00FF00u;
    if (r->d[0] != 0u)
        wr16(m, a4 + 0x78u, 1u);            /* 0x05B062 move.w #$1,$78(a4) */
    r->a[7] += 4u;                          /* 0x05B068 rts */
    return 0;
}
/* 0x05AA3A: state 2 — the object drifts on its own: steer A4+0x74/A4+0x20,
 * integrate the angle A4+0x7E into the velocity words and the position, draw
 * with 0x5B1AA, wind the angle by 0x180 and continue in 0x5AF64. */
static int sub_05AA3A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint8_t b = rd8(m, a4 + 0x7Cu);

    /* 0x05AA3A move.b $7c(a4),d0 ; 0x05AA3E cmp2.b $5aad2(pc),d0 ; bcc.w $5aad6 */
    if (b < 0x04u || b > 0x92u) {
        wr16(m, a4 + 0x7Cu, 0x4000u);       /* 0x05AAD6 move.w #$4000,$7c(a4) */
        wr32(m, a4 + 4u, 0x0005AAE4u);      /* 0x05AADC move.l #$5aae4,$4(a4) */
        return sub_05AAE4(m, r);
    }

    /* 0x05AA48 move.b $7c(a4),d4 ; 0x05AA4C move.b d4,d0 ; 0x05AA4E jsr $9e5e.l */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | b;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    push_long(m, r, 0x05AA54u);
    sub_009E5E(m, r);
    /* 0x05AA54 asr.l #$6,d0 ; 0x05AA56 muls.w #$3,d0 ; 0x05AA5A sub.l $74(a4),d0
     * 0x05AA5E asr.l #$3,d0 ; 0x05AA60 add.l d0,$74(a4) */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);
    r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu) * 3);
    r->d[0] -= rd32(m, a4 + 0x74u);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 3);
    wr32(m, a4 + 0x74u, rd32(m, a4 + 0x74u) + r->d[0]);
    /* 0x05AA64 move.b d4,d0 ; 0x05AA66 jsr $9e4e.l ; 0x05AA6C neg.l d0
     * 0x05AA6E asr.l #$6 ; 0x05AA70 muls.w #$3 ; 0x05AA74 sub.l $20(a4),d0
     * 0x05AA78 asr.l #$2 ; 0x05AA7A add.l d0,$20(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[4] & 0xFFu);
    push_long(m, r, 0x05AA6Cu);
    sub_009E4E(m, r);
    r->d[0] = 0u - r->d[0];
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);
    r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu) * 3);
    r->d[0] -= rd32(m, a4 + 0x20u);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 2);
    wr32(m, a4 + 0x20u, rd32(m, a4 + 0x20u) + r->d[0]);

    /* 0x05AA7E move.b $7e(a4),d4 ; 0x05AA82 move.b d4,d0 ; 0x05AA84 jsr $9e5e.l
     * 0x05AA8A asr.l #$6 ; 0x05AA8C muls.w $76(a4),d0 ; 0x05AA90 asr.l #$8
     * 0x05AA92 move.l d0,$18(a4) */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x7Eu);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[4] & 0xFFu);
    push_long(m, r, 0x05AA8Au);
    sub_009E5E(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);
    r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu)
                         * (int32_t)(int16_t)rd16(m, a4 + 0x76u));
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);
    wr32(m, a4 + 0x18u, r->d[0]);
    /* 0x05AA96 move.b d4,d0 ; 0x05AA98 jsr $9e4e.l ; 0x05AA9E asr.l #$6
     * 0x05AAA0 muls.w $76(a4),d0 ; 0x05AAA4 asr.l #$8 ; 0x05AAA6 move.l d0,$1c(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[4] & 0xFFu);
    push_long(m, r, 0x05AA9Eu);
    sub_009E4E(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);
    r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu)
                         * (int32_t)(int16_t)rd16(m, a4 + 0x76u));
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);
    wr32(m, a4 + 0x1Cu, r->d[0]);

    /* 0x05AAAA move.l $18(a4),d0 ; 0x05AAAE add.l d0,$8(a4)
     * 0x05AAB2 move.l $1c(a4),d0 ; 0x05AAB6 add.l -$294c(a5),d0 ; 0x05AABA add.l d0,$c(a4)
     * 0x05AABE move.l $20(a4),d0 ; 0x05AAC2 add.l d0,$10(a4) */
    r->d[0] = rd32(m, a4 + 0x18u);
    wr32(m, a4 + 8u, rd32(m, a4 + 8u) + r->d[0]);
    r->d[0] = rd32(m, a4 + 0x1Cu) + rd32(m, a5 - 0x294Cu);
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]);
    r->d[0] = rd32(m, a4 + 0x20u);
    wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + r->d[0]);

    /* 0x05AAC6 jsr $5b1aa(pc) ; 0x05AACA addi.w #$180,$7c(a4) */
    push_long(m, r, 0x05AACAu);
    if (sub_5B1AA(m, r) != 0)
        return -1;
    wr16(m, a4 + 0x7Cu, (uint16_t)(rd16(m, a4 + 0x7Cu) + 0x0180u));
    /* 0x05AAD0 bra.w $5af64 */
    return sub_5AF64(m, r);
}

/* 0x05AAE4: state 3 — approach the player's angle A4+0x41+0x80, then hand
 * over to the state-4 tick (0x05ABA0) once the two angles meet. */
static int sub_05AAE4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint8_t b;

    /* 0x05AAE4 move.w $7e(a4),$38(a4) */
    wr16(m, a4 + 0x38u, rd16(m, a4 + 0x7Eu));
    /* 0x05AAEA move.b $41(a4),d0 ; 0x05AAEE addi.b #$80,d0 ; 0x05AAF2 cmp.b $7e(a4),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, a4 + 0x41u) + 0x80u);
    if ((uint8_t)r->d[0] == rd8(m, a4 + 0x7Eu))      /* 0x05AAF6 beq.w $5ab86 */
        goto meet;

    /* 0x05AAFA move.b $7c(a4),d4 ; 0x05AAFE move.b d4,d0 ; 0x05AB00 jsr $9e5e.l */
    b = rd8(m, a4 + 0x7Cu);
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | b;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    push_long(m, r, 0x05AB06u);
    sub_009E5E(m, r);
    /* 0x05AB06 asr.l #$6 ; 0x05AB08 muls.w #$3 ; 0x05AB0C sub.l $74(a4),d0
     * 0x05AB10 asr.l #$4 ; 0x05AB12 add.l d0,$74(a4) */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);
    r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu) * 3);
    r->d[0] -= rd32(m, a4 + 0x74u);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);
    wr32(m, a4 + 0x74u, rd32(m, a4 + 0x74u) + r->d[0]);
    /* 0x05AB16 move.b d4,d0 ; 0x05AB18 jsr $9e4e.l ; 0x05AB1E neg.l d0
     * 0x05AB20 asr.l #$6 ; 0x05AB22 muls.w #$3 ; 0x05AB26 sub.l $20(a4),d0
     * 0x05AB2A asr.l #$4 ; 0x05AB2C add.l d0,$20(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[4] & 0xFFu);
    push_long(m, r, 0x05AB1Eu);
    sub_009E4E(m, r);
    r->d[0] = 0u - r->d[0];
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);
    r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu) * 3);
    r->d[0] -= rd32(m, a4 + 0x20u);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);
    wr32(m, a4 + 0x20u, rd32(m, a4 + 0x20u) + r->d[0]);

    /* 0x05AB30 move.b $7e(a4),d4 ; 0x05AB34 move.b d4,d0 ; 0x05AB36 jsr $9e5e.l
     * 0x05AB3C asr.l #$6 ; 0x05AB3E muls.w $76(a4),d0 ; 0x05AB42 asr.l #$8
     * 0x05AB44 move.l d0,$18(a4) */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x7Eu);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[4] & 0xFFu);
    push_long(m, r, 0x05AB3Cu);
    sub_009E5E(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);
    r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu)
                         * (int32_t)(int16_t)rd16(m, a4 + 0x76u));
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);
    wr32(m, a4 + 0x18u, r->d[0]);
    /* 0x05AB48 move.b d4,d0 ; 0x05AB4A jsr $9e4e.l ; 0x05AB50 asr.l #$6
     * 0x05AB52 muls.w $76(a4),d0 ; 0x05AB56 asr.l #$8 ; 0x05AB58 move.l d0,$1c(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[4] & 0xFFu);
    push_long(m, r, 0x05AB50u);
    sub_009E4E(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);
    r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu)
                         * (int32_t)(int16_t)rd16(m, a4 + 0x76u));
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);
    wr32(m, a4 + 0x1Cu, r->d[0]);

    /* 0x05AB5C..0x05AB74 position integration */
    r->d[0] = rd32(m, a4 + 0x18u);
    wr32(m, a4 + 8u, rd32(m, a4 + 8u) + r->d[0]);
    r->d[0] = rd32(m, a4 + 0x1Cu) + rd32(m, a5 - 0x294Cu);
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]);
    r->d[0] = rd32(m, a4 + 0x20u);
    wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + r->d[0]);

    /* 0x05AB78 jsr $5b1aa(pc) ; 0x05AB7C addi.w #$400,$7e(a4) */
    push_long(m, r, 0x05AB7Cu);
    if (sub_5B1AA(m, r) != 0)
        return -1;
    wr16(m, a4 + 0x7Eu, (uint16_t)(rd16(m, a4 + 0x7Eu) + 0x0400u));
    /* 0x05AB82 bra.w $5af64 */
    return sub_5AF64(m, r);

meet:
    /* 0x05AB86 move.b $41(a4),d0 ; 0x05AB8A addi.b #$80,d0 ; 0x05AB8E move.b d0,$38(a4)
     * 0x05AB92 move.b #$0,$39(a4) ; 0x05AB98 move.l #$5aba0,$4(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, a4 + 0x41u) + 0x80u);
    wr8(m, a4 + 0x38u, (uint8_t)r->d[0]);
    wr8(m, a4 + 0x39u, 0u);
    wr32(m, a4 + 4u, 0x0005ABA0u);
    return sub_05ABA0(m, r);
}

/* 0x05ABA0: state 4 — final dive: while the height is above 0x3700 keep
 * drifting and drawing; below it clamp the height to 0x3447, set the fall
 * vector from the player angle and hand over to 0x05AC92. */
static int sub_05ABA0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint8_t b;

    /* 0x05ABA0 cmpi.l #$3700,$10(a4) ; ble.w $5ac3e */
    if ((int32_t)rd32(m, a4 + 0x10u) <= 0x00003700)
        goto land;

    /* 0x05ABAC move.b $7c(a4),d4 ; 0x05ABB0 move.b d4,d0 ; 0x05ABB2 jsr $9e5e.l */
    b = rd8(m, a4 + 0x7Cu);
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | b;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    push_long(m, r, 0x05ABB8u);
    sub_009E5E(m, r);
    /* 0x05ABB8 asr.l #$6 ; 0x05ABBA muls.w #$3 ; 0x05ABBE sub.l $74(a4),d0
     * 0x05ABC2 asr.l #$4 ; 0x05ABC4 add.l d0,$74(a4) */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);
    r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu) * 3);
    r->d[0] -= rd32(m, a4 + 0x74u);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);
    wr32(m, a4 + 0x74u, rd32(m, a4 + 0x74u) + r->d[0]);
    /* 0x05ABC8 move.b d4,d0 ; 0x05ABCA jsr $9e4e.l ; 0x05ABD0 neg.l d0
     * 0x05ABD2 asr.l #$6 ; 0x05ABD4 muls.w #$3 ; 0x05ABD8 sub.l $20(a4),d0
     * 0x05ABDC asr.l #$4 ; 0x05ABDE add.l d0,$20(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[4] & 0xFFu);
    push_long(m, r, 0x05ABD0u);
    sub_009E4E(m, r);
    r->d[0] = 0u - r->d[0];
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);
    r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu) * 3);
    r->d[0] -= rd32(m, a4 + 0x20u);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);
    wr32(m, a4 + 0x20u, rd32(m, a4 + 0x20u) + r->d[0]);

    /* 0x05ABE2 move.b $7e(a4),d4 ; 0x05ABE6 move.b d4,d0 ; 0x05ABE8 jsr $9e5e.l
     * 0x05ABEE asr.l #$6 ; 0x05ABF0 muls.w $76(a4),d0 ; 0x05ABF4 asr.l #$8
     * 0x05ABF6 move.l d0,$18(a4) */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x7Eu);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[4] & 0xFFu);
    push_long(m, r, 0x05ABEEu);
    sub_009E5E(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);
    r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu)
                         * (int32_t)(int16_t)rd16(m, a4 + 0x76u));
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);
    wr32(m, a4 + 0x18u, r->d[0]);
    /* 0x05ABFA move.b d4,d0 ; 0x05ABFC jsr $9e4e.l ; 0x05AC02 asr.l #$6
     * 0x05AC04 muls.w $76(a4),d0 ; 0x05AC08 asr.l #$8 ; 0x05AC0A move.l d0,$1c(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[4] & 0xFFu);
    push_long(m, r, 0x05AC02u);
    sub_009E4E(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);
    r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu)
                         * (int32_t)(int16_t)rd16(m, a4 + 0x76u));
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);
    wr32(m, a4 + 0x1Cu, r->d[0]);

    /* 0x05AC0E..0x05AC26 position integration */
    r->d[0] = rd32(m, a4 + 0x18u);
    wr32(m, a4 + 8u, rd32(m, a4 + 8u) + r->d[0]);
    r->d[0] = rd32(m, a4 + 0x1Cu) + rd32(m, a5 - 0x294Cu);
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]);
    r->d[0] = rd32(m, a4 + 0x20u);
    wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + r->d[0]);

    /* 0x05AC2A jsr $5b1aa(pc) ; 0x05AC2E tst.b $7c(a4) ; 0x05AC32 bpl.w $5af64 */
    push_long(m, r, 0x05AC2Eu);
    if (sub_5B1AA(m, r) != 0)
        return -1;
    if ((rd8(m, a4 + 0x7Cu) & 0x80u) == 0u)
        return sub_5AF64(m, r);
    wr16(m, a4 + 0x7Cu, 0u);                /* 0x05AC36 clr.w $7c(a4) */
    /* 0x05AC3A bra.w $5af64 */
    return sub_5AF64(m, r);

land:
    /* 0x05AC3E move.l #$3447,$10(a4) ; 0x05AC46 clr.w $68(a4)
     * 0x05AC4A move.w #$ff00,d0 ; 0x05AC4E move.b #$60,d1 */
    wr32(m, a4 + 0x10u, 0x00003447u);
    wr16(m, a4 + 0x68u, 0u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFF00u;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x60u;
    /* 0x05AC52 tst.b $41(a4) ; bgt.b $5ac82 */
    b = rd8(m, a4 + 0x41u);
    if ((int8_t)b > 0)
        goto land_tail;
    /* 0x05AC58 cmpi.b #$e0,$41(a4) ; bge.b $5ac6e */
    if ((int8_t)b >= (int8_t)0xE0)
        goto land_vec;
    /* 0x05AC60 cmpi.b #$a0,$41(a4) ; bhi.b $5ac82 */
    if (b > 0xA0u)
        goto land_tail;
    /* 0x05AC68 neg.w d0 ; 0x05AC6A move.b #$20,d1 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0u - (r->d[0] & 0xFFFFu));
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x20u;
land_vec:
    /* 0x05AC6E move.w d0,$68(a4) ; 0x05AC72 move.b d1,$6c(a4)
     * 0x05AC76 move.b d1,$6d(a4) ; 0x05AC7A subq.b #$2,$6c(a4)
     * 0x05AC7E addq.b #$2,$6d(a4) */
    wr16(m, a4 + 0x68u, (uint16_t)r->d[0]);
    wr8(m, a4 + 0x6Cu, (uint8_t)r->d[1]);
    wr8(m, a4 + 0x6Du, (uint8_t)r->d[1]);
    wr8(m, a4 + 0x6Cu, (uint8_t)(rd8(m, a4 + 0x6Cu) - 2u));
    wr8(m, a4 + 0x6Du, (uint8_t)(rd8(m, a4 + 0x6Du) + 2u));
land_tail:
    /* 0x05AC82 move.l -$294c(a5),d0 ; 0x05AC86 add.l d0,$1c(a4)
     * 0x05AC8A move.l #$5ac92,$4(a4) */
    r->d[0] = rd32(m, a5 - 0x294Cu);
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + r->d[0]);
    wr32(m, a4 + 4u, 0x0005AC92u);
    /* 0x05AC92: a separate function, not translated yet */
    return -1;
}

/* 0x05A9C6: state 1 — the object sinks: steer A4+0x18/A4+0x1C and drift while
 * A4+0x7A counts down; when it hits 0 arm the animation (0x47DEA, set 5/6)
 * and fall into state 2 (0x05AA3A). */
static int sub_05A9C6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];

    if (rd8(m, a4 + 0x7Au) != 0u) {         /* 0x05A9C6 tst.b $7a(a4) ; beq.b $5aa1c */
        /* 0x05A9CC move.b $7e(a4),d4 ; 0x05A9D0 move.b d4,d0 ; 0x05A9D2 jsr $9e5e.l */
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x7Eu);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[4] & 0xFFu);
        push_long(m, r, 0x05A9D8u);
        sub_009E5E(m, r);
        /* 0x05A9D8 asr.l #$6 ; 0x05A9DA muls.w #$3 ; 0x05A9DE sub.l $18(a4),d0
         * 0x05A9E2 asr.l #$4 ; 0x05A9E4 add.l d0,$18(a4) */
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);
        r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu) * 3);
        r->d[0] -= rd32(m, a4 + 0x18u);
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);
        wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + r->d[0]);
        /* 0x05A9E8 move.b d4,d0 ; 0x05A9EA jsr $9e4e.l ; 0x05A9F0 asr.l #$6
         * 0x05A9F2 muls.w #$3 ; 0x05A9F6 sub.l $1c(a4),d0 ; 0x05A9FA asr.l #$4
         * 0x05A9FC add.l d0,$1c(a4) */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[4] & 0xFFu);
        push_long(m, r, 0x05A9F0u);
        sub_009E4E(m, r);
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);
        r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu) * 3);
        r->d[0] -= rd32(m, a4 + 0x1Cu);
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);
        wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + r->d[0]);
        /* 0x05AA00 move.l $18(a4),d0 ; 0x05AA04 add.l d0,$8(a4)
         * 0x05AA08 move.l $1c(a4),d0 ; 0x05AA0C add.l -$294c(a5),d0 ; 0x05AA10 add.l d0,$c(a4)
         * 0x05AA14 subq.b #$1,$7a(a4) */
        r->d[0] = rd32(m, a4 + 0x18u);
        wr32(m, a4 + 8u, rd32(m, a4 + 8u) + r->d[0]);
        r->d[0] = rd32(m, a4 + 0x1Cu) + rd32(m, a5 - 0x294Cu);
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]);
        wr8(m, a4 + 0x7Au, (uint8_t)(rd8(m, a4 + 0x7Au) - 1u));
        /* 0x05AA18 bra.w $5af64 */
        return sub_5AF64(m, r);
    }

    /* 0x05AA1C moveq #$5,d0 ; 0x05AA1E moveq #$6,d1 ; 0x05AA20 lea.l $170(a4),a3 */
    r->d[0] = 5u;
    r->d[1] = 6u;
    r->a[3] = a4 + 0x170u;
    push_long(m, r, 0x05AA2Au);             /* 0x05AA24 jsr $47dea.l */
    if (sub_047DEA(m, r) != 0)
        return -1;
    /* 0x05AA2A move.l #$300,$74(a4) ; 0x05AA32 move.l #$5aa3a,$4(a4) */
    wr32(m, a4 + 0x74u, 0x00000300u);
    wr32(m, a4 + 4u, 0x0005AA3Au);
    /* falls through into 0x05AA3A */
    return sub_05AA3A(m, r);
}

int Gl_05A938(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1;

    /* 0x05A938 move.w #$34,d0 ; 0x05A93C cmpi.l #$10000,$10(a4) ; ble.b $5a94a
     * 0x05A946 addi.w #$80,d0 ; 0x05A94A move.w d0,$46(a4) */
    d0 = 0x34u;
    if ((int32_t)rd32(m, a4 + 0x10u) > 0x00010000)
        d0 = (uint16_t)(d0 + 0x80u);
    wr16(m, a4 + 0x46u, (uint16_t)d0);

    /* 0x05A94E move.l #$1000,d0 ; 0x05A954/0x05A958 $28(a4)/$2c(a4) */
    wr32(m, a4 + 0x28u, 0x00001000u);
    wr32(m, a4 + 0x2Cu, 0x00001000u);
    wr16(m, a4 + 0x36u, 0x002Fu);           /* 0x05A95C move.w #$2f,$36(a4) */
    /* 0x05A962 moveq #$0,d0 ; 0x05A964 move.w d0,$7c(a4) */
    r->d[0] = 0u;
    wr16(m, a4 + 0x7Cu, 0u);
    /* 0x05A968 move.b $41(a4),d0 ; 0x05A96C lsl.w #$8,d0
     * 0x05A96E move.w d0,$7e(a4) ; 0x05A972 move.w d0,$38(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x41u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((r->d[0] & 0xFFFFu) << 8);
    wr16(m, a4 + 0x7Eu, (uint16_t)r->d[0]);
    wr16(m, a4 + 0x38u, (uint16_t)r->d[0]);
    wr16(m, a4 + 0x80u, 0u);                /* 0x05A976 clr.w $80(a4) */

    /* 0x05A97A move.l $10(a4),d0 ; 0x05A97E asr.l #$8 ; 0x05A980 addi.l #$100
     * 0x05A986 move.l d0,d1 */
    d0 = (uint32_t)((int32_t)rd32(m, a4 + 0x10u) >> 8) + 0x00000100u;
    d1 = d0;
    /* 0x05A988 muls.w #$b8,d0 ; 0x05A98C asr.l #$8 ; 0x05A98E addi.l #$10
     * 0x05A994 lsl.l #$8 ; 0x05A996 move.l d0,$60(a4) */
    d0 = (uint32_t)(((int32_t)(int16_t)(d0 & 0xFFFFu) * 0xB8) >> 8) + 0x10u;
    d0 <<= 8;
    wr32(m, a4 + 0x60u, d0);
    /* 0x05A99A muls.w #$a0,d1 ; 0x05A99E asr.l #$8 ; 0x05A9A0 addi.l #$18
     * 0x05A9A6 lsl.l #$8 ; 0x05A9A8 move.l d1,$64(a4) */
    d1 = (uint32_t)(((int32_t)(int16_t)(d1 & 0xFFFFu) * 0xA0) >> 8) + 0x18u;
    d1 <<= 8;
    wr32(m, a4 + 0x64u, d1);

    wr32(m, a4 + 0x18u, 0u);                /* 0x05A9AC clr.l $18(a4) */
    wr32(m, a4 + 0x1Cu, 0u);                /* 0x05A9B0 clr.l $1c(a4) */
    wr32(m, a4 + 0x20u, 0u);                /* 0x05A9B4 clr.l $20(a4) */
    wr8(m, a4 + 0x7Au, rd8(m, a4 + 0x42u)); /* 0x05A9B8 move.b $42(a4),$7a(a4) */
    wr32(m, a4 + 4u, 0x0005A9C6u);          /* 0x05A9BE move.l #$5a9c6,$4(a4) */
    /* falls through into 0x05A9C6 */
    return sub_05A9C6(m, r);
}
