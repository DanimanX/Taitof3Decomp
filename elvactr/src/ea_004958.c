/* ROM 0x004958: stage a "0x13" sound effect through the 0x002F3A dispatcher,
 * then seed the A5-0xAC0/-0xAC2/-0xAC4 staging words from the caller's object
 * (A4+0x46/+0x4A/+0x52/+0x54/+0xA8/+0xAA/+0xAC) and pop one pending record
 * through 0x0B948A, which runs its 0x0B94B2 handler (index A5-0xABE = 1 here)
 * to arm the record's motion. */
#include "ea_auto.h"

static void s_2f8e(const f3mem_t *m, f3regs_t *r);
static void s_3024(const f3mem_t *m, f3regs_t *r);
static void s_307a(const f3mem_t *m, f3regs_t *r);
static void s_311e(const f3mem_t *m, f3regs_t *r);

/* 0x002E8C: copy the length-prefixed packet at A5-0x7E2C into the sound DPRAM
 * window at A1 with the running 10-bit index in D1.w; D1.w ends advanced by
 * the packet length. */
static void s_2e8c(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = r->a[1];
    uint32_t a2 = a5 - 0x7E2Cu;                    /* 0x002E8C lea.l -$7e2c(a5),a2 */
    uint16_t d1 = (uint16_t)r->d[1];
    uint16_t d0 = rd8(m, a2);                      /* 0x002E92 move.b (a2)+,d0 */
    a2 += 1u;

    wr8(m, a1 + (uint32_t)d1, (uint8_t)d0);        /* 0x002E94 move.b d0,(a1,d1.w) */
    d0 = (uint16_t)(d0 - 1u);                      /* 0x002E98 subq.w #1,d0 */
    for (;;) {
        d1 = (uint16_t)((d1 + 1u) & 0x03FFu);      /* 0x002EA0/0x002EA2 */
        d0 = (uint16_t)(d0 - 1u);                  /* 0x002EA6 dbra d0 */
        if (d0 == 0xFFFFu)
            break;
        wr8(m, a1 + (uint32_t)d1, rd8(m, a2));     /* 0x002E9C move.b (a2)+,(a1,d1.w) */
        a2 += 1u;
    }
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);
    r->a[2] = a2;
    r->a[7] += 4u;                                 /* 0x002EAA rts */
}

/* 0x003706: derive the 7-bit pitch byte A5-0x7E18 from A5-0x7F2A bent by the
 * A5-0x7E1A slide amount; the A5-0x7E1C direction word picks the arm. */
static void s_3706(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0;

    d0 = set_word(r->d[0], rd16(m, a5 - 0x7F2Au)); /* 0x00370C */
    if (rd16(m, a5 - 0x7E1Cu) != 0u) {             /* 0x003710 tst.w -$7e1c(a5) */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 0x20u)); /* 0x003716 */
        if ((int16_t)(uint16_t)d0 >= 0) {          /* 0x00371A bge */
            d0 = set_word(d0, rd16(m, a5 - 0x7E1Au)); /* 0x00373C */
        } else {
            d0 = set_word(d0, (uint16_t)((int32_t)(int16_t)(uint16_t)d0 *
                                         (int32_t)(int16_t)rd16(m, a5 - 0x7E1Au))); /* 0x00371C */
            d0 = set_word(d0, (uint16_t)((int16_t)(uint16_t)d0 >> 8)); /* 0x003720 asr.w #8 */
            d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a5 - 0x7E1Au))); /* 0x003722 */
        }
    } else {
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 0x20u)); /* 0x003728 */
        if ((int16_t)(uint16_t)d0 <= 0) {          /* 0x00372C ble */
            d0 = set_word(d0, rd16(m, a5 - 0x7E1Au)); /* 0x00373C */
        } else {
            d0 = set_word(d0, (uint16_t)((int32_t)(int16_t)(uint16_t)d0 *
                                         (int32_t)(int16_t)rd16(m, a5 - 0x7E1Au))); /* 0x00372E */
            d0 = set_word(d0, (uint16_t)((int16_t)(uint16_t)d0 >> 8)); /* 0x003732 */
            d0 = set_word(d0, (uint16_t)(0u - (uint16_t)d0));          /* 0x003734 neg.w */
            d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a5 - 0x7E1Au))); /* 0x003736 */
        }
    }
    wr8(m, a5 - 0x7E18u, (uint8_t)((uint16_t)d0 & 0x7Fu)); /* 0x003740 andi.b #$7f */
    r->d[0] = d0;
    r->a[7] += 4u;                                 /* 0x00374C rts */
}

