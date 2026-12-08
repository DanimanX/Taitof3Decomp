/* ROM 0x03FAA2: launch a homing missile - sets the wing/frame word at $46(A4)
 * and the $1000 velocity from $40(A4), points it along the frame byte $38(A4),
 * picks the target object with 0x3A8EA and computes the approach angle with
 * 0xA6C2 and 0xAFA4. It has no rts of its own: after arming $4(A4) with
 * 0x03FB78 it falls straight through into the 0x03FB78 flight tick below. */
#include "gl_auto.h"

/* ROM 0x009E4E: D0 = (int16)sin table entry (D0 & 0xFF) from 0x9EF6, A0 = table. */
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

/* ROM 0x009E5E: D0 = (int16)cos table entry (D0 & 0xFF) from 0x9F76, A0 = table. */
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

/* ROM 0x03A8EA (falls through into 0x03A8F0): pick the homing target position
 * and return its base in A1 - either the player (A5-0x34EC) or the shared
 * decoy list (A5-0x33EC) - by comparing the two octant distances from this
 * object's position in D0/D1. */
static int sGl_03A8EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t d4b;
    uint16_t d4w, dist;

    /* 0x03A8EA movem.l $8(a4),d0-d1 ; 0x03A8F0 move.b -$34ee(a5),d4 */
    r->d[0] = rd32(m, r->a[4] + 0x08u);
    r->d[1] = rd32(m, r->a[4] + 0x0Cu);
    d4b = rd8(m, a5 - 0x34EEu);
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint32_t)d4b;
    /* 0x03A8F4 beq.b $3a92a ; 0x03A8F6 btst.b #$1,d4 ; 0x03A8FA beq.b $3a92a */
    if (d4b == 0u || (d4b & 0x02u) == 0u) {
        r->a[1] = a5 - 0x34ECu;                /* 0x03A92A lea.l -$34ec(a5),a1 */
        r->a[7] += 4u;                         /* 0x03A92E rts */
        return 0;
    }
    /* 0x03A8FC btst.b #$0,d4 ; 0x03A900 beq.b $3a930 */
    if ((d4b & 0x01u) == 0u) {
        r->a[1] = a5 - 0x33ECu;                /* 0x03A930 lea.l -$33ec(a5),a1 */
        r->a[7] += 4u;                         /* 0x03A934 rts */
        return 0;
    }

    /* 0x03A902 movem.l d0-d1,-(a7) */
    push_long(m, r, r->d[0]);
    push_long(m, r, r->d[1]);
    /* 0x03A906 movem.l -$34e4(a5),d2-d3 ; 0x03A90C jsr $b7b6.l */
    r->d[2] = rd32(m, a5 - 0x34E4u);
    r->d[3] = rd32(m, a5 - 0x34E0u);
    push_long(m, r, 0x0003A912u);
    Gl_00B7B6(m, r);
    /* 0x03A912 move.w d1,d4 */
    d4w = (uint16_t)r->d[1];
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint32_t)d4w;
    /* 0x03A914 movem.l (a7)+,d0-d1 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    /* 0x03A918 movem.l -$33e4(a5),d2-d3 ; 0x03A91E jsr $b7b6.l */
    r->d[2] = rd32(m, a5 - 0x33E4u);
    r->d[3] = rd32(m, a5 - 0x33E0u);
    push_long(m, r, 0x0003A924u);
    Gl_00B7B6(m, r);
    /* 0x03A924 cmp.w d4,d1 ; 0x03A926 bls.b $3a930 */
    dist = (uint16_t)r->d[1];
    if (dist <= d4w) {
        r->a[1] = a5 - 0x33ECu;                /* 0x03A930 lea.l -$33ec(a5),a1 */
        r->a[7] += 4u;                         /* 0x03A934 rts */
        return 0;
    }
    /* 0x03A928 move.w d4,d1 ; 0x03A92A lea.l -$34ec(a5),a1 ; 0x03A92E rts */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint32_t)d4w;
    r->a[1] = a5 - 0x34ECu;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x03FB78: homing-missile flight tick - steers $18/$1C(A4) toward the
 * sin/cos of the frame byte at $38(A4), integrates the position at $8/$C(A4),
 * re-acquires the target with 0xA6C2 every 8 frames, drains health at $36(A4)
 * via 0x025632, draws with 0x02B28C and updates the sprite/anim state.
 * Reached both as its own entry (from $4(A4)) and by fall-through from 0x03FAA2. */
