/* ROM 0x0A0F26: state 2 gameplay frame tick (stage player, update subsystems, handle round clear/lose transitions, commit, HUD). */
#include "pb_auto.h"

/* partial 0x0A81DC: dispatch to P1 (0x0A81E8) or P2 (0x0A829E) state load based on 0x41F85E. */
static int sub_0A81DC(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, 0x0041F85Eu) == 1u) {                /* 0x0A81DC..0x0A81E4 */
        return Pb_0A81E8(m, r);
    }
    return Pb_0A829E(m, r);
}

/* partial 0x0A842A: dispatch to P1 (0x0A8436) or P2 (0x0A8474) state commit based on 0x41F85E. */
static int sub_0A842A(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, 0x0041F85Eu) == 1u) {                /* 0x0A842A..0x0A8432 */
        return Pb_0A8436(m, r);
    }
    return Pb_0A8474(m, r);
}

/* partial 0x0B5062: dispatch P1 AI controller if 0x40AFE5==1 and 0x41F772==2, else tail-jump to Pb_0B04CA. */
static int sub_0B5062(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, 0x0040AFE5u) == 1u) {                /* 0x0B5062..0x0B506A */
        wr8(m, 0x0041F831u, 0u);
        wr8(m, 0x0041F832u, 0u);
        if (rd16(m, 0x0041F772u) == 2u) {
            return -1;
        }
    }
    return Pb_0B04CA(m, r);                         /* 0x0B50B8 jmp $b04ca.l */
}

/* partial 0x003EAC: stop all active sound channels in A5-0x1B54 by emitting 0x0486/0x0382 packets via Pb_003C32. */
static int sub_003EAC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 32u;
    uint32_t a1 = 0x00C00000u;
    uint16_t d1w, d2w, d3w;
    int rc;

    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->a[0]);
    wr32(m, save_sp + 24u, r->a[1]);
    wr32(m, save_sp + 28u, r->a[2]);

    r->a[1] = a1;
    d1w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[3] = 0u;
    r->d[0] = 0u;
    d2w = 0x007Fu;
    d3w = 0u;

    for (;;) {
        uint32_t a2 = a5 - 0x1B54u;
        uint32_t idx = (uint32_t)(int32_t)(int16_t)d3w;
        uint8_t d4b = rd8(m, a2 + idx);

        r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;
        r->a[2] = a2;
        if (d4b != 0u) {
            wr8(m, a2 + idx, 0u);

            a2 = a5 - 0x1AD4u;
            wr16(m, a2, 0x0486u);
            a2 += 2u;
            wr8(m, a2, d4b);
            a2 += 1u;
            wr8(m, a2, 0u);
            a2 += 1u;
            r->a[2] = a2;
            push_long(m, r, 0x00003EE2u);
            if ((rc = Pb_003C32(m, r)) < 0) return rc;

            a2 = a5 - 0x1AD4u;
            wr16(m, a2, 0x0382u);
            a2 += 2u;
            wr8(m, a2, d4b);
            a2 += 1u;
            r->a[2] = a2;
            push_long(m, r, 0x00003EF0u);
            if ((rc = Pb_003C32(m, r)) < 0) return rc;
        }
        d3w = (uint16_t)(d3w + 1u);
        r->d[3] = set_word(r->d[3], d3w);
        if (d2w-- == 0u) break;
    }

    d1w = (uint16_t)(r->d[1] & 0xFFFFu);
    d1w = (uint16_t)(d1w + d1w);
    wr16(m, a1 + 0x480u, d1w);

    r->d[0] = rd32(m, save_sp + 0u);
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->a[0] = rd32(m, save_sp + 20u);
    r->a[1] = rd32(m, save_sp + 24u);
    r->a[2] = rd32(m, save_sp + 28u);
    r->a[7] = sp + 4u;
    return 0;
}

