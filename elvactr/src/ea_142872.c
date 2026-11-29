/* ROM 0x142872: per-frame update of an effect object. It integrates the
 * +0x26/+0x2A velocity pair into +0x1E/+0x22, brakes +0x26 by +0x18 (clamped
 * at 0) and pulls +0x2A down by 0x1B0; when that goes non-positive the effect
 * is finished: +0x1C = 4, +0x2A = 0 and one of the two sprite-RAM windows is
 * filled with 0x26AE (0x627630 forwards, or 0x6277D0 backwards when
 * A5-0x7EC2 is set). Then the seven per-frame helpers run:
 *
 *   142872  l[A4+0x26]/l[A4+0x2A] velocity ; A4+0x1E/A4+0x22 position
 *   142882  l[A4+0x26] -= l[A4+0x18] ; if < 0 -> 0 ; A4+0x2A -= 0x1B0 ;
 *           if <= 0 -> finished block above
 *   1428EE  bsr 0x143E20, 0x1429D2, 0x1429EC, 0x142A16, 0x142BCC,
 *           0x142CDC, 0x142D48
 *   14290A  rts
 */
#include "ea_auto.h"

static int s_2F3A(const f3mem_t *m, f3regs_t *r);

/* Memory bit fields number from the MSB of the first byte. */
static unsigned bit1_get_b(const f3mem_t *m, uint32_t ea, unsigned off)
{
    return (unsigned)((rd8(m, ea + (off >> 3)) >> (7u - (off & 7u))) & 1u);
}

/* --- the four animation handlers behind the 0x142A44 table ------------- */

/* ROM 0x142B44: reload +0xC(a1) with the duration of frame w[+0xA(a1)] from
 * the per-effect long table at 0x142B5C. */
static void s_142B44(const f3mem_t *m, f3regs_t *r, uint32_t a0, uint32_t a1)
{
    uint32_t a2;
    uint16_t d0;

    /* 0x142B44 move.w $4e(a0),d0 ; 0x142B48 movea.l (0x12,PC,D0.w*4),a2 ;
     * 0x142B50 move.w $a(a1),d0 ; 0x142B54 move.w (a2,d0.w*2),$c(a1) */
    d0 = rd16(m, a0 + 0x4Eu);
    a2 = rd32(m, 0x142B5Cu + (uint32_t)(int32_t)(int16_t)d0 * 4u);
    r->d[0] = set_word(r->d[0], rd16(m, a1 + 0x0Au));
    r->a[2] = a2;
    wr16(m, a1 + 0x0Cu,
         rd16(m, a2 + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0] * 2u));
    r->a[7] += 4u;                                /* 0x142B5A rts */
}

/* ROM 0x142A54: idle frame - start the build-up when the effect is alive. */
static void h_142A54(const f3mem_t *m, f3regs_t *r, uint32_t a0, uint32_t a1)
{
    (void)m;
    /* 0x142A54 tst.w (a0) ; 0x142A56 bpl.b $142a60 ; 0x142A5A move.w #$1,$8(a1) */
    if ((int16_t)rd16(m, a0) < 0)
        wr16(m, a1 + 0x08u, 1u);
    r->a[7] += 4u;                                /* 0x142A60 rts */
}

/* ROM 0x142A62: build-up frames. */
static void h_142A62(const f3mem_t *m, f3regs_t *r, uint32_t a0, uint32_t a1)
{
    uint16_t d0, d1;

    /* 0x142A62 cmpi.w #$4,$1c(a4) ; 0x142A68 bne.b $142a84 */
    if (rd16(m, r->a[4] + 0x1Cu) == 4u) {
        /* 0x142A6C move.w #$2,$8(a1) ; 0x142A72 move.w $4e(a0),d0 ;
         * 0x142A76 move.w (0x3e,PC,D0.w*2),$a(a1) ; 0x142A80 bra.b $142aaa */
        wr16(m, a1 + 0x08u, 2u);
        d0 = rd16(m, a0 + 0x4Eu);
        r->d[0] = set_word(r->d[0], d0);
        wr16(m, a1 + 0x0Au,
             rd16(m, 0x142AB6u + (uint32_t)(int32_t)(int16_t)d0 * 2u));
    } else {
        /* 0x142A84 subq.w #1,$c(a1) ; 0x142A88 bgt.b $142aae */
        wr16(m, a1 + 0x0Cu, (uint16_t)(rd16(m, a1 + 0x0Cu) - 1u));
        if ((int16_t)rd16(m, a1 + 0x0Cu) <= 0) {
            /* 0x142A8C move.w $4e(a0),d0 ; 0x142A90 move.w (0x1e,PC,D0.w*2),d1 ;
             * 0x142A98 addq.w #1,$a(a1) ; 0x142A9C cmp.w $a(a1),d1 ;
             * 0x142AA0 bcc.b $142aaa ; 0x142AA4 move.w #$0,$a(a1) */
            d0 = rd16(m, a0 + 0x4Eu);
            r->d[0] = set_word(r->d[0], d0);
            d1 = rd16(m, 0x142AB0u + (uint32_t)(int32_t)(int16_t)d0 * 2u);
            r->d[1] = set_word(r->d[1], d1);
            wr16(m, a1 + 0x0Au, (uint16_t)(rd16(m, a1 + 0x0Au) + 1u));
            if ((uint16_t)r->d[1] <= rd16(m, a1 + 0x0Au))
                wr16(m, a1 + 0x0Au, 0u);
            /* 0x142AAA bsr.w $142b44 */
            push_long(m, r, 0x000142AAEu);
            s_142B44(m, r, a0, a1);
        }
    }
    r->a[7] += 4u;                                /* 0x142AAE rts */
}

