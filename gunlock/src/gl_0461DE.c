/* ROM 0x0461DE: arm the third shadow sub-block's extend-out motion script
 * (handler 0x046206, state 2, script at ROM 0x462CE, initial angle 0xC000) and
 * fall straight into 0x046206. */
#include "gl_auto.h"

/* ROM 0x0464F4: frame body of the third shadow object (mirror of 0x045CF8). */
static int sub_0464F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d2;
    uint16_t w;

    if (rd8(m, a4 + 0x0174u) == 0u) {                   /* 0x0464F4 tst.b $174(a4) ; 0x0464F8 bne */
        r->d[0] = rd32(m, a4 + 0x08u) + rd32(m, a4 + 0x160u); /* 0x0464FA movem.l $8(a4),d0-d2 */
        r->d[1] = rd32(m, a4 + 0x0Cu) + rd32(m, a4 + 0x164u);
        r->d[2] = rd32(m, a4 + 0x10u) + rd32(m, a4 + 0x168u);
        wr32(m, a4 + 0x148u, r->d[0]);                  /* 0x04650C movem.l d0-d2,$148(a4) */
        wr32(m, a4 + 0x14Cu, r->d[1]);
        wr32(m, a4 + 0x150u, r->d[2]);
    } else {
        /* 0x046514 (no capture reaches it yet, not counted). */
        return -1;
    }

    if ((int16_t)rd16(m, a4 + 0x013Au) < 0) {           /* 0x04653E tst.w $13a(a4) ; bmi.w $46636 */
        goto e36;
    }
    if (rd32(m, a4 + 0x0150u) != 0u) {                  /* 0x046546 tst.l $150(a4) ; bne.w $4660a */
        goto e0a;
    }
    if (rd8(m, a4 + 0x0142u) != 0u) {                   /* 0x04654E tst.b $142(a4) ; bne $465ac */
        goto dac;
    }
    r->d[2] = rd32(m, a4 + 0x148u);                     /* 0x046554..0x046572 first hit box */
    r->d[4] = rd32(m, a4 + 0x14Cu);
    r->d[3] = r->d[2];
    r->d[5] = r->d[4];
    r->d[2] -= 0x00001200u;
    r->d[3] += 0x00000800u;
    r->d[4] -= 0x00002800u;
    r->d[5] -= 0x00001000u;
    push_long(m, r, 0x04657Eu);                         /* 0x046578 jsr $25676.l */
    push_long(m, r, 0x02567Au);                         /* 0x025676 jsr $256aa(pc) */
    if (Gl_0256AA(m, r) < 0 || Gl_025930(m, r) < 0)
        return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);     /* 0x04657E move.w d1,d0 */
    if ((uint16_t)r->d[1] != 0u) {                      /* 0x046580 beq.b $465ac */
        return -1;
    }

dac:
    r->d[2] = rd32(m, a4 + 0x148u);                     /* 0x0465AC..0x0465CA second hit box */
    r->d[4] = rd32(m, a4 + 0x14Cu);
    r->d[3] = r->d[2];
    r->d[5] = r->d[4];
    r->d[2] -= 0x00001000u;
    r->d[3] += 0x00001000u;
    r->d[4] -= 0x00001000u;
    r->d[5] += 0x00002600u;
    push_long(m, r, 0x0465D6u);                         /* 0x0465D0 jsr $25676.l */
    push_long(m, r, 0x02567Au);                         /* 0x025676 jsr $256aa(pc) */
    if (Gl_0256AA(m, r) < 0 || Gl_025930(m, r) < 0)
        return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);     /* 0x0465D6 move.w d1,d0 */
    if ((uint16_t)r->d[1] != 0u) {                      /* 0x0465D8 beq.b $4660a */
        return -1;
    }

e0a:
    r->a[0] = a4 + 0x016Cu;                             /* 0x04660A lea.l $16c(a4),a0 */
    push_long(m, r, 0x046614u);                         /* 0x04660E jsr $307f8.l */
    if (Gl_0307F8(m, r) < 0)
        return -1;
    if ((uint16_t)r->d[1] != 0u) {                      /* 0x046614 beq.b $46636 */
        return -1;
    }