/* partial 0x003E00: stop/release sound entry arg0 via table A5-0x1B5C and C00480 ring. */
static int sub_003E00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 24u;
    uint32_t a1 = 0x00C00000u;
    uint32_t a0;
    uint16_t d0w, d1w;
    int rc;

    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[0]);
    wr32(m, save_sp + 16u, r->a[1]);
    wr32(m, save_sp + 20u, r->a[2]);

    d0w = rd16(m, save_sp + 0x1Cu);
    r->a[1] = a1;
    d1w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);
    r->d[1] = set_word(r->d[1], d1w);

    a0 = rd32(m, a5 - 0x1B5Cu);
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 4));
    d0w = rd8(m, a0);
    a0 += 1u;
    r->a[0] = a0;

    d0w = rd16(m, 0x00003E38u + (uint32_t)((int32_t)(int16_t)d0w * 2));
    r->d[0] = (uint32_t)d0w;
    push_long(m, r, 0x00003E2Cu);
    switch (0x00003E38u + (uint32_t)(int32_t)(int16_t)d0w) {
    case 0x00003E42u: {
        uint8_t ch = (uint8_t)(rd8(m, a0) & 0x7Fu);
        uint32_t a2 = a5 - 0x1B54u;
        uint8_t d2b = rd8(m, a2 + ch);

        r->d[0] = (uint32_t)ch;
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;
        r->a[2] = a2;
        if (d2b != 0u) {
            wr8(m, a2 + ch, 0u);
            a2 = a5 - 0x1AD4u;
            wr16(m, a2, 0x0486u);
            a2 += 2u;
            wr8(m, a2, d2b);
            a2 += 1u;
            wr8(m, a2, 0u);
            a2 += 1u;
            r->a[2] = a2;
            push_long(m, r, 0x00003E6Au);
            if ((rc = Pb_003C32(m, r)) < 0) return rc;

            a2 = a5 - 0x1AD4u;
            wr16(m, a2, 0x0382u);
            a2 += 2u;
            wr8(m, a2, d2b);
            a2 += 1u;
            r->a[2] = a2;
            push_long(m, r, 0x00003E78u);
            if ((rc = Pb_003C32(m, r)) < 0) return rc;
        }
        r->a[7] += 4u;
        break;
    }
    case 0x00003E7Au:
        if ((rc = Pb_003E7A(m, r)) < 0) return rc;
        break;
    case 0x00003EAAu:
        r->a[7] += 4u;
        break;
    default:
        return -1;
    }

    d1w = (uint16_t)(r->d[1] & 0xFFFFu);
    d1w = (uint16_t)(d1w + d1w);
    wr16(m, a1 + 0x480u, d1w);

    r->d[0] = rd32(m, save_sp + 0u);
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[1] = rd32(m, save_sp + 16u);
    r->a[2] = rd32(m, save_sp + 20u);
    r->a[7] = sp + 4u;
    return 0;
}

/* partial 0x0A3122: stop sound RAM_41F7F2 if > 0 via 0x003E00, else stop all channels via 0x003EAC. */
static int sub_0A3122(const f3mem_t *m, f3regs_t *r)
{
    int16_t snd = (int16_t)rd16(m, 0x0041F7F2u);
    int rc;

    if (snd <= 0) {
        push_long(m, r, 0x000A3120u);
        if ((rc = sub_003EAC(m, r)) < 0) return rc;
        r->a[7] += 4u;
        return 0;
    }

    push_word(m, r, (uint16_t)snd);
    push_long(m, r, 0x000A3138u);
    if ((rc = sub_003E00(m, r)) < 0) return rc;
    r->a[7] += 2u;
    r->a[7] += 4u;
    return 0;
}

