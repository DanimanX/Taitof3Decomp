/* ROM 0x0281A6: spawn the level-end "explosion" effect: bump the 0x4038CE
 * counter, step the effect index at 0x404BE6 (capped at 9), queue the object
 * with the 0x1000-step size table at 0x28312 through 0x1F24, then hand the
 * slot position to the effect allocator 0x28990. */
#include "gl_auto.h"

/* 0x028990: claim one of the 0x18 effect slots at 0x405458 (0x18 bytes each,
 * first with a negative sign word), store the position/speed, and split D3
 * into three 4-bit tile codes starting at the first non-zero nibble.  Entered
 * with a jmp, so its rts pops its caller's return address. */
static void sub_028990(const f3mem_t *m, f3regs_t *r, uint32_t a5)
{
    uint32_t a0;
    uint32_t d3;
    uint16_t d0w, d1w, d2w;
    int found = 0;

    /* 0x028990 movem.l d0-d3/d7/a0,-(a7): D0 ends at the lowest address */
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[7]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    r->d[7] = 0u;                                  /* 0x028994 moveq #$0,d7 */
    a0 = a5 - 0x2BA8u;                             /* 0x028996 lea -$2ba8(a5),a0 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | 0x0017u;   /* 0x02899A move.w #$17,d7 */
    for (;;) {
        if ((int16_t)rd16(m, a0) < 0) {             /* 0x02899E tst.w (a0) ; 0x0289A0 bmi */
            found = 1;
            break;
        }
        a0 += 0x18u;                               /* 0x0289A2 lea $18(a0),a0 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)((r->d[7] & 0xFFFFu) - 1u);
        if ((r->d[7] & 0xFFFFu) == 0xFFFFu) {       /* 0x0289A6 dbra d7 */
            break;
        }
    }

    if (found) {
        r->d[2] = (uint32_t)((int32_t)r->d[2] >> 8);      /* 0x0289B0 asr.l #$8,d2 */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((r->d[2] & 0xFFFFu) + 0x100u);
        d2w = (uint16_t)r->d[2];
        if (d2w != 0u && d2w < 0x900u) {           /* 0x0289B6 beq / 0x0289BC bcc */
            wr16(m, a0, 0x0066u);                  /* 0x0289BE move.w #$66,(a0) */
            wr32(m, a0 + 4u, r->d[0]);             /* 0x0289C2 move.l d0,$4(a0) */
            wr32(m, a0 + 8u, r->d[1]);             /* 0x0289C6 move.l d1,$8(a0) */
            wr16(m, a0 + 0x0Cu, d2w);              /* 0x0289CA move.w d2,$c(a0) */
            r->d[7] = (r->d[7] << 16) | (r->d[7] >> 16); /* 0x0289CE swap d7 */
            wr8(m, a0 + 2u, (uint8_t)(r->d[7] & 0xFFu)); /* 0x0289D0 move.b d7,$2(a0) */
            if (((uint8_t)(r->d[7] & 0xFFu) & 0x80u) == 0u) { /* 0x0289D4 bmi */
                wr16(m, a0, 0x004Eu);              /* 0x0289D6 move.w #$4e,(a0) */
            }
            wr32(m, a0 + 0x0Eu, 0xFFF30000u);      /* 0x0289DA move.l #$fff30000,$e(a0) */
            wr8(m, a0 + 3u, 0u);                   /* 0x0289E2 move.b #$0,$3(a0) */
            if ((int16_t)(uint16_t)r->d[4] < 0) {  /* 0x0289E8 tst.w d4 ; 0x0289EA bpl */
                wr8(m, a0 + 3u, 0x1Au);            /* 0x0289EC move.b #$1a,$3(a0) */
            }

            r->d[7] = 0u;                          /* 0x0289F2 moveq #$0,d7 */
            d1w = 0x000Fu;                         /* 0x0289F4 move.w #$f,d1 */
            d2w = rd16(m, 0x000C71CEu);            /* 0x0289F8 move.w $c71ce,d2 */
            if (rd8(m, a0 + 2u) != 0u) {           /* 0x0289FE tst.b $2(a0) ; 0x028A02 beq */
                d2w = (uint16_t)(d2w + 0x0Bu);     /* 0x028A04 addi.w #$b,d2 */
            }
            r->d[0] = 0x0000000Cu;                 /* 0x028A08 moveq #$c,d0 */
            d3 = r->d[3];
            {
                unsigned n = (unsigned)(r->d[0] & 63u) & 31u;
                if (n != 0u) {
                    d3 = (d3 << n) | (d3 >> (32u - n)); /* 0x028A0A rol.l d0,d3 */
                }
            }
            d3 = (d3 << 4) | (d3 >> 28);            /* 0x028A0C rol.l #$4,d3 */

            for (unsigned k = 0; k < 3u; k++) {    /* 0x028A0E..0x028A44 */
                if (k != 0u) {
                    d3 = (d3 << 4) | (d3 >> 28);   /* 0x028A20 / 0x028A34 rol.l #$4,d3 */
                }
                d0w = (uint16_t)((uint16_t)d3 & d1w);
                if (d0w != 0u || (r->d[7] & 0xFFFFu) != 0u) {
                    d0w = (uint16_t)(d0w + d2w);   /* 0x028A18 add.w d2,d0 */
                    r->d[7] = (r->d[7] & 0xFFFF0000u) | 1u; /* 0x028A1A moveq #$1,d7 */
                }
                wr16(m, a0 + 0x12u + k * 2u, d0w); /* 0x028A1C / 0x028A30 / 0x028A44 */
            }
            r->d[3] = d3;
        }
    }

    /* 0x0289AA / 0x028A48 movem.l (a7)+,d0-d3/d7/a0 */
    r->d[0] = rd32(m, r->a[7]);                    /* D0 at the lowest address */
    r->a[7] += 4u;
    r->d[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[2] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[3] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                 /* 0x0289AE / 0x028A4C rts (jmp entry) */
}

