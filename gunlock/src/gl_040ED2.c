/* ROM 0x040ED2: missile flight timer - decays the $60(A4) frame timer and the
 * $62(A4) life counter, drops $1C(A4) by 0x10 per frame down to 0x40, then either
 * runs the shared 0x040FE6 tick (0x040EB8) or, once the life expires, re-arms
 * $4(A4) with 0x040FD0 and spawns the death puff at 0x040F28. */
#include "gl_auto.h"

static int sPos_040EB0(const f3mem_t *m, f3regs_t *r);
static int sSpawn_040F28(const f3mem_t *m, f3regs_t *r);

/* ROM 0x040FE6: shared tail of the 0x040E24/0x040EA2/0x040ED2/0x040F28 chain -
 * damage check, sprite-set selection, draw and the off-screen/death handling. */
static int sBody_040FE6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    /* 0x040FE6 lea.l $3c(a4),a0 ; 0x040FEA jsr $3079c.l */
    r->a[0] = a4 + 0x3Cu;
    push_long(m, r, 0x00040FF0u);
    Gl_03079C(m, r);
    /* 0x040FF0 move.w d1,d0 ; 0x040FF2 andi.w #$3fff,d0 ; 0x040FF6 beq.b $4100c */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu);
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              (uint32_t)(uint16_t)((uint16_t)r->d[0] & 0x3FFFu);
    if ((uint16_t)r->d[0] != 0u) {
        /* 0x040FF8 sub.w d0,$36(a4) ; 0x040FFC bmi.w $410f8 */
        w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[0]);
        wr16(m, a4 + 0x36u, w);
        if ((w & 0x8000u) != 0u) {
            /* 0x0410F8 move.l #$800,d0 ; lea.l $3c(a4),a0 ; 0x041102 jsr $308bc.l */
            r->d[0] = 0x00000800u;
            r->a[0] = a4 + 0x3Cu;
            /* ROM 0x041102 jsr $308bc (no capture reaches it yet, not counted) */
            return -1;
        }
        /* 0x041000 tst.w $3a(a4) ; 0x041004 bpl.b $4100c ;
         * 0x041006 move.w #$1,$3a(a4) */
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0) {
            wr16(m, a4 + 0x3Au, 0x0001u);
        }
    }

    /* 0x04100C move.w $46(a4),d3 ; 0x041010 move.w $3a(a4),d6 ; 0x041014 bmi.b $41020 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint32_t)rd16(m, a4 + 0x46u);
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint32_t)rd16(m, a4 + 0x3Au);
    if ((int16_t)(uint16_t)r->d[6] >= 0) {
        /* 0x041016 subq.w #$1,d6 ; 0x041018 move.w d6,$3a(a4) ; 0x04101C bmi.b $41020 ;
         * 0x04101E moveq #$2,d3 */
        r->d[6] = (r->d[6] & 0xFFFF0000u) |
                  (uint32_t)(uint16_t)((uint16_t)r->d[6] - 1u);
        wr16(m, a4 + 0x3Au, (uint16_t)r->d[6]);
        if ((uint16_t)r->d[6] < 0x8000u) {
            r->d[3] = 0x00000002u;
        }
    }

    /* 0x041020 move.l $8(a4),d0 ; move.l $c(a4),d1 ; move.l $10(a4),d2 ;
     * moveq #$0,d4 ; moveq #$0,d5 */
    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[4] = 0u;
    r->d[5] = 0u;
    /* 0x041030 tst.b $64(a4) ; 0x041034 bne.b $41070 */
    if (rd8(m, a4 + 0x64u) == 0u) {
        /* 0x041036 tst.b $7e(a4) ; 0x04103A bne.b $41056 */
        if (rd8(m, a4 + 0x7Eu) == 0u) {
            /* 0x04103C lea.l $c0dcc.l,a0 ; 0x041042 jsr $29dc2.l */
            r->a[0] = 0x000C0DCCu;
            push_long(m, r, 0x00041048u);
            Gl_029DC2(m, r);
        } else {
            /* 0x041056 lea.l $c0dd2.l,a0 ; 0x04105C jsr $29e20.l */
            r->a[0] = 0x000C0DD2u;
            push_long(m, r, 0x00041062u);
            Gl_029E20(m, r);
        }
    } else {
        /* 0x041070 tst.b $7e(a4) ; 0x041074 bne.b $41090 */
        if (rd8(m, a4 + 0x7Eu) == 0u) {
            /* 0x041076 lea.l $c0de0.l,a0 ; 0x04107C jsr $29e20.l */
            r->a[0] = 0x000C0DE0u;
            push_long(m, r, 0x00041082u);
            Gl_029E20(m, r);
        } else {
            /* 0x041090 lea.l $c0dee.l,a0 ; 0x041096 jsr $29e20.l */
            r->a[0] = 0x000C0DEEu;
            push_long(m, r, 0x0004109Cu);
            Gl_029E20(m, r);
        }
    }
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);     /* 0x041048 move.w d0,$24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);     /* 0x04104C move.w d1,$26(a4) */
    wr8(m, a4 + 0x44u, (uint8_t)r->d[4]);       /* 0x041050 move.b d4,$44(a4) */

    /* 0x0410A8 move.w d0,d2 ; move.w d1,d6 ; 0x0410AC addi.w #$3c0,d6 ;
     * 0x0410B0 cmpi.w #$780,d6 ; 0x0410B4 bhi.w $41196 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (r->d[0] & 0xFFFFu);
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu);
    r->d[6] = (r->d[6] & 0xFFFF0000u) |
              (uint32_t)(uint16_t)((uint16_t)r->d[6] + 0x03C0u);
    if ((uint16_t)r->d[6] > 0x0780u) {
        goto offscreen;
    }
    /* 0x0410B8 addi.w #$f0,d2 ; 0x0410BC cmpi.w #$1e0,d2 ; 0x0410C0 bhi.w $41196 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) |
              (uint32_t)(uint16_t)((uint16_t)r->d[2] + 0x00F0u);
    if ((uint16_t)r->d[2] > 0x01E0u) {
        goto offscreen;
    }
    /* 0x0410C4 st.b $66(a4) ; 0x0410C8 subi.w #$18,d1 */
    wr8(m, a4 + 0x66u, 0xFFu);
    r->d[1] = (r->d[1] & 0xFFFF0000u) |
              (uint32_t)(uint16_t)((uint16_t)r->d[1] - 0x0018u);
    /* 0x0410CC move.w #$df,d2 ; 0x0410D0 swap d2 ; 0x0410D2 move.w #$4,d2 ;
     * 0x0410D6 move.w #$4,d3 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x00DFu;
    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0004u;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0004u;
    /* 0x0410DA move.l $8(a4),d5 ; 0x0410DE move.l $c(a4),d6 ;
     * 0x0410E2 subi.l #$6000,d6 ; 0x0410E8 move.l $10(a4),d7 ;
     * 0x0410EC lea.l $3c(a4),a0 ; 0x0410F0 jsr $30446.l */
    r->d[5] = rd32(m, a4 + 0x08u);
    r->d[6] = rd32(m, a4 + 0x0Cu) - 0x00006000u;
    r->d[7] = rd32(m, a4 + 0x10u);
    r->a[0] = a4 + 0x3Cu;
    push_long(m, r, 0x000410F6u);
    Gl_030446(m, r);
    r->a[7] += 4u;                             /* 0x0410F6 rts */
    return 0;

