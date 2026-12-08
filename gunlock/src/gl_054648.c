/* ROM 0x054648: handler of the arcing/homing object at A4 (per-frame). It
 * reseeds the two timers at 0x60/0x62(A4) and the radius at 0x68(A4), steers
 * the object with 0x4B638 (the sine/scale helper) around A4+0x6A, integrates
 * the velocity pair 0x18/0x1C(A4) into 0x8/0xC(A4), runs the bullet checks
 * (0x25632 / 0x30798) into the hit flash byte at 0x3A(A4) and draws the body
 * with 0x2DB44 (flat) or 0x29BD8 plus the 0x47E10/0x47E32 effect slots. */
#include "gl_auto.h"

/* 0x047E32: command builder tail used by 0x047E10 and called directly here.
 * Advances the slot cursor at (A3), looks the size word up in the script, runs
 * the dispatch word at 2(A3) through the table at 0x47E56 and jumps to the
 * emitter stored at 0xC(A3). */
static int h_47E32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d5 = r->d[5], d6;
    uint32_t a0;
    uint16_t w;
    int16_t sw;

    d2 += 0x00000100u;                          /* 0x047E32 addi.l #$100,d2 */
    a0 = rd32(m, a3 + 0x4u);                    /* 0x047E38 movea.l $4(a3),a0 (script cursor) */
    w = (uint16_t)(rd16(m, a3 + 0x0u) + 1u);    /* 0x047E3C addq.w #$1,(a3) */
    wr16(m, a3 + 0x0u, w);
    d6 = set_word(0u, w);                       /* 0x047E3E move.w (a3),d6 */
    w = rd16(m, a0 + (uint32_t)((int32_t)(int16_t)w * 2)); /* 0x047E40 move.w (a0,d6.w*2),d6 */
    d6 = set_word(d6, w);
    if ((int16_t)w < 0) {                       /* 0x047E44 bpl.s $47e4a */
        d6 = 0x00000000u;                       /* 0x047E46 moveq #$0,d6 */
        wr16(m, a3 + 0x0u, 0x0000u);            /* 0x047E48 clr.w (a3) */
    }
    d3 = (d3 << 16) | (d3 >> 16);               /* 0x047E4A swap d3 */
    d3 = set_word(d3, rd16(m, a3 + 0x2u));      /* 0x047E4C move.w $2(a3),d3 */

    sw = (int16_t)(d3 & 0xFFFFu);               /* 0x047E50 jmp ([$47e56,pc,d3.w*4]) */
    switch (sw) {
    case 0:                                     /* 0x047E6A */
        d6 = set_word(d6, (uint16_t)((uint16_t)d6 << 5));
        d5 = set_word(d5, (uint16_t)((uint16_t)d5 + 4u));
        d5 = set_word(d5, (uint16_t)((uint16_t)d5 & 0x00FFu));
        d5 = set_word(d5, (uint16_t)((uint16_t)d5 >> 3));
        break;
    case 1:                                     /* 0x047E76 */
        d6 = set_word(d6, (uint16_t)((uint16_t)d6 << 4));
        d5 = set_word(d5, (uint16_t)((uint16_t)d5 + 8u));
        d5 = set_word(d5, (uint16_t)((uint16_t)d5 & 0x00FFu));
        d5 = set_word(d5, (uint16_t)((uint16_t)d5 >> 4));
        break;
    case 2:                                     /* 0x047E82 */
        d3 = set_word(d3, (uint16_t)d6);
        d6 = set_word(d6, (uint16_t)((uint16_t)d6 << 3));
        d6 = set_word(d6, (uint16_t)((uint16_t)d6 - (uint16_t)d3));
        break;
    case 3:                                     /* 0x047E8A */
        d3 = set_word(d3, (uint16_t)d6);
        d6 = set_word(d6, (uint16_t)((uint16_t)d6 << 3));
        d6 = set_word(d6, (uint16_t)((uint16_t)d6 - (uint16_t)d3));
        d3 = set_word(d3, (uint16_t)d5);
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 >> 8));
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 & 0x00F0u));
        d5 = set_word(d5, (uint16_t)((uint16_t)d5 & 0x000Fu));
        d5 = (d5 << 16) | (d5 >> 16);           /* swap d5 */
        d5 = set_word(d5, (uint16_t)d3);
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 >> 3));
        d5 = set_word(d5, (uint16_t)((uint16_t)d5 - (uint16_t)d3));
        d6 = set_word(d6, (uint16_t)((uint16_t)d6 + (uint16_t)d5));
        d5 = (d5 << 16) | (d5 >> 16);           /* swap d5 */
        break;
    case 4: {                                   /* 0x047EAA exg.l d5,d6 */
        uint32_t t = d5;
        d5 = d6;
        d6 = t;
        d6 = set_word(d6, (uint16_t)((uint16_t)d6 + (uint16_t)d6));
        break;
    }
    default:
        return -1;
    }

    d3 = set_word(d3, (uint16_t)d6);            /* 0x047EAE move.w d6,d3 */
    d6 = set_word(d6, (uint16_t)((uint16_t)d6 << 2));       /* 0x047EB0 */
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 + (uint16_t)d3)); /* 0x047EB2 */
    d6 = set_word(d6, (uint16_t)((uint16_t)d6 + (uint16_t)d3)); /* 0x047EB4 */
    d3 = (d3 << 16) | (d3 >> 16);               /* 0x047EB6 swap d3 */
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 & 0x00C0u));  /* 0x047EB8 */
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 + 0x0012u));  /* 0x047EBC */
    a0 = rd32(m, a3 + 0x8u) + (uint32_t)(int32_t)(int16_t)(d6 & 0xFFFFu); /* 0x047EC0/0x047EC4 */
    a3 = rd32(m, a3 + 0xCu);                    /* 0x047EC6 ; 0x047ECA jmp (a3) */

    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2;
    r->d[3] = d3; r->d[5] = d5; r->d[6] = d6;
    r->a[0] = a0; r->a[3] = a3;

    switch (a3) {
    case 0x0002A04Eu: return Gl_02A04E(m, r);
    case 0x00029BD8u: return Gl_029BD8(m, r);
    case 0x0002D244u: return Gl_02D244(m, r);
    case 0x0002DB44u: return Gl_02DB44(m, r);
    case 0x0002DE44u: return Gl_02DE44(m, r);
    case 0x0002D284u: return Gl_02D284(m, r);
    case 0x0002DE84u: return Gl_02DE84(m, r);
    default: return -1;                         /* 0x2DB84 is not translated */
    }
}

