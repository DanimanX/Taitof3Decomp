/* ROM 0x098DE4: draw character select portrait, name/text, and state<3 selection frame while counting down A4+0x2A, then trigger SFX A4+0x26 if state==2 and advance (A6) to 0x098E22. */
#include "pb_auto.h"

/* ROM 0x099016: draw sprite descriptor A4+0x1C centered at (A4+0x8, A4+0xC) with palette A4+0x22. */
static int sub_099016(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = rd32(m, a4 + 0x1Cu);             /* 0x099016 movea.l $1c(a4), a0 */
    uint32_t d0 = 0u;                               /* 0x09901A moveq #$0, d0 */
    uint32_t d1 = 0u;                               /* 0x09901C moveq #$0, d1 */
    uint16_t d0w, d1w;
    int rc;

    d1w = (uint16_t)((rd8(m, a0) + 1u) << 3);       /* 0x09901E..0x09902A */
    d0w = (uint16_t)((rd8(m, a0 + 1u) + 1u) << 3);  /* 0x099020..0x099028 */
    d0w = (uint16_t)(-(int16_t)d0w + rd16(m, a4 + 0x08u)); /* 0x09902C..0x099030 */
    d1w = (uint16_t)(-(int16_t)d1w + rd16(m, a4 + 0x0Cu)); /* 0x09902E..0x099034 */
    d0 = set_word(d0, d0w);
    d1 = set_word(d1, d1w);

    r->a[0] = a0;
    r->d[0] = d0;
    r->d[1] = d1;
    push_word(m, r, 0u);                            /* 0x099038 move.w #$0, -(a7) */
    push_word(m, r, rd16(m, a4 + 0x22u));           /* 0x09903C move.w $22(a4), -(a7) */
    push_word(m, r, d1w);                           /* 0x099040 move.w d1, -(a7) */
    push_word(m, r, d0w);                           /* 0x099042 move.w d0, -(a7) */
    push_word(m, r, 0u);                            /* 0x099044 move.w #$0, -(a7) */
    push_long(m, r, a0);                            /* 0x099048 move.l a0, -(a7) */
    push_long(m, r, 0x00099050u);                   /* 0x09904A jsr $2a70.l */
    if ((rc = Pb_002A70(m, r)) < 0) return rc;
    r->a[7] += 14u;                                 /* 0x099050 lea.l $e(a7), a7 */
    r->a[7] += 4u;                                  /* 0x099054 rts */
    return 0;
}

