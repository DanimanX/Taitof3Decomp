/* ROM 0x048D78: state body: move by the velocity at $18(a4), draw the frame (table 0x048E5C or animated records 0x048E6C), then the trail sprites or the off-screen check that frees the object. */
#include "gl_auto.h"
int Gl_048D78(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t w;
    uint8_t b;

    /* 0x048D78 movem.l $18(a4), d0-d1 ; 0x048D7E add.l d0, $8(a4) ; 0x048D82 add.l d1, $c(a4) */
    r->d[0] = rd32(m, a4 + 0x18u);
    r->d[1] = rd32(m, a4 + 0x1Cu);
    wr32(m, a4 + 8u, rd32(m, a4 + 8u) + r->d[0]);
    wr32(m, a4 + 0xCu, rd32(m, a4 + 0xCu) + r->d[1]);
    /* 0x048D86 movem.l $8(a4), d0-d1 ; 0x048D8C jsr $258d8.l */
    r->d[0] = rd32(m, a4 + 8u);
    r->d[1] = rd32(m, a4 + 0xCu);
    push_long(m, r, 0x00048D92u);
    Gl_0258D8(m, r);
    /* 0x048D92 moveq #$c, d3 */
    r->d[3] = 0x0000000Cu;
    /* 0x048D94 tst.b $40(a4) ; 0x048D98 bne.b $48dba */
    if (rd8(m, a4 + 0x40u) != 0) {
        goto l_48dba;
    }
    /* 0x048D9A moveq #$0, d4 ; 0x048D9C move.b $41(a4), d4 */
    r->d[4] = (uint32_t)rd8(m, a4 + 0x41u);
    /* 0x048DA0 movea.l $ba(a16,d4.w*4), a0 (long table at 0x48E5C) */
    r->a[0] = rd32(m, 0x0048E5Cu + (uint32_t)(int32_t)(int16_t)(r->d[4] & 0xFFFFu) * 4u);
    /* 0x048DA6 move.b $62(a4), d5 ; 0x048DAA addq.b #$4 ; 0x048DAC lsr.b #$3 ; 0x048DAE andi.w #$1f */
    b = (uint8_t)((uint8_t)(rd8(m, a4 + 0x62u) + 4u) >> 3);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(b & 0x1Fu);
    /* 0x048DB2 jsr $2d784.l */
    push_long(m, r, 0x00048DB8u);
    Gl_02D784(m, r);
    goto l_48de4;                                  /* 0x048DB8 bra.b $48de4 */

l_48dba:
    /* 0x048DBA moveq #$0, d4 ; 0x048DBC move.b $41(a4), d4 */
    r->d[4] = (uint32_t)rd8(m, a4 + 0x41u);
    /* 0x048DC0 lea.l $aa(a16,d4.w*8), a1 (records of 8 bytes at 0x48E6C) */
    a1 = 0x0048E6Cu + (uint32_t)(int32_t)(int16_t)(r->d[4] & 0xFFFFu) * 8u;
    r->a[1] = a1;
    /* 0x048DC6 movea.l (a1)+, a0 */
    r->a[0] = rd32(m, a1);
    a1 += 4u;
    r->a[1] = a1;
    /* 0x048DC8 addq.w #$1, $7c(a4) ; 0x048DCC move.w $7c(a4), d5 */
    wr16(m, a4 + 0x7Cu, (uint16_t)(rd16(m, a4 + 0x7Cu) + 1u));
    r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x7Cu));
    /* 0x048DD0 move.b ([a1],d5.w), d5 */
    b = rd8(m, rd32(m, a1) + (uint32_t)(int16_t)(r->d[5] & 0xFFFFu));
    r->d[5] = set_word(r->d[5], b);
    /* 0x048DD4 bpl.b $48dde */
    if ((int8_t)b < 0) {
        /* 0x048DD6 move.b ([a1]), d5 ; 0x048DDA clr.w $7c(a4) */
        r->d[5] = set_word(r->d[5], rd8(m, rd32(m, a1)));
        wr16(m, a4 + 0x7Cu, 0u);
    }
    /* 0x048DDE jsr $2d784.l */
    push_long(m, r, 0x00048DE4u);
    Gl_02D784(m, r);