/* ROM 0x142ABC: flight frames - integrate +0xE/+0x12 by +0x16/+0x1A with
 * gravity, land at 0x4A0000 and fire the landing sound. */
static void h_142ABC(const f3mem_t *m, f3regs_t *r, uint32_t a0, uint32_t a1)
{
    uint32_t d0;

    /* 0x142ABC move.l $16(a1),d0 ; 0x142AC0 move.l $1a(a1),d1 ;
     * 0x142AC4 add.l d0,$e(a1) ; 0x142AC8 add.l d1,$12(a1) ;
     * 0x142ACC addi.l #$2000,$1a(a1) */
    r->d[0] = rd32(m, a1 + 0x16u);
    r->d[1] = rd32(m, a1 + 0x1Au);
    wr32(m, a1 + 0x0Eu, rd32(m, a1 + 0x0Eu) + r->d[0]);
    wr32(m, a1 + 0x12u, rd32(m, a1 + 0x12u) + r->d[1]);
    wr32(m, a1 + 0x1Au, rd32(m, a1 + 0x1Au) + 0x2000u);

    /* 0x142AD4 cmpi.l #$4a0000,$12(a1) ; 0x142ADC blt.w $142b12 */
    if ((int32_t)rd32(m, a1 + 0x12u) >= 0x004A0000) {
        /* 0x142AE0 move.w #$3,$8(a1) ; 0x142AE6 move.l #$4a0000,$12(a1) ;
         * 0x142AEE move.w $4e(a0),d0 ;
         * 0x142AF2 move.w (0x30,PC,D0.w*2),$a(a1) ;
         * 0x142AFC move.w (0x2c,PC,D0.w*2),d1 ;
         * 0x142B04 move.w d1,-(a7) ; 0x142B06 jsr $2f3a.l ; 0x142B0C addq */
        wr16(m, a1 + 0x08u, 3u);
        wr32(m, a1 + 0x12u, 0x004A0000u);
        d0 = rd16(m, a0 + 0x4Eu);
        r->d[0] = set_word(r->d[0], d0);
        wr16(m, a1 + 0x0Au,
             rd16(m, 0x142B24u + (uint32_t)(int32_t)(int16_t)d0 * 2u));
        r->d[1] = set_word(r->d[1],
             rd16(m, 0x142B2Au + (uint32_t)(int32_t)(int16_t)d0 * 2u));
        push_word(m, r, (uint16_t)r->d[1]);
        push_long(m, r, 0x000142B0Cu);
        s_2F3A(m, r);
        r->a[7] += 2u;                            /* 0x142B0C addq.l #2,a7 */
        goto LB1E;
    }
    /* 0x142B12 subq.w #1,$c(a1) ; 0x142B16 bgt.b $142b22 */
    wr16(m, a1 + 0x0Cu, (uint16_t)(rd16(m, a1 + 0x0Cu) - 1u));
    if ((int16_t)rd16(m, a1 + 0x0Cu) <= 0)
        wr16(m, a1 + 0x0Au, (uint16_t)(rd16(m, a1 + 0x0Au) + 1u)); /* 0x142B1A */
LB1E:
    push_long(m, r, 0x000142B22u);                /* 0x142B1E bsr.w $142b44 */
    s_142B44(m, r, a0, a1);
    r->a[7] += 4u;                                /* 0x142B22 rts */
}