/* 0x0030A4/0x0030B8/0x0030E6 helper: start a queue packet at A5-0x7E2C. */
static uint32_t q_put_word(const f3mem_t *m, uint32_t a5, uint32_t pos, uint16_t w)
{
    wr16(m, a5 - 0x7E2Cu + pos, w);
    return pos + 2u;
}

static uint32_t q_put_byte(const f3mem_t *m, uint32_t a5, uint32_t pos, uint8_t b)
{
    wr8(m, a5 - 0x7E2Cu + pos, b);
    return pos + 1u;
}

/* 0x00307A: command 0x02 of the 0x007BBC script table -- instrument note with
 * a per-(patch,channel) voice gate and the slide/pitch words. The two PEA
 * addresses (A5+0x9EAE+idx*2 and A5+0x9E8F+idx) are computed up front from the
 * index in D0 and popped at the end, after D0 has been reused. */
static void s_307a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0 = r->a[0];
    uint32_t d0, idx, pos;

    d0 = set_word(r->d[0], rd8(m, a0));            /* 0x307C move.b (a0),d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 1u)); /* 0x307E subi.w #$1,d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 << 3)); /* 0x3082 asl.w #3,d0 */
    d0 = set_word(d0, (uint16_t)((uint8_t)d0 + rd8(m, a0 + 0x02u))); /* 0x3084 add.b */
    idx = (uint16_t)d0;
    r->d[0] = d0;
    r->a[0] = a0;

    if (rd16(m, a5 - 0x6152u + (uint32_t)(int32_t)(int16_t)(uint16_t)(idx * 2u)) != 0u &&
        rd8(m, a5 - 0x6171u + (uint32_t)idx) != 0u) {
        uint8_t gate = rd8(m, a5 - 0x6171u + (uint32_t)idx); /* 0x309C */
        pos = q_put_word(m, a5, 0u, 0x058Fu);      /* 0x30A8 */
        pos = q_put_byte(m, a5, pos, rd8(m, a0));  /* 0x30AC */
        pos = q_put_byte(m, a5, pos, rd8(m, a0 + 0x02u)); /* 0x30AE */
        (void)q_put_byte(m, a5, pos, gate);        /* 0x30B2 */
        r->d[0] = d0;
        r->a[0] = a0;
        r->a[1] = 0xC00000u;
        push_long(m, r, 0x0030B8u);                /* 0x30B4 bsr.w $2e8c */
        s_2e8c(m, r);
    }

    pos = q_put_word(m, a5, 0u, 0x068Du);          /* 0x30BC */
    pos = q_put_byte(m, a5, pos, rd8(m, a0));      /* 0x30C0 */
    pos = q_put_byte(m, a5, pos, rd8(m, a0 + 0x02u)); /* 0x30C2 */
    pos = q_put_byte(m, a5, pos, rd8(m, a0 + 0x03u)); /* 0x30C6 */
    (void)q_put_byte(m, a5, pos, rd8(m, a0 + 0x04u)); /* 0x30CA */
    r->d[0] = d0;
    r->a[0] = a0;
    r->a[1] = 0xC00000u;
    push_long(m, r, 0x0030D2u);                    /* 0x30CE bsr.w $2e8c */
    s_2e8c(m, r);

    wr16(m, a5 - 0x7E1Cu, 0xFFFFu);                /* 0x30D2 */
    wr16(m, a5 - 0x7E1Au, 0u);                     /* 0x30D8 */
    wr8(m, a5 - 0x7E19u, rd8(m, a0 + 0x01u));      /* 0x30DC */
    push_long(m, r, 0x0030E6u);                    /* 0x30E2 bsr.w $3706 */
    s_3706(m, r);

    pos = q_put_word(m, a5, 0u, 0x068Eu);          /* 0x30EA */
    pos = q_put_byte(m, a5, pos, rd8(m, a0));      /* 0x30EE */
    pos = q_put_byte(m, a5, pos, rd8(m, a0 + 0x02u)); /* 0x30F0 */
    pos = q_put_byte(m, a5, pos, rd8(m, a0 + 0x05u)); /* 0x30F4 */
    (void)q_put_byte(m, a5, pos, rd8(m, a5 - 0x7E18u)); /* 0x30F8 */
    r->d[0] = d0;
    r->a[0] = a0;
    r->a[1] = 0xC00000u;
    push_long(m, r, 0x003100u);                    /* 0x30FC bsr.w $2e8c */
    s_2e8c(m, r);

    /* 0x3100 movea.l (a7)+,a2 ; 0x3102 move.b $5(a0),(a2) */
    r->a[2] = a5 - 0x6171u + (uint32_t)idx;
    wr8(m, r->a[2], rd8(m, a0 + 0x05u));

    d0 = set_word(r->d[0], rd8(m, a0 + 0x06u));    /* 0x310A move.b $6(a0),d0 */
    d0 = set_word(d0, (uint16_t)(int16_t)(int8_t)(uint8_t)d0); /* 0x310E ext.w d0 */
    if ((int16_t)(uint16_t)d0 >= 0) {              /* 0x3110 bmi */
        if ((uint16_t)d0 == 0u)                    /* 0x3112 bne */
            d0 = set_word(d0, 1u);                 /* 0x3114 moveq #1,d0 */
        d0 = set_word(d0, (uint16_t)((int32_t)(int16_t)(uint16_t)d0 * 0x3C)); /* 0x3116 */
    }
    /* 0x3106 movea.l (a7)+,a2 ; 0x311A move.w d0,(a2) */
    r->d[0] = d0;
    wr16(m, a5 - 0x6152u + (uint32_t)(int32_t)(int16_t)(uint16_t)(idx * 2u),
         (uint16_t)d0);
    r->a[0] = a0;
}