l_48de4:
    /* 0x048DE4 tst.b -$5ce4(a5) ; 0x048DE8 bne.b $48e58 */
    if (rd8(m, a5 - 0x5CE4u) != 0) {
        goto l_48e58;
    }
    /* 0x048DEA cmpi.w #$7, $3a(a4) ; 0x048DF0 bcc.b $48e42 */
    if (rd16(m, a4 + 0x3Au) >= 0x0007u) {
        goto l_48e42;
    }
    /* 0x048DF2 moveq #$0, d0 ; 0x048DF4 move.b $41(a4), d0 */
    r->d[0] = (uint32_t)rd8(m, a4 + 0x41u);
    /* 0x048DF8 tst.b $40(a4) ; 0x048DFC bne.b $48e06 */
    if (rd8(m, a4 + 0x40u) != 0) {
        /* 0x048E06 movea.l $13a(a16,d0.w*4), a0 (long table at 0x48F42) */
        r->a[0] = rd32(m, 0x0048F42u + (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu) * 4u);
    } else {
        /* 0x048DFE movea.l $132(a16,d0.w*4), a0 (long table at 0x48F32) ; 0x048E04 bra.b $48e0c */
        r->a[0] = rd32(m, 0x0048F32u + (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu) * 4u);
    }
    /* 0x048E0C movea.l $70(a4), a1 */
    a1 = rd32(m, a4 + 0x70u);
    r->a[1] = a1;
    /* 0x048E10 movem.w $74(a4), d0-d1 (movem.w sign-extends into Dn) */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x74u);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x76u);
    /* 0x048E16 add.w (a1)+, d0 ; 0x048E18 add.w (a1), d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a1)));
    a1 += 2u;
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + rd16(m, a1)));
    r->a[1] = a1;
    /* 0x048E1A ext.l d0 ; 0x048E1C asl.l #$8, d0 ; 0x048E1E add.l -$2968(a5), d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu) << 8);
    r->d[0] += rd32(m, a5 - 0x2968u);
    /* 0x048E22 ext.l d1 ; 0x048E24 asl.l #$8, d1 */
    r->d[1] = (uint32_t)((int32_t)(int16_t)(r->d[1] & 0xFFFFu) << 8);
    /* 0x048E26 move.l $78.w, d2 */
    r->d[2] = rd32(m, 0x00000078u);
    /* 0x048E2A moveq #$c, d3 */
    r->d[3] = 0x0000000Cu;
    /* 0x048E2C move.w $3a(a4), d5 ; 0x048E30 move.w $160(a16,d5.w*2), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x3Au));
    w = rd16(m, 0x0048F92u + (uint32_t)(int32_t)(int16_t)(r->d[5] & 0xFFFFu) * 2u);
    r->d[5] = set_word(r->d[5], w);
    /* 0x048E36 jsr $295a8.l */
    push_long(m, r, 0x00048E3Cu);
    Gl_0295A8(m, r);
    /* 0x048E3C addq.w #$1, $3a(a4) ; 0x048E40 bra.b $48e56 */
    wr16(m, a4 + 0x3Au, (uint16_t)(rd16(m, a4 + 0x3Au) + 1u));
    /* 0x048E56 rts */
    r->a[7] += 4u;
    return 0;

l_48e42:
    /* 0x048E42 addi.w #$b0, d1 ; 0x048E46 cmpi.w #$160, d1 ; 0x048E4A bhi.b $48e58 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x00B0u));
    if ((uint16_t)r->d[1] > 0x0160u) {
        goto l_48e58;
    }
    /* 0x048E4C addi.w #$90, d0 ; 0x048E50 cmpi.w #$120, d0 ; 0x048E54 bhi.b $48e58 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0090u));
    if ((uint16_t)r->d[0] > 0x0120u) {
        goto l_48e58;
    }
    /* 0x048E56 rts */
    r->a[7] += 4u;
    return 0;

l_48e58:
    /* 0x048E58 clr.w (a4) ; 0x048E5A rts */
    wr16(m, a4, 0u);
    r->a[7] += 4u;
    return 0;
}