/* ROM 0x142B32: fade frames. */
static void h_142B32(const f3mem_t *m, f3regs_t *r, uint32_t a0, uint32_t a1)
{
    /* 0x142B32 subq.w #1,$c(a1) ; 0x142B36 bgt.b $142b42 ;
     * 0x142B3A addq.w #1,$a(a1) ; 0x142B3E bsr.w $142b44 */
    wr16(m, a1 + 0x0Cu, (uint16_t)(rd16(m, a1 + 0x0Cu) - 1u));
    if ((int16_t)rd16(m, a1 + 0x0Cu) <= 0) {
        wr16(m, a1 + 0x0Au, (uint16_t)(rd16(m, a1 + 0x0Au) + 1u));
        push_long(m, r, 0x000142B42u);
        s_142B44(m, r, a0, a1);
    }
    r->a[7] += 4u;                                /* 0x142B42 rts */
}

/* ROM 0x00142A16: animation step of the two sprite frames (A5-0x842/+0x38 and
 * A5+0x9A/+0x56), dispatching on w[a1+8] through the 0x142A44 table. */
static void s_142A16(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];
    uint32_t a0, a1;
    uint16_t id;

    /* 0x142A16..0x142A2A: first frame record */
    a0 = a5 - 0x842u;
    a1 = a4 + 0x38u;
    r->a[0] = a0;
    r->a[1] = a1;
    id = rd16(m, a1 + 0x08u);
    r->d[0] = set_word(r->d[0], id);
    r->a[2] = rd32(m, 0x142A44u + (uint32_t)(int32_t)(int16_t)id * 4u);
    r->d[0] = r->d[0];                             /* (flags only) */
    {
        uint32_t tgt = r->a[2];
        push_long(m, r, 0x000142A2Cu);             /* jsr (a2) */
        switch (tgt) {
        case 0x00142A54u: h_142A54(m, r, a0, a1); break;
        case 0x00142A62u: h_142A62(m, r, a0, a1); break;
        case 0x00142ABCu: h_142ABC(m, r, a0, a1); break;
        case 0x00142B32u: h_142B32(m, r, a0, a1); break;
        default: r->a[7] += 4u; break;             /* outside the table */
        }
    }

    /* 0x142A2C..0x142A40: second frame record */
    a0 = a5 + 0x9Au;
    a1 = a4 + 0x56u;
    r->a[0] = a0;
    r->a[1] = a1;
    id = rd16(m, a1 + 0x08u);
    r->d[0] = set_word(r->d[0], id);
    r->a[2] = rd32(m, 0x142A44u + (uint32_t)(int32_t)(int16_t)id * 4u);
    {
        uint32_t tgt = r->a[2];
        push_long(m, r, 0x000142A42u);             /* jsr (a2) */
        switch (tgt) {
        case 0x00142A54u: h_142A54(m, r, a0, a1); break;
        case 0x00142A62u: h_142A62(m, r, a0, a1); break;
        case 0x00142ABCu: h_142ABC(m, r, a0, a1); break;
        case 0x00142B32u: h_142B32(m, r, a0, a1); break;
        default: r->a[7] += 4u; break;
        }
    }
    r->a[7] += 4u;                                /* 0x142A42 rts */
}

/* ROM 0x001429D2: 0..2 frame tick of the +0x30 sub-animation. */
static void s_1429D2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x1429D2 subq.w #1,$2e(a4) ; 0x1429D6 bgt.b $1429ea */
    wr16(m, a4 + 0x2Eu, (uint16_t)(rd16(m, a4 + 0x2Eu) - 1u));
    if ((int16_t)rd16(m, a4 + 0x2Eu) <= 0) {
        wr16(m, a4 + 0x2Eu, 2u);                  /* 0x1429DA move.w #$2 */
        wr16(m, a4 + 0x30u, (uint16_t)(rd16(m, a4 + 0x30u) + 1u)); /* 0x1429E0 */
        wr16(m, a4 + 0x30u, (uint16_t)(rd16(m, a4 + 0x30u) & 3u)); /* 0x1429E4 */
    }
    r->a[7] += 4u;                                /* 0x1429EA rts */
}

