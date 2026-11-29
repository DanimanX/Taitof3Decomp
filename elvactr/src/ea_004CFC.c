/* ROM 0x004CFC: cycle the four-entry sound-command ring (A5-0x60B2 picks the
 * slot, wrapped at 4) through one of the two id tables at 0x4D40 / 0x4D48 —
 * 0x4D48 (ids 0x7E..0x81) once A5-0x60D6 has reached 2 — and hand the id to
 * the sound driver 0x2F3A.
 *
 *   004CFC  movem.l d0/a0,-(a7)
 *   004D00  A0 = 0x4D40 ; if (A5-0x60D6 >= 2) A0 = 0x4D48
 *   004D14  A5-0x60B2 = (A5-0x60B2 + 1) & 3 ; D0.w = A0[A5-0x60B2]
 *   004D2E  push.w D0 ; jsr $2F3A ; lea 2(a7),a7 ; movem.l (a7)+ ; rts */
#include "ea_auto.h"

/* ROM 0x003706: slope-corrected pitch byte from A5-0x7F2A into A5-0x7E18. */
static void ea_s3706(const f3mem_t *m, f3regs_t *r);

/* ROM 0x003024: 7-bit voice command (the mirror of 0x2F8E's plain form). */
static void ea_h3024(const f3mem_t *m, f3regs_t *r);

/* ROM 0x00307A: note-on: 0x58F (only when the slot is armed), 0x68D, 0x68E. */
static void ea_h307A(const f3mem_t *m, f3regs_t *r);

/* ROM 0x002F3A: queue the descriptor A5-0x7EB4[id] under sound DPRAM word
 * 0xC00480. Returns -1 for a descriptor byte whose handler is not modelled. */
static int h_2f3a(const f3mem_t *m, f3regs_t *r);

static void ea_s3706(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t d0;

    r->a[7] = sp - 4u;                            /* 0x003706 movem.l d0,-(a7) */
    wr32(m, r->a[7], r->d[0]);

    d0 = rd16(m, a5 - 0x7F2Au);
    if (rd16(m, a5 - 0x7E1Cu) != 0) {             /* 0x003710 tst.w */
        d0 = (uint16_t)(d0 - 0x20u);
        if ((int16_t)d0 < 0) {                    /* 0x00371A bge 0x373C */
            int32_t t = (int32_t)(int16_t)d0 * (int16_t)rd16(m, a5 - 0x7E1Au);
            d0 = (uint16_t)(int16_t)((int16_t)(uint16_t)t >> 8);
            d0 = (uint16_t)(d0 + rd16(m, a5 - 0x7E1Au));
        } else {
            d0 = rd16(m, a5 - 0x7E1Au);
        }
    } else {
        d0 = (uint16_t)(d0 - 0x20u);
        if ((int16_t)d0 <= 0) {                   /* 0x00372C ble 0x373C */
            d0 = rd16(m, a5 - 0x7E1Au);
        } else {
            int32_t t = (int32_t)(int16_t)d0 * (int16_t)rd16(m, a5 - 0x7E1Au);
            d0 = (uint16_t)(int16_t)((int16_t)(uint16_t)t >> 8);
            d0 = (uint16_t)(-(int16_t)d0);        /* 0x003734 neg.w */
            d0 = (uint16_t)(d0 + rd16(m, a5 - 0x7E1Au));
        }
    }
    d0 = (uint16_t)((d0 & 0xFF00u) | (d0 & 0x007Fu)); /* 0x003740 andi.b #$7f,d0 */
    wr8(m, a5 - 0x7E18u, (uint8_t)d0);                /* 0x003744 */

    r->d[0] = rd32(m, r->a[7]);                   /* 0x003748 movem.l (a7)+,d0 */
    r->a[7] = sp + 4u;                            /* 0x00374C rts */
}