/* 0x047E10: add the object position to the command coordinates and fall
 * through into 0x047E32. */
static int h_47E10(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] += rd32(m, a4 + 0x8u);              /* 0x047E10 add.l $8(a4),d0 */
    r->d[1] += rd32(m, a4 + 0xCu);              /* 0x047E14 add.l $c(a4),d1 */
    r->d[2] = rd32(m, a4 + 0x10u);              /* 0x047E18 move.l $10(a4),d2 */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u)); /* 0x047E1C move.w $46(a4),d3 */
    return h_47E32(m, r);                       /* 0x047E20 bra.s $47e32 */
}

/* 0x030798: count the live "bullet" slots flagged in the mask bytes at
 * 0x3C(A4) / 0x3E(A4); D1 = 0x10 per live slot. Returns 1 when D1 != 0 (the Z
 * flag the caller's `beq` sees after the rts). */
static int h_30798(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], a0, a1;
    uint16_t d0, d2, d1 = 0u;
    uint8_t sel;

    push_long(m, r, ret);                       /* jsr return address */
    a0 = a4 + 0x3Cu;                            /* 0x030798 lea $3c(a4),a0 */
    r->a[0] = a0;
    r->d[1] = 0x00000000u;                      /* 0x03079C moveq #$0,d1 */
    sel = rd8(m, a0);                           /* 0x03079E move.b (a0),d3 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | sel;
    if (sel != 0u) {                            /* 0x0307A0 beq.s $307c6 */
        a1 = a5 + 0x4648u;                      /* 0x0307A2 lea $4648(a5),a1 */
        d0 = 0u;
        d2 = 8u;
        for (;;) {
            if ((sel & (uint8_t)(1u << (d0 & 7u))) != 0u && /* 0x0307AA btst.l d0,(a0) */
                rd16(m, a1) != 0u &&                       /* 0x0307AE tst.w (a1) */
                rd8(m, a5 - 0x34EEu) != 0u)                /* 0x0307B2 tst.b -$34ee(a5) */
                d1 = (uint16_t)(d1 + 0x10u);               /* 0x0307B8 addi.w #$10,d1 */
            a1 += 0x1C0u;                       /* 0x0307BC lea $1c0(a1),a1 */
            d0 = (uint16_t)(d0 + 1u);           /* 0x0307C0 addq.w #$1,d0 */
            if (d0 >= d2)                       /* 0x0307C2 cmp.w d2,d0 ; 0x0307C4 bcs.s */
                break;
        }
        r->a[1] = a1;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    }
    sel = rd8(m, a0 + 0x2u);                    /* 0x0307C6 move.b $2(a0),d3 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | sel;
    if (sel != 0u) {                            /* 0x0307CA beq.s $307f0 */
        a1 = a5 + 0x5448u;                      /* 0x0307CC lea $5448(a5),a1 */
        d0 = 0u;
        d2 = 8u;
        for (;;) {
            if ((sel & (uint8_t)(1u << (d0 & 7u))) != 0u &&
                rd16(m, a1) != 0u &&
                rd8(m, a5 - 0x34EEu) != 0u)
                d1 = (uint16_t)(d1 + 0x10u);    /* 0x0307E2 addi.w #$10,d1 */
            a1 += 0x1C0u;                       /* 0x0307E6 */
            d0 = (uint16_t)(d0 + 1u);           /* 0x0307EA */
            if (d0 >= d2)                       /* 0x0307EC/0x0307EE bcs.s */
                break;
        }
        r->a[1] = a1;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->a[7] += 4u;                              /* 0x0307F2 rts (flags: tst.w d1) */
    return (d1 != 0u);
}

