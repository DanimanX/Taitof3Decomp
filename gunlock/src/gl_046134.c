/* ROM 0x046134: entry of the third shadow handler; if bit 1 of A4+0x6C is
 * clear it just runs the shared 0x0464F4 body, otherwise it arms the 0x046158
 * sub-state (A4+0x172 from the A5-0x5CF0 speed, A4+0x170 = 0) and falls into it. */
#include "gl_auto.h"

/* ROM 0x009E5E: D0.l = (int16)0x9F76[(uint8)D0] (cosine table), A0 = 0x9F76. */
static void sub_9E5E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);                        /* 0x009E62 andi.w #$ff, d0 */

    r->a[0] = 0x00009F76u;                                             /* 0x009E5E lea.l $9f76(pc), a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, 0x00009F76u + (uint32_t)idx * 2u); /* 0x009E66 move.w (a0,d0.w*2), d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x009E6A ext.l d0 */
    r->a[7] += 4u;                                                     /* 0x009E6C rts */
}

/* ROM 0x009E4E: D0.l = (int16)0x9EF6[(uint8)D0] (sine table), A0 = 0x9EF6. */
static void sub_9E4E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);                        /* 0x009E52 andi.w #$ff, d0 */

    r->a[0] = 0x00009EF6u;                                             /* 0x009E4E lea.l $9ef6(pc), a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, 0x00009EF6u + (uint32_t)idx * 2u); /* 0x009E56 move.w (a0,d0.w*2), d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x009E5A ext.l d0 */
    r->a[7] += 4u;                                                     /* 0x009E5C rts */
}

/* ROM 0x03C830: build one shadow sprite: pick the frame via 0x03C61C, scale the
 * 0x3C59C table entry by the sin/cos of D5 and store the two 0x14/0x18(a1)
 * offsets. A zero A5-0x34EF kills the record (long 0xFFFFFFFF at (a1), a1 = 0). */
static int sub_3C830(const f3mem_t *m, f3regs_t *r)
{

    push_long(m, r, 0x03C834u);                                       /* 0x03C830 jsr $3c61c(pc) */
    if (Gl_03C61C(m, r) < 0)
        return -1;
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(r->d[4] & 0x0003u); /* 0x03C834 andi.w #$3,d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) |
              (uint16_t)((r->d[4] & 0xFFFFu) << 4);                   /* 0x03C838 lsl.w #$4,d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) |
              (uint16_t)((r->d[4] & 0xFFFFu) + rd16(m, r->a[5] - 0x5CF0u)); /* 0x03C83A add.w -$5cf0(a5),d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) |
              rd16(m, 0x0003C59Cu + (uint32_t)((uint32_t)(int32_t)(int16_t)r->d[4] * 2u)); /* 0x03C83E move.w $fd5c(pc,d4.w*2),d4 */
    if (rd8(m, r->a[5] - 0x34EFu) == 0u) {                            /* 0x03C844 tst.b -$34ef(a5) ; 0x03C848 beq.w $3c87a */
        wr32(m, r->a[1], 0xFFFFFFFFu);                                /* 0x03C87A move.l #$ffffffff,(a1) */
        r->a[1] = 0u;                                                 /* 0x03C880 suba.l a1,a1 */
        r->a[7] += 4u;                                                /* 0x03C884 rts */
        return 0;
    }

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[5] & 0xFFu);             /* 0x03C84C move.b d5,d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (r->d[0] & 0xFFu);             /* 0x03C84E move.b d0,d1 */
    push_long(m, r, 0x03C856u);                                       /* 0x03C850 jsr $9e5e.l */
    sub_9E5E(m, r);
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)r->d[4]); /* 0x03C856 muls.w d4,d0 */
    r->d[0] = r->d[0] << 6;                                           /* 0x03C858 asl.l #$6,d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x03C85A swap d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x03C85C ext.l d0 */
    wr32(m, r->a[1] + 0x14u, r->d[0]);                                /* 0x03C85E move.l d0,$14(a1) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[1] & 0xFFu);             /* 0x03C862 move.b d1,d0 */
    push_long(m, r, 0x03C86Au);                                       /* 0x03C864 jsr $9e4e.l */
    sub_9E4E(m, r);
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)r->d[4]); /* 0x03C86A muls.w d4,d0 */
    r->d[0] = r->d[0] << 6;                                           /* 0x03C86C asl.l #$6,d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x03C86E swap d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x03C870 ext.l d0 */
    wr32(m, r->a[1] + 0x18u, r->d[0]);                                /* 0x03C872 move.l d0,$18(a1) */
    r->a[7] += 4u;                                                    /* 0x03C878 rts (after tst.l a1) */
    return 0;
}
/* ROM 0x0464F4: frame body of the third shadow object (a copy of 0x045CF8 with
 * the A4+0x148..0x172 fields): integrate A4+0x160..0x168 into A4+0x148..0x150,
 * run the hit checks (0x25676 / 0x0307F8) and draw through 0x029BD8 / 0x02DB44,
 * then hand the sprite setup to 0x030446 (A4+0x150 set) or 0x0306E6. */