e36:
    r->a[0] = 0x000C144Au;                              /* 0x046636 lea.l $c144a.l,a0 */
    r->d[3] = 0x0000002Au;                              /* 0x04663C moveq #$2a,d3 */
    if (rd32(m, a4 + 0x0150u) != 0u) {                  /* 0x04663E tst.l $150(a4) ; beq */
        r->d[3] = 0x00000030u;                          /* 0x046644 moveq #$30,d3 */
    }
    w = rd16(m, a4 + 0x0140u);                          /* 0x046646 tst.w $140(a4) ; bmi.b $46654 */
    if ((w & 0x8000u) == 0u) {
        w = (uint16_t)(w - 1u);
        wr16(m, a4 + 0x0140u, w);                       /* 0x04664C subq.w #$1,$140(a4) */
        if ((w & 0x8000u) == 0u)
            r->d[3] = 0x00000002u;                      /* 0x046652 moveq #$2,d3 */
    }

    r->d[5] = 0u;                                       /* 0x046654 moveq #$0,d5 */
    if (rd8(m, a4 + 0x0142u) != 0u)                     /* 0x046656 tst.b $142(a4) ; beq */
        r->d[5] = 1u;                                   /* 0x04665C moveq #$1,d5 */
    d2 = rd32(m, a4 + 0x0150u);                         /* 0x04665E move.l $150(a4),d2 */
    r->d[2] = d2;
    r->d[0] = rd32(m, a4 + 0x148u);                     /* 0x046664/0x046672 movem.l $148(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x14Cu);
    if (d2 == 0u) {
        push_long(m, r, 0x046670u);                     /* 0x04666A jsr $2db44.l */
        if (Gl_02DB44(m, r) < 0)
            return -1;
    } else {
        push_long(m, r, 0x04667Eu);                     /* 0x046678 jsr $29bd8.l */
        if (Gl_029BD8(m, r) < 0)
            return -1;
    }

    wr16(m, a4 + 0x0144u, (uint16_t)r->d[0]);           /* 0x04667E movem.w d0-d1,$144(a4) */
    wr16(m, a4 + 0x0146u, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x0143u, (uint8_t)r->d[4]);             /* 0x046684 move.b d4,$143(a4) */
    r->d[2] = set_word(r->d[2], rd16(m, a4 + 0x013Au)); /* 0x046688 move.w $13a(a4),d2 */
    if ((r->d[2] & 0x8000u) != 0u) {                    /* 0x04668C bmi.b $466bc */
        r->a[7] += 4u;                                  /* 0x0466BC rts */
        return 0;
    }
    r->a[0] = a4 + 0x016Cu;                             /* 0x04668E lea.l $16c(a4),a0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x0144u); /* 0x046692 movem.w $144(a4),d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x0146u);
    r->d[5] = rd32(m, a4 + 0x148u);                     /* 0x046698 movem.l $148(a4),d5-d7 */
    r->d[6] = rd32(m, a4 + 0x14Cu);
    r->d[7] = rd32(m, a4 + 0x150u);
    if (r->d[7] == 0u)                                  /* 0x04669E tst.l d7 ; bne */
        return Gl_0306E6(m, r);                         /* 0x0466A2 jmp $306e6.l */
    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);        /* 0x0466A8 swap d2 */
    r->d[2] = set_word(r->d[2], 0x0002u);               /* 0x0466AA move.w #$2,d2 */
    r->d[3] = set_word(r->d[3], 0x0006u);               /* 0x0466AE move.w #$6,d3 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x0143u); /* 0x0466B2 move.b $143(a4),d4 */
    return Gl_030446(m, r);                             /* 0x0466B6 jmp $30446.l */
}