int Gl_054648(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t w;
    uint8_t b;

    wr32(m, a4 + 0x4u, 0x0005466Eu);            /* 0x054648 move.l #$5466e,$4(a4) */
    w = rd16(m, a5 - 0x5CF0u);                  /* 0x054650 move.w -$5cf0(a5),d0 */
    w = (uint16_t)((uint16_t)(w + 3u) >> 3);    /* 0x054654 addq.w #$3 ; 0x054656 lsr.w #$3 */
    w = (uint16_t)(w + 1u);                     /* 0x054658 addq.w #$1,d0 */
    wr16(m, a4 + 0x62u, w);                     /* 0x05465A move.w d0,$62(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;

    w = rd16(m, a5 - 0x5CF0u);                  /* 0x05465E move.w -$5cf0(a5),d0 */
    w = (uint16_t)(w >> 1);                     /* 0x054662 lsr.w #$1,d0 */
    w = (uint16_t)(0u - w);                     /* 0x054664 neg.w d0 */
    w = (uint16_t)(w + 0x000Eu);                /* 0x054666 addi.w #$e,d0 */
    wr16(m, a4 + 0x60u, w);                     /* 0x05466A move.w d0,$60(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;

    w = (uint16_t)(rd16(m, a4 + 0x68u) - 0x000Cu); /* 0x05466E subi.w #$c,$68(a4) */
    if ((int16_t)w < 0x00E0)                    /* 0x054674 cmpi.w #$e0 ; 0x05467A bge.s */
        w = 0x00E0u;                            /* 0x05467C move.w #$e0,$68(a4) */
    wr16(m, a4 + 0x68u, w);

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x6Cu); /* 0x054682 move.w $6c(a4),d0 */
    w = (uint16_t)((int16_t)r->d[0] >> 1);      /* 0x054686 asr.w #$1,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    wr16(m, a4 + 0x6Au, (uint16_t)(rd16(m, a4 + 0x6Au) + w)); /* 0x054688 add.w d0,$6a(a4) */

    b = rd8(m, a4 + 0x6Au);                     /* 0x05468C move.b $6a(a4),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x68u); /* 0x054690 move.w $68(a4),d1 */
    push_long(m, r, 0x5469Au);                  /* 0x054694 jsr $4b638.l */
    Gl_04B638(m, r);

    r->d[0] -= rd32(m, a4 + 0x18u);             /* 0x05469A sub.l $18(a4),d0 */
    r->d[1] -= rd32(m, a4 + 0x1Cu);             /* 0x05469E sub.l $1c(a4),d1 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5);/* 0x0546A2 asr.l #$5,d0 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 5);/* 0x0546A4 asr.l #$5,d1 */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + r->d[0]); /* 0x0546A6 */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + r->d[1]); /* 0x0546AA */

    r->d[0] = rd32(m, a4 + 0x18u);              /* 0x0546AE movem.l $18(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x1Cu);
    wr32(m, a4 + 0x8u, rd32(m, a4 + 0x8u) + r->d[0]);   /* 0x0546B4 add.l d0,$8(a4) */
    wr32(m, a4 + 0xCu, rd32(m, a4 + 0xCu) + r->d[1]);   /* 0x0546B8 add.l d1,$c(a4) */

    w = (uint16_t)(rd16(m, a4 + 0x60u) - 1u);   /* 0x0546BC subq.w #$1,$60(a4) */
    wr16(m, a4 + 0x60u, w);
    if ((int16_t)w >= 0)                        /* 0x0546C0 bpl.w $54752 */
        goto hit_check;

    w = (uint16_t)(rd16(m, a4 + 0x62u) - 1u);   /* 0x0546C4 subq.w #$1,$62(a4) */
    wr16(m, a4 + 0x62u, w);
    if ((int16_t)w >= 0) {                      /* 0x0546C8 bmi.s $546fc */
        w = rd16(m, a5 - 0x5CF0u);              /* 0x0546CA move.w -$5cf0(a5),d0 */
        w = (uint16_t)(w >> 2);                 /* 0x0546CE lsr.w #$2,d0 */
        w = (uint16_t)(0u - w);                 /* 0x0546D0 neg.w d0 */
        w = (uint16_t)(w + 7u);                 /* 0x0546D2 addq.w #$7,d0 */
        if (rd16(m, a4 + 0x62u) == 0u)          /* 0x0546D4 tst.w $62(a4) ; 0x0546D8 bne.s */
            w = (uint16_t)(w + 4u);             /* 0x0546DA addi.w #$4,d0 */
        wr16(m, a4 + 0x60u, w);                 /* 0x0546DE move.w d0,$60(a4) */
        r->d[0] = rd32(m, a4 + 0x8u);           /* 0x0546E2 movem.l $8(a4),d0-d1 */
        r->d[1] = rd32(m, a4 + 0xCu);
        r->d[4] = 0x00050002u;                  /* 0x0546E8 move.l #$50002,d4 */
        r->a[0] = a4 + 0x8u;                    /* 0x0546EE lea $8(a4),a0 */
        push_long(m, r, 0x546F8u);              /* 0x0546F2 jsr $3c6b8.l */
        Gl_03C6B8(m, r);
        goto hit_check;                         /* 0x0546F8 bra.w $54752 */
    }

    /* 0x0546FC: second phase; no capture reaches it yet */
    return -1;