static int sub_464F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d2;
    uint16_t w;

    if (rd8(m, a4 + 0x0174u) == 0u) {                                 /* 0x0464F4 tst.b $174(a4) ; 0x0464F8 bne */
        r->d[0] = rd32(m, a4 + 0x08u) + rd32(m, a4 + 0x160u);          /* 0x0464FA movem.l $8(a4),d0-d2 */
        r->d[1] = rd32(m, a4 + 0x0Cu) + rd32(m, a4 + 0x164u);          /* 0x046504 add.l $164(a4),d1 */
        r->d[2] = rd32(m, a4 + 0x10u) + rd32(m, a4 + 0x168u);          /* 0x046508 add.l $168(a4),d2 */
        wr32(m, a4 + 0x148u, r->d[0]);                                /* 0x04650C movem.l d0-d2,$148(a4) */
        wr32(m, a4 + 0x14Cu, r->d[1]);
        wr32(m, a4 + 0x150u, r->d[2]);
    } else {
        r->d[0] = (uint32_t)((int32_t)rd32(m, a4 + 0x154u) >> 4);      /* 0x046514 movem.l $154(a4),d0-d2 ; asr.l #4 */
        r->d[1] = (uint32_t)((int32_t)rd32(m, a4 + 0x158u) >> 4);
        r->d[2] = (uint32_t)((int32_t)rd32(m, a4 + 0x15Cu) >> 4);
        wr32(m, a4 + 0x154u, rd32(m, a4 + 0x154u) - r->d[0]);          /* 0x046520 sub.l d0,$154(a4) */
        wr32(m, a4 + 0x158u, rd32(m, a4 + 0x158u) - r->d[1]);          /* 0x046524 */
        wr32(m, a4 + 0x15Cu, rd32(m, a4 + 0x15Cu) - r->d[2]);          /* 0x046528 */
        r->d[0] = rd32(m, a4 + 0x154u);                                /* 0x04652C movem.l $154(a4),d0-d2 */
        r->d[1] = rd32(m, a4 + 0x158u);
        r->d[2] = rd32(m, a4 + 0x15Cu);
        wr32(m, a4 + 0x148u, rd32(m, a4 + 0x148u) + r->d[0]);          /* 0x046532 add.l d0,$148(a4) */
        wr32(m, a4 + 0x14Cu, rd32(m, a4 + 0x14Cu) + r->d[1]);          /* 0x046536 */
        wr32(m, a4 + 0x150u, rd32(m, a4 + 0x150u) + r->d[2]);          /* 0x04653A */
    }

    if ((int16_t)rd16(m, a4 + 0x013Au) < 0) {                         /* 0x04653E tst.w $13a(a4) ; 0x046542 bmi.w $46636 */
        goto e36;
    }
    if (rd32(m, a4 + 0x0150u) != 0u) {                                /* 0x046546 tst.l $150(a4) ; 0x04654A bne.w $4660a */
        goto e0a;
    }
    if (rd8(m, a4 + 0x0142u) != 0u) {                                 /* 0x04654E tst.b $142(a4) ; 0x046552 bne */
        goto dac;
    }
    /* 0x046554..0x046572: first hit box, then 0x025676. */
    r->d[2] = rd32(m, a4 + 0x148u);
    r->d[4] = rd32(m, a4 + 0x14Cu);
    r->d[3] = r->d[2];
    r->d[5] = r->d[4];
    r->d[2] -= 0x00001200u;
    r->d[3] += 0x00000800u;
    r->d[4] -= 0x00002800u;
    r->d[5] -= 0x00001000u;
    push_long(m, r, 0x04657Eu);                                       /* 0x046578 jsr $25676.l */
    push_long(m, r, 0x02567Au);                                       /* 0x025676 jsr $256aa(pc) */
    if (Gl_0256AA(m, r) < 0)
        return -1;
    if (Gl_025930(m, r) < 0)                                          /* 0x02567A bra.w $25930 (rts pops 0x4657E) */
        return -1;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu);          /* 0x04657E move.w d1,d0 */
    if ((r->d[1] & 0xFFFFu) == 0u) {                                  /* 0x046580 beq.b $465ac */
        goto dac;
    }
    if (rd8(m, a4 + 0x006Fu) == 0u) {                                 /* 0x046582 tst.b $6f(a4) ; 0x046586 bne */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] & 0x3FFFu); /* 0x046588 andi.w #$3fff,d0 */
        w = (uint16_t)(rd16(m, a4 + 0x013Au) - (uint16_t)(r->d[0] & 0xFFFFu));
        wr16(m, a4 + 0x013Au, w);                                     /* 0x04658C sub.w d0,$13a(a4) */
        if ((w & 0x8000u) != 0u) {
            return -1;                                                /* 0x046590 bmi.w $466e6 (0x0466E6 path) */
        }
        if ((int16_t)rd16(m, a4 + 0x013Au) <= 0x27) {
            return -1;                                                /* 0x04659C jsr $466be(pc) (0x0466BE path) */
        }
    }
    /* 0x0465A0 */
    if ((int16_t)rd16(m, a4 + 0x0140u) >= 0) {                        /* 0x0465A0 tst.w $140(a4) ; 0x0465A4 bpl.b $465ac */
        goto dac;
    }
    wr16(m, a4 + 0x0140u, 0x0001u);                                   /* 0x0465A6 move.w #$1,$140(a4) */

