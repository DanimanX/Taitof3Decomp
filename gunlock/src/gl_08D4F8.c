/* ROM 0x08D4F8: per-frame update of the object at A4: aim at its target
 * (0x00A6C2), steer its velocity, spawn the shadow/effect sprite and refresh
 * the angle-driven fields, then hand off to the common tail at 0x08E556. */
#include "gl_auto.h"

/* ROM 0x009E5E: D0 = (int32)(int16)word_table_0x9F76[D0.b] (sin LUT). */
static int sGl_009E5E(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x00009F76u + (uint32_t)(r->d[0] & 0xFFu) * 2u);
    r->a[7] += 4u;                             /* 0x009E6C rts */
    return 0;
}

/* ROM 0x009E4E: D0 = (int32)(int16)word_table_0x9EF6[D0.b] (cos LUT). */
static int sGl_009E4E(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x00009EF6u + (uint32_t)(r->d[0] & 0xFFu) * 2u);
    r->a[7] += 4u;                             /* 0x009E5C rts */
    return 0;
}

/* ROM 0x03A3B8: allocate one sprite record of type D3.w in the 0x30-slot
 * sprite list (0x414208 up / 0x418A08 down), store X/Y/Z (D0-D2), attributes
 * D4; returns the record in A1 (0 when the list is full). */
static int sGl_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t d7;
    uint8_t t;

    push_long(m, r, r->d[7]);                  /* 0x03A3B8 move.l d7,-(a7) */
    t = (uint8_t)~rd8(m, a5 + 0x6209u);        /* 0x03A3BA not.b $6209(a5) */
    wr8(m, a5 + 0x6209u, t);
    if (t & 0x80u) {                           /* 0x03A3BE bmi $3a3de */
        a1 = 0x00418A08u;                      /* 0x03A3DE lea $418a08.l,a1 */
        for (d7 = 0x2Fu; ; d7--) {             /* 0x03A3E4 move.w #$2f,d7 */
            a1 -= 0x180u;                      /* 0x03A3E8 lea -$180(a1),a1 */
            if (rd16(m, a1) == 0u) break;      /* 0x03A3EC tst.w (a1) ; 0x03A3EE beq */
            if (d7 == 0u) break;               /* 0x03A3F0 dbra d7 */
        }
        if (d7 == 0u && rd16(m, a1) != 0u) {   /* 0x03A3F4 list full (no capture reaches it yet, not counted) */
            r->d[7] = rd32(m, r->a[7]);        /* 0x03A3F4 move.l (a7)+,d7 */
            r->a[7] += 4u;
            r->a[1] = 0u;                      /* 0x03A3F6 suba.l a1,a1 */
            r->a[7] += 4u;                     /* 0x03A3FA rts */
            return 0;
        }
    } else {
        a1 = 0x00414208u;                      /* 0x03A3C0 lea $414208.l,a1 (no capture reaches it yet, not counted) */
        for (d7 = 0x2Fu; ; d7--) {             /* 0x03A3C6 move.w #$2f,d7 */
            if (rd16(m, a1) == 0u) break;      /* 0x03A3CA tst.w (a1) ; 0x03A3CC beq */
            a1 += 0x180u;                      /* 0x03A3CE lea $180(a1),a1 */
            if (d7 == 0u) break;               /* 0x03A3D2 dbra d7 */
        }
        if (d7 == 0u && rd16(m, a1) != 0u) {   /* 0x03A3D6 list full (no capture reaches it yet, not counted) */
            r->d[7] = rd32(m, r->a[7]);        /* 0x03A3D6 move.l (a7)+,d7 */
            r->a[7] += 4u;
            r->a[1] = 0u;                      /* 0x03A3D8 suba.l a1,a1 */
            r->a[7] += 4u;                     /* 0x03A3DC rts */
            return 0;
        }
    }

    wr16(m, a1, (uint16_t)r->d[3]);            /* 0x03A3FC move.w d3,(a1) */
    /* 0x03A3FE move.l $ec4c(pc,d3.w*4),$4(a1): base 0x03A400, tab 0x03904C */
    wr32(m, a1 + 4u, rd32(m, 0x03904Cu + (uint32_t)(int32_t)(int16_t)r->d[3] * 4u));
    wr32(m, a1 + 8u, r->d[0]);                 /* 0x03A406 movem.l d0-d2,$8(a1) */
    wr32(m, a1 + 0x0Cu, r->d[1]);
    wr32(m, a1 + 0x10u, r->d[2]);
    wr32(m, a1 + 0x40u, r->d[4]);              /* 0x03A40C move.l d4,$40(a1) */
    wr32(m, a1 + 0x3Cu, 0u);                   /* 0x03A410 clr.l $3c(a1) */
    wr16(m, a1 + 0x34u, 0u);                   /* 0x03A414 clr.w $34(a1) */
    wr16(m, a1 + 0x3Au, 0u);                   /* 0x03A418 clr.w $3a(a1) */
    wr16(m, a1 + 0x24u, 0x07FFu);              /* 0x03A41C move.w #$7ff,$24(a1) */
    wr16(m, a1 + 0x26u, 0x07FFu);              /* 0x03A422 move.w #$7ff,$26(a1) */
    r->d[7] = rd32(m, r->a[7]);                /* 0x03A428 move.l (a7)+,d7 */
    r->a[7] += 4u;
    r->a[1] = a1;                              /* 0x03A42A tst.l a1 */
    r->a[7] += 4u;                             /* 0x03A42C rts */
    return 0;
}