hit_check:
    /* 0x054752 */
    wr8(m, a4 + 0x3Bu, 0x00u);                  /* 0x054752 sf.b $3b(a4) */
    if (rd32(m, a4 + 0x10u) == 0u) {            /* 0x054756 tst.l $10(a4) ; 0x05475A bne.s */
        push_long(m, r, 0x54762u);              /* 0x05475C jsr $25632.l */
        Gl_025632(m, r);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)r->d[1]; /* 0x054762 move.w d1,d0 */
        if ((uint16_t)r->d[0] != 0u) {          /* 0x054764 beq.s $54776 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] & 0x3FFFu);
            wr16(m, a4 + 0x36u, (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[0]));
            if ((int16_t)rd16(m, a4 + 0x36u) < 0)   /* 0x05476E bmi.w $548f6 */
                return -1;
            wr8(m, a4 + 0x3Bu, 0xFFu);          /* 0x054772 st.b $3b(a4) */
        }
    }

    if (h_30798(m, r, 0x5477Cu) != 0) {         /* 0x054776 jsr $30798.l ; 0x05477C beq.s */
        wr16(m, a4 + 0x36u, (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[1]));
        if ((int16_t)rd16(m, a4 + 0x36u) < 0)   /* 0x054782 bmi.w $54914 */
            return -1;
        wr8(m, a4 + 0x3Bu, 0xFFu);              /* 0x054786 st.b $3b(a4) */
    }

    /* 0x05478A: flash / colour select */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u); /* 0x05478A move.w $46(a4),d3 */
    b = (uint8_t)((rd8(m, a4 + 0x3Au) == 0u) ? 0xFFu : 0x00u); /* 0x05478E/0x054792 seq.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    b = (uint8_t)(b & rd8(m, a4 + 0x3Bu));      /* 0x054794 and.b $3b(a4),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    wr8(m, a4 + 0x3Au, (uint8_t)((b != 0u) ? 0xFFu : 0x00u)); /* 0x054798 sne.b $3a(a4) */
    if (b != 0u)                                /* 0x05479C beq.s $547a0 */
        r->d[3] = 0x00000002u;                  /* 0x05479E moveq #$2,d3 */

    /* 0x0547A0: sprite body */
    r->d[0] = rd32(m, a4 + 0x8u);               /* 0x0547A0 movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0xCu);
    r->d[2] = rd32(m, a4 + 0x10u);
    if (r->d[2] != 0u)                          /* 0x0547A6 tst.l d2 ; 0x0547A8 bne.s */
        return -1;                              /* 0x0547CE (no capture reaches it yet) */

    r->d[5] = 0u;                               /* 0x0547AA moveq #$0,d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x38u); /* 0x0547AC move.b $38(a4),d5 */
    b = (uint8_t)((uint8_t)(r->d[5] & 0xFFu) + 8u);         /* 0x0547B0 addq.b #$8,d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | b;
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((uint16_t)(b) >> 4); /* 0x0547B2 lsr.w #$4,d5 */
    r->a[0] = 0x000C1C08u;                      /* 0x0547B4 lea $c1c08.l,a0 */
    push_long(m, r, 0x547C0u);                  /* 0x0547BA jsr $2db44.l */
    Gl_02DB44(m, r);

    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);     /* 0x0547C0 movem.w d0-d1,$24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x44u, 0x00u);                  /* 0x0547C6 clr.b $44(a4) */

    /* 0x0548B0: on-screen test */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x24u); /* 0x0548B0 movem.w $24(a4),d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x26u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + 0x00C0u); /* 0x0548B6 */
    if ((uint16_t)r->d[0] > 0x0180u)            /* 0x0548BA cmpi.w #$180,d0 ; 0x0548BE bhi.s */
        return -1;                              /* 0x0548CA jsr $30880 (no capture reaches it yet) */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] + 0x00E0u); /* 0x0548C0 */
    if ((uint16_t)r->d[1] > 0x01C0u)            /* 0x0548C4 cmpi.w #$1c0,d1 ; 0x0548C8 bls.s */
        return -1;                              /* 0x0548CA jsr $30880 (no capture reaches it yet) */

    /* 0x0548D4 */
    if ((int16_t)rd16(m, a4 + 0x36u) < 0) {     /* 0x0548D4 tst.w $36(a4) ; 0x0548D8 bmi.s */
        r->a[7] += 4u;                          /* 0x0548F4 rts */
        return 0;
    }
    if (rd32(m, a4 + 0x10u) == 0u)              /* 0x0548DA tst.l $10(a4) ; 0x0548DE bne.s */
        return Gl_030738(m, r);                 /* 0x0548E0 jmp $30738.l */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0004u;/* 0x0548E6 move.w #$4,d2 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x44u); /* 0x0548EA move.b $44(a4),d4 */
    return Gl_03058A(m, r);                     /* 0x0548EE jmp $3058a.l */
}
