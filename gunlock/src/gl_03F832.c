/* ROM 0x03F832: per-frame velocity integrator for a launched object - consumes
 * $60(A4) frames of life, accelerates $C(A4) by the 1.375-scaled delta of
 * -$2964(A5), picks a 16-way sin/cos phase from $60/$66(A4) and $7F08(A5),
 * stores $18/$1C/$94(A4) and spawns one type-4 slot per frame via 0x03A3B8. */
#include "gl_auto.h"

/* ROM 0x009E4E: D0 = (int16)sin_table[D0 & 0xFF] (table at 0x9EF6), A0 = table. */
static int sGl_009E4E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x00009EF6u;

    /* 0x009E4E lea.l $9ef6(pc),a0 ; 0x009E52 andi.w #$ff,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              (uint32_t)(uint16_t)((uint16_t)r->d[0] & 0x00FFu);
    /* 0x009E56 move.w (a0,d0.w*2),d0 ; 0x009E5A ext.l d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)
              rd16(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0] * 2u);
    r->a[0] = a0;
    r->a[7] += 4u;                             /* 0x009E5C rts */
    return 0;
}

/* ROM 0x009E5E: D0 = (int16)table[D0 & 0xFF] (table at 0x9F76, 128-shifted sin
 * = cosine), A0 = table. */
static int sGl_009E5E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x00009F76u;

    /* 0x009E5E lea.l $9f76(pc),a0 ; 0x009E62 andi.w #$ff,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              (uint32_t)(uint16_t)((uint16_t)r->d[0] & 0x00FFu);
    /* 0x009E66 move.w (a0,d0.w*2),d0 ; 0x009E6A ext.l d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)
              rd16(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0] * 2u);
    r->a[0] = a0;
    r->a[7] += 4u;                             /* 0x009E6C rts */
    return 0;
}

/* ROM 0x03A3B8: allocate a 0x180-byte slot from 0x414208/0x418A08 (alternating
 * per call via $6209(A5)) and initialise it from D0-D4; returns the slot in A1
 * (0 if the pool is full). */
static int sGl_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1;
    uint16_t d3w, d7w;
    uint8_t tog;

    push_long(m, r, r->d[7]);                  /* 0x03A3B8 move.l d7,-(a7) */
    tog = (uint8_t)~rd8(m, r->a[5] + 0x6209u); /* 0x03A3BA not.b $6209(a5) */
    wr8(m, r->a[5] + 0x6209u, tog);
    /* 0x03A3BE bmi.b $3a3de */
    d7w = 0x002Fu;
    if ((tog & 0x80u) == 0u) {
        /* 0x03A3C0 lea.l $414208.l,a1 ; move.w #$2f,d7 */
        a1 = 0x00414208u;
        for (;;) {
            /* 0x03A3CA tst.w (a1) ; beq.b $3a3fc */
            if (rd16(m, a1) == 0u) {
                break;
            }
            /* 0x03A3CE lea.l $180(a1),a1 ; dbra d7,$3a3ca */
            a1 += 0x180u;
            d7w = (uint16_t)(d7w - 1u);
            if (d7w == 0xFFFFu) {
                /* 0x03A3D6 move.l (a7)+,d7 ; suba.l a1,a1 ; tst.l a1 ; rts */
                r->d[7] = rd32(m, r->a[7]);
                r->a[1] = 0u;
                r->a[7] += 8u;
                return 0;
            }
        }
    } else {
        /* 0x03A3DE lea.l $418a08.l,a1 ; move.w #$2f,d7 */
        a1 = 0x00418A08u;
        for (;;) {
            /* 0x03A3E8 lea.l -$180(a1),a1 ; tst.w (a1) ; beq.b $3a3fc */
            a1 -= 0x180u;
            if (rd16(m, a1) == 0u) {
                break;
            }
            /* 0x03A3F0 dbra d7,$3a3e8 */
            d7w = (uint16_t)(d7w - 1u);
            if (d7w == 0xFFFFu) {
                /* 0x03A3F4 move.l (a7)+,d7 ; suba.l a1,a1 ; tst.l a1 ; rts */
                r->d[7] = rd32(m, r->a[7]);
                r->a[1] = 0u;
                r->a[7] += 8u;
                return 0;
            }
        }
    }

    /* 0x03A3FC move.w d3,(a1) ; move.l $3904c(pc,d3.w*4),$4(a1) */
    d3w = (uint16_t)r->d[3];
    wr16(m, a1, d3w);
    wr32(m, a1 + 4u, rd32(m, 0x0003904Cu + (uint32_t)(int32_t)(int16_t)d3w * 4u));
    /* 0x03A406 movem.l d0-d2,$8(a1) */
    wr32(m, a1 + 0x08u, r->d[0]);
    wr32(m, a1 + 0x0Cu, r->d[1]);
    wr32(m, a1 + 0x10u, r->d[2]);
    /* 0x03A40C move.l d4,$40(a1) ; clr.l $3c(a1) ; clr.w $34(a1) ; clr.w $3a(a1) */
    wr32(m, a1 + 0x40u, r->d[4]);
    wr32(m, a1 + 0x3Cu, 0u);
    wr16(m, a1 + 0x34u, 0u);
    wr16(m, a1 + 0x3Au, 0u);
    /* 0x03A41C move.w #$7ff,$24(a1) ; move.w #$7ff,$26(a1) */
    wr16(m, a1 + 0x24u, 0x07FFu);
    wr16(m, a1 + 0x26u, 0x07FFu);
    /* 0x03A428 move.l (a7)+,d7 ; tst.l a1 ; rts */
    r->d[7] = rd32(m, r->a[7]);
    r->a[1] = a1;
    r->a[7] += 8u;
    return 0;
}