/* ROM 0x03BBAA: allocate a type-D0 sprite record with attributes D4 and link
 * it to the object at A4 (record $60 = &A4+8, $64 = template A0). */
static int sGl_03BBAA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[4] = rd32(m, a4 + 0x46u);             /* 0x03BBAA move.l $46(a4),d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (r->d[0] & 0xFFFFu); /* 0x03BBAE move.w d0,d4 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x000Bu;  /* 0x03BBB0 moveq #$b,d3 */
    push_long(m, r, 0x0003BBB8u);              /* 0x03BBB2 jsr $3a3b8.l */
    sGl_03A3B8(m, r);
    if (r->a[1] != 0u) {                       /* 0x03BBB8 beq.b $3bbc6 */
        wr32(m, r->a[1] + 0x64u, r->a[0]);     /* 0x03BBBA move.l a0,$64(a1) */
        r->a[0] = a4 + 8u;                     /* 0x03BBBE lea $8(a4),a0 */
        wr32(m, r->a[1] + 0x60u, r->a[0]);     /* 0x03BBC2 move.l a0,$60(a1) */
    }
    r->a[7] += 4u;                             /* 0x03BBC6 rts */
    return 0;
}

/* ROM 0x090234: ease the heading $224(A4) toward $222(A4), turn it into the
 * velocity target at $118/$11C, smooth $194/$198 and add them to the global
 * motion accumulators at A5-0x7f40 / A5-0x7f3c. */