offscreen:
    /* 0x041196 tst.b $66(a4) ; 0x04119A bne.b $4119e ; 0x04119C rts */
    if (rd8(m, a4 + 0x66u) != 0u) {
        /* 0x04119E lea.l $3c(a4),a0 ; 0x0411A2 jsr $30884.l ; 0x0411A8 clr.w (a4) */
        r->a[0] = a4 + 0x3Cu;
        push_long(m, r, 0x000411A8u);
        Gl_030884(m, r);
        wr16(m, a4, 0u);
    }
    r->a[7] += 4u;                             /* 0x04119C / 0x0411AA rts */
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

int Gl_040ED2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    /* 0x040ED2 cmpi.l #$40,$1c(a4) ; 0x040EDA ble.b $40ee4 ;
     * 0x040EDC subi.l #$10,$1c(a4) */
    if ((int32_t)rd32(m, a4 + 0x1Cu) > 0x00000040) {
        wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) - 0x00000010u);
    }
    /* 0x040EE4 subq.w #$1,$60(a4) ; 0x040EE8 bhi.b $40eb0 */
    w = rd16(m, a4 + 0x60u);
    wr16(m, a4 + 0x60u, (uint16_t)(w - 1u));
    if (w >= 2u) {
        return sPos_040EB0(m, r);              /* 0x040EB0 integrate + 0x040FE6 body */
    }
    /* 0x040EEA subq.w #$1,$62(a4) ; 0x040EEE bpl.b $40f08 */
    w = (uint16_t)(rd16(m, a4 + 0x62u) - 1u);
    wr16(m, a4 + 0x62u, w);
    if ((w & 0x8000u) == 0u) {
        /* 0x040F08 move.w #$18,$60(a4) ; 0x040F0E tst.w $62(a4) ;
         * 0x040F12 bhi.b $40f1a ; 0x040F14 addi.w #$18,$60(a4) */
        wr16(m, a4 + 0x60u, 0x0018u);
        if (rd16(m, a4 + 0x62u) == 0u) {
            wr16(m, a4 + 0x60u,
                 (uint16_t)(rd16(m, a4 + 0x60u) + 0x0018u));
        }
        /* 0x040F1A move.l $8(a4),d0 ; 0x040F1E move.l $c(a4),d1 ;
         * 0x040F22 addi.l #$f000,d1 : falls into 0x040F28 */
        r->d[0] = rd32(m, a4 + 0x08u);
        r->d[1] = rd32(m, a4 + 0x0Cu) + 0x0000F000u;
        return sSpawn_040F28(m, r);
    }
    /* 0x040EF0 move.l #$40fd0,$4(a4) ; 0x040EF8 sf.b $64(a4) ;
     * 0x040EFC move.l $1c(a4),d0 ; 0x040F00 add.l d0,$c(a4) ;
     * 0x040F04 jmp $40fe6(pc) */
    wr32(m, a4 + 4u, 0x00040FD0u);
    wr8(m, a4 + 0x64u, 0u);
    r->d[0] = rd32(m, a4 + 0x1Cu);
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]);
    return sBody_040FE6(m, r);
}

