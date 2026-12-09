/* ROM 0x076330: per-frame body tick of the A4 object: bump the animation word
 * $60(A4), refresh the collision-layer count (0x30798), decay the hit points
 * $36(A4) and set the "hit" flag $3A(A4); project the position through 0x29BD8
 * and 0x2C0DE, cull when the projected point leaves the 0x190/0x1F0 window,
 * optionally emit the 0x47E32 sprite row, hand the lock-on slot to 0x3058A,
 * credit the parent object's $62 counter and finally rotate the frame word
 * A5-0x7F0A by $2(A4)&0x1F into $78(A4). */
#include "gl_auto.h"

int Gl_076330(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t p, d0, d1;
    uint16_t w, d0w, d1w;
    uint32_t n;

    /* 0x076330 addq.w #$1,$60(a4) ; 0x076334 move.w $60(a4),d0 ; 0x076338 andi.w #$3,d0 */
    w = (uint16_t)(rd16(m, a4 + 0x60u) + 1u);
    wr16(m, a4 + 0x60u, w);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(w & 3u);
    if ((w & 3u) != 0u) {                              /* 0x07633C beq.b $76344 */
        push_long(m, r, 0x00076344u);                  /* 0x07633E jsr $28c52.l */
        Gl_028C52(m, r);
    }

    push_long(m, r, 0x0007634Au);                      /* 0x076344 jsr $30798.l */
    Gl_030798(m, r);
    if ((uint16_t)r->d[1] != 0u) {                     /* 0x07634A beq.b $7636a */
        w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[1]);
        wr16(m, a4 + 0x36u, w);                        /* 0x07634C sub.w d1,$36(a4) */
        if ((w & 0x8000u) != 0u) {
            return -1;                                 /* 0x076350 bmi.w $764fc (needs 0x308B8) */
        }
        if (rd8(m, a4 + 0x3Au) != 0u) {                /* 0x076354 tst.b $3a(a4) ; 0x076358 bne */
            /* 0x07636A sf.b $3a(a4) ; 0x07636E move.w $46(a4),d3 */
            wr8(m, a4 + 0x3Au, 0u);
            r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);
        } else {
            /* 0x07635A st.b $3a(a4) ; 0x07635E move.w $46(a4),d3 ;
             * 0x076362 andi.w #$c0,d3 ; 0x076366 addq.w #$2,d3 */
            wr8(m, a4 + 0x3Au, 0xFFu);
            r->d[3] = (r->d[3] & 0xFFFF0000u)
                    | (uint16_t)((rd16(m, a4 + 0x46u) & 0x00C0u) + 2u);
        }
    } else {
        /* 0x07636A sf.b $3a(a4) ; 0x07636E move.w $46(a4),d3 */
        wr8(m, a4 + 0x3Au, 0u);
        r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);
    }

    /* 0x076372 movem.l $8(a4),d0-d2 ; 0x076378 move.w $64(a4),d5 ; 0x07637C andi.w #$f,d5 ;
     * 0x076380 lea.l $c2842.l,a0 ; 0x076386 jsr $29bd8.l */
    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(rd16(m, a4 + 0x64u) & 0x000Fu);
    r->a[0] = 0x000C2842u;
    push_long(m, r, 0x0007638Cu);
    Gl_029BD8(m, r);

    /* 0x07638C movem.w d0-d1,$24(a4) ; 0x076392 move.w d4,$44(a4) */
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    wr16(m, a4 + 0x44u, (uint16_t)r->d[4]);

    /* 0x076396 movem.l $8(a4),d0-d2 ; 0x07639C..0x0763A0 ; 0x0763A4 lea.l $c2842 ;
     * 0x0763AA jsr $2c0de.l */
    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(rd16(m, a4 + 0x64u) & 0x000Fu);
    r->a[0] = 0x000C2842u;
    push_long(m, r, 0x000763B0u);
    Gl_02C0DE(m, r);

    /* 0x0763B0 cmpi.l #$758ba,$4(a4) ; 0x0763B8 beq.b $763ea */
    if (rd32(m, a4 + 0x04u) != 0x000758BAu) {
        /* 0x0763BA movem.w $24(a4),d0-d1 (sign-extended) ; 0x0763C0 addi.w #$c8,d0 */
        d0 = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x24u);
        d1 = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x26u);
        d0w = (uint16_t)((uint16_t)d0 + 0x00C8u);
        d1w = (uint16_t)d1;
        if (d0w > 0x0190u) {
            return -1;                                 /* 0x0763C8 bhi.w $76588 (needs 0x30880) */
        }
        if (rd8(m, a4 + 0x43u) < 0xFEu) {              /* 0x0763CC cmpi.b #$fe ; 0x0763D2 bcc */
            d1w = (uint16_t)(d1w + 0x00F8u);           /* 0x0763D4 addi.w #$f8,d1 */
            if (d1w > 0x01F0u) {
                return -1;                             /* 0x0763DC bhi.w $76588 */
            }
        } else {
            if ((int16_t)d1w <= (int16_t)0xFF08u) {
                return -1;                             /* 0x0763E6 ble.w $76588 */
            }
        }
    }

    /* 0x0763EA tst.b $70(a4) ; 0x0763EE beq.b $7640c */
    if (rd8(m, a4 + 0x70u) != 0u) {
        /* 0x0763F0 movem.l $8(a4),d0-d2 ; 0x0763F6 subi.l #$1000,d1 ;
         * 0x0763FC move.w $46(a4),d3 ; 0x076400 moveq #$40,d5 ;
         * 0x076402 lea.l $e0(a4),a3 ; 0x076406 jsr $47e32.l */
        r->d[0] = rd32(m, a4 + 0x08u);
        r->d[1] = rd32(m, a4 + 0x0Cu) - 0x00001000u;
        r->d[2] = rd32(m, a4 + 0x10u);
        r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);
        r->d[5] = 0x00000040u;
        r->a[3] = a4 + 0x00E0u;
        push_long(m, r, 0x0007640Cu);
        Gl_047E32(m, r);
    }

    /* 0x07640C move.w $44(a4),d4 ; 0x076410 move.w #$3,d2 ; 0x076414 jsr $3058a.l */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | rd16(m, a4 + 0x44u);
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0003u;
    push_long(m, r, 0x0007641Au);
    Gl_03058A(m, r);

    /* 0x07641A tst.b $43(a4) ; 0x07641E bmi.b $76428 */
    if ((int8_t)rd8(m, a4 + 0x43u) >= 0) {
        /* 0x076420 addq.w #$1,([$30,a4],$62) : memory-indirect full-format EA,
         * the word at (*(A4+0x30))+0x62. */
        p = rd32(m, a4 + 0x30u);
        wr16(m, p + 0x62u, (uint16_t)(rd16(m, p + 0x62u) + 1u));
    }

    /* 0x076428 move.l -$7f0a(a5),d0 ; 0x07642C move.w $2(a4),d1 ; 0x076430 andi.w #$1f,d1 ;
     * 0x076434 ror.l d1,d0 ; 0x076436 move.l d0,$78(a4) ; 0x07643A rts */
    d0 = rd32(m, a5 - 0x7F0Au);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(rd16(m, a4 + 0x02u) & 0x001Fu);
    n = r->d[1] & 0x3Fu;
    if (n != 0u) {
        d0 = (d0 >> n) | (d0 << (32u - n));
    }
    r->d[0] = d0;
    wr32(m, a4 + 0x78u, d0);

    r->a[7] = sp + 4u;
    return 0;
}