/* 0x002F8E: command 0x01 (single-byte voice update; bit 7 selects a second
 * 0x0486 packet for the mirrored channel). */
static void s_2f8e(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0 = r->a[0];
    uint32_t d0 = set_word(r->d[0], rd8(m, a0));   /* 0x2F90 move.b (a0),d0 */
    uint32_t pos;

    if (((uint8_t)d0 & 0x80u) == 0u) {             /* 0x2F92 bmi.b $2fd0 */
        wr8(m, a5 - 0x7EACu + (uint32_t)(uint16_t)d0, rd8(m, a0)); /* 0x2F98 */
        pos = q_put_word(m, a5, 0u, 0x0381u);      /* 0x2FA0 */
        pos = q_put_byte(m, a5, pos, rd8(m, a0));  /* 0x2FA4 */
        r->d[0] = d0;
        r->a[0] = a0;
        r->a[1] = 0xC00000u;
        push_long(m, r, 0x002FAAu);                /* 0x2FA6 bsr.w $2e8c */
        s_2e8c(m, r);
        wr16(m, a5 - 0x7E1Cu, 0u);                 /* 0x2FAA */
        wr16(m, a5 - 0x7E1Au, 0u);                 /* 0x2FAE */
        wr8(m, a5 - 0x7E19u, rd8(m, a0 + 0x01u));  /* 0x2FB2 */
        push_long(m, r, 0x002FBCu);                /* 0x2FB8 bsr.w $3706 */
        s_3706(m, r);
        pos = q_put_word(m, a5, 0u, 0x0486u);      /* 0x2FC0 */
        pos = q_put_byte(m, a5, pos, rd8(m, a0));  /* 0x2FC4 */
        (void)q_put_byte(m, a5, pos, rd8(m, a5 - 0x7E18u)); /* 0x2FC6 */
        r->d[0] = d0;
        r->a[0] = a0;
        r->a[1] = 0xC00000u;
        push_long(m, r, 0x002FCEu);                /* 0x2FCA bsr.w $2e8c */
        s_2e8c(m, r);
        return;                                    /* 0x2FCE rts */
    }

    d0 = set_word(d0, (uint16_t)((uint8_t)d0 & 0x7Fu)); /* 0x2FD0 andi.b #$7f,d0 */
    wr8(m, a5 - 0x7EACu + (uint32_t)(uint16_t)d0, rd8(m, a0)); /* 0x2FD8 */
    r->d[2] = set_word(r->d[2], (uint16_t)(uint8_t)d0); /* 0x2FDC move.b d0,d2 */
    pos = q_put_word(m, a5, 0u, 0x0381u);          /* 0x2FE2 */
    pos = q_put_byte(m, a5, pos, rd8(m, a0));      /* 0x2FE6 */
    r->d[0] = d0;
    r->a[0] = a0;
    r->a[1] = 0xC00000u;
    push_long(m, r, 0x002FECu);                    /* 0x2FE8 bsr.w $2e8c */
    s_2e8c(m, r);
    wr16(m, a5 - 0x7E1Cu, 0u);                     /* 0x2FEC */
    wr16(m, a5 - 0x7E1Au, 0u);                     /* 0x2FF0 */
    wr8(m, a5 - 0x7E19u, rd8(m, a0 + 0x01u));      /* 0x2FF4 */
    push_long(m, r, 0x002FFEu);                    /* 0x2FFA bsr.w $3706 */
    s_3706(m, r);

    pos = q_put_word(m, a5, 0u, 0x0486u);          /* 0x3002 */
    pos = q_put_byte(m, a5, pos, rd8(m, a0));      /* 0x3006 */
    (void)q_put_byte(m, a5, pos, rd8(m, a5 - 0x7E18u)); /* 0x3008 */
    r->d[0] = d0;
    r->a[0] = a0;
    r->a[1] = 0xC00000u;
    push_long(m, r, 0x003010u);                    /* 0x300C bsr.w $2e8c */
    s_2e8c(m, r);

    pos = q_put_word(m, a5, 0u, 0x0486u);          /* 0x3014 */
    pos = q_put_byte(m, a5, pos, (uint8_t)r->d[2]); /* 0x3018 move.b d2,(a2)+ */
    (void)q_put_byte(m, a5, pos, rd8(m, a5 - 0x7E18u)); /* 0x301A */
    r->d[0] = d0;
    r->a[1] = 0xC00000u;
    push_long(m, r, 0x003022u);                    /* 0x301E bsr.w $2e8c */
    s_2e8c(m, r);
    r->a[0] = a0;
}