/* ROM 0x098E3E: draw label/name sprite list at A4+0x2C (if non-null) above (A4+0x8, A4+0xC). */
static int sub_098E3E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = rd32(m, a4 + 0x2Cu);              /* 0x098E3E move.l $2c(a4), d0 */
    uint32_t a0, d1, d2, d3;
    uint16_t d0w, d1w, d2w, d3w;
    int rc;

    if (d0 == 0u) {                                 /* 0x098E42 beq.w $98e8c */
        r->d[0] = 0u;
        r->a[7] += 4u;                              /* 0x098E8C rts */
        return 0;
    }

    a0 = d0;                                        /* 0x098E46 movea.l d0, a0 */
    d0w = rd16(m, a4 + 0x08u);                      /* 0x098E48 move.w $8(a4), d0 */
    d1w = rd16(m, a4 + 0x0Cu);                      /* 0x098E4C move.w $c(a4), d1 */
    d2w = rd16(m, a0); a0 += 2u;                    /* 0x098E50 move.w (a0)+, d2 */
    d3w = d2w;                                      /* 0x098E52 move.w d2, d3 */
    d2w = (uint16_t)(d2w << 2);                     /* 0x098E54 lsl.w #$2, d2 */
    d0w = (uint16_t)(d0w - d2w);                    /* 0x098E56 sub.w d2, d0 */
    d1w = (uint16_t)(d1w - 0x0068u);                /* 0x098E58 subi.w #$68, d1 */

    d0 = set_word(d0, d0w);
    d1 = set_word(r->d[1], d1w);
    d2 = set_word(r->d[2], d2w);
    d3 = set_word(r->d[3], d3w);

    if (rd32(m, a4 + 0x2Cu) == 0x00098D40u) {       /* 0x098E5C..0x098E64 cmpi.l #$98d40, $2c(a4) ; beq.w $98e8e */
        uint32_t ptr = rd32(m, a0); a0 += 4u;
        d0w = (uint16_t)(d0w - 0x000Cu);            /* 0x098E8E subi.w #$c, d0 */
        d0 = set_word(d0, d0w);
        r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3; r->a[0] = a0;
        push_word(m, r, 0u);                        /* 0x098E92 */
        push_word(m, r, 0x01A0u);                   /* 0x098E96 */
        push_word(m, r, d1w);                       /* 0x098E9A */
        push_word(m, r, d0w);                       /* 0x098E9C */
        push_word(m, r, 0u);                        /* 0x098E9E */
        push_long(m, r, ptr);                       /* 0x098EA2 move.l (a0)+, -(a7) */
        push_long(m, r, 0x00098EAAu);               /* 0x098EA4 jsr $2a70.l */
        if ((rc = Pb_002A70(m, r)) < 0) return rc;
        r->a[7] += 14u;                             /* 0x098EAA lea.l $e(a7), a7 */
        r->a[7] += 4u;                              /* 0x098EAE rts */
        return 0;
    }

    d3w = (uint16_t)(d3w - 1u);                     /* 0x098E68 subq.w #$1, d3 */
    for (;;) {
        uint32_t ptr = rd32(m, a0); a0 += 4u;
        r->d[0] = set_word(d0, d0w);
        r->d[1] = d1;
        r->d[2] = d2;
        r->d[3] = set_word(d3, d3w);
        r->a[0] = a0;
        push_word(m, r, 0u);                        /* 0x098E6A */
        push_word(m, r, 0x01A1u);                   /* 0x098E6E */
        push_word(m, r, d1w);                       /* 0x098E72 */
        push_word(m, r, d0w);                       /* 0x098E74 */
        push_word(m, r, 0u);                        /* 0x098E76 */
        push_long(m, r, ptr);                       /* 0x098E7A move.l (a0)+, -(a7) */
        push_long(m, r, 0x00098E82u);               /* 0x098E7C jsr $2a70.l */
        if ((rc = Pb_002A70(m, r)) < 0) return rc;
        r->a[7] += 14u;                             /* 0x098E82 lea.l $e(a7), a7 */
        d0w = (uint16_t)(d0w + 8u);                 /* 0x098E86 addq.w #$8, d0 */
        d3w--;                                      /* 0x098E88 dbra d3, $98e6a */
        if (d3w == 0xFFFFu)
            break;
    }

    r->d[0] = set_word(d0, d0w);
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = set_word(d3, d3w);
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x098E8C rts */
    return 0;
}

/* ROM 0x099068: draw portrait sprite (A4) centered at (A4+0x8, A4+0xC) with palette A4+0x4. */
static int sub_099068(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = rd32(m, a4);                      /* 0x099068 movea.l (a4), a0 */
    uint16_t d0w = (uint16_t)(-(int16_t)((rd8(m, a0 + 1u) + 1u) << 3) + rd16(m, a4 + 0x08u));
    uint16_t d1w = (uint16_t)(-(int16_t)((rd8(m, a0) + 1u) << 3) + rd16(m, a4 + 0x0Cu));
    int rc;

    r->a[0] = a0;
    r->d[0] = (uint32_t)d0w;
    r->d[1] = (uint32_t)d1w;
    push_word(m, r, 0u);                            /* 0x099088 */
    push_word(m, r, rd16(m, a4 + 0x04u));           /* 0x09908C */
    push_word(m, r, d1w);                           /* 0x099090 */
    push_word(m, r, d0w);                           /* 0x099092 */
    push_word(m, r, 0u);                            /* 0x099094 */
    push_long(m, r, a0);                            /* 0x099098 */
    push_long(m, r, 0x000990A0u);                   /* 0x09909A jsr $2a70.l */
    if ((rc = Pb_002A70(m, r)) < 0) return rc;
    r->a[7] += 14u;                                 /* 0x0990A0 lea.l $e(a7), a7 */
    r->a[7] += 4u;                                  /* 0x0990A4 rts */
    return 0;
}