/* ROM 0x046206: advance the third shadow's extend-out script and run 0x0464F4. */
static int sub_046206(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t timer = (uint16_t)(rd16(m, a4 + 0x170u) - 1u); /* 0x046206 subq.w #1,$170(a4) */
    wr16(m, a4 + 0x170u, timer);

    if ((int16_t)timer < 0) {                           /* 0x04620A bpl.b $4625a */
        r->a[0] = rd32(m, a4 + 0x17Cu);                 /* 0x04620C movea.l $17c(a4),a0 */
        uint16_t cmd = rd16(m, r->a[0]);                /* 0x046210 move.w (a0)+,d0 */
        r->a[0] += 2u;
        r->d[0] = set_word(r->d[0], cmd);
        if ((int16_t)cmd < 0) {                         /* 0x046212 bpl.b $46230 */
            /* 0x046214/0x0462BC (no capture reaches it yet, not counted). */
            return -1;
        }
        wr16(m, a4 + 0x170u, cmd);                      /* 0x046230 move.w d0,$170(a4) */
        wr16(m, a4 + 0x178u, rd16(m, r->a[0]));         /* 0x046234 move.w (a0)+,$178(a4) */
        r->a[0] += 2u;
        uint16_t angle = rd16(m, r->a[0]);              /* 0x046238 move.w (a0)+,d0 */
        r->a[0] += 2u;
        uint16_t even_angle = angle & 0xFFFEu;          /* 0x04623A bclr #$0,d0 */
        if ((angle & 1u) != 0u)                         /* 0x04623E beq.b $46244 */
            wr16(m, a4 + 0x176u, even_angle);           /* 0x046240 move.w d0,$176(a4) */
        wr8(m, a4 + 0x175u, (uint8_t)(even_angle >> 8)); /* 0x046244 lsr.w #8,d0 ; 0x046246 move.b d0,$175(a4) */
        wr16(m, a4 + 0x17Au, rd16(m, r->a[0]));         /* 0x04624A move.w (a0)+,$17a(a4) */
        r->a[0] += 2u;
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[0]); /* 0x04624E move.w (a0)+,d0 ; 0x046250 ext.l d0 */
        r->a[0] += 2u;
        wr32(m, a4 + 0x15Cu, r->d[0]);                  /* 0x046252 move.l d0,$15c(a4) */
        wr32(m, a4 + 0x17Cu, r->a[0]);                  /* 0x046256 move.l a0,$17c(a4) */
    }

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x176u));  /* 0x04625A move.w $176(a4),d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x178u));  /* 0x04625E move.w $178(a4),d1 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x175u); /* 0x046262 move.b $175(a4),d2 */
    push_long(m, r, 0x04626Cu);                         /* 0x046266 jsr $3a982.l */
    if (Gl_03A982(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x176u, (uint16_t)r->d[0]);            /* 0x04626C move.w d0,$176(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x176u); /* 0x046270 move.b $176(a4),d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x17Au));  /* 0x046274 move.w $17a(a4),d1 */
    push_long(m, r, 0x04627Eu);                         /* 0x046278 jsr $4b638.l */
    if (Gl_04B638(m, r) < 0)
        return -1;

    r->d[0] -= rd32(m, a4 + 0x154u);                    /* 0x04627E sub.l $154(a4),d0 */
    r->d[1] -= rd32(m, a4 + 0x158u);                    /* 0x046282 sub.l $158(a4),d1 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);        /* 0x046286..046288 asr.l #2,d0 ; asr.l #2,d0 */
    wr32(m, a4 + 0x154u, rd32(m, a4 + 0x154u) + r->d[0]); /* 0x04628A add.l d0,$154(a4) */
    wr32(m, a4 + 0x158u, rd32(m, a4 + 0x158u) + r->d[1]); /* 0x04628E add.l d1,$158(a4) */
    r->d[0] = rd32(m, a4 + 0x154u);                     /* 0x046292 movem.l $154(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x158u);
    r->d[2] = rd32(m, a4 + 0x15Cu);
    wr32(m, a4 + 0x160u, rd32(m, a4 + 0x160u) + r->d[0]); /* 0x046298 add.l d0,$160(a4) */
    wr32(m, a4 + 0x164u, rd32(m, a4 + 0x164u) + r->d[1]); /* 0x04629C add.l d1,$164(a4) */
    uint32_t z = rd32(m, a4 + 0x168u) + r->d[2];        /* 0x0462A0 add.l d2,$168(a4) */
    wr32(m, a4 + 0x168u, z);
    if ((int32_t)z > (int32_t)0xFFFFEC00u)              /* 0x0462A4 cmpi.l #$ffffec00,$168(a4) ; ble.w $464f4 */
        wr32(m, a4 + 0x168u, 0xFFFFEC00u);              /* 0x0462B0 move.l #$ffffec00,$168(a4) */
    return sub_0464F4(m, r);                            /* 0x0462B8 bra.w $464f4 */
}

int Gl_0461DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x013Cu, 0x00046206u);                 /* 0x0461DE move.l #$46206,$13c(a4) */
    wr16(m, a4 + 0x0138u, 0x0002u);                     /* 0x0461E6 move.w #$2,$138(a4) */
    wr32(m, a4 + 0x0158u, 0xFFFFFE00u);                 /* 0x0461EC move.l #$fffffe00,$158(a4) */
    wr16(m, a4 + 0x0176u, 0xC000u);                     /* 0x0461F4 move.w #$c000,$176(a4) */
    wr32(m, a4 + 0x017Cu, 0x000462CEu);                 /* 0x0461FA move.l #$462ce,$17c(a4) */
    wr16(m, a4 + 0x0170u, 0x0000u);                     /* 0x046202 clr.w $170(a4) */
    return sub_046206(m, r);                            /* falls through into 0x046206 */
}