static int sGl_090234(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x224u); /* 0x090234 move.w $224(a4),d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0200u;  /* 0x090238 move.w #$200,d1 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x222u);  /* 0x09023C move.b $222(a4),d2 */
    push_long(m, r, 0x00090246u);              /* 0x090240 jsr $3a982.l */
    Gl_03A982(m, r);
    wr16(m, a4 + 0x224u, (uint16_t)r->d[0]);   /* 0x090246 move.w d0,$224(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x224u);  /* 0x09024A move.b $224(a4),d0 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, a4 + 0x226u); /* 0x09024E move.w $226(a4),d2 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (r->d[0] & 0xFFu);    /* 0x090252 move.b d0,d1 */
    push_long(m, r, 0x0009025Au);              /* 0x090254 jsr $9e5e.l */
    sGl_009E5E(m, r);
    {   /* 0x09025A muls.w d2,d0 ; 0x09025C asr.l #$6,d0 */
        int32_t p = (int32_t)(int16_t)(r->d[0] & 0xFFFFu) * (int32_t)(int16_t)(r->d[2] & 0xFFFFu);
        r->d[0] = (uint32_t)(p >> 6);
    }
    wr32(m, a4 + 0x118u, r->d[0]);             /* 0x09025E move.l d0,$118(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[1] & 0xFFu);    /* 0x090262 move.b d1,d0 */
    push_long(m, r, 0x0009026Au);              /* 0x090264 jsr $9e4e.l */
    sGl_009E4E(m, r);
    {   /* 0x09026A muls.w d2,d0 ; 0x09026C asr.l #$6,d0 */
        int32_t p = (int32_t)(int16_t)(r->d[0] & 0xFFFFu) * (int32_t)(int16_t)(r->d[2] & 0xFFFFu);
        r->d[0] = (uint32_t)(p >> 6);
    }
    wr32(m, a4 + 0x11Cu, r->d[0]);             /* 0x09026E move.l d0,$11c(a4) */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x228u); /* 0x090272 move.w $228(a4),d1 */
    r->d[0] = rd32(m, a4 + 0x118u);            /* 0x090276 move.l $118(a4),d0 */
    r->d[0] -= rd32(m, a4 + 0x194u);           /* 0x09027A sub.l $194(a4),d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> (r->d[1] & 63u)); /* 0x09027E asr.l d1,d0 */
    wr32(m, a4 + 0x194u, rd32(m, a4 + 0x194u) + r->d[0]); /* 0x090280 add.l d0,$194(a4) */
    r->d[0] = rd32(m, a4 + 0x11Cu);            /* 0x090284 move.l $11c(a4),d0 */
    r->d[0] -= rd32(m, a4 + 0x198u);           /* 0x090288 sub.l $198(a4),d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> (r->d[1] & 63u)); /* 0x09028C asr.l d1,d0 */
    wr32(m, a4 + 0x198u, rd32(m, a4 + 0x198u) + r->d[0]); /* 0x09028E add.l d0,$198(a4) */
    r->d[0] = rd32(m, a4 + 0x194u);            /* 0x090292 move.l $194(a4),d0 */
    r->d[1] = rd32(m, a4 + 0x198u);            /* 0x090296 move.l $198(a4),d1 */
    wr32(m, a5 - 0x7F40u, rd32(m, a5 - 0x7F40u) + r->d[0]); /* 0x09029A add.l d0,-$7f40(a5) */
    wr32(m, a5 - 0x7F3Cu, rd32(m, a5 - 0x7F3Cu) + r->d[1]); /* 0x09029E add.l d1,-$7f3c(a5) */
    r->a[7] += 4u;                             /* 0x0902A2 rts */
    return 0;
}