/* 0x003024: command 0x04 (voice update with the extra 0x0488 pair). */
static void s_3024(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0 = r->a[0];
    uint32_t d0 = set_word(r->d[0], (uint16_t)(rd8(m, a0) & 0x7Fu)); /* 0x3026/0x3028 */
    uint32_t pos;

    wr8(m, a5 - 0x7EACu + (uint32_t)(uint16_t)d0, rd8(m, a0)); /* 0x3030 */
    pos = q_put_word(m, a5, 0u, 0x0381u);          /* 0x3038 */
    pos = q_put_byte(m, a5, pos, rd8(m, a0));      /* 0x303C */
    r->d[0] = d0;
    r->a[1] = 0xC00000u;
    push_long(m, r, 0x003042u);                    /* 0x303E bsr.w $2e8c */
    s_2e8c(m, r);
    a0 = r->a[0];

    wr16(m, a5 - 0x7E1Cu, 0u);                     /* 0x3042 */
    wr16(m, a5 - 0x7E1Au, 0u);                     /* 0x3046 */
    wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));         /* 0x304A */
    push_long(m, r, 0x003054u);                    /* 0x3050 bsr.w $3706 */
    s_3706(m, r);
    a0 = r->a[0];

    pos = q_put_word(m, a5, 0u, 0x0486u);          /* 0x3058 */
    pos = q_put_byte(m, a5, pos, rd8(m, a0));      /* 0x305C */
    pos = q_put_byte(m, a5, pos, rd8(m, a5 - 0x7E18u)); /* 0x305E */
    r->a[1] = 0xC00000u;
    push_long(m, r, 0x003066u);                    /* 0x3062 bsr.w $2e8c */
    s_2e8c(m, r);
    a0 = r->a[0];

    pos = q_put_word(m, a5, 0u, 0x0488u);          /* 0x306A */
    pos = q_put_byte(m, a5, pos, rd8(m, a0));      /* 0x306E */
    pos = q_put_byte(m, a5, pos, rd8(m, a0 + 1u)); /* 0x3070 */
    r->a[1] = 0xC00000u;
    push_long(m, r, 0x003078u);                    /* 0x3074 bsr.w $2e8c */
    s_2e8c(m, r);
    r->a[0] = a0;
}