/* ROM 0x001429EC: +0x34/+0x36 animation frame tick, duration from 0x142A0E. */
static void s_1429EC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x1429EC subq.w #1,$36(a4) ; 0x1429F0 bgt.b $142a0c */
    wr16(m, a4 + 0x36u, (uint16_t)(rd16(m, a4 + 0x36u) - 1u));
    if ((int16_t)rd16(m, a4 + 0x36u) <= 0) {
        /* 0x1429F4 addq.w #1,$34(a4) ; 0x1429F8 andi.w #$3,$34(a4) ;
         * 0x1429FE move.w $34(a4),d0 ;
         * 0x142A02 move.w (0x08,PC,D0.w*2),$36(a4) */
        wr16(m, a4 + 0x34u, (uint16_t)(rd16(m, a4 + 0x34u) + 1u));
        wr16(m, a4 + 0x34u, (uint16_t)(rd16(m, a4 + 0x34u) & 3u));
        r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x34u));
        wr16(m, a4 + 0x36u,
             rd16(m, 0x142A0Eu + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0] * 2u));
    }
    r->a[7] += 4u;                                /* 0x142A0C rts */
}

/* ROM 0x00143E20, 0x00142BCC, 0x00142CDC, 0x00142D48: sprite-window and
 * display-list builders. All four start with `tst.w A5+0x34FE ; beq body ;
 * rts`, and the body (the effect-render setup chain) is not translated yet:
 * the routine reports it as an undecompiled path. */
static int s_guarded_zero34FE(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, r->a[5] + 0x34FEu) != 0u) {
        r->a[7] += 4u;                            /* beq not taken -> rts */
        return 0;
    }
    return -1;                                    /* body not decompiled */
}

/* ---- sound dispatcher 0x2F3A and its handlers (shared with 0x130E5C) ---- */
/* ROM 0x003706: slope-corrected pitch byte from A5-0x7F2A, stored at
 * A5-0x7E18 (D0 is preserved; A5-0x7E1C picks the sign of the correction). */
static void s_3706(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = (r->d[0] & 0xFFFF0000u) | (uint32_t)rd16(m, a5 - 0x7F2Au);
    int16_t v;

    if (rd16(m, a5 - 0x7E1Cu) != 0u) {                    /* 0x003710 */
        v = (int16_t)(uint16_t)(d0 - 0x20u);              /* 0x003716 */
        if (v >= 0) {                                     /* 0x00371A bge */
            v = (int16_t)rd16(m, a5 - 0x7E1Au);
        } else {
            int32_t p = (int32_t)v * (int16_t)rd16(m, a5 - 0x7E1Au);
            v = (int16_t)(uint16_t)(p >> 8);              /* 0x00371C/0x003720 */
            v = (int16_t)(uint16_t)(v + rd16(m, a5 - 0x7E1Au));
        }
    } else {
        v = (int16_t)(uint16_t)(d0 - 0x20u);              /* 0x003728 */
        if (v > 0) {                                      /* 0x00372C ble */
            int32_t p = (int32_t)v * (int16_t)rd16(m, a5 - 0x7E1Au);
            v = (int16_t)(uint16_t)(p >> 8);              /* 0x00372E/0x003732 */
            v = (int16_t)(uint16_t)(0u - (uint16_t)v);    /* 0x003734 neg.w */
            v = (int16_t)(uint16_t)(v + rd16(m, a5 - 0x7E1Au));
        } else {
            v = (int16_t)rd16(m, a5 - 0x7E1Au);           /* 0x00373C */
        }
    }
    wr8(m, a5 - 0x7E18u, (uint8_t)((uint8_t)v & 0x7Fu));  /* 0x003740/0x003744 */
    r->a[7] += 4u;                                        /* 0x00374C rts */
}

/* ROM 0x002F8E: handler 0 (object command 0x1E), single or double note. */
static void h_2F8E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0 = r->a[0];
    uint32_t d0 = (uint32_t)rd8(m, a0);                   /* 0x002F8E/0x002F90 */
    uint8_t note;
    uint8_t alt;

    if ((int8_t)d0 < 0)                                   /* 0x002F92 bmi.b $2fd0 */
        goto L2FD0;

    /* 0x002F94 lea.l -$7eac(a5),a2 ; 0x002F98 move.b (a0),(a2,d0.w) */
    wr8(m, a5 - 0x7EACu + d0, (uint8_t)rd8(m, a0));
    /* 0x002F9C..0x002FA6 record 0x381 with byte (a0) */
    wr16(m, a5 - 0x7E2Cu, 0x0381u);
    wr8(m, a5 - 0x7E2Au, rd8(m, a0));
    r->a[2] = a5 - 0x7E28u;
    push_long(m, r, 0x002FAAu);
    Ea_002E8C(m, r);

    wr16(m, a5 - 0x7E1Cu, 0u);                            /* 0x002FAA */
    wr16(m, a5 - 0x7E1Au, 0u);                            /* 0x002FAE */
    wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));                /* 0x002FB2 */
    push_long(m, r, 0x002FBCu);                           /* 0x002FB8 bsr.w $3706 */
    s_3706(m, r);

    /* 0x002FBC..0x002FCA record 0x486 with byte (a0) and the pitch */
    wr16(m, a5 - 0x7E2Cu, 0x0486u);
    wr8(m, a5 - 0x7E2Au, rd8(m, a0));
    wr8(m, a5 - 0x7E29u, rd8(m, a5 - 0x7E18u));
    r->a[2] = a5 - 0x7E28u;
    push_long(m, r, 0x002FCEu);
    Ea_002E8C(m, r);
    r->a[7] += 4u;                                        /* 0x002FCE rts */
    return;