int Pb_0A0F26(const f3mem_t *m, f3regs_t *r)
{
    int rc;
    int seg = 0;

    /* Reachable via MODE=seg mid-routine injection for 0x0A0FCE (blocked earlier by Pb_0A8F18 when 0x41F838 & 1). */
    switch (r->pc) {
    case 0x000A0FCEu: seg = 1; goto L_0A0FCE;
    default: break;
    }

    wr32(m, 0x0041F6C0u, rd32(m, 0x0041F6C0u) + 1u); /* 0x0A0F26 addi.l #$1, $41f6c0.l */
    push_long(m, r, 0x000A0F36u);                   /* 0x0A0F30 jsr $a81dc.l */
    if ((rc = sub_0A81DC(m, r)) < 0) return rc;
    push_long(m, r, 0x000A0F3Cu);                   /* 0x0A0F36 jsr $afea6.l */
    if ((rc = Pb_0AFEA6(m, r)) < 0) return rc;
    push_long(m, r, 0x000A0F42u);                   /* 0x0A0F3C jsr $b5062.l */
    if ((rc = sub_0B5062(m, r)) < 0) return rc;
    push_long(m, r, 0x000A0F48u);                   /* 0x0A0F42 jsr $b2362.l */
    if ((rc = Pb_0B2362(m, r)) < 0) return rc;
    push_long(m, r, 0x000A0F4Eu);                   /* 0x0A0F48 jsr $b06ae.l */
    if ((rc = Pb_0B06AE(m, r)) < 0) return rc;

    push_long(m, r, r->a[1]);                       /* 0x0A0F4E movem.l a1, -(a7) */
    r->a[1] = r->a[0];                              /* 0x0A0F52 movea.l a0, a1 */
    push_long(m, r, 0x000A0F5Au);                   /* 0x0A0F54 jsr $a8730.l */
    if ((rc = Pb_0A8730(m, r)) < 0) return rc;
    r->a[1] = rd32(m, r->a[7]);                     /* 0x0A0F5A movem.l (a7)+, a1 */
    r->a[7] += 4u;

    push_long(m, r, 0x000A0F64u);                   /* 0x0A0F5E jsr $a8f18.l */
    if ((rc = Pb_0A8F18(m, r)) < 0) return rc;
    push_long(m, r, 0x000A0F6Au);                   /* 0x0A0F64 jsr $b462e.l */
    if ((rc = Pb_0B462E(m, r)) < 0) return rc;
    push_long(m, r, 0x000A0F70u);                   /* 0x0A0F6A jsr $a1018.l */
    if ((rc = Pb_0A1018(m, r)) < 0) return rc;

    if ((rd8(m, 0x0041F83Bu) & 0x40u) != 0u) {      /* 0x0A0F70..0x0A0F78 btst.b #$6, $41f83b.l ; beq.b $a0fce */
        if (rd8(m, 0x0040AFE4u) != 0u) {            /* 0x0A0F7A..0x0A0F80 tst.b $40afe4.l ; beq.b $a0f98 */
            push_long(m, r, 0x000A0F86u);           /* 0x0A0F82 bsr.w $a3122 */
            if ((rc = sub_0A3122(m, r)) < 0) return rc;
            wr16(m, 0x0041F772u, 0u);               /* 0x0A0F86 move.w #$0, $41f772.l */
            wr16(m, 0x0041F776u, 1u);               /* 0x0A0F8E move.w #$1, $41f776.l */
            goto L_0A1000;                          /* 0x0A0F96 bra.b $a1000 */
        } else {
            wr8(m, r->a[0] + 0x56u, 0u);            /* 0x0A0F98 move.b #$0, $56(a0) */
            push_long(m, r, 0x000A0FA4u);           /* 0x0A0F9E jsr $ad8a8.l */
            if ((rc = Pb_0AD8A8(m, r)) < 0) return rc;
            if (rd16(m, 0x0041F76Eu) != 2u) {       /* 0x0A0FA4..0x0A0FAC cmpi.w #$2, $41f76e.l ; beq.b $a0fb4 */
                wr8(m, r->a[0] + 0x56u, 8u);        /* 0x0A0FAE move.b #$8, $56(a0) */
            }
            wr8(m, 0x0040AFE6u, 1u);                /* 0x0A0FB4 move.b #$1, $40afe6.l */
            wr16(m, 0x0041F772u, 0x001Fu);          /* 0x0A0FBC move.w #$1f, $41f772.l */
            wr16(m, 0x0041F7F2u, 0x00B3u);          /* 0x0A0FC4 move.w #$b3, $41f7f2.l */
            goto L_0A1000;                          /* 0x0A0FCC bra.b $a1000 */
        }
    }

L_0A0FCE:
    if ((rd8(m, 0x0041F838u) & 0x01u) != 0u) {      /* 0x0A0FCE..0x0A0FD6 btst.b #$0, $41f838.l ; beq.b $a1000 */
        push_long(m, r, 0x000A0FDCu);               /* 0x0A0FD8 bsr.w $a1d3c */
        if ((rc = Pb_0A1D3C(m, r)) < 0) return rc;
        wr8(m, r->a[0] + 0x56u, 9u);                /* 0x0A0FDC move.b #$9, $56(a0) */
        wr8(m, 0x0040AFE6u, 1u);                    /* 0x0A0FE2 move.b #$1, $40afe6.l */
        wr16(m, 0x0041F772u, 6u);                   /* 0x0A0FEA move.w #$6, $41f772.l */
        push_word(m, r, 0x003Bu);                   /* 0x0A0FF2 move.w #$3b, -(a7) */
        push_long(m, r, 0x000A0FFCu);               /* 0x0A0FF6 jsr $3c72.l */
        if ((rc = Pb_003C72(m, r)) < 0) return rc;
        r->a[7] += 2u;                              /* 0x0A0FFC lea.l $2(a7), a7 */
    }

L_0A1000:
    push_long(m, r, 0x000A1006u);                   /* 0x0A1000 jsr $a842a.l */
    if ((rc = sub_0A842A(m, r)) < 0) return rc;
    push_long(m, r, 0x000A100Cu);                   /* 0x0A1006 jsr $aa012.l */
    if ((rc = Pb_0AA012(m, r)) < 0) return rc;
    push_long(m, r, 0x000A1012u);                   /* 0x0A100C jsr $aadec.l */
    if ((rc = Pb_0AADEC(m, r)) < 0) return rc;
    push_long(m, r, 0x000A1016u);                   /* 0x0A1012 bsr.w $a2d66 */
    if ((rc = Pb_0A2D66(m, r)) < 0) return rc;

    if (seg) {
        r->pc = 0x000A1016u;
        return 0;
    }
    r->a[7] += 4u;                                  /* 0x0A1016 rts */
    return 0;
}
