/* ROM 0x040EBC: gate the death fall on the +0xc(A4) velocity: while it is still
 * above -$20000 stamp the +0x64(A4) "hit" flag and switch the state to 0x040ED2;
 * once it drops below, integrate +0x1c into +0xc and run the shared 0x040FE6
 * body (collide, sprite set, draw, off-screen cull):
 *
 *   040EBC  cmpi.l #$fffe0000, $c(a4) ; bmi.b $40eb0
 *   040EC6  st.b $64(a4) ; move.l #$40ed2, $4(a4)
 *   040EB0  move.l $1c(a4), d0 ; add.l d0, $c(a4) ; jmp $40fe6
 */
#include "gl_auto.h"

/* ROM 0x040FE6: shared tail of the 0x040E24/0x040EA2/0x040ED2/0x040F28 chain -
 * damage check, sprite-set selection, draw and the off-screen/death handling.
 * Leaves the stack as the entry's own rts expects (pops one return address). */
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
            /* 0x0410F8 move.l #$800,d0 ; 0x0410FE lea.l $3c(a4),a0 ;
             * 0x041102 jsr $308bc.l ; ... 0x0411DC jmp $411fe(pc) */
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
    /* 0x041048 / 0x041062 / 0x041082 / 0x04109C: move.w d0,$24(a4) ;
     * move.w d1,$26(a4) ; move.b d4,$44(a4) */
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x44u, (uint8_t)r->d[4]);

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

int Gl_040EBC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x040EBC cmpi.l #$fffe0000, $c(a4) ; 0x040EC4 bmi.b $40eb0 */
    if ((int32_t)rd32(m, a4 + 0x000Cu) >= (int32_t)0xFFFE0000u) {
        /* 0x040EC6 st.b $64(a4) */
        wr8(m, a4 + 0x0064u, 0xFFu);
        /* 0x040ECA move.l #$40ed2, $4(a4) */
        wr32(m, a4 + 0x0004u, 0x00040ED2u);
        /* falls through into 0x040ED2 */
        return Gl_040ED2(m, r);
    }

    /* 0x040EB0 move.l $1c(a4), d0 ; 0x040EB4 add.l d0, $c(a4) */
    r->d[0] = rd32(m, a4 + 0x001Cu);
    wr32(m, a4 + 0x000Cu, rd32(m, a4 + 0x000Cu) + r->d[0]);
    /* 0x040EB8 jmp $40fe6(pc) */
    return sBody_040FE6(m, r);
}