dac:
    /* 0x0465AC..0x0465CA (second hit box). */
    r->d[2] = rd32(m, a4 + 0x148u);
    r->d[4] = rd32(m, a4 + 0x14Cu);
    r->d[3] = r->d[2];
    r->d[5] = r->d[4];
    r->d[2] -= 0x00001000u;
    r->d[3] += 0x00001000u;
    r->d[4] -= 0x00001000u;
    r->d[5] += 0x00002600u;
    push_long(m, r, 0x04660Au);                                       /* 0x0465D0 jsr $25676.l */
    push_long(m, r, 0x02567Au);                                       /* 0x025676 jsr $256aa(pc) */
    if (Gl_0256AA(m, r) < 0)
        return -1;
    if (Gl_025930(m, r) < 0)                                          /* 0x02567A bra.w $25930 (rts pops 0x4660A) */
        return -1;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu);          /* 0x0465D6 move.w d1,d0 */
    if ((r->d[1] & 0xFFFFu) == 0u) {                                  /* 0x0465D8 beq.b $4660a */
        goto e0a;
    }
    if (rd8(m, a4 + 0x006Fu) == 0u) {                                 /* 0x0465DA tst.b $6f(a4) ; 0x0465DE bne */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] & 0x3FFFu); /* 0x0465E0 andi.w #$3fff,d0 */
        w = (uint16_t)(rd16(m, a4 + 0x013Au) - (uint16_t)(r->d[0] & 0xFFFFu));
        wr16(m, a4 + 0x013Au, w);                                     /* 0x0465E4 sub.w d0,$13a(a4) */
        if ((w & 0x8000u) != 0u) {
            return -1;                                                /* 0x0465E8 bmi.w $466e6 (0x0466E6 path) */
        }
        if (rd8(m, a4 + 0x0142u) == 0u && (int16_t)rd16(m, a4 + 0x013Au) <= 0x27) {
            return -1;                                                /* 0x0465FA jsr $466be(pc) (0x0466BE path) */
        }
    }
    if ((int16_t)rd16(m, a4 + 0x0140u) >= 0) {                        /* 0x0465FE tst.w $140(a4) ; 0x046602 bpl.b $4660a */
        goto e0a;
    }
    wr16(m, a4 + 0x0140u, 0x0001u);                                   /* 0x046604 move.w #$1,$140(a4) */