/* ROM 0x040EB0: shared position integrator - $C(A4) += $1C(A4) and tail-jump to
 * the 0x040FE6 body (0x040EB8 jmp). */
static int sPos_040EB0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = rd32(m, a4 + 0x1Cu);             /* 0x040EB0 move.l $1c(a4),d0 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]); /* 0x040EB4 add.l d0,$c(a4) */
    return sBody_040FE6(m, r);                 /* 0x040EB8 jmp $40fe6(pc) */
}

/* ROM 0x040F28: spawn a type-4 debris/death puff through 0x03A3B8 at the
 * missile position, steered by the 8-entry $72(A4)&7 offset tables at 0x40FB0 /
 * 0x40FC0, then fall into the shared 0x040FE6 tick (0x040FAE bra). */
static int sSpawn_040F28(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t idx;

    /* 0x040F28 move.l #$30000,d2 ; 0x040F2E moveq #$4,d3 ; 0x040F30 moveq #$1,d4 ;
     * 0x040F32 jsr $3a3b8.l */
    r->d[2] = 0x00030000u;
    r->d[3] = 0x00000004u;
    r->d[4] = 0x00000001u;
    push_long(m, r, 0x00040F38u);
    sGl_03A3B8(m, r);
    /* 0x040F38 cmpa.l #$0,a1 ; 0x040F3E beq.b $40fa6 */
    if (r->a[1] != 0u) {
        /* 0x040F40 tst.w $62(a4) ; 0x040F44 bne.b $40f4c ;
         * 0x040F46 move.b $40(a4),$40(a1) */
        if (rd16(m, a4 + 0x62u) == 0u) {
            wr8(m, r->a[1] + 0x40u, rd8(m, a4 + 0x40u));
        }
        /* 0x040F4C move.w $72(a4),d0 ; 0x040F50 andi.w #$7,d0 ;
         * 0x040F54 move.w d0,$8a(a1) */
        r->d[0] = (r->d[0] & 0xFFFF0000u) |
                  (uint32_t)(uint16_t)(rd16(m, a4 + 0x72u) & 0x0007u);
        idx = (uint16_t)r->d[0];
        wr16(m, r->a[1] + 0x8Au, idx);
        /* 0x040F58 move.w $d6(a4),d3 ; 0x040F5C move.w d3,$d6(a1) */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint32_t)rd16(m, a4 + 0xD6u);
        wr16(m, r->a[1] + 0xD6u, (uint16_t)r->d[3]);
        /* 0x040F60 move.w $40fb0(pc,d0.w),d1 ; 0x040F66 ext.l d1 ;
         * 0x040F68 move.w $40fc0(pc,d0.w),d2 ; 0x040F6E ext.l d2 */
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x00040FB0u +
                                                 (uint32_t)idx * 2u);
        r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x00040FC0u +
                                                 (uint32_t)idx * 2u);
        /* 0x040F70 move.l $8(a4),d0 ; 0x040F74 sub.l -$2968(a5),d0 ;
         * 0x040F78 bmi.b $40f8c */
        r->d[0] = rd32(m, a4 + 0x08u) - rd32(m, a5 - 0x2968u);
        if ((int32_t)r->d[0] >= 0) {
            /* 0x040F7A neg.l d1 ; 0x040F7C cmpi.l #$4000,d0 ; 0x040F82 bmi.b $40f9a ;
             * 0x040F84 subi.l #$10,d1 ; 0x040F8A bra.b $40f9a */
            r->d[1] = (uint32_t)(-(int32_t)r->d[1]);
            if ((int32_t)r->d[0] >= 0x00004000) {
                r->d[1] -= 0x00000010u;
            }
        } else {
            /* 0x040F8C cmpi.l #$ffffc000,d0 ; 0x040F92 bhi.b $40f9a ;
             * 0x040F94 addi.l #$10,d1 */
            if ((uint32_t)r->d[0] <= 0xFFFFC000u) {
                r->d[1] += 0x00000010u;
            }
        }
        /* 0x040F9A move.l d1,$a0(a1) ; 0x040F9E move.l d2,$a4(a1) ;
         * 0x040FA2 addq.w #$1,$72(a4) */
        wr32(m, r->a[1] + 0xA0u, r->d[1]);
        wr32(m, r->a[1] + 0xA4u, r->d[2]);
        wr16(m, a4 + 0x72u, (uint16_t)(rd16(m, a4 + 0x72u) + 1u));
    }
    /* 0x040FA6 move.l $1c(a4),d0 ; 0x040FAA add.l d0,$c(a4) ; 0x040FAE bra.b $40fe6 */
    r->d[0] = rd32(m, a4 + 0x1Cu);
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]);
    return sBody_040FE6(m, r);
}