static int sBody_03FB78(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], ptr;
    uint16_t w;

    /* 0x03FB78 movea.l $64(a4),a3 ; 0x03FB7C move.w #$0,d1 */
    r->a[3] = rd32(m, a4 + 0x64u);
    r->d[1] = (r->d[1] & 0xFFFF0000u);
    /* 0x03FB80 cmpi.l #$ffff7400,$c(a4) ; 0x03FB88 ble.b $3fbc2 */
    if ((int32_t)rd32(m, a4 + 0x0Cu) > (int32_t)0xFFFF7400) {
        /* 0x03FB8A tst.b $75(a4) ; 0x03FB8E bmi.b $3fb96 ;
         * 0x03FB90 subq.b #$1,$75(a4) ; 0x03FB94 bpl.b $3fbc2 */
        int skip = 0;

        if ((rd8(m, a4 + 0x75u) & 0x80u) == 0u) {
            uint8_t b = (uint8_t)(rd8(m, a4 + 0x75u) - 1u);
            wr8(m, a4 + 0x75u, b);
            if ((b & 0x80u) == 0u) {
                skip = 1;
            }
        }
        if (skip == 0) {
            /* 0x03FB96 tst.w $70(a4) ; 0x03FB9A bmi.b $3fbc2 */
            if ((int16_t)rd16(m, a4 + 0x70u) >= 0) {
                /* 0x03FB9C move.w $24(a4),d0 ; 0x03FBA0 addi.w #$80,d0 ;
                 * 0x03FBA4 cmpi.w #$100,d0 ; 0x03FBA8 bhi.b $3fbc2 */
                r->d[0] = (r->d[0] & 0xFFFF0000u) |
                          (uint32_t)(uint16_t)(rd16(m, a4 + 0x24u) + 0x0080u);
                if ((uint16_t)r->d[0] <= 0x0100u) {
                    /* 0x03FBAA move.w #$60,d1 ; 0x03FBAE subq.w #$1,$70(a4) ;
                     * 0x03FBB2 bmi.b $3fbc2 */
                    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0060u;
                    w = (uint16_t)(rd16(m, a4 + 0x70u) - 1u);
                    wr16(m, a4 + 0x70u, w);
                    if ((w & 0x8000u) == 0u) {
                        /* 0x03FBB4 cmpi.w #$80,$6a(a4) ; 0x03FBBA bge.b $3fbbe ;
                         * 0x03FBBC bra.b $3fbc2 */
                        if ((int16_t)rd16(m, a4 + 0x6Au) >= 0x80) {
                            r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0170u; /* 0x03FBBE */
                        }
                    }
                }
            }
        }
    }

    /* 0x03FBC2 move.b $68(a4),d2 ; 0x03FBC6 jsr $3a9ae.l */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint32_t)rd8(m, a4 + 0x68u);
    push_long(m, r, 0x0003FBCCu);
    Gl_03A9AE(m, r);
    /* 0x03FBCC move.b $38(a4),d4 ; 0x03FBD0 move.b d4,d0 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint32_t)rd8(m, a4 + 0x38u);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[4] & 0xFFu);
    /* 0x03FBD2 jsr $9e5e.l ; 0x03FBD8 asr.l #$5,d0 ; 0x03FBDA move.l d0,d1 ;
     * 0x03FBDC asr.l #$3,d1 ; 0x03FBDE add.l d1,d0 ; 0x03FBE0 asr.l #$2,d1 ;
     * 0x03FBE2 sub.l d1,d0 ; 0x03FBE4 sub.l $18(a4),d0 ; 0x03FBE8 asr.l #$4,d0 ;
     * 0x03FBEA add.l d0,$18(a4) */
    push_long(m, r, 0x0003FBD8u);
    sGl_009E5E(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5);
    r->d[1] = r->d[0];
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 3);
    r->d[0] += r->d[1];
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 2);
    r->d[0] -= r->d[1];
    r->d[0] -= rd32(m, a4 + 0x18u);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + r->d[0]);
    /* 0x03FBEE move.b d4,d0 ; 0x03FBF0 jsr $9e4e.l ; ... 0x03FC08 add.l d0,$1c(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[4] & 0xFFu);
    push_long(m, r, 0x0003FBF6u);
    sGl_009E4E(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5);
    r->d[1] = r->d[0];
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 3);
    r->d[0] += r->d[1];
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 2);
    r->d[0] -= r->d[1];
    r->d[0] -= rd32(m, a4 + 0x1Cu);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + r->d[0]);
    /* 0x03FC0C bra.b $3fc4e */

    /* 0x03FC4E move.l $18(a4),d0 ; 0x03FC52 add.l d0,$8(a4) ;
     * 0x03FC56 move.l $1c(a4),d0 ; 0x03FC5A add.l d0,$c(a4) */
    r->d[0] = rd32(m, a4 + 0x18u);
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]);
    r->d[0] = rd32(m, a4 + 0x1Cu);
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]);
    /* 0x03FC5E tst.b $42(a4) ; 0x03FC62 beq.b $3fcc0 */
    if (rd8(m, a4 + 0x42u) != 0u) {
        /* 0x03FC64 tst.w $72(a4) ; 0x03FC68 bmi.b $3fcc0 */
        if ((int16_t)rd16(m, a4 + 0x72u) >= 0) {
            /* 0x03FC6A subq.w #$1,$72(a4) ; 0x03FC6E bne.b $3fcc0 */
            w = (uint16_t)(rd16(m, a4 + 0x72u) - 1u);
            wr16(m, a4 + 0x72u, w);
            if (w == 0u) {
                /* 0x03FC70 movem.l $8(a4),d0-d1 ; 0x03FC76 cmpi.l #$3200,d1 ;
                 * 0x03FC7C ble.b $3fcc0 */
                r->d[0] = rd32(m, a4 + 0x08u);
                r->d[1] = rd32(m, a4 + 0x0Cu);
                if ((int32_t)r->d[1] > 0x00003200) {
                    /* 0x03FC7E movem.l ([$64,a4],$8),d2-d3 ;
                     * 0x03FC88 jsr $b7b6.l ; 0x03FC8E cmpi.w #$50,d1 ;
                     * 0x03FC92 bgt.b $3fc9c */
                    ptr = rd32(m, a4 + 0x64u);
                    r->d[2] = rd32(m, ptr + 0x08u);
                    r->d[3] = rd32(m, ptr + 0x0Cu);
                    push_long(m, r, 0x0003FC8Eu);
                    Gl_00B7B6(m, r);
                    if ((int16_t)(uint16_t)r->d[1] > 0x50) {
                        /* 0x03FC9C move.l $8(a4),d0 ; move.l $c(a4),d1 ;
                         * moveq #$1,d4 ; movea.l $64(a4),a2 ;
                         * lea.l $8(a4),a0 ; jsr $3c79a.l */
                        r->d[0] = rd32(m, a4 + 0x08u);
                        r->d[1] = rd32(m, a4 + 0x0Cu);
                        r->d[4] = 0x00000001u;
                        r->a[2] = rd32(m, a4 + 0x64u);
                        r->a[0] = a4 + 0x08u;
                        /* ROM 0x03FCAA jsr $3c79a (no capture reaches it yet, not counted) */
                        return -1;
                    }
                    /* 0x03FC94 move.w #$1,$72(a4) ; 0x03FC9A bra.b $3fcc0 */
                    wr16(m, a4 + 0x72u, 0x0001u);
                }
            }
        }
    }

    /* 0x03FCC0 bra.w $3fd3e : 0x03FD3E addq.b #$1,$69(a4) ;
     * 0x03FD42 andi.b #$7,$69(a4) ; 0x03FD48 bne.b $3fd68 */
    {
        uint8_t b = (uint8_t)(((uint8_t)(rd8(m, a4 + 0x69u) + 1u)) & 0x07u);
        wr8(m, a4 + 0x69u, b);
        if (b == 0u) {
            /* 0x03FD4A movem.l $8(a4),d0-d1 ; 0x03FD50 movem.l ([$64,a4],$8),d2-d3 ;
             * 0x03FD5A jsr $a6c2.l */
            r->d[0] = rd32(m, a4 + 0x08u);
            r->d[1] = rd32(m, a4 + 0x0Cu);
            ptr = rd32(m, a4 + 0x64u);
            r->d[2] = rd32(m, ptr + 0x08u);
            r->d[3] = rd32(m, ptr + 0x0Cu);
            push_long(m, r, 0x0003FD60u);
            Gl_00A6C2(m, r);
            /* 0x03FD60 move.b d0,$68(a4) ; 0x03FD64 move.w d1,$6a(a4) */
            wr8(m, a4 + 0x68u, (uint8_t)r->d[0]);
            wr16(m, a4 + 0x6Au, (uint16_t)r->d[1]);
        }
    }

    /* 0x03FD68 jsr $25632.l ; 0x03FD6E move.w d1,d0 ; 0x03FD70 beq.b $3fd8a */
    push_long(m, r, 0x0003FD6Eu);
    Gl_025632(m, r);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu);
    if ((uint16_t)r->d[0] != 0u) {
        /* 0x03FD72 andi.w #$3fff,d0 ; 0x03FD76 sub.w d0,$36(a4) ;
         * 0x03FD7A bmi.w $3fe36 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) |
                  (uint32_t)(uint16_t)((uint16_t)r->d[0] & 0x3FFFu);
        w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[0]);
        wr16(m, a4 + 0x36u, w);
        if ((w & 0x8000u) != 0u) {
            /* 0x03FE36 move.l #$200,d0 ; 0x03FE3C jsr $1f24.l ;
             * 0x03FE42 addq.w #$1,-$4732(a5) ; 0x03FE46 jsr $27cae.l ;
             * 0x03FE4C moveq #$0,d4 ; 0x03FE4E jmp $3ad4a.l */
            r->d[0] = 0x00000200u;
            push_long(m, r, 0x0003FE42u);
            Gl_001F24(m, r);
            wr16(m, r->a[5] - 0x4732u,
                 (uint16_t)(rd16(m, r->a[5] - 0x4732u) + 1u));
            push_long(m, r, 0x0003FE4Cu);
            Gl_027CAE(m, r);
            r->d[4] = 0u;
            /* ROM 0x03FE4E jmp $3ad4a (no capture reaches it yet, not counted) */
            return -1;
        }
        /* 0x03FD7E tst.w $3a(a4) ; 0x03FD82 bpl.b $3fd8a ;
         * 0x03FD84 move.w #$1,$3a(a4) */
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0) {
            wr16(m, a4 + 0x3Au, 0x0001u);
        }
    }

    /* 0x03FD8A moveq #$0,d5 ; move.b $38(a4),d5 ; addq.b #$8,d5 ; lsr.b #$4,d5 ;
     * 0x03FD94 lea.l $c0e08.l,a0 */
    r->d[5] = 0u;
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint32_t)rd8(m, a4 + 0x38u);
    r->d[5] = (r->d[5] & 0xFFFFFF00u) |
              (uint32_t)(uint8_t)((uint8_t)r->d[5] + 8u);
    r->d[5] = (r->d[5] & 0xFFFFFF00u) |
              (uint32_t)(uint8_t)((uint8_t)r->d[5] >> 4);
    r->a[0] = 0x000C0E08u;
    /* 0x03FD9A movem.l $8(a4),d0-d2 ; 0x03FDA0 move.w $46(a4),d3 ;
     * 0x03FDA4 jsr $2b28c.l */
    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint32_t)rd16(m, a4 + 0x46u);
    push_long(m, r, 0x0003FDAAu);
    Gl_02B28C(m, r);
    /* 0x03FDAA move.w $46(a4),d3 ; 0x03FDAE tst.w $3a(a4) ; 0x03FDB2 bmi.b $3fdbc ;
     * 0x03FDB4 subq.w #$1,$3a(a4) ; 0x03FDB8 bmi.b $3fdbc ; 0x03FDBA moveq #$2,d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint32_t)rd16(m, a4 + 0x46u);
    if ((int16_t)rd16(m, a4 + 0x3Au) >= 0) {
        w = (uint16_t)(rd16(m, a4 + 0x3Au) - 1u);
        wr16(m, a4 + 0x3Au, w);
        if ((w & 0x8000u) == 0u) {
            r->d[3] = 0x00000002u;
        }
    }
    /* 0x03FDBC move.l $8(a4),d0 ; move.l $c(a4),d1 ; 0x03FDC4 jsr $2da84.l ;
     * 0x03FDCA move.w d0,$24(a4) ; 0x03FDCE move.w d1,$26(a4) */
    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    push_long(m, r, 0x0003FDCAu);
    Gl_02DA84(m, r);
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    /* 0x03FDD2 tst.b $75(a4) ; 0x03FDD6 bpl.b $3fdf0 */
    if ((int8_t)rd8(m, a4 + 0x75u) < 0) {
        /* 0x03FDD8 addi.w #$7e,d0 ; 0x03FDDC cmpi.w #$fc,d0 ; 0x03FDE0 bhi.w $3fe54 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) |
                  (uint32_t)(uint16_t)((uint16_t)r->d[0] + 0x007Eu);
        if ((uint16_t)r->d[0] > 0x00FCu) {
            goto offscreen;                    /* 0x03FE54 clr.w (a4) ; rts */
        }
        /* 0x03FDE4 addi.w #$110,d1 ; 0x03FDE8 cmpi.w #$220,d1 ;
         * 0x03FDEC bhi.w $3fe54 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) |
                  (uint32_t)(uint16_t)((uint16_t)r->d[1] + 0x0110u);
        if ((uint16_t)r->d[1] > 0x0220u) {
            goto offscreen;
        }
    }
    /* 0x03FDF0 move.w $60(a4),d7 ; 0x03FDF4 bmi.b $3fe34 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint32_t)rd16(m, a4 + 0x60u);
    if ((int16_t)(uint16_t)r->d[7] >= 0) {
        /* 0x03FDF6 cmpi.w #$4,d7 ; 0x03FDFA bcs.b $3fe04 */
        if ((uint16_t)r->d[7] >= 4u) {
            /* 0x03FDFC move.w #$ffff,$60(a4) ; 0x03FE02 bra.b $3fe34 */
            wr16(m, a4 + 0x60u, 0xFFFFu);
        } else {
            /* 0x03FE04 moveq #$10,d3 ; 0x03FE06 cmpi.w #$3,d7 ;
             * 0x03FE0A bcc.b $3fe16 ; 0x03FE0C tst.w d7 ;
             * 0x03FE0E beq.b $3fe14 ; 0x03FE10 moveq #$2,d3 */
            r->d[3] = 0x00000010u;
            if ((uint16_t)r->d[7] < 3u) {
                if ((uint16_t)r->d[7] == 0u) {
                    r->d[3] = 0u;              /* 0x03FE14 moveq #$0,d3 */
                } else {
                    r->d[3] = 0x00000002u;     /* 0x03FE10 moveq #$2,d3 */
                }
            }
            /* 0x03FE16 addq.w #$1,d7 ; 0x03FE18 move.w d7,$60(a4) */
            r->d[7] = (r->d[7] & 0xFFFF0000u) |
                      (uint32_t)(uint16_t)((uint16_t)r->d[7] + 1u);
            wr16(m, a4 + 0x60u, (uint16_t)r->d[7]);
            /* 0x03FE1C move.l $8(a4),d0 ; move.l $c(a4),d1 ;
             * moveq #$0,d5 ; move.b $38(a4),d5 ; addq.b #$8,d5 ;
             * lsr.b #$4,d5 ; 0x03FE2E lea.l $c4c7e.l,a0 */
            r->d[0] = rd32(m, a4 + 0x08u);
            r->d[1] = rd32(m, a4 + 0x0Cu);
            r->d[5] = 0u;
            r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint32_t)rd8(m, a4 + 0x38u);
            r->d[5] = (r->d[5] & 0xFFFFFF00u) |
                      (uint32_t)(uint8_t)((uint8_t)r->d[5] + 8u);
            r->d[5] = (r->d[5] & 0xFFFFFF00u) |
                      (uint32_t)(uint8_t)((uint8_t)r->d[5] >> 4);
            r->a[0] = 0x000C4C7Eu;
        }
    }
    r->a[7] += 4u;                             /* 0x03FE34 rts */
    return 0;