e0a:
    r->a[0] = a4 + 0x016Cu;                                           /* 0x04660A lea.l $16c(a4),a0 */
    push_long(m, r, 0x046614u);                                       /* 0x04660E jsr $307f8.l */
    if (Gl_0307F8(m, r) < 0)
        return -1;
    if ((r->d[1] & 0xFFFFu) == 0u) {                                  /* 0x046614 beq.b $46636 */
        goto e36;
    }
    if (rd8(m, a4 + 0x006Fu) == 0u) {                                 /* 0x046616 tst.b $6f(a4) ; 0x04661A bne */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[1] & 0x3FFFu); /* 0x04661C move.w d1,d0 ; 0x04661E andi.w #$3fff */
        w = (uint16_t)(rd16(m, a4 + 0x013Au) - (uint16_t)(r->d[0] & 0xFFFFu));
        wr16(m, a4 + 0x013Au, w);                                     /* 0x046622 sub.w d0,$13a(a4) */
        if ((w & 0x8000u) != 0u) {
            return -1;                                                /* 0x046626 bmi.w $466e6 (0x0466E6 path) */
        }
    }
    if ((int16_t)rd16(m, a4 + 0x0140u) >= 0) {                        /* 0x04662A tst.w $140(a4) ; 0x04662E bpl.b $46636 */
        goto e36;
    }
    wr16(m, a4 + 0x0140u, 0x0001u);                                   /* 0x046630 move.w #$1,$140(a4) */