static void ea_h3024(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint8_t b = rd8(m, a0);

    wr8(m, a5 - 0x7EACu + (b & 0x7Fu), b);        /* 0x00302C..0x003030 */
    wr16(m, a5 - 0x7E2Cu, 0x0381u);               /* 0x003034 */
    wr8(m, a5 - 0x7E2Au, b);                      /* 0x003038 */
    push_long(m, r, 0x00303Eu);                   /* 0x00303E bsr.w $2e8c */
    Ea_002E8C(m, r);

    wr16(m, a5 - 0x7E1Cu, 0u);                    /* 0x003042 */
    wr16(m, a5 - 0x7E1Au, 0u);                    /* 0x003046 */
    wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));        /* 0x00304A */
    push_long(m, r, 0x003050u);                   /* 0x003050 bsr.w $3706 */
    ea_s3706(m, r);

    wr16(m, a5 - 0x7E2Cu, 0x0486u);               /* 0x003054 */
    wr8(m, a5 - 0x7E2Au, b);                      /* 0x003058 */
    wr8(m, a5 - 0x7E29u, rd8(m, a5 - 0x7E18u));   /* 0x00305E */
    push_long(m, r, 0x003062u);                   /* 0x003062 bsr.w $2e8c */
    Ea_002E8C(m, r);

    wr16(m, a5 - 0x7E2Cu, 0x0488u);               /* 0x003066 */
    wr8(m, a5 - 0x7E2Au, b);                      /* 0x00306E */
    wr8(m, a5 - 0x7E29u, rd8(m, a0 + 2u));        /* 0x003070 */
    push_long(m, r, 0x003074u);                   /* 0x003074 bsr.w $2e8c */
    Ea_002E8C(m, r);
    r->a[7] += 4u;                                /* 0x003078 rts */
}