/* 0x00311E: raw byte-stream copy -- D0 = count, A2 = source, A1/D1.w the
 * DPRAM ring. */
static void s_311e(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1], a2 = r->a[2];
    uint16_t d1 = (uint16_t)r->d[1];
    uint16_t d0 = (uint16_t)(uint8_t)rd8(m, a2);   /* 0x3120 move.b (a0)+,d0 */

    a2 += 1u;
    for (;;) {
        wr8(m, a1 + (uint32_t)d1, rd8(m, a2));     /* 0x3124 */
        a2 += 1u;
        d1 = (uint16_t)((d1 + 1u) & 0x03FFu);      /* 0x3128/0x312A */
        d0 = (uint16_t)(d0 - 1u);                  /* 0x312E dbra d0 */
        if (d0 == 0xFFFFu)
            break;
    }
    r->a[2] = a2;
    r->a[7] += 4u;                                 /* 0x3132 rts */
}

/* 0x002F3A: run the sound script whose index is the pushed word. */
static void s_2f3a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t d0, d1;
    uint16_t off;

    r->a[7] = sp - 24u;                            /* 0x002F3A movem.l d0-d2/a0-a2 */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);
    wr32(m, r->a[7] + 20u, r->a[2]);

    if (rd8(m, a5 - 0x7EB0u) == 0u &&              /* 0x002F3E tst.b -$7eb0(a5) */
        (int16_t)(d0 = rd16(m, sp + 4u)) >= 0 &&   /* 0x002F44 move.w $1c(a7),d0 */
        (int16_t)(uint16_t)d0 <= (int16_t)rd16(m, 0x00008334u)) { /* 0x002F50 bgt */
        r->d[0] = set_word(r->d[0], (uint16_t)d0);
        r->a[1] = 0xC00000u;                       /* 0x002F54 lea.l $c00000.l,a1 */
        d1 = set_word(r->d[1], (uint16_t)(rd16(m, 0xC00000u + 0x480u) >> 1)); /* 0x002F5A */
        r->d[1] = d1;
        r->a[0] = rd32(m, a5 - 0x7EB4u);           /* 0x002F60 movea.l -$7eb4(a5),a0 */
        r->a[0] = rd32(m, r->a[0] + (uint32_t)(uint16_t)d0 * 4u); /* 0x002F64 */
        d0 = set_word(r->d[0], rd8(m, r->a[0]));   /* 0x002F68/0x002F6A move.b (a0)+,d0 */
        r->a[0] += 1u;
        off = rd16(m, 0x00002F84u + (uint32_t)(uint16_t)d0 * 2u); /* 0x002F6C */
        r->d[0] = set_word(r->d[0], (uint16_t)d0);
        r->a[1] = 0xC00000u;
        r->d[1] = d1;
        switch (off) {
        case 0x000Au: s_2f8e(m, r); break;
        case 0x00A0u: s_3024(m, r); break;
        case 0x00F6u: s_307a(m, r); break;
        case 0x019Au: s_311e(m, r); break;
        default: break;                            /* 0x01B0 and beyond: bare rts */
        }
        d1 = r->d[1];
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 + (uint16_t)d1)); /* 0x002F78 add.w d1,d1 */
        wr16(m, 0xC00000u + 0x480u, (uint16_t)d1); /* 0x002F7A move.w d1,$480(a1) */
        r->d[1] = d1;
    }

    r->d[0] = rd32(m, r->a[7] + 0u);               /* 0x002F7E movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[7] = sp + 4u;                             /* 0x002F82 rts */
}