int Gl_03F832(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t w;

    /* 0x03F832 subq.w #$1,$60(a4) ; bpl.b $3f83c */
    w = (uint16_t)(rd16(m, a4 + 0x60u) - 1u);
    wr16(m, a4 + 0x60u, w);
    if ((int16_t)w < 0) {
        /* 0x03F838 clr.w (a4) ; rts */
        wr16(m, a4, 0u);
        r->a[7] += 4u;
        return 0;
    }
    /* 0x03F83C move.l -$2964(a5),d0 ; move.l d0,d1 */
    r->d[0] = rd32(m, a5 - 0x2964u);
    r->d[1] = r->d[0];
    /* 0x03F842 sub.l $ac(a4),d0 ; move.l d0,d2 */
    r->d[0] -= rd32(m, a4 + 0xACu);
    r->d[2] = r->d[0];
    /* 0x03F848 asr.l #$2,d2 ; move.l d2,d3 ; asr.l #$1,d3 ; add.l d3,d2 */
    r->d[2] = (uint32_t)((int32_t)r->d[2] >> 2);
    r->d[3] = r->d[2];
    r->d[3] = (uint32_t)((int32_t)r->d[3] >> 1);
    r->d[2] += r->d[3];
    /* 0x03F850 add.l d2,d0 ; 0x03F852 sub.l d0,$c(a4) */
    r->d[0] += r->d[2];
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) - r->d[0]);
    /* 0x03F856 move.l d1,$ac(a4) */
    wr32(m, a4 + 0xACu, r->d[1]);
    /* 0x03F85A move.w -$7f08(a5),d1 ; add.w $60(a4),d1 ; andi.w #$7,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint32_t)rd16(m, a5 - 0x7F08u);
    r->d[1] = (r->d[1] & 0xFFFF0000u) |
              (uint32_t)(uint16_t)((uint16_t)r->d[1] + rd16(m, a4 + 0x60u));
    r->d[1] = (r->d[1] & 0xFFFF0000u) |
              (uint32_t)(uint16_t)((uint16_t)r->d[1] & 0x0007u);
    /* 0x03F866 move.w $66(a4),d2 ; asl.w #$3,d2 ; add.w d2,d1 ; andi.w #$f,d1 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint32_t)rd16(m, a4 + 0x66u);
    r->d[2] = (r->d[2] & 0xFFFF0000u) |
              (uint32_t)(uint16_t)((uint16_t)r->d[2] << 3);
    r->d[1] = (r->d[1] & 0xFFFF0000u) |
              (uint32_t)(uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[2]);
    r->d[1] = (r->d[1] & 0xFFFF0000u) |
              (uint32_t)(uint16_t)((uint16_t)r->d[1] & 0x000Fu);
    /* 0x03F872 move.w $3f7b6(pc,d1.w*2),d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) |
              (uint32_t)rd16(m, 0x0003F7B6u +
                             (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1] * 2u);
    /* 0x03F878 move.w d1,d0 ; 0x03F87A jsr $9e5e.l */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu);
    push_long(m, r, 0x0003F880u);
    sGl_009E5E(m, r);
    /* 0x03F880 asr.l #$7,d0 ; move.l d0,d2 ; asr.l #$1,d2 ; add.l d2,d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 7);
    r->d[2] = r->d[0];
    r->d[2] = (uint32_t)((int32_t)r->d[2] >> 1);
    r->d[0] += r->d[2];
    /* 0x03F888 move.l d0,$18(a4) ; 0x03F88C clr.l $70(a4) */
    wr32(m, a4 + 0x18u, r->d[0]);
    wr32(m, a4 + 0x70u, 0u);
    /* 0x03F890 move.w d1,d0 ; 0x03F892 jsr $9e4e.l */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu);
    push_long(m, r, 0x0003F898u);
    sGl_009E4E(m, r);
    /* 0x03F898 asr.l #$5,d0 ; move.l d0,d1 ; asr.l #$1,d1 ; add.l d1,d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5);
    r->d[1] = r->d[0];
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 1);
    r->d[0] += r->d[1];
    /* 0x03F8A0 move.l d0,$94(a4) ; 0x03F8A4 move.l d0,$1c(a4) */
    wr32(m, a4 + 0x94u, r->d[0]);
    wr32(m, a4 + 0x1Cu, r->d[0]);
    /* 0x03F8A8 move.l $70(a4),d0 ; move.l $c(a4),d1 ; move.l #$10000,d2 ;
     * moveq #$4,d3 ; moveq #$0,d4 */
    r->d[0] = rd32(m, a4 + 0x70u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = 0x00010000u;
    r->d[3] = 0x00000004u;
    r->d[4] = 0u;
    /* 0x03F8BA jsr $3a3b8.l */
    push_long(m, r, 0x0003F8C0u);
    sGl_03A3B8(m, r);
    /* 0x03F8C0 beq.b $3f90a */
    if (r->a[1] != 0u) {
        /* 0x03F8C2 clr.w $40(a1) */
        wr16(m, r->a[1] + 0x40u, 0u);
        /* 0x03F8C6 tst.w $60(a4) ; bne.b $3f8d2 */
        if (rd16(m, a4 + 0x60u) == 0u) {
            /* 0x03F8CC move.b $40(a4),$40(a1) */
            wr8(m, r->a[1] + 0x40u, rd8(m, a4 + 0x40u));
        }
        /* 0x03F8D2 move.l -$2964(a5),d0 ; move.l d0,$ac(a1) */
        r->d[0] = rd32(m, a5 - 0x2964u);
        wr32(m, r->a[1] + 0xACu, r->d[0]);
        /* 0x03F8DA move.w $6e(a4),d0 ; move.b $76(a4),d1 ;
         * 0x03F8E2 move.w $38(a4),d2 ; move.l $18(a4),d3 ; move.l $1c(a4),d4 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)rd16(m, a4 + 0x6Eu);
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint32_t)rd8(m, a4 + 0x76u);
        r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint32_t)rd16(m, a4 + 0x38u);
        r->d[3] = rd32(m, a4 + 0x18u);
        r->d[4] = rd32(m, a4 + 0x1Cu);
        /* 0x03F8EE move.w d0,$6e(a1) ; move.b d1,$76(a1) ; move.w d2,$38(a1) ;
         * move.w d2,$62(a1) ; move.l d3,$18(a1) ; move.l d4,$1c(a1) */
        wr16(m, r->a[1] + 0x6Eu, (uint16_t)r->d[0]);
        wr8(m, r->a[1] + 0x76u, (uint8_t)r->d[1]);
        wr16(m, r->a[1] + 0x38u, (uint16_t)r->d[2]);
        wr16(m, r->a[1] + 0x62u, (uint16_t)r->d[2]);
        wr32(m, r->a[1] + 0x18u, r->d[3]);
        wr32(m, r->a[1] + 0x1Cu, r->d[4]);
        /* 0x03F906 clr.l $20(a4) */
        wr32(m, a4 + 0x20u, 0u);
    }
    /* 0x03F90A move.w $64(a4),d0 ; move.w d0,$34(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)rd16(m, a4 + 0x64u);
    wr16(m, a4 + 0x34u, (uint16_t)r->d[0]);
    /* 0x03F912 move.l #$3f832,$4(a4) ; rts */
    wr32(m, a4 + 4u, 0x0003F832u);
    r->a[7] += 4u;
    return 0;
}