/* ROM 0x0990A6: draw blinking placeholder portrait 0x016F46 centered at (A4+0x8, A4+0xC). */
static int sub_0990A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t a0 = 0x00016F46u;                      /* 0x0990A6 lea.l $16f46.l, a0 */
    uint16_t d0w = (uint16_t)(-(int16_t)((rd8(m, a0 + 1u) + 1u) << 3) + rd16(m, a4 + 0x08u));
    uint16_t d1w = (uint16_t)(-(int16_t)((rd8(m, a0) + 1u) << 3) + rd16(m, a4 + 0x0Cu));
    uint16_t d2w = (uint16_t)(rd16(m, a5 - 0x0622u) & 1u); /* 0x0990CA..0x0990CE */
    int rc;

    r->a[0] = a0;
    r->d[0] = (uint32_t)d0w;
    r->d[1] = (uint32_t)d1w;
    r->d[2] = set_word(r->d[2], d2w);
    push_word(m, r, d2w);                           /* 0x0990D2 move.w d2, -(a7) */
    push_word(m, r, 0x01AEu);                       /* 0x0990D4 */
    push_word(m, r, d1w);                           /* 0x0990D8 */
    push_word(m, r, d0w);                           /* 0x0990DA */
    push_word(m, r, 0u);                            /* 0x0990DC */
    push_long(m, r, a0);                            /* 0x0990E0 */
    push_long(m, r, 0x000990E8u);                   /* 0x0990E2 jsr $2a70.l */
    if ((rc = Pb_002A70(m, r)) < 0) return rc;
    r->a[7] += 14u;                                 /* 0x0990E8 lea.l $e(a7), a7 */
    r->a[7] += 4u;                                  /* 0x0990EC rts */
    return 0;
}

/* ROM 0x099056: draw portrait (0x099068) if A4+0x28 > D0.w, else blinking placeholder (0x0990A6). */
static int sub_099056(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    if ((int16_t)r->d[0] >= (int16_t)rd16(m, r->a[4] + 0x28u)) { /* 0x099056..0x09905A */
        push_long(m, r, 0x00099066u);               /* 0x099062 bsr.w $990a6 */
        if ((rc = sub_0990A6(m, r)) < 0) return rc;
        r->a[7] += 4u;                              /* 0x099066 rts */
        return 0;
    }

    push_long(m, r, 0x00099060u);                   /* 0x09905C bsr.w $99068 */
    if ((rc = sub_099068(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x099060 rts */
    return 0;
}

static int emit_frame_sprite(const f3mem_t *m, f3regs_t *r, uint16_t flip,
                             uint16_t y, uint16_t x, uint32_t desc, uint32_t ret)
{
    int rc;
    push_word(m, r, flip);
    push_word(m, r, 0x01A2u);
    push_word(m, r, y);
    push_word(m, r, x);
    push_word(m, r, 0u);
    push_long(m, r, desc);
    push_long(m, r, ret);
    if ((rc = Pb_002A70(m, r)) < 0) return rc;
    r->a[7] += 14u;
    return 0;
}

/* ROM 0x098EB0: draw tiled border frame around portrait centered at (A4+0x8, A4+0xC). */
static int sub_098EB0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = rd32(m, a4);                      /* 0x098EB0 movea.l (a4), a0 */
    uint16_t d0w = (uint16_t)(-(int16_t)((rd8(m, a0 + 1u) + 1u) << 3) + rd16(m, a4 + 0x08u));
    uint16_t d1w = (uint16_t)(-(int16_t)((rd8(m, a0) + 1u) << 3) + rd16(m, a4 + 0x0Cu));
    uint16_t d2w = (uint16_t)(d0w + 8u);            /* 0x098ED0..0x098ED4 */
    uint16_t d3w = (uint16_t)(d1w - 8u);            /* 0x098ED2..0x098ED6 */
    uint16_t d4w = (uint16_t)(d3w + 0x0060u);       /* 0x098ED8..0x098EDA */
    uint16_t d7w = 6u;                              /* 0x098EDE moveq #$6, d7 */
    int rc;

    r->a[0] = a0;
    r->d[0] = (uint32_t)d0w;
    r->d[1] = (uint32_t)d1w;
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);
    r->d[4] = set_word(r->d[4], d4w);
    r->d[7] = (uint32_t)d7w;

    for (;;) {
        if ((rc = emit_frame_sprite(m, r, 2u, d3w, d2w, 0x0001FE6Cu, 0x00098EFCu)) < 0) return rc;
        if ((rc = emit_frame_sprite(m, r, 0u, d4w, d2w, 0x0001FE6Cu, 0x00098F1Cu)) < 0) return rc;
        d2w = (uint16_t)(d2w + 0x0010u);            /* 0x098F20 addi.w #$10, d2 */
        d7w--;                                      /* 0x098F24 dbra d7, $98ee0 */
        if (d7w == 0xFFFFu)
            break;
    }

    d2w = (uint16_t)(d0w - 8u);                     /* 0x098F28..0x098F2C */
    d3w = (uint16_t)(d1w + 8u);                     /* 0x098F2A..0x098F2E */
    d4w = (uint16_t)(d2w + 0x0080u);                /* 0x098F30..0x098F32 */
    d7w = 4u;                                       /* 0x098F36 moveq #$4, d7 */
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);
    r->d[4] = set_word(r->d[4], d4w);
    r->d[7] = (uint32_t)d7w;

    for (;;) {
        if ((rc = emit_frame_sprite(m, r, 0u, d3w, d2w, 0x0001FE72u, 0x00098F54u)) < 0) return rc;
        if ((rc = emit_frame_sprite(m, r, 1u, d3w, d4w, 0x0001FE72u, 0x00098F74u)) < 0) return rc;
        d3w = (uint16_t)(d3w + 0x0010u);            /* 0x098F78 addi.w #$10, d3 */
        d7w--;                                      /* 0x098F7C dbra d7, $98f38 */
        if (d7w == 0xFFFFu)
            break;
    }

    d2w = (uint16_t)(d0w - 8u);                     /* 0x098F80..0x098F84 */
    d3w = (uint16_t)(d1w - 8u);                     /* 0x098F82..0x098F86 */
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);
    r->d[7] = set_word(r->d[7], d7w);

    if ((rc = emit_frame_sprite(m, r, 2u, d3w, d2w, 0x0001FE66u, 0x00098FA4u)) < 0) return rc;
    d2w = (uint16_t)(d2w + 0x0080u);                /* 0x098FA8 */
    r->d[2] = set_word(r->d[2], d2w);
    if ((rc = emit_frame_sprite(m, r, 3u, d3w, d2w, 0x0001FE66u, 0x00098FC8u)) < 0) return rc;
    d3w = (uint16_t)(d3w + 0x0060u);                /* 0x098FCC */
    r->d[3] = set_word(r->d[3], d3w);
    if ((rc = emit_frame_sprite(m, r, 1u, d3w, d2w, 0x0001FE66u, 0x00098FECu)) < 0) return rc;
    d2w = (uint16_t)(d2w - 0x0080u);                /* 0x098FF0 */
    r->d[2] = set_word(r->d[2], d2w);
    if ((rc = emit_frame_sprite(m, r, 0u, d3w, d2w, 0x0001FE66u, 0x00099010u)) < 0) return rc;

    r->a[7] += 4u;                                  /* 0x099014 rts */
    return 0;
}