e36:
    r->a[0] = 0x000C144Au;                                            /* 0x046636 lea.l $c144a.l,a0 */
    r->d[3] = 0x0000002Au;                                            /* 0x04663C moveq #$2a,d3 */
    if (rd32(m, a4 + 0x0150u) != 0u) {                                /* 0x04663E tst.l $150(a4) ; 0x046642 beq */
        r->d[3] = 0x00000030u;                                        /* 0x046644 moveq #$30,d3 */
    }
    w = rd16(m, a4 + 0x0140u);                                        /* 0x046646 tst.w $140(a4) ; 0x04664A bmi.b $46654 */
    if ((w & 0x8000u) == 0u) {
        w = (uint16_t)(w - 1u);
        wr16(m, a4 + 0x0140u, w);                                     /* 0x04664C subq.w #$1,$140(a4) */
        if ((w & 0x8000u) == 0u) {
            r->d[3] = 0x00000002u;                                    /* 0x046652 moveq #$2,d3 */
        }
    }

    r->d[5] = 0x00000000u;                                            /* 0x046654 moveq #$0,d5 */
    if (rd8(m, a4 + 0x0142u) != 0u) {                                 /* 0x046656 tst.b $142(a4) ; 0x04665A beq */
        r->d[5] = 0x00000001u;                                        /* 0x04665C moveq #$1,d5 */
    }
    d2 = rd32(m, a4 + 0x0150u);                                       /* 0x04665E move.l $150(a4),d2 */
    r->d[2] = d2;
    r->d[0] = rd32(m, a4 + 0x148u);                                   /* 0x046664/0x046672 movem.l $148(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x14Cu);
    if (d2 == 0u) {
        push_long(m, r, 0x046670u);                                   /* 0x04666A jsr $2db44.l */
        if (Gl_02DB44(m, r) < 0)
            return -1;
    } else {
        push_long(m, r, 0x04667Eu);                                   /* 0x046678 jsr $29bd8.l */
        if (Gl_029BD8(m, r) < 0)
            return -1;
    }

    wr16(m, a4 + 0x0144u, (uint16_t)r->d[0]);                         /* 0x04667E movem.w d0-d1,$144(a4) */
    wr16(m, a4 + 0x0146u, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x0143u, (uint8_t)r->d[4]);                           /* 0x046684 move.b d4,$143(a4) */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, a4 + 0x013Au);        /* 0x046688 move.w $13a(a4),d2 */
    if ((r->d[2] & 0x8000u) != 0u) {                                  /* 0x04668C bmi.b $466bc */
        r->a[7] += 4u;                                                /* 0x0466BC rts */
        return 0;
    }
    r->a[0] = a4 + 0x016Cu;                                           /* 0x04668E lea.l $16c(a4),a0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x0144u);      /* 0x046692 movem.w $144(a4),d0-d1 (sign-extended) */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x0146u);
    r->d[5] = rd32(m, a4 + 0x148u);                                   /* 0x046698 movem.l $148(a4),d5-d7 */
    r->d[6] = rd32(m, a4 + 0x14Cu);
    r->d[7] = rd32(m, a4 + 0x150u);
    if (r->d[7] == 0u) {                                              /* 0x04669E tst.l d7 ; 0x0466A0 bne */
        return Gl_0306E6(m, r);                                       /* 0x0466A2 jmp $306e6.l (tail, pops our PC) */
    }
    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);                      /* 0x0466A8 swap d2 ; 0x0466AA move.w #$2,d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0002u;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0006u;                      /* 0x0466AE move.w #$6,d3 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x0143u);         /* 0x0466B2 move.b $143(a4),d4 */
    return Gl_030446(m, r);                                           /* 0x0466B6 jmp $30446.l (tail, pops our PC) */
}