int Gl_08D4F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t w;

    r->d[0] = 0u;                              /* 0x08D4F8 moveq #$0,d0 */
    r->a[0] = 0x000911B2u;                     /* 0x08D4FA lea $911b2(pc),a0 */
    push_long(m, r, 0x0008D504u);              /* 0x08D4FE jsr $3bbaa.l */
    sGl_03BBAA(m, r);

    wr16(m, a4 + 0x226u, 0x0880u);             /* 0x08D504 move.w #$880,$226(a4) */
    wr16(m, a4 + 0x228u, 0x0006u);             /* 0x08D50A move.w #$6,$228(a4) */
    wr16(m, a4 + 0x2F0u, 0x0186u);             /* 0x08D510 move.w #$186,$2f0(a4) */
    wr16(m, a4 + 0x2F6u, 0x00C8u);             /* 0x08D516 move.w #$c8,$2f6(a4) */
    wr16(m, a4 + 0x2F2u, 0x00FFu);             /* 0x08D51C move.w #$ff,$2f2(a4) */
    wr16(m, a4 + 0x2F4u, 0xFF05u);             /* 0x08D522 move.w #$ff05,$2f4(a4) */
    wr16(m, a4 + 0x2F8u, 0u);                  /* 0x08D528 clr.w $2f8(a4) */
    wr32(m, a4 + 0x04u, 0x0008D534u);          /* 0x08D52C move.l #$8d534,$4(a4) */
    if (rd16(m, a5 - 0x5CE4u) == 2u) {         /* 0x08D534 cmpi.w #$2,-$5ce4(a5) (no capture reaches it yet, not counted) */
        wr16(m, a4, 0u);                       /* 0x08D674 clr.w (a4) */
        r->a[7] += 4u;                         /* 0x08D676 rts */
        return 0;
    }

    r->d[0] = rd32(m, a4 + 0x08u);             /* 0x08D53E move.l $8(a4),d0 */
    r->d[1] = rd32(m, a4 + 0x0Cu);             /* 0x08D542 move.l $c(a4),d1 */
    r->d[2] = 0u;                              /* 0x08D546 moveq #$0,d2 */
    r->d[3] = 0u;                              /* 0x08D548 moveq #$0,d3 */
    push_long(m, r, 0x0008D550u);              /* 0x08D54A jsr $a6c2.l */
    Gl_00A6C2(m, r);
    if ((int16_t)(r->d[1] & 0xFFFFu) > 0x20) { /* 0x08D550 cmpi.w #$20,d1 ; 0x08D554 ble */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | (r->d[0] & 0xFFu);  /* 0x08D556 move.b d0,d1 */
        push_long(m, r, 0x0008D55Eu);          /* 0x08D558 jsr $9e5e.l */
        sGl_009E5E(m, r);
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);  /* 0x08D55E asr.l #$6,d0 */
        r->d[2] = r->d[0];                     /* 0x08D560 move.l d0,d2 */
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 1);  /* 0x08D562 asr.l #$1,d0 */
        r->d[0] += r->d[2];                    /* 0x08D564 add.l d2,d0 */
        r->d[0] -= rd32(m, a4 + 0x18u);        /* 0x08D566 sub.l $18(a4),d0 */
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);  /* 0x08D56A asr.l #$6,d0 */
        wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + r->d[0]); /* 0x08D56C add.l d0,$18(a4) */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[1] & 0xFFu);  /* 0x08D570 move.b d1,d0 */
        push_long(m, r, 0x0008D578u);          /* 0x08D572 jsr $9e4e.l */
        sGl_009E4E(m, r);
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);  /* 0x08D578 asr.l #$6,d0 */
        r->d[2] = r->d[0];                     /* 0x08D57A move.l d0,d2 */
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 1);  /* 0x08D57C asr.l #$1,d0 */
        r->d[0] += r->d[2];                    /* 0x08D57E add.l d2,d0 */
        r->d[0] -= rd32(m, a4 + 0x1Cu);        /* 0x08D580 sub.l $1c(a4),d0 */
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);  /* 0x08D584 asr.l #$6,d0 */
        wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + r->d[0]); /* 0x08D586 add.l d0,$1c(a4) */
    } else {                                   /* 0x08D58C (no capture reaches it yet, not counted) */
        r->d[0] = rd32(m, a4 + 0x18u);         /* 0x08D58C move.l $18(a4),d0 */
        r->d[1] = rd32(m, a4 + 0x1Cu);         /* 0x08D590 move.l $1c(a4),d1 */
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5);  /* 0x08D594 asr.l #$5,d0 */
        r->d[1] = (uint32_t)((int32_t)r->d[1] >> 5);  /* 0x08D596 asr.l #$5,d1 */
        wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) - r->d[0]); /* 0x08D598 sub.l d0,$18(a4) */
        wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) - r->d[1]); /* 0x08D59C sub.l d1,$1c(a4) */
        if ((int32_t)rd32(m, a4 + 0x18u) > 0 &&
            (int32_t)rd32(m, a4 + 0x18u) < 0x20) /* 0x08D5A0 tst.l ; 0x08D5A4 ble ; 0x08D5A6 cmpi.l #$20 ; 0x08D5AE bge */
            wr32(m, a4 + 0x18u, 0u);           /* 0x08D5B0 clr.l $18(a4) */
        if ((int32_t)rd32(m, a4 + 0x1Cu) > 0 &&
            (int32_t)rd32(m, a4 + 0x1Cu) < 0x20) /* 0x08D5B4 tst.l ; 0x08D5B8 ble ; 0x08D5BA cmpi.l #$20 ; 0x08D5C2 bge */
            wr32(m, a4 + 0x1Cu, 0u);           /* 0x08D5C4 clr.l $1c(a4) */
    }

    r->d[0] = rd32(m, a4 + 0x18u);             /* 0x08D5C8 move.l $18(a4),d0 */
    r->d[1] = rd32(m, a4 + 0x1Cu);             /* 0x08D5CC move.l $1c(a4),d1 */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]); /* 0x08D5D0 add.l d0,$8(a4) */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[1]); /* 0x08D5D4 add.l d1,$c(a4) */

    w = rd16(m, a4 + 0x2F0u);
    if ((int16_t)w > 0x3D && (int16_t)w <= 0x11D) { /* 0x08D5D8 cmpi.w #$3d ; 0x08D5DE ble ; 0x08D5E2 cmpi.w #$11d ; 0x08D5E8 bgt (no capture reaches it yet, not counted) */
        if ((int8_t)rd8(m, a4 + 0x2F4u) < 0) { /* 0x08D5EC tst.b $2f4(a4) ; 0x08D5F0 bpl */
            wr8(m, a4 + 0x2F5u, (uint8_t)(rd8(m, a4 + 0x2F5u) - 1u)); /* 0x08D5F2 subq.b #$1,$2f5(a4) */
            if ((int8_t)rd8(m, a4 + 0x2F5u) < 0) /* 0x08D5F6 bpl */
                wr8(m, a4 + 0x2F5u, 0u);       /* 0x08D5F8 move.b #$0,$2f5(a4) */
            wr8(m, a4 + 0x2F4u, rd8(m, a4 + 0x2F5u)); /* 0x08D5FE move.b $2f5(a4),$2f4(a4) */
            r->d[0] = rd32(m, a4 + 0x08u);     /* 0x08D604 movem.l $8(a4),d0-d2 */
            r->d[1] = rd32(m, a4 + 0x0Cu);
            r->d[2] = rd32(m, a4 + 0x10u);
            r->d[2] -= 0x100u;                 /* 0x08D60A subi.l #$100,d2 */
            r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0072u; /* 0x08D610 move.w #$72,d3 */
            r->d[4] = 0u;                      /* 0x08D614 moveq #$0,d4 */
            push_long(m, r, 0x0008D61Cu);      /* 0x08D616 jsr $3a3b8.l */
            sGl_03A3B8(m, r);
        }
        wr8(m, a4 + 0x2F4u, (uint8_t)(rd8(m, a4 + 0x2F4u) - 1u)); /* 0x08D61C subq.b #$1,$2f4(a4) */
    }

    if ((int16_t)rd16(m, a4 + 0x2F0u) >= 0xB4 &&   /* 0x08D620 cmpi.w #$b4 ; 0x08D626 blt (no capture reaches this block yet, not counted) */
        rd16(m, a4 + 0x2F6u) == 0u) {          /* 0x08D628 tst.w $2f6(a4) ; 0x08D62C bne */
        wr16(m, a4 + 0x2F6u, 0x00C8u);         /* 0x08D62E move.w #$c8,$2f6(a4) */
        r->d[0] = 0u;                          /* 0x08D634 moveq #$0,d0 */
        r->a[0] = 0x000911B2u;                 /* 0x08D636 lea $911b2(pc),a0 */
        push_long(m, r, 0x0008D640u);          /* 0x08D63A jsr $3bbaa.l */
        sGl_03BBAA(m, r);
    }
    wr16(m, a4 + 0x2F6u, (uint16_t)(rd16(m, a4 + 0x2F6u) - 1u)); /* 0x08D640 subq.w #$1,$2f6(a4) */
    push_long(m, r, 0x0008D648u);              /* 0x08D644 jsr $8d6ba(pc) */
    Gl_08D6BA(m, r);
    wr16(m, a4 + 0x2F8u, (uint16_t)(rd16(m, a4 + 0x2F8u) - 1u)); /* 0x08D648 subq.w #$1,$2f8(a4) */
    if ((int16_t)rd16(m, a4 + 0x2F8u) < 0) {   /* 0x08D64C bpl.b $8d668 */
        wr16(m, a4 + 0x2F8u, 0x006Eu);         /* 0x08D64E move.w #$6e,$2f8(a4) */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0x60u; /* 0x08D654 move.b #$60,d0 */
        if ((int32_t)rd32(m, a5 - 0x7F07u) >= 0)   /* 0x08D658 tst.l -$7f07(a5) ; 0x08D65C bmi */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(-(int8_t)(r->d[0] & 0xFFu)); /* 0x08D65E neg.b d0 (no capture reaches it yet, not counted) */
        wr8(m, a4 + 0x222u, (uint8_t)(rd8(m, a4 + 0x222u) + (r->d[0] & 0xFFu))); /* 0x08D660 */
        wr8(m, a4 + 0x224u, (uint8_t)(rd8(m, a4 + 0x224u) + (r->d[0] & 0xFFu))); /* 0x08D664 */
    }
    push_long(m, r, 0x0008D66Cu);              /* 0x08D668 jsr $90234(pc) */
    sGl_090234(m, r);
    wr16(m, a4 + 0x2F0u, (uint16_t)(rd16(m, a4 + 0x2F0u) - 1u)); /* 0x08D66C subq.w #$1,$2f0(a4) */
    /* 0x08D670 bra.w $8e556: tail jump, so 0x08E556's rts returns to our caller */
    Gl_08E556(m, r);
    return 0;
}