L2FD0:
    /* 0x002FD0 andi.b #$7f,d0 ; 0x002FD8 move.b (a0),(a2,d0.w) ;
     * 0x002FDC move.b d0,d2 */
    d0 = (uint32_t)((uint8_t)d0 & 0x7Fu);
    note = (uint8_t)rd8(m, a0);
    alt = (uint8_t)d0;
    wr8(m, a5 - 0x7EACu + d0, note);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | alt;

    /* 0x002FDE..0x002FE8 */
    wr16(m, a5 - 0x7E2Cu, 0x0381u);
    wr8(m, a5 - 0x7E2Au, note);
    r->a[2] = a5 - 0x7E28u;
    push_long(m, r, 0x002FECu);
    Ea_002E8C(m, r);

    wr16(m, a5 - 0x7E1Cu, 0u);                            /* 0x002FEC */
    wr16(m, a5 - 0x7E1Au, 0u);                            /* 0x002FF0 */
    wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));                /* 0x002FF4 */
    push_long(m, r, 0x002FFEu);                           /* 0x002FFA bsr.w $3706 */
    s_3706(m, r);

    /* 0x002FFE..0x00300C: 0x486 with the note */
    wr16(m, a5 - 0x7E2Cu, 0x0486u);
    wr8(m, a5 - 0x7E2Au, note);
    wr8(m, a5 - 0x7E29u, rd8(m, a5 - 0x7E18u));
    r->a[2] = a5 - 0x7E28u;
    push_long(m, r, 0x003010u);
    Ea_002E8C(m, r);

    /* 0x003010..0x00301E: 0x486 with the second note */
    wr16(m, a5 - 0x7E2Cu, 0x0486u);
    wr8(m, a5 - 0x7E2Au, alt);
    wr8(m, a5 - 0x7E29u, rd8(m, a5 - 0x7E18u));
    r->a[2] = a5 - 0x7E28u;
    push_long(m, r, 0x003022u);
    Ea_002E8C(m, r);
    r->a[7] += 4u;                                        /* 0x003022 rts */
}

/* ROM 0x003024: handler 1, 0x381 + 0x486 pitch + 0x488 with +2(a0). */
static void h_3024(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0 = r->a[0];
    uint32_t d0 = (uint32_t)rd8(m, a0) & 0x7Fu;           /* 0x003024..0x003028 */

    wr8(m, a5 - 0x7EACu + d0, rd8(m, a0));                /* 0x00302C/0x003030 */
    wr16(m, a5 - 0x7E2Cu, 0x0381u);                       /* 0x003034..0x00303C */
    wr8(m, a5 - 0x7E2Au, rd8(m, a0));
    r->a[2] = a5 - 0x7E28u;
    push_long(m, r, 0x003042u);
    Ea_002E8C(m, r);

    wr16(m, a5 - 0x7E1Cu, 0u);                            /* 0x003042 */
    wr16(m, a5 - 0x7E1Au, 0u);                            /* 0x003046 */
    wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));                /* 0x00304A */
    push_long(m, r, 0x003054u);                           /* 0x003050 bsr.w $3706 */
    s_3706(m, r);

    wr16(m, a5 - 0x7E2Cu, 0x0486u);                       /* 0x003054..0x003062 */
    wr8(m, a5 - 0x7E2Au, rd8(m, a0));
    wr8(m, a5 - 0x7E29u, rd8(m, a5 - 0x7E18u));
    r->a[2] = a5 - 0x7E28u;
    push_long(m, r, 0x003066u);
    Ea_002E8C(m, r);

    wr16(m, a5 - 0x7E2Cu, 0x0488u);                       /* 0x003066..0x003074 */
    wr8(m, a5 - 0x7E2Au, rd8(m, a0));
    wr8(m, a5 - 0x7E29u, rd8(m, a0 + 2u));
    r->a[2] = a5 - 0x7E28u;
    push_long(m, r, 0x003078u);
    Ea_002E8C(m, r);
    r->a[7] += 4u;                                        /* 0x003078 rts */
}