static int sub_46158(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    w = (uint16_t)(rd16(m, a4 + 0x0170u) - 1u);                        /* 0x046158 subq.w #$1,$170(a4) */
    wr16(m, a4 + 0x0170u, w);
    if ((w & 0x8000u) == 0u) {                                        /* 0x04615C bpl.w $464f4 */
        return sub_464F4(m, r);
    }
    w = (uint16_t)(rd16(m, a4 + 0x0172u) - 1u);                        /* 0x046160 subq.w #$1,$172(a4) */
    wr16(m, a4 + 0x0172u, w);
    if ((w & 0x8000u) != 0u) {                                        /* 0x046164 bmi.b $461cc */
        goto cc;
    }

    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              (uint16_t)(rd16(m, r->a[5] - 0x5CF0u) + 2u);             /* 0x046166 move.w -$5cf0(a5),d0 ; 0x04616A addq.w #$2,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((r->d[0] & 0xFFFFu) >> 2); /* 0x04616C lsr.w #$2,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0u - (r->d[0] & 0xFFFFu)); /* 0x04616E neg.w d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((r->d[0] & 0xFFFFu) + 0x0Fu); /* 0x046170 addi.w #$f,d0 */
    wr16(m, a4 + 0x0170u, (uint16_t)r->d[0]);                          /* 0x046174 move.w d0,$170(a4) */
    if ((rd8(m, a4 + 0x0173u) & 0x01u) == 0u) {                        /* 0x046178 btst.b #$0,$173(a4) ; 0x04617E bne */
        r->d[0] = 0xFFFFEB00u;                                        /* 0x046180 move.l #$ffffeb00,d0 */
        r->d[1] = 0xFFFFE700u;                                        /* 0x046186 move.l #$ffffe700,d1 */
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | 0x00A6u;                   /* 0x04618C move.b #$a6,d2 */
    } else {
        r->d[0] = 0xFFFFE800u;                                        /* 0x046192 move.l #$ffffe800,d0 */
        r->d[1] = 0xFFFFEF00u;                                        /* 0x046198 move.l #$ffffef00,d1 */
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | 0x009Au;                   /* 0x04619E move.b #$9a,d2 */
    }
    if (rd8(m, a4 + 0x0142u) != 0u) {                                 /* 0x0461A2 tst.b $142(a4) ; 0x0461A6 bne.b $461cc */
        goto cc;
    }
    r->d[0] += rd32(m, a4 + 0x0148u);                                 /* 0x0461A8 add.l $148(a4),d0 */
    r->d[1] += rd32(m, a4 + 0x014Cu);                                 /* 0x0461AC add.l $14c(a4),d1 */
    r->d[4] = 0u;                                                     /* 0x0461B0 moveq #$0,d4 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, r->a[5] - 0x7F0Au);     /* 0x0461B2 move.b -$7f0a(a5),d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) |
              (uint8_t)((int8_t)(uint8_t)(r->d[5] & 0xFFu) >> 4);      /* 0x0461B6 asr.b #$4,d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((r->d[5] & 0xFFFFu) & 0x00FCu); /* 0x0461B8 andi.w #$fc,d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) |
              (uint8_t)((r->d[5] & 0xFFu) + (r->d[2] & 0xFFu));        /* 0x0461BC add.b d2,d5 */
    r->a[0] = a4 + 0x08u;                                             /* 0x0461BE lea.l $8(a4),a0 */
    push_long(m, r, 0x0461C8u);                                       /* 0x0461C2 jsr $3c830.l */
    if (sub_3C830(m, r) < 0)
        return -1;
    return sub_464F4(m, r);                                           /* 0x0461C8 bra.w $464f4 */

cc:
    wr32(m, a4 + 0x013Cu, 0x000464F4u);                               /* 0x0461CC move.l #$464f4,$13c(a4) */
    wr8(m, a4 + 0x006Cu, (uint8_t)(rd8(m, a4 + 0x006Cu) & 0xFDu));    /* 0x0461D4 bclr.b #$1,$6c(a4) */
    return sub_464F4(m, r);                                           /* 0x0461DA bra.w $464f4 */
}

int Gl_046134(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    if ((rd8(m, a4 + 0x006Cu) & 0x02u) == 0u) {                        /* 0x046134 btst.b #$1,$6c(a4) ; 0x04613A beq.w $464f4 */
        return sub_464F4(m, r);
    }
    wr32(m, a4 + 0x013Cu, 0x00046158u);                               /* 0x04613E move.l #$46158,$13c(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              (uint16_t)(rd16(m, r->a[5] - 0x5CF0u) + 2u);             /* 0x046146 move.w -$5cf0(a5),d0 ; 0x04614A addq.w #$2,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((r->d[0] & 0xFFFFu) >> 3); /* 0x04614C lsr.w #$3,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((r->d[0] & 0xFFFFu) + 2u); /* 0x04614E addq.w #$2,d0 */
    wr16(m, a4 + 0x0172u, (uint16_t)r->d[0]);                          /* 0x046150 move.w d0,$172(a4) */
    wr16(m, a4 + 0x0170u, 0u);                                        /* 0x046154 clr.w $170(a4) */
    return sub_46158(m, r);                                           /* falls through into 0x046158 */
}