static void ea_h307A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    /* $9e8f(a5,D0.w) and $9eae(a5,D0.w*2) are SIGNED words: A5-0x6171 and
     * A5-0x6152 (0x401E8F / 0x401EAE). */
    uint32_t p_byte, p_word;
    uint16_t idx, d0;

    idx = rd8(m, a0);                             /* 0x00307A..0x00307C */
    idx = (uint16_t)(idx - 1u);                   /* 0x00307E subi.w #1 */
    idx = (uint16_t)(idx << 3);                   /* 0x003082 asl.w #3 */
    idx = (uint16_t)((idx & 0xFF00u) |
                     (((idx & 0xFFu) + rd8(m, a0 + 2u)) & 0xFFu)); /* 0x003084 add.b */
    p_word = a5 - 0x6152u + (uint32_t)((int32_t)(int16_t)idx * 2); /* 0x003088 pea */
    p_byte = a5 - 0x6171u + (uint32_t)(int32_t)(int16_t)idx;       /* 0x00308E pea */
    push_long(m, r, p_word);
    push_long(m, r, p_byte);

    if (rd16(m, p_word) != 0u) {                  /* 0x003094 tst.w ; beq 0x30B8 */
        d0 = rd8(m, p_byte);                      /* 0x00309C */
        if (d0 != 0u) {                           /* 0x0030A2 beq 0x30B8 */
            wr16(m, a5 - 0x7E2Cu, 0x058Fu);       /* 0x0030A8 */
            wr8(m, a5 - 0x7E2Au, rd8(m, a0));     /* 0x0030AC */
            wr8(m, a5 - 0x7E29u, rd8(m, a0 + 2u));/* 0x0030AE */
            wr8(m, a5 - 0x7E28u, (uint8_t)d0);    /* 0x0030B2 */
            push_long(m, r, 0x0030B8u);           /* 0x0030B4 bsr.w $2e8c */
            Ea_002E8C(m, r);
            r->d[0] = set_word(r->d[0], d0);
        }
    }

    wr16(m, a5 - 0x7E2Cu, 0x068Du);               /* 0x0030B8 */
    wr8(m, a5 - 0x7E2Au, rd8(m, a0));             /* 0x0030C0 */
    wr8(m, a5 - 0x7E29u, rd8(m, a0 + 2u));        /* 0x0030C2 */
    wr8(m, a5 - 0x7E28u, rd8(m, a0 + 3u));        /* 0x0030C6 */
    wr8(m, a5 - 0x7E27u, rd8(m, a0 + 4u));        /* 0x0030CA */
    push_long(m, r, 0x0030D2u);                   /* 0x0030CE bsr.w $2e8c */
    Ea_002E8C(m, r);

    wr16(m, a5 - 0x7E1Cu, 0xFFFFu);               /* 0x0030D2 */
    wr16(m, a5 - 0x7E1Au, 0u);                    /* 0x0030D8 */
    wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));        /* 0x0030DC */
    push_long(m, r, 0x0030E2u);                   /* 0x0030E2 bsr.w $3706 */
    ea_s3706(m, r);

    wr16(m, a5 - 0x7E2Cu, 0x068Eu);               /* 0x0030E6 */
    wr8(m, a5 - 0x7E2Au, rd8(m, a0));             /* 0x0030EE */
    wr8(m, a5 - 0x7E29u, rd8(m, a0 + 2u));        /* 0x0030F0 */
    wr8(m, a5 - 0x7E28u, rd8(m, a0 + 5u));        /* 0x0030F4 */
    wr8(m, a5 - 0x7E27u, rd8(m, a5 - 0x7E18u));   /* 0x0030F8 */
    push_long(m, r, 0x003100u);                   /* 0x0030FC bsr.w $2e8c */
    Ea_002E8C(m, r);

    r->a[2] = rd32(m, r->a[7]);                   /* 0x003100 movea.l (a7)+,a2 */
    r->a[7] += 4u;
    wr8(m, p_byte, rd8(m, a0 + 5u));              /* 0x003102 */
    r->a[2] = rd32(m, r->a[7]);                   /* 0x003106 movea.l (a7)+,a2 */
    r->a[7] += 4u;

    d0 = (uint16_t)(int16_t)(int8_t)rd8(m, a0 + 6u);          /* 0x003108..0x00310E */
    if ((int16_t)d0 < 0) {                        /* 0x003110 bmi */
        /* keep the (negative) value */
    } else if ((int16_t)d0 != 0) {                /* 0x003112 bne */
        d0 = (uint16_t)((int16_t)d0 * 0x3C);      /* 0x003116 muls.w #$3c */
    } else {
        d0 = 0x003Cu;                             /* 0x003114 moveq #1 then muls */
    }
    wr16(m, p_word, d0);                          /* 0x00311A move.w d0,(a2) */
    r->d[0] = set_word(r->d[0], d0);
    r->a[7] += 4u;                                /* 0x00311C rts */
}