/* 0x0B9564: shared tail of the 0x0B94E0/0x0B94F2/0x0B9504/0x0B9516/
 * 0x0B9544/0x0B9556 handlers -- arm the popped record with the staged box. */
static void s_b9564(const f3mem_t *m, f3regs_t *r, uint32_t d0)
{
    uint32_t a5 = r->a[5], a2 = r->a[2];

    if (rd16(m, a5 - 0x85Eu) != 0u)                /* 0x0B9564 tst.w -$85e(a5) */
        return;
    if (rd16(m, a5 - 0xAC4u) == 0u)                /* 0x0B956C tst.w -$ac4(a5) */
        d0 = 0u - d0;                              /* 0x0B9572 neg.l d0 */
    wr32(m, a2 + 0x0014u, d0);                     /* 0x0B9574 */
    wr16(m, a2 + 0x0018u, 0u);                     /* 0x0B9578 */
    wr16(m, a2 + 0x000Eu, 0u);                     /* 0x0B957C */
    wr32(m, a2 + 0x0004u, 0u);                     /* 0x0B9580 */
    wr32(m, a2 + 0x0008u, 0u);                     /* 0x0B9584 */
    wr16(m, a2 + 0x0004u, rd16(m, a5 - 0xAC2u));   /* 0x0B9588 */
    wr16(m, a2 + 0x0008u, rd16(m, a5 - 0xAC0u));   /* 0x0B958E */
    wr16(m, a2 + 0x0008u, (uint16_t)(rd16(m, a2 + 0x0008u) - 0x10u)); /* 0x0B9594 */
    r->a[6] = 0x0000B95A2u;                        /* 0x0B959A lea.l $b95a2(pc),a6 */
    wr32(m, a2, r->a[6]);                          /* 0x0B959E move.l a6,(a2) */
    r->d[0] = d0;
}

/* 0x0B95E0: the two bit-handler tail (0x0B9528/0x0B9536). */
static void s_b95e0(const f3mem_t *m, f3regs_t *r, uint32_t d0)
{
    uint32_t a5 = r->a[5], a2 = r->a[2];

    if (rd16(m, a5 - 0x85Eu) != 0u)                /* 0x0B95E0 */
        return;
    if (rd16(m, a5 - 0xAC4u) == 0u)                /* 0x0B95E8 */
        d0 = 0u - d0;                              /* 0x0B95EE neg.l d0 */
    wr32(m, a2 + 0x0014u, d0);                     /* 0x0B95F0 */
    wr16(m, a2 + 0x0018u, 0u);                     /* 0x0B95F4 */
    wr32(m, a2 + 0x0004u, 0u);                     /* 0x0B95F8 */
    wr32(m, a2 + 0x0008u, 0u);                     /* 0x0B95FC */
    wr16(m, a2 + 0x0004u, rd16(m, a5 - 0xAC2u));   /* 0x0B9600 */
    wr16(m, a2 + 0x0008u, rd16(m, a5 - 0xAC0u));   /* 0x0B9606 */
    wr16(m, a2 + 0x0008u, (uint16_t)(rd16(m, a2 + 0x0008u) - 0x10u)); /* 0x0B960C */
    r->a[6] = 0x0000B961Au;                        /* 0x0B9612 */
    wr32(m, a2, r->a[6]);                          /* 0x0B9616 */
    r->d[0] = d0;
}

/* 0x0B948A: pop one pending record off the A5-0xA6E ring and run the handler
 * picked by A5-0xABE from the 0x0B94B2 table onto it. */