/* ROM 0x00307A: handler 2, live-track lookup plus 0x68D/0x68E and a
 * duration written through the two addresses pushed on the stack. */
static void h_307A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0 = r->a[0];
    uint32_t sp = r->a[7];
    uint32_t d0;
    uint32_t adr1, adr2;
    uint8_t b0;

    /* 0x00307A..0x003084: d0 = ((byte(a0) - 1) << 3) + byte $2(a0) */
    d0 = (uint32_t)rd8(m, a0);
    d0 = (d0 - 1u) & 0xFFFFu;
    d0 = (d0 << 3) & 0xFFFFu;
    d0 = (d0 + (uint32_t)rd8(m, a0 + 2u)) & 0xFFFFu;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;

    /* 0x003088 pea.l $9eae(a5,d0.w*2) ; 0x00308E pea.l $9e8f(a5,d0.w) */
    adr2 = a5 + 0x9EAEu + d0 * 2u;
    adr1 = a5 + 0x9E8Fu + d0;
    r->a[7] = sp - 8u;
    wr32(m, r->a[7], adr2);
    wr32(m, r->a[7] + 4u, adr1);

    /* 0x003094 tst.w ; 0x00309A beq.b $30b8 */
    if (rd16(m, adr2) == 0u || rd8(m, adr1) == 0u)        /* 0x00309C/0x0030A2 */
        goto L30B8;

    b0 = rd8(m, adr1);                                    /* 0x00309C move.b ... ,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint32_t)b0;
    wr16(m, a5 - 0x7E2Cu, 0x058Fu);                       /* 0x0030A4..0x0030B4 */
    wr8(m, a5 - 0x7E2Au, rd8(m, a0));
    wr8(m, a5 - 0x7E29u, rd8(m, a0 + 2u));
    wr8(m, a5 - 0x7E28u, b0);
    r->a[2] = a5 - 0x7E27u;
    push_long(m, r, 0x0030B8u);
    Ea_002E8C(m, r);

L30B8:
    wr16(m, a5 - 0x7E2Cu, 0x068Du);                       /* 0x0030B8..0x0030CA */
    wr8(m, a5 - 0x7E2Au, rd8(m, a0));
    wr8(m, a5 - 0x7E29u, rd8(m, a0 + 2u));
    wr8(m, a5 - 0x7E28u, rd8(m, a0 + 3u));
    wr8(m, a5 - 0x7E27u, rd8(m, a0 + 4u));
    r->a[2] = a5 - 0x7E26u;
    push_long(m, r, 0x0030D2u);
    Ea_002E8C(m, r);

    wr16(m, a5 - 0x7E1Cu, 0xFFFFu);                       /* 0x0030D2 move.w #$ffff */
    wr16(m, a5 - 0x7E1Au, 0u);                            /* 0x0030D8 */
    wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));                /* 0x0030DC */
    push_long(m, r, 0x0030E6u);                           /* 0x0030E2 bsr.w $3706 */
    s_3706(m, r);

    wr16(m, a5 - 0x7E2Cu, 0x068Eu);                       /* 0x0030E6..0x0030FC */
    wr8(m, a5 - 0x7E2Au, rd8(m, a0));
    wr8(m, a5 - 0x7E29u, rd8(m, a0 + 2u));
    wr8(m, a5 - 0x7E28u, rd8(m, a0 + 5u));
    wr8(m, a5 - 0x7E27u, rd8(m, a5 - 0x7E18u));
    r->a[2] = a5 - 0x7E26u;
    push_long(m, r, 0x003100u);
    Ea_002E8C(m, r);

    /* 0x003100 movea.l (a7)+,a2 ; 0x003102 move.b $5(a0),(a2) */
    r->a[2] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    wr8(m, r->a[2], rd8(m, a0 + 5u));

    /* 0x003106 movea.l (a7)+,a2 ; 0x003108..0x00310E d0 = ext.w(byte $6(a0)) */
    r->a[2] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[0] = (uint32_t)(int32_t)(int16_t)(int8_t)rd8(m, a0 + 6u);
    /* 0x003110 bmi.b $311a */
    if ((int16_t)r->d[0] >= 0) {
        /* 0x003112 bne.b $3116 ; 0x003114 moveq #$1,d0 */
        if ((int16_t)r->d[0] == 0)
            r->d[0] = 1u;
        /* 0x003116 muls.w #$3c,d0 */
        r->d[0] = (uint32_t)(int32_t)(int16_t)((int16_t)r->d[0] * 0x3C);
    }
    /* 0x00311A move.w d0,(a2) */
    wr16(m, r->a[2], (uint16_t)r->d[0]);
    r->a[7] += 4u;                                        /* 0x00311C rts */
}