static int h_2f3a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t s = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2];
    uint32_t target;
    int rc = 0;

    /* 0x002F3A movem.l d0-d2/a0-a2,-(a7): a7 = s-24, $1c(a7) = s+4 */
    r->a[7] = s - 24u;
    wr32(m, s - 4u, a2);
    wr32(m, s - 8u, a1);
    wr32(m, s - 12u, a0);
    wr32(m, s - 16u, d2);
    wr32(m, s - 20u, d1);
    wr32(m, s - 24u, d0);

    d0 = (d0 & 0xFFFF0000u) | rd16(m, s + 4u);    /* 0x002F44 move.w $1c(a7),d0 */
    if (rd8(m, a5 - 0x7EB0u) == 0u &&             /* 0x002F3E tst.b ; bne 0x2F7E */
        (int16_t)(uint16_t)d0 >= 0) {             /* 0x002F48 bmi 0x2F7E */
        d2 = (d2 & 0xFFFF0000u) | rd16(m, 0x00008334u);           /* 0x002F4A */
        if ((int16_t)(uint16_t)d0 <= (int16_t)(uint16_t)d2) {     /* 0x002F52 bgt */
            a1 = 0xC00000u;                       /* 0x002F54 */
            d1 = (d1 & 0xFFFF0000u) |
                 (uint16_t)(rd16(m, a1 + 0x480u) >> 1);            /* 0x002F5A/0x002F5E */
            a0 = rd32(m, a5 - 0x7EB4u);           /* 0x002F60 */
            a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 4)); /* 0x002F64 */
            d0 = rd8(m, a0);                      /* 0x002F6A move.b (a0)+,d0 */
            a0 += 1u;
            d0 = (d0 & 0xFFFF0000u) |
                 rd16(m, 0x002F84u +
                      (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 2)); /* 0x002F6C */
            target = 0x002F84u + (uint32_t)(int32_t)(int16_t)(uint16_t)d0; /* 0x002F74 */

            r->a[0] = a0;
            r->a[1] = a1;
            r->d[1] = d1;
            push_long(m, r, 0x002F78u);           /* the jsr's return address */
            switch (target) {
            case 0x002F8Eu: (void)Ea_002F8E(m, r); break;  /* 0x002F8E */
            case 0x003024u: ea_h3024(m, r); break;         /* 0x003024 */
            case 0x00307Au: ea_h307A(m, r); break;         /* 0x00307A */
            case 0x00311Eu: (void)Ea_00311E(m, r); break;  /* 0x00311E */
            case 0x003134u: r->a[7] += 4u; break;          /* 0x003134 bare rts */
            default: r->a[7] += 4u; rc = -1; break;        /* no handler modelled */
            }
            d1 = r->d[1];                         /* the handlers bump D1 */
            d1 = (d1 & 0xFFFF0000u) |
                 (uint16_t)(2u * (uint16_t)d1);   /* 0x002F78 add.w d1,d1 */
            wr16(m, a1 + 0x480u, (uint16_t)d1);   /* 0x002F7A */
        }
    }

    /* 0x002F7E movem.l (a7)+,d0-d2/a0-a2 */
    r->d[0] = rd32(m, s - 24u);
    r->d[1] = rd32(m, s - 20u);
    r->d[2] = rd32(m, s - 16u);
    r->a[0] = rd32(m, s - 12u);
    r->a[1] = rd32(m, s - 8u);
    r->a[2] = rd32(m, s - 4u);
    r->a[7] = s + 4u;                             /* 0x002F82 rts */
    return rc;
}

int Ea_004CFC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], a0 = r->a[0];
    uint32_t tbl;
    uint16_t n;

    /* 0x004CFC movem.l d0/a0,-(a7): d0 at sp-8, a0 at sp-4 */
    r->a[7] = sp - 8u;
    wr32(m, sp - 4u, a0);
    wr32(m, sp - 8u, d0);

    tbl = 0x00004D40u;                            /* 0x004D00 lea $4d40(pc),a0 */
    if ((int16_t)rd16(m, a5 - 0x60D6u) >= 2)      /* 0x004D06 cmpi.w #2 ; blt */
        tbl = 0x00004D48u;                        /* 0x004D0E lea $4d48(pc),a0 */

    n = (uint16_t)(rd16(m, a5 - 0x60B2u) + 1u);   /* 0x004D14 addq.w #1 */
    wr16(m, a5 - 0x60B2u, n);
    d0 = (d0 & 0xFFFF0000u) | n;                  /* 0x004D18 */
    if ((int16_t)n >= 4) {                        /* 0x004D1C cmpi.w #4 ; blt */
        d0 = 0u;                                  /* 0x004D24 moveq #$0,d0 */
        wr16(m, a5 - 0x60B2u, 0u);                /* 0x004D26 */
    }
    d0 = (d0 & 0xFFFF0000u) |                     /* 0x004D2A move.w (a0,d0.w*2) */
         rd16(m, tbl + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 2));

    push_word(m, r, (uint16_t)d0);                /* 0x004D2E */
    push_long(m, r, 0x004D36u);                   /* 0x004D30 jsr $2f3a.l */
    int rc = h_2f3a(m, r);
    r->a[7] = r->a[7] + 2u;                       /* 0x004D36 lea.l $2(a7),a7 */

    r->d[0] = rd32(m, sp - 8u);                   /* 0x004D3A movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                            /* 0x004D3E rts */
    return rc;
}