static void s_b948a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = rd32(m, a5 - 0xA6Eu);            /* 0x0B948A movea.l -$a6e(a5),a0 */
    uint32_t d0, a1;

    if (a0 >= 0x00407584u) {                       /* 0x0B948E cmpa.l #$407584,a0 */
        r->a[0] = a0;
        r->a[7] += 4u;                             /* 0x0B94B0 rts */
        return;
    }
    r->a[2] = rd32(m, a0);                         /* 0x0B9496 movea.l (a0),a2 */
    d0 = r->a[2];                                  /* 0x0B9498 move.l a2,d0 */
    wr32(m, a0, 0u);                               /* 0x0B949A clr.l (a0)+ */
    a0 += 4u;
    wr32(m, a5 - 0xA6Eu, a0);                      /* 0x0B949C */
    r->d[0] = d0;
    r->a[0] = a0;

    d0 = set_word(d0, rd16(m, a5 - 0xABEu));       /* 0x0B94A0 move.w -$abe(a5),d0 */
    a1 = rd32(m, 0x0000B94B2u + (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 4u); /* 0x0B94A4 */
    r->a[1] = a1;
    r->d[0] = d0;

    /* Each entry arms A2+0x10 and then falls into one of the two shared
     * tails (0x0B9564 / 0x0B95E0). */
    switch (a1) {
    case 0x000B94E0u: wr32(m, r->a[2] + 0x0010u, 0x00010000u);
                      s_b9564(m, r, 0x00048000u); break;
    case 0x000B94F2u: wr32(m, r->a[2] + 0x0010u, 0x00010000u);
                      s_b9564(m, r, 0x00058000u); break;
    case 0x000B9504u: wr32(m, r->a[2] + 0x0010u, 0x00008000u);
                      s_b9564(m, r, 0x0002C000u); break;
    case 0x000B9516u: wr32(m, r->a[2] + 0x0010u, 0x00004000u);
                      s_b9564(m, r, 0x0002C000u); break;
    case 0x000B9528u: wr32(m, r->a[2] + 0x0010u, 0x00008000u);
                      s_b95e0(m, r, 1u); break;
    case 0x000B9536u: wr32(m, r->a[2] + 0x0010u, 0x00004000u);
                      s_b95e0(m, r, 1u); break;
    case 0x000B9544u: wr32(m, r->a[2] + 0x0010u, 0x00010000u);
                      s_b9564(m, r, 0x00030000u); break;
    case 0x000B9556u: wr32(m, r->a[2] + 0x0010u, 0x00010000u);
                      s_b9564(m, r, 0x0002C000u); break;
    default: break;
    }
    r->a[7] += 4u;                                 /* 0x0B94AE rts */
}

int Ea_004958(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];

    push_word(m, r, 0x0013u);                      /* 0x004958 move.w #$13,-(a7) */
    push_long(m, r, 0x004962u);                    /* 0x00495C jsr $2f3a.l */
    s_2f3a(m, r);
    r->a[7] += 2u;                                 /* 0x004962 lea.l $2(a7),a7 */

    wr16(m, a5 - 0x0ABEu, 1u);                     /* 0x004966 move.w #$1,-$abe(a5) */
    wr16(m, a5 - 0x0AC2u, rd16(m, a4 + 0x0046u));  /* 0x00496C */
    wr16(m, a5 - 0x0AC0u, rd16(m, a4 + 0x004Au));  /* 0x004972 */

    {   /* 0x004978..0x004996 */
        uint32_t d0 = set_word(r->d[0], rd16(m, a4 + 0x0052u));
        uint32_t d1 = set_word(r->d[1], rd16(m, a4 + 0x0054u));
        wr16(m, a5 - 0x0AC2u, (uint16_t)(rd16(m, a5 - 0x0AC2u) + (uint16_t)d0));
        wr16(m, a5 - 0x0AC0u, (uint16_t)(rd16(m, a5 - 0x0AC0u) + (uint16_t)d1));
        d0 = set_word(d0, rd16(m, a4 + 0x00A8u));
        wr16(m, a5 - 0x0AC2u, (uint16_t)(rd16(m, a5 - 0x0AC2u) + (uint16_t)d0));
        d0 = set_word(d0, rd16(m, a4 + 0x00AAu));
        wr16(m, a5 - 0x0AC0u, (uint16_t)(rd16(m, a5 - 0x0AC0u) + (uint16_t)d0));
        r->d[0] = d0;
        r->d[1] = d1;
    }
    wr16(m, a5 - 0x0AC4u, rd16(m, a4 + 0x00ACu));  /* 0x004998 */

    push_long(m, r, 0x0049A4u);                    /* 0x00499E jsr $b948a.l */
    s_b948a(m, r);
    r->a[7] += 4u;                                 /* 0x0049A4 rts */
    return 0;
}