int Pb_098DE4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t cnt;
    int rc;

    push_long(m, r, 0x00098DE8u);                   /* 0x098DE4 bsr.w $99016 */
    if ((rc = sub_099016(m, r)) < 0) return rc;

    push_long(m, r, 0x00098DECu);                   /* 0x098DE8 bsr.w $98e3e */
    if ((rc = sub_098E3E(m, r)) < 0) return rc;

    if ((int16_t)rd16(m, a4 + 0x28u) < 3) {         /* 0x098DEC..0x098DF2 cmpi.w #$3, $28(a4) ; bge.b $98dfe */
        r->d[0] = 2u;                               /* 0x098DF4 moveq #$2, d0 */
        push_long(m, r, 0x00098DFAu);               /* 0x098DF6 bsr.w $99056 */
        if ((rc = sub_099056(m, r)) < 0) return rc;

        push_long(m, r, 0x00098DFEu);               /* 0x098DFA bsr.w $98eb0 */
        if ((rc = sub_098EB0(m, r)) < 0) return rc;
    }

    cnt = (uint16_t)(rd16(m, a4 + 0x2Au) - 1u);     /* 0x098DFE subq.w #$1, $2a(a4) */
    wr16(m, a4 + 0x2Au, cnt);
    if ((int16_t)cnt >= 0) {                        /* 0x098E02 bpl.b $98ddc */
        wr32(m, r->a[6], 0x00098DE4u);              /* 0x098DDC move.l #$98de4, (a6) */
        r->a[7] += 4u;                              /* 0x098DE2 rts */
        return 0;
    }

    if (rd16(m, a4 + 0x28u) == 2u) {                /* 0x098E04..0x098E0A cmpi.w #$2, $28(a4) ; bne.b $98e1a */
        push_word(m, r, rd16(m, a4 + 0x26u));       /* 0x098E0C move.w $26(a4), -(a7) */
        push_long(m, r, 0x00098E16u);               /* 0x098E10 jsr $3c72.l */
        if ((rc = Pb_003C72(m, r)) < 0) return rc;
        r->a[7] += 2u;                              /* 0x098E16 lea.l $2(a7), a7 */
    }

    wr32(m, r->a[6], 0x00098E22u);                  /* 0x098E1A move.l #$98e22, (a6) */
    r->a[7] += 4u;                                  /* 0x098E20 rts */
    return 0;
}