/* ROM 0x002F3A: sound-command dispatcher. Arg word at $1C(a7) indexes the
 * object table at l[A5-0x7EB4]; the object's first byte selects one of the
 * five handlers in the offset table at 0x2F84 (0x2F8E, 0x3024, 0x307A,
 * 0x311E, 0x3134), then the DPRAM counter at 0xC00480 is doubled back. */
static int s_2F3A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a1, d0;
    uint16_t off;

    /* 0x002F3A movem.l d0-d2/a0-a2,-(a7) */
    r->a[7] = sp - 24u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);
    wr32(m, r->a[7] + 20u, r->a[2]);

    /* 0x002F3E tst.b -$7eb0(a5) ; 0x002F42 bne.b $2f7e */
    if (rd8(m, a5 - 0x7EB0u) == 0u) {
        /* 0x002F44 move.w $1c(a7),d0 ; 0x002F48 bmi.b $2f7e */
        d0 = (uint32_t)rd16(m, r->a[7] + 0x1Cu);
        r->d[0] = d0;
        if ((int16_t)d0 >= 0) {
            /* 0x002F4A move.w $8334.l,d2 ; 0x002F50 cmp.w d2,d0 ; 0x002F52 bgt */
            r->d[2] = (uint32_t)rd16(m, 0x00008334u);
            if ((int16_t)d0 <= (int16_t)r->d[2]) {
                /* 0x002F54 lea.l $c00000.l,a1 ; 0x002F5A move.w $480(a1),d1 ;
                 * 0x002F5E lsr.w #$1,d1 */
                a1 = 0xC00000u;
                r->a[1] = a1;
                r->d[1] = (uint32_t)(rd16(m, a1 + 0x0480u) >> 1);
                r->a[0] = rd32(m, a5 - 0x7EB4u);       /* 0x002F60 */
                r->a[0] = rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 4));
                r->d[0] = 0u;                          /* 0x002F68 moveq #$0,d0 */
                r->d[0] = (uint32_t)rd8(m, r->a[0]);   /* 0x002F6A move.b (a0)+,d0 */
                r->a[0] += 1u;

                /* 0x002F6C move.w $2f84(pc,d0.w),d0 — brief PC-indexed EA,
                 * base 0x2F6E + 0x16 = 0x2F84, byte offset from the command */
                off = rd16(m, 0x002F84u + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]);
                r->d[0] = (uint32_t)off;

                /* 0x002F74 jsr $2f84(pc,d0.w) — target 0x2F84 + offset */
                switch (off) {
                case 0x000Au:                          /* 0x002F8E */
                    push_long(m, r, 0x002F78u);
                    h_2F8E(m, r);
                    break;
                case 0x00A0u:                          /* 0x003024 */
                    push_long(m, r, 0x002F78u);
                    h_3024(m, r);
                    break;
                case 0x00F6u:                          /* 0x00307A */
                    push_long(m, r, 0x002F78u);
                    h_307A(m, r);
                    break;
                case 0x019Au:                          /* 0x00311E */
                    push_long(m, r, 0x002F78u);
                    Ea_00311E(m, r);
                    break;
                case 0x01B0u:                          /* 0x003134: bare rts */
                    break;
                default:
                    r->a[7] += 4u;                     /* 0x002F82 rts */
                    return -1;                         /* outside the table */
                }

                /* 0x002F78 add.w d1,d1 ; 0x002F7A move.w d1,$480(a1) */
                r->d[1] = (r->d[1] + r->d[1]) & 0xFFFFu;
                wr16(m, a1 + 0x0480u, (uint16_t)r->d[1]);
            }
        }
    }

    /* 0x002F7E movem.l (a7)+,d0-d2/a0-a2 ; 0x002F82 rts */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[7] = sp + 4u;
    return 0;
}