int Gl_0281A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    if (rd16(m, a5 - 0x346Au) != 0x0500u) {         /* 0x0281A6 cmpi.w #$500,-$346a(a5) */
        wr16(m, a5 - 0x4732u, (uint16_t)(rd16(m, a5 - 0x4732u) + 2u)); /* 0x0281AE addq.w #$2 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x4000u;   /* 0x0281B2 move.w #$4000,d1 */
        r->d[0] = 0x00001000u;                     /* 0x0281B6 move.l #$1000,d0 */
        return Gl_001F24(m, r);                    /* 0x0281BC jmp $1f24 */
    }

    wr16(m, a5 - 0x4732u, (uint16_t)(rd16(m, a5 - 0x4732u) + 3u)); /* 0x0281C2 addq.w #$3 */
    r->d[0] = rd8(m, a5 - 0x341Au);                /* 0x0281C6 moveq #$0,d0 ; 0x0281C8 move.b */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((r->d[0] & 0xFFFFu) + 1u); /* 0x0281CC addq.w #1 */
    if ((uint16_t)r->d[0] > 9u) {                  /* 0x0281CE cmpi.w #$9,d0 ; bls */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | 9u;    /* 0x0281D4 moveq #$9,d0 */
    }
    wr8(m, a5 - 0x341Au, (uint8_t)(r->d[0] & 0xFFu)); /* 0x0281D6 move.b d0,-$341a(a5) */
    r->d[0] = rd32(m, 0x00028312u + (r->d[0] & 0xFFFFu) * 4u); /* 0x0281DA move.l tbl(pc,d0.w*4),d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x4000u;   /* 0x0281E0 move.w #$4000,d1 */
    push_long(m, r, r->d[0]);                      /* 0x0281E4 move.l d0,-(a7) */
    push_long(m, r, 0x000281ECu);                  /* 0x0281E6 jsr $1f24 */
    if (Gl_001F24(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                    /* 0x0281EC move.l (a7)+,d0 */
    r->a[7] += 4u;
    r->d[3] = r->d[0];                             /* 0x0281EE move.l d0,d3 */
    r->d[0] = rd32(m, a4 + 4u);                    /* 0x0281F0 movem.l $4(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 8u);
    r->d[2] = 0u;                                  /* 0x0281F6 moveq #$0,d2 */
    r->d[4] = 0u;                                  /* 0x0281F8 moveq #$0,d4 */
    sub_028990(m, r, a5);                          /* 0x0281FA jmp $28990 */
    return 0;
}