offscreen:
    wr16(m, a4, 0u);                           /* 0x03FE54 clr.w (a4) */
    r->a[7] += 4u;                             /* 0x03FE56 rts */
    return 0;
}

int Gl_03FAA2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], ptr;
    uint16_t w;

    /* 0x03FAA2 move.w #$18,d0 ; tst.b $40(a4) ; beq.b $3fab0 ;
     * 0x03FAAC move.w #$38,d0 */
    w = (rd8(m, a4 + 0x40u) == 0u) ? 0x0018u : 0x0038u;
    /* 0x03FAB0 move.w d0,$46(a4) */
    wr16(m, a4 + 0x46u, w);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)w;
    /* 0x03FAB4 move.l #$1000,d0 ; move.l d0,$28(a4) ; move.l d0,$2c(a4) */
    r->d[0] = 0x00001000u;
    wr32(m, a4 + 0x28u, r->d[0]);
    wr32(m, a4 + 0x2Cu, r->d[0]);
    /* 0x03FAC2 move.w #$8,$36(a4) */
    wr16(m, a4 + 0x36u, 0x0008u);
    /* 0x03FAC8 move.b $41(a4),d0 ; 0x03FACC move.b d0,d1 ;
     * 0x03FACE move.b d0,$38(a4) ; 0x03FAD2 clr.b $39(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint32_t)rd8(m, a4 + 0x41u);
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (r->d[0] & 0xFFu);
    wr8(m, a4 + 0x38u, (uint8_t)r->d[0]);
    wr8(m, a4 + 0x39u, 0u);
    /* 0x03FAD6 move.b $38(a4),d0 ; 0x03FADA jsr $9e5e.l ;
     * 0x03FAE0 asr.l #$3,d0 ; 0x03FAE2 move.l d0,$18(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint32_t)rd8(m, a4 + 0x38u);
    push_long(m, r, 0x0003FAE0u);
    sGl_009E5E(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 3);
    wr32(m, a4 + 0x18u, r->d[0]);
    /* 0x03FAE6 move.b $38(a4),d0 ; 0x03FAEA jsr $9e4e.l ;
     * 0x03FAF0 asr.l #$3,d0 ; 0x03FAF2 move.l d0,$1c(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint32_t)rd8(m, a4 + 0x38u);
    push_long(m, r, 0x0003FAF0u);
    sGl_009E4E(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 3);
    wr32(m, a4 + 0x1Cu, r->d[0]);
    /* 0x03FAF6 clr.l $20(a4) */
    wr32(m, a4 + 0x20u, 0u);
    /* 0x03FAFA jsr $3a8ea.l ; 0x03FB00 move.l a1,$64(a4) */
    push_long(m, r, 0x0003FB00u);
    sGl_03A8EA(m, r);
    wr32(m, a4 + 0x64u, r->a[1]);
    /* 0x03FB04 movem.l $8(a4),d0-d1 ; 0x03FB0A movem.l ([$64,a4],$8),d2-d3 ;
     * 0x03FB10 jsr $a6c2.l */
    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    ptr = rd32(m, a4 + 0x64u);
    r->d[2] = rd32(m, ptr + 0x08u);
    r->d[3] = rd32(m, ptr + 0x0Cu);
    push_long(m, r, 0x0003FB16u);
    Gl_00A6C2(m, r);
    /* 0x03FB16 move.b d0,$68(a4) ; 0x03FB1A move.w d1,$6a(a4) */
    wr8(m, a4 + 0x68u, (uint8_t)r->d[0]);
    wr16(m, a4 + 0x6Au, (uint16_t)r->d[1]);
    /* 0x03FB1E move.w #$ffff,$60(a4) ; 0x03FB24 move.b $3(a4),$69(a4) */
    wr16(m, a4 + 0x60u, 0xFFFFu);
    wr8(m, a4 + 0x69u, rd8(m, a4 + 3u));
    /* 0x03FB2A movem.l $8(a4),d0-d1 ; 0x03FB30 movem.l ([$64,a4],$8),d2-d3 ;
     * 0x03FB3A jsr $afa4.l ; 0x03FB40 move.b d0,$68(a4) */
    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    ptr = rd32(m, a4 + 0x64u);
    r->d[2] = rd32(m, ptr + 0x08u);
    r->d[3] = rd32(m, ptr + 0x0Cu);
    push_long(m, r, 0x0003FB40u);
    Gl_00AFA4(m, r);
    wr8(m, a4 + 0x68u, (uint8_t)r->d[0]);
    /* 0x03FB44 move.w #$7fff,$6a(a4) ; 0x03FB4A move.w #$64,$70(a4) */
    wr16(m, a4 + 0x6Au, 0x7FFFu);
    wr16(m, a4 + 0x70u, 0x0064u);
    /* 0x03FB50 move.w $2(a4),d0 ; 0x03FB54 andi.w #$f,d0 ;
     * 0x03FB58 move.w -$7f0a(a5),d1 ; 0x03FB5C ror.w d0,d1 ;
     * 0x03FB5E andi.w #$3f,d1 ; 0x03FB62 addi.w #$14,d1 ;
     * 0x03FB66 move.w d1,$72(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              (uint32_t)(uint16_t)(rd16(m, a4 + 2u) & 0x000Fu);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint32_t)rd16(m, a5 - 0x7F0Au);
    {
        uint32_t n = r->d[0] & 0x3Fu;          /* ror.w uses count mod 64 */
        uint16_t v = (uint16_t)r->d[1];
        uint16_t rot = (n == 0u) ? v
                     : (uint16_t)((uint16_t)(v >> n) |
                                  (uint16_t)(v << (16u - n)));
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint32_t)rot;
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u) |
              (uint32_t)(uint16_t)((uint16_t)r->d[1] & 0x003Fu);
    r->d[1] = (r->d[1] & 0xFFFF0000u) |
              (uint32_t)(uint16_t)((uint16_t)r->d[1] + 0x0014u);
    wr16(m, a4 + 0x72u, (uint16_t)r->d[1]);
    /* 0x03FB6A move.b #$14,$75(a4) ; 0x03FB70 move.l #$3fb78,$4(a4) */
    wr8(m, a4 + 0x75u, 0x14u);
    wr32(m, a4 + 4u, 0x0003FB78u);
    /* no rts here - the ROM falls straight into 0x03FB78 */
    return sBody_03FB78(m, r);
}