int Ea_142872(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];

    /* 0x142872 move.l $26(a4),d0 ; 0x142876 move.l $2a(a4),d1 ;
     * 0x14287A add.l d0,$1e(a4) ; 0x14287E add.l d1,$22(a4) */
    r->d[0] = rd32(m, a4 + 0x26u);
    r->d[1] = rd32(m, a4 + 0x2Au);
    wr32(m, a4 + 0x1Eu, rd32(m, a4 + 0x1Eu) + r->d[0]);
    wr32(m, a4 + 0x22u, rd32(m, a4 + 0x22u) + r->d[1]);

    /* 0x142882 move.l $18(a4),d0 ; 0x142886 sub.l d0,$26(a4) ;
     * 0x14288A bpl.w $142896 ; 0x14288E move.l #$0,$26(a4) */
    r->d[0] = rd32(m, a4 + 0x18u);
    wr32(m, a4 + 0x26u, rd32(m, a4 + 0x26u) - r->d[0]);
    if ((int32_t)rd32(m, a4 + 0x26u) < 0)
        wr32(m, a4 + 0x26u, 0u);

    /* 0x142896 subi.l #$1b0,$2a(a4) ; 0x14289E bgt.w $1428ec */
    wr32(m, a4 + 0x2Au, rd32(m, a4 + 0x2Au) - 0x1B0u);
    if ((int32_t)rd32(m, a4 + 0x2Au) <= 0) {
        /* 0x1428A2 move.w #$4,$1c(a4) ; 0x1428A8 move.l #$0,$2a(a4) */
        wr16(m, a4 + 0x1Cu, 4u);
        wr32(m, a4 + 0x2Au, 0u);

        /* 0x1428B0 movem.l d0-d1/a0,-(a7) */
        {
            uint32_t sp = r->a[7];
            r->a[7] = sp - 12u;
            wr32(m, r->a[7] + 0u, r->d[0]);
            wr32(m, r->a[7] + 4u, r->d[1]);
            wr32(m, r->a[7] + 8u, r->a[0]);

            /* 0x1428B4 tst.w -$7ec2(a5) ; 0x1428B8 bne.w $1428d4 */
            r->d[0] = set_word(r->d[0], 0u);      /* 0x1428C2 move.w #$0,d0 */
            r->d[1] = set_word(r->d[1], 0x26AEu); /* 0x1428C6 move.w #$26ae,d1 */
            if (rd16(m, a5 - 0x7EC2u) == 0u) {
                /* 0x1428BC lea.l $627630.l,a0 ; 0x1428CA write / dbra */
                r->a[0] = 0x00627630u;
                wr16(m, r->a[0], (uint16_t)r->d[1]);
                r->a[0] += 2u;
            } else {
                /* 0x1428D4 lea.l $6277d0.l,a0 ; 0x1428E2 write / dbra */
                r->a[0] = 0x006277D0u;
                r->a[0] -= 2u;
                wr16(m, r->a[0], (uint16_t)r->d[1]);
            }
            /* dbra d0 from 0: one pass, D0 ends at 0xFFFF */
            r->d[0] = set_word(r->d[0], 0xFFFFu);

            /* 0x1428E8 movem.l (a7)+,d0-d1/a0 */
            r->d[0] = rd32(m, r->a[7] + 0u);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->a[0] = rd32(m, r->a[7] + 8u);
            r->a[7] = sp;
        }
    }

    /* 0x1428EC nop ; 0x1428EE bsr.w $143e20 */
    push_long(m, r, 0x0001428F2u);
    if (s_guarded_zero34FE(m, r) < 0)
        return -1;
    push_long(m, r, 0x0001428F6u);                /* 0x1428F2 bsr.w $1429d2 */
    s_1429D2(m, r);
    push_long(m, r, 0x0001428FAu);                /* 0x1428F6 bsr.w $1429ec */
    s_1429EC(m, r);
    push_long(m, r, 0x0001428FEu);                /* 0x1428FA bsr.w $142a16 */
    s_142A16(m, r);
    push_long(m, r, 0x000142902u);                /* 0x1428FE bsr.w $142bcc */
    if (s_guarded_zero34FE(m, r) < 0)
        return -1;
    push_long(m, r, 0x000142906u);                /* 0x142902 bsr.w $142cdc */
    if (s_guarded_zero34FE(m, r) < 0)
        return -1;
    push_long(m, r, 0x00014290Au);                /* 0x142906 bsr.w $142d48 */
    if (s_guarded_zero34FE(m, r) < 0)
        return -1;

    r->a[7] += 4u;                                /* 0x14290A rts */
    return 0;
}
