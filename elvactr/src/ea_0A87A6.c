/* ROM 0x0A87A6: pick the object's next script from the floor probe made by
 * 0x0A8392 (D0 = 0 when the object stands outside its cell, D1 = the cell
 * edge word). Standing clear of the edge on the first probe installs the
 * idle script 0x0A8D9C; hitting the edge flips bit 0 of A4+0xAD and re-probes,
 * which selects 0x0A8F74 (still blocked) or 0x0A8DC0 (edge found). The state
 * then arms A4+0x20 at A4+0x34 and tail-jumps through the object's 0x03FE4
 * vtable stub into 0x0A8BA4.
 *
 * 0x0A8BA4's tick reaches the actor-attack path here, which stages sound
 * through 0x004A50/0x004CB0/0x004CFC/0x004DB4, spawns through
 * 0x0043B2 -> 0x00393C and finishes through 0x003FF4; that part is below. */
#include "ea_auto.h"

/* Set when a callee reached from a helper could not finish: the entry then reports the bail. */
static int ea_callee_bailed;

/* Word operand sign-extended to a 32-bit address delta. */
static int32_t sx16(uint16_t v)
{
    return (int32_t)(int16_t)v;
}

/* 0x0039C0: pop an object block off the A5-0x60EE pool and clear it with
 * 0x0039E0. D0 = the block (A4 points at it), 0 when the pool is exhausted. */
static void s_39c0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[0] = rd32(m, a5 - 0x60EEu);               /* 0x0039C0 */
    if (r->a[0] < 0x00403090u) {                   /* 0x0039C4 cmpa.l #$403090,a0 */
        r->a[4] = rd32(m, r->a[0]);                /* 0x0039CC movea.l (a0),a4 */
        r->d[0] = r->a[4];                         /* 0x0039CE move.l a4,d0 */
        wr32(m, r->a[0], 0u);                      /* 0x0039D0 clr.l (a0)+ */
        r->a[0] += 4u;
        wr32(m, a5 - 0x60EEu, r->a[0]);            /* 0x0039D2 */
        push_long(m, r, 0x0039DAu);                /* 0x0039D6 bsr.w $39e0 */
        (void)Ea_0039E0(m, r);
    } else {
        r->d[0] = 0u;                              /* 0x0039DC moveq #$0,d0 */
    }
    r->a[7] += 4u;                                 /* 0x0039DE rts */
}

/* 0x0A68FE: pop an anim block off the A5-0xAE8 free list, hang it on A4+4 and
 * clear it. D0 = the block, 0 when the list is exhausted. */
static void s_a68fe(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];

    r->a[0] = rd32(m, a5 - 0x0AE8u);               /* 0x0A68FE */
    if (r->a[0] < 0x00407518u) {                   /* 0x0A6902 cmpa.l #$407518,a0 */
        r->a[1] = rd32(m, r->a[0]);                /* 0x0A690A movea.l (a0),a1 */
        r->d[0] = r->a[1];                         /* 0x0A690C move.l a1,d0 */
        wr32(m, r->a[0], 0u);                      /* 0x0A690E clr.l (a0)+ */
        r->a[0] += 4u;
        wr32(m, a5 - 0x0AE8u, r->a[0]);            /* 0x0A6910 */
        wr32(m, a4 + 0x0004u, r->a[1]);            /* 0x0A6914 */
        wr16(m, r->a[1] + 0x0000u, 0u);            /* 0x0A6918 clr.w (a1) */
        wr16(m, r->a[1] + 0x0008u, 0u);            /* 0x0A691A */
        wr16(m, r->a[1] + 0x0004u, 0u);            /* 0x0A691E */
        wr16(m, r->a[1] + 0x000Cu, 0u);            /* 0x0A6922 */
        wr16(m, r->a[1] + 0x0010u, 0u);            /* 0x0A6926 */
        wr8(m, r->a[1] + 0x0012u, 0xFFu);          /* 0x0A692A move.b #$ff,$12(a1) */
        wr8(m, r->a[1] + 0x0013u, 0x00u);          /* 0x0A6930 clr.b $13(a1) */
    } else {
        r->d[0] = 0u;                              /* 0x0A6936 moveq #$0,d0 */
    }
    r->a[7] += 4u;                                 /* 0x0A6938 rts */
}

/* 0x0A6954: release the anim block at A4+4 back onto the A5-0xAE8 free list. */
static void s_a6954(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = rd32(m, a4 + 0x04u);

    r->d[0] = d0;                                  /* 0x0A6954 move.l $4(a4),d0 */
    if (d0 != 0u) {
        r->a[1] = d0;                              /* 0x0A695A movea.l d0,a1 */
        r->a[0] = rd32(m, a5 - 0x0AE8u);           /* 0x0A695C */
        r->a[0] -= 4u;                             /* 0x0A6960 move.l a1,-(a0) */
        wr32(m, r->a[0], r->a[1]);
        wr32(m, a5 - 0x0AE8u, r->a[0]);            /* 0x0A6962 */
        wr8(m, r->a[1] + 0x0013u, 0x00u);          /* 0x0A6966 */
        wr32(m, a4 + 0x0004u, 0u);                 /* 0x0A696C */
    }
    r->a[7] += 4u;                                 /* 0x0A6974 rts */
}

/* 0x003A4A: the shared object epilogue -- installs the four handler slots,
 * arms +0x20 at +0x34 and the 0x3A7A script loop. */
static void s_3a4a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x000Cu, 0x00003A9Au);            /* 0x003A4A */
    wr32(m, a4 + 0x0010u, 0x00003AA0u);            /* 0x003A52 */
    wr32(m, a4 + 0x0014u, 0x00003AA6u);            /* 0x003A5A */
    wr32(m, a4 + 0x0018u, 0x00003AACu);            /* 0x003A62 */
    r->a[0] = a4 + 0x0034u;                        /* 0x003A6A lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                /* 0x003A6E */
    r->a[6] = 0x00003A7Au;                         /* 0x003A72 lea.l $3a7a(pc),a6 */
    wr32(m, a4 + 0x0000u, r->a[6]);                /* 0x003A76 move.l a6,(a4) */
    r->a[7] += 4u;                                 /* 0x003A78 rts */
}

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

/* 0x004566/0x004590 body: push (x, y-0x28, y-2) for 0x0BDB38/0x0BDD0E, then
 * read back the found key word (SP+4) and the record pointer (SP+6). */
static void s_y_probe(const f3mem_t *m, f3regs_t *r, uint32_t fn, uint32_t ret)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = set_word(r->d[0], rd16(m, a4 + 0x0046u));       /* 0x00456E */
    uint32_t d1 = set_word(r->d[1], rd16(m, a4 + 0x004Au));       /* 0x004572 */
    uint32_t d2 = set_word(r->d[2], (uint16_t)d1);                /* 0x004576 move.w d1,d2 */

    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 0x28u));          /* 0x004578 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 - 2u));             /* 0x00457C */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    push_word(m, r, (uint16_t)d2);                                /* 0x00457E */
    push_word(m, r, (uint16_t)d1);                                /* 0x004580 */
    push_word(m, r, (uint16_t)d0);                                /* 0x004582 */
    push_long(m, r, ret);                                         /* 0x004584 jsr */
    if (fn == 0x0000BDB38u)
        (void)Ea_0BDB38(m, r);
    else
        (void)Ea_0BDD0E(m, r);

    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));                /* 0x00458A */
    r->a[7] += 2u;
    r->a[0] = rd32(m, r->a[7]);                                   /* 0x00458C */
    r->a[7] += 4u;
}

/* 0x00456E: the 0x0BDB38 variant. */
static void s_456e(const f3mem_t *m, f3regs_t *r)
{
    s_y_probe(m, r, 0x0000BDB38u, 0x00458Au);
    r->a[7] += 4u;                                                /* 0x00458E rts */
}

/* 0x004590: the 0x0BDD0E variant. */
static void s_4590(const f3mem_t *m, f3regs_t *r)
{
    s_y_probe(m, r, 0x0000BDD0Eu, 0x0045ACu);
    r->a[7] += 4u;                                                /* 0x0045B0 rts */
}

/* 0x004466: cache the floor cell under the object into A4+0xBE..0xC6, nudge
 * A4+0x4A by a cell when the probe rounded, then widen the cached cell with
 * the two edge probes. */
static void s_4466(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1, a0;
    uint16_t y;

    d0 = set_word(r->d[0], rd16(m, a4 + 0x0046u));                /* 0x004466 */
    d1 = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x004Au) - 8u)); /* 0x004472 */
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x00447Cu);                                   /* 0x004476 jsr $bd9f2.l */
    (void)Ea_0BD9F2(m, r);

    d0 = r->d[0];
    a0 = r->a[0];
    wr16(m, a4 + 0x00BEu, (uint16_t)d0);                          /* 0x00447C */
    wr16(m, a4 + 0x00C0u, rd16(m, a0 + 0x0000u));                 /* 0x004480 */
    wr16(m, a4 + 0x00C2u, rd16(m, a0 + 0x0002u));                 /* 0x004484 */
    wr16(m, a4 + 0x00C4u, rd16(m, a0 + 0x0004u));                 /* 0x00448A */
    wr16(m, a4 + 0x00C6u, rd16(m, a0 + 0x0006u));                 /* 0x004490 */

    y = rd16(m, a4 + 0x004Au);
    if ((uint16_t)d0 != y) {                                      /* 0x004496 cmp/beq */
        if ((int16_t)(uint16_t)d0 < (int16_t)y)                   /* 0x00449C blt */
            wr32(m, a4 + 0x004Au, rd32(m, a4 + 0x004Au) - 0x00010000u); /* 0x0044A8 */
        else
            wr32(m, a4 + 0x004Au, rd32(m, a4 + 0x004Au) + 0x00018000u); /* 0x00449E */
    }

    push_long(m, r, d0);                                          /* 0x0044B0 movem.l d0,-(a7) */
    push_long(m, r, 0x0044B8u);                                   /* 0x0044B4 bsr.w $456e */
    s_456e(m, r);
    if ((int16_t)(uint16_t)r->d[0] > (int16_t)rd16(m, a4 + 0x00C0u)) /* 0x0044B8 ble */
        wr16(m, a4 + 0x00C0u, (uint16_t)r->d[0]);                 /* 0x0044BE */
    push_long(m, r, 0x0044C6u);                                   /* 0x0044C2 bsr.w $4590 */
    s_4590(m, r);
    if ((int16_t)(uint16_t)r->d[0] < (int16_t)rd16(m, a4 + 0x00C2u)) /* 0x0044C6 bge */
        wr16(m, a4 + 0x00C2u, (uint16_t)r->d[0]);                 /* 0x0044CC */

    r->d[0] = rd32(m, r->a[7]);                                   /* 0x0044D0 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                                /* 0x0044D4 rts */
}

/* 0x0A8392: D0 = 0/0xFFFF "object is outside its cell on the A4+0xAC side",
 * D1 = the edge word of that side. */
static void s_a8392(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1;

    push_long(m, r, 0x0A8396u);                                   /* 0x0A8392 jsr $4466.w */
    s_4466(m, r);

    d0 = set_word(r->d[0], rd16(m, a4 + 0x0046u));                /* 0x0A8396 */
    if (rd16(m, a4 + 0x00ACu) == 0u) {                            /* 0x0A839A */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 0x18u));      /* 0x0A83A0 */
        d1 = set_word(r->d[1], rd16(m, a4 + 0x00C4u));            /* 0x0A83A4 */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a4 + 0x00C0u))); /* 0x0A83A8 */
        if ((int16_t)(uint16_t)d0 > 0)                            /* 0x0A83AC bgt */
            d0 = set_word(d0, 0u);                                /* 0x0A83C4 */
        else
            d0 = set_word(d0, 0xFFFFu);                           /* 0x0A83BE */
    } else {
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 0x18u));      /* 0x0A83B0 */
        d1 = set_word(r->d[1], rd16(m, a4 + 0x00C6u));            /* 0x0A83B4 */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a4 + 0x00C2u))); /* 0x0A83B8 */
        if ((int16_t)(uint16_t)d0 < 0)                            /* 0x0A83BC blt */
            d0 = set_word(d0, 0u);                                /* 0x0A83C4 */
        else
            d0 = set_word(d0, 0xFFFFu);                           /* 0x0A83BE */
    }
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 4u;                                 /* 0x0A83C2/0x0A83C6 rts */
}

/* ---- 0x0BC216: initialiser for id 0x40 --------------------------------- */
static void s_bc216(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr8(m, a4 + 0x005Eu, (uint8_t)(rd8(m, a4 + 0x005Eu) & ~0x40u)); /* 0x0BC216 bfclr{1:1} */
    wr16(m, a4 + 0x0090u, 0u);                     /* 0x0BC21C clr.w $90(a4) */
    wr16(m, a4 + 0x0056u, 0u);                     /* 0x0BC220 move.w #0,$56(a4) */
    push_long(m, r, 0x0BC22Cu);                    /* 0x0BC226 jsr $a6954.l */
    s_a6954(m, r);
    wr32(m, a4 + 0x001Cu, 0x000BC3B8u);            /* 0x0BC22C */
    s_3a4a(m, r);                                  /* 0x0BC234 jmp $3a4a.l */
}

/* ---- 0x00393C: object spawn (the 0x0A6352 initialiser table) ----------- */
static int s_393c(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t d1, a4;
    uint16_t type;

    r->a[7] -= 24u;                                /* 0x00393C movem.l */
    wr32(m, r->a[7] + 0u, r->a[4]);
    wr32(m, r->a[7] + 4u, r->a[2]);
    wr32(m, r->a[7] + 8u, r->a[1]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->d[2]);
    wr32(m, r->a[7] + 20u, r->d[1]);

    push_long(m, r, 0x003944u);                    /* 0x003940 bsr.w $39c0 */
    s_39c0(m, r);
    push_long(m, r, r->d[0]);                      /* 0x003944 movem.l d0,-(a7) */

    if (r->d[0] != 0u) {
        push_long(m, r, 0x003952u);                /* 0x00394C jsr $a68fe.l */
        s_a68fe(m, r);
        if (r->d[0] != 0u) {
            a4 = r->a[4];
            wr16(m, a5 - 0x60F0u, (uint16_t)(rd16(m, a5 - 0x60F0u) + 1u)); /* 0x003956 */
            wr32(m, a4 + 0x0038u, 0u);             /* 0x00395A */
            d1 = rd32(m, a5 - 0x60E2u);            /* 0x003962 */
            if (d1 == 0u)
                wr32(m, a5 - 0x60E6u, a4);         /* 0x003968 */
            wr32(m, a5 - 0x60E2u, a4);             /* 0x00396C */
            wr32(m, a4 + 0x0034u, d1);             /* 0x003970 */
            if (d1 != 0u) {
                r->a[0] = d1;                      /* 0x003976 */
                wr32(m, d1 + 0x0038u, a4);         /* 0x003978 */
            }
            wr16(m, a4 + 0x005Cu, rd16(m, a5 - 0x60C0u)); /* 0x00397C */
            wr16(m, a4 + 0x00D2u, rd16(m, a5 + 0x1BACu)); /* 0x003982 */
            wr16(m, a4 + 0x0046u, rd16(m, a5 - 0x60C6u)); /* 0x003988 */
            wr16(m, a4 + 0x004Au, rd16(m, a5 - 0x60C4u)); /* 0x00398E */

            type = rd16(m, a5 - 0x60C2u);          /* 0x003994 */
            d1 = set_word(r->d[1], type);
            r->d[1] = d1;
            wr16(m, a4 + 0x005Au, (uint16_t)d1);   /* 0x003998 */
            d1 = set_word(d1, (uint16_t)(((uint16_t)d1 - 1u) & 0x00FFu)); /* 0x00399C/9E */
            r->d[1] = d1;
            r->a[0] = 0x000A6352u;                 /* 0x0039A2 */
            r->a[1] = rd32(m, 0x000A6352u + (uint32_t)sx16((uint16_t)d1) * 4u); /* 0x0039A8 */

            push_long(m, r, r->d[0]);              /* 0x0039AC movem.l d0,-(a7) */
            push_long(m, r, 0x0039B2u);            /* 0x0039B0 jsr (a1) */
            if (r->a[1] == 0x000BC216u) {
                s_bc216(m, r);
            } else {
                return -1;                         /* initialiser not carried here */
            }
            r->d[0] = rd32(m, r->a[7]);            /* 0x0039B2 */
            r->a[7] += 4u;
        }
    }

    r->d[0] = rd32(m, r->a[7]);                    /* 0x0039B6 */
    r->a[7] += 4u;
    r->a[4] = rd32(m, r->a[7] + 0u);               /* 0x0039BA movem.l (a7)+ */
    r->a[2] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->d[2] = rd32(m, r->a[7] + 16u);
    r->d[1] = rd32(m, r->a[7] + 20u);
    r->a[7] += 28u;                                /* 0x0039BE rts */
    return 0;
}

/* ---- 0x0043B2: spawn id 0x40 at (D0,D1) unless bit 4 of D2.b is set ----- */
static void s_43b2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0 = r->a[0];
    uint32_t d2;

    wr32(m, r->a[7] - 4u, a0);                     /* 0x0043B2 movem.l a0,-(a7) */
    r->a[7] -= 4u;

    d2 = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] >> 8)); /* 0x0043B6 lsr.w #$8,d2 */
    r->d[2] = d2;
    if (((uint8_t)d2 & 0x10u) == 0u) {             /* 0x0043B8 btst.b #4,d2 ; bne */
        wr16(m, a5 - 0x60C6u, (uint16_t)r->d[0]);  /* 0x0043BE */
        wr16(m, a5 - 0x60C4u, (uint16_t)r->d[1]);  /* 0x0043C2 */
        wr16(m, a5 - 0x60C2u, 0x0040u);            /* 0x0043C6 */
        push_long(m, r, 0x0043D2u);                /* 0x0043CC jsr $393c.l */
        if (s_393c(m, r) < 0) {
            r->a[7] += 4u;                         /* unwind and give up */
            return;
        }
    }
    r->a[0] = rd32(m, r->a[7]);                    /* 0x0043D2 movem.l (a7)+,a0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                 /* 0x0043D6 rts */
}

/* ---- 0x004E2C: lift the A5-0x610E accumulator -------------------------- */
static void s_4e2c(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr32(m, a5 - 0x610Eu, rd32(m, a5 - 0x610Eu) + 0x00004000u); /* 0x004E2C */
    r->a[7] += 4u;                                 /* 0x004E34 rts */
}

/* ---- shared tail 0x004D14 of 0x004CB0 / 0x004CFC ----------------------- */
static void s_4d14(const f3mem_t *m, f3regs_t *r, uint32_t a0, uint32_t d0save,
                   uint32_t a0save, uint32_t ret)
{
    uint32_t a5 = r->a[5];
    uint32_t d0;

    wr16(m, a5 - 0x60B2u, (uint16_t)(rd16(m, a5 - 0x60B2u) + 1u)); /* 0x004D14 */
    d0 = set_word(r->d[0], rd16(m, a5 - 0x60B2u)); /* 0x004D18 */
    if ((int16_t)(uint16_t)d0 >= 4) {              /* 0x004D1C blt */
        d0 = set_word(d0, 0u);                     /* 0x004D24 */
        wr16(m, a5 - 0x60B2u, 0u);                 /* 0x004D26 */
    }
    d0 = set_word(d0, rd16(m, a0 + (uint32_t)(uint16_t)d0 * 2u)); /* 0x004D2A */
    r->d[0] = d0;
    push_word(m, r, (uint16_t)d0);                 /* 0x004D2E */
    push_long(m, r, ret);                          /* 0x004D30 jsr $2f3a.l */
    s_2f3a(m, r);
    r->a[7] += 2u;                                 /* 0x004D36 lea.l $2(a7),a7 */
    r->d[0] = d0save;                              /* 0x004D3A movem.l (a7)+,d0/a0 */
    r->a[0] = a0save;
    r->a[7] += 4u;                                 /* 0x004D3E rts */
}

/* ---- 0x004CB0: footstep sound for the current anim block --------------- */
static void s_4cb0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = rd32(m, a4 + 0x0004u);           /* 0x004CB4 */
    uint32_t d0save = r->d[0], a0save = r->a[0];

    if ((rd8(m, a0 + 0x0011u) & 0x01u) == 0u) {    /* 0x004CB8 beq $4cf6 */
        r->d[0] = d0save;
        r->a[0] = a0save;
        r->a[7] += 4u;
        return;
    }
    if ((rd8(m, a0 + 0x0011u) & 0x02u) != 0u) {    /* 0x004CC2 bne $4ce0 */
        a0 = 0x00004D58u;                          /* 0x004CE0 */
        if ((rd8(m, a0 + 0x0010u) & 0x08u) != 0u)  /* 0x004CE6 beq $4d14 */
            a0 = 0x00004D68u;                      /* 0x004CEE */
    } else {
        a0 = 0x00004D50u;                          /* 0x004CCA */
        if ((rd8(m, a0 + 0x0010u) & 0x08u) != 0u)  /* 0x004CD0 beq $4d14 */
            a0 = 0x00004D60u;                      /* 0x004CD8 */
    }
    s_4d14(m, r, a0, d0save, a0save, 0x004D3Eu);
}

/* ---- 0x004CFC: impact sound, cycling through the four-way table -------- */
static void s_4cfc(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x00004D40u;                     /* 0x004D00 */
    uint32_t d0save = r->d[0], a0save = r->a[0];

    if ((int16_t)rd16(m, a5 - 0x60D6u) >= 2)       /* 0x004D06 blt $4d14 */
        a0 = 0x00004D48u;                          /* 0x004D0E */
    s_4d14(m, r, a0, d0save, a0save, 0x004D3Eu);
}

/* ---- 0x004DB4: dust puff under the actor ------------------------------- */
static void s_4db4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;

    if ((rd8(m, a4 + 0x005Fu) & 0x02u) == 0u) {    /* 0x004DB4 bftst $5e{14:1} ; beq $4dde */
        r->a[7] += 4u;
        return;
    }
    push_long(m, r, 0x004DC0u);                    /* 0x004DBC bsr.w $4e2c */
    s_4e2c(m, r);
    d0 = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x004Au) - 0x18u)); /* 0x004DC0 */
    push_word(m, r, 4u);                           /* 0x004DC8 */
    push_word(m, r, 1u);                           /* 0x004DCC */
    push_word(m, r, (uint16_t)d0);                 /* 0x004DD0 */
    push_word(m, r, rd16(m, a4 + 0x0046u));        /* 0x004DD2 */
    push_long(m, r, 0x004DDCu);                    /* 0x004DD6 jsr $15045e.l */
    if (Ea_15045E(m, r) != 0) ea_callee_bailed = 1;
    r->a[7] += 8u;                                 /* 0x004DDC addq.w #$8,a7 */
    r->a[7] += 4u;                                 /* 0x004DDE rts */
}

/* ---- bit-field helpers on the A4+0x5E flags word ----------------------- */
static int bftst_b(const f3mem_t *m, uint32_t a4, unsigned n)
{
    return (rd8(m, a4 + 0x5Eu + (n >> 3)) >> (7u - (n & 7u))) & 1u;
}

static void bfset_b(const f3mem_t *m, uint32_t a4, unsigned n)
{
    uint32_t a = a4 + 0x5Eu + (n >> 3);

    wr8(m, a, (uint8_t)(rd8(m, a) | (0x80u >> (n & 7u))));
}

/* ---- 0x0049F2: sector gate --------------------------------------------- */
static int cmp2_w_out(int16_t v, int16_t lo, int16_t hi)
{
    return (lo <= hi) ? !(v >= lo && v <= hi) : !(v > hi || v < lo);
}

static void s_49f2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0], d1 = r->d[1], a5 = F3_A5;
    uint16_t v;

    v = (uint16_t)(rd16(m, a4 + 0x004Au) - rd16(m, a5 + 0x1BC6u));
    if (cmp2_w_out((int16_t)v, 8, 0x11F)) {        /* 0x0049F2 */
        r->d[0] = set_word(d0, 0xFFFFu);           /* 0x004A02 */
        return;
    }
    v = (uint16_t)(rd16(m, a4 + 0x0046u) + rd16(m, a4 + 0x0052u));
    v = (uint16_t)(v - rd16(m, a5 + 0x1BC4u));     /* 0x004A08 */
    {
        int16_t dd = (int16_t)((int16_t)v - 0x0147); /* 0x004A14 sub.w #$147 */
        if (dd > 0) {
            r->d[0] = set_word(d0, 1u);            /* 0x004A26 */
            r->d[1] = set_word(d1, (uint16_t)dd);
            return;
        }
        dd = (int16_t)((int16_t)v - (int16_t)0xFFF8); /* 0x004A1C */
        if (dd >= 0) {
            bfset_b(m, a4, 1);                     /* 0x004A2C */
            r->d[0] = set_word(d0, 0u);            /* 0x004A32 */
            r->d[1] = set_word(d1, (uint16_t)dd);
            return;
        }
        r->d[0] = set_word(d0, 1u);                /* 0x004A24 neg.w */
        r->d[1] = set_word(d1, (uint16_t)(-(int16_t)dd));
    }
}

/* ---- 0x0A8BA4: the actor tick, including its live-input attack arm ----- */
static int s_a8ba4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t entry_sp = r->a[7];
    uint32_t d0, d1, d2, a0;

    if (rd16(m, a4 + 0x00CCu) != 0u) {             /* 0x0A8BA4 */
        d0 = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x00CCu) - 1u));
        wr16(m, a4 + 0x00CCu, (uint16_t)(rd16(m, a4 + 0x00CCu) - 1u));
    } else {
        d0 = set_word(r->d[0], 0u);
    }
    r->d[0] = d0;

    s_49f2(m, r);                                  /* 0x0A8BAE jsr $49f2 */
    d0 = r->d[0];
    d1 = r->d[1];
    if ((uint16_t)d0 != 0u) {
        if ((int16_t)(uint16_t)d0 < 0) {           /* 0x0A8BB4 blt */
            if (bftst_b(m, a4, 11) && !bftst_b(m, a4, 1)) /* 0x0A8BBE */
                goto L8BE6;
            wr32(m, a4 + 0x001Cu, 0x000A9486u);    /* 0x0A8BCE */
            r->a[0] = a4 + 0x0034u;
            wr32(m, a4 + 0x0020u, r->a[0]);
            wr16(m, a4 + 0x0044u, 0u);
            goto L8D4A;
        }
        if ((int16_t)(uint16_t)d1 >= 0x20) {       /* 0x0A8BB8 cmpi.w #$20 ; blt */
            if (bftst_b(m, a4, 11) && !bftst_b(m, a4, 1))
                goto L8BE6;
            wr32(m, a4 + 0x001Cu, 0x000A9486u);
            r->a[0] = a4 + 0x0034u;
            wr32(m, a4 + 0x0020u, r->a[0]);
            wr16(m, a4 + 0x0044u, 0u);
            goto L8D4A;
        }
    }

L8BE6:
    if ((int16_t)rd16(m, a4 + 0x0056u) < 0)        /* 0x0A8BE6 blt $a8d4a */
        goto L8D4A;
    a0 = rd32(m, a4 + 0x0004u);                    /* 0x0A8BEE movea.l $4(a4),a0 */
    r->a[0] = a0;
    if (rd16(m, a0 + 0x0010u) == 0u)               /* 0x0A8BEE beq $a8cf2 */
        return -1;                                 /* 0x0A8CF2 path not carried */

    wr16(m, a4 + 0x0056u, (uint16_t)(rd16(m, a4 + 0x0056u) - 1u)); /* 0x0A8BFA */
    if ((rd8(m, a0 + 0x0010u) & 0x10u) != 0u)      /* 0x0A8C00 btst.b #4 */
        wr16(m, a4 + 0x0056u, 0u);
    wr16(m, a4 + 0x0054u, 0x000Au);                /* 0x0A8C0A bsr $a826a */
    if ((rd8(m, a0 + 0x0010u) & 0x40u) != 0u) {    /* 0x0A8C12 btst.b #6 ; bne $a8d1e */
        push_long(m, r, 0x0A8D22u);                /* 0x0A8D1E jsr $4a50.w */
        (void)Ea_004A50(m, r);
        wr16(m, a4 + 0x0056u, 0xFFFFu);            /* 0x0A8D22 */
        push_word(m, r, 0x0036u);                  /* 0x0A8D28 */
        push_long(m, r, 0x0A8D32u);                /* 0x0A8D2C jsr $2f3a.l */
        s_2f3a(m, r);
        r->a[7] += 2u;                             /* 0x0A8D32 lea.l $2(a7),a7 */
        wr32(m, a4 + 0x001Cu, 0x000AB9F2u);        /* 0x0A8D36 */
        r->a[0] = a4 + 0x0034u;                    /* 0x0A8D3E */
        wr32(m, a4 + 0x0020u, r->a[0]);
        wr16(m, a4 + 0x0044u, 0u);
        goto L8D4A;
    }

    /* 0x0A8C18: stage the attack */
    d0 = set_word(r->d[0], rd16(m, a0 + 0x0014u));
    d1 = set_word(r->d[1], rd16(m, a0 + 0x0016u));
    d2 = set_word(r->d[2], rd16(m, a0 + 0x0010u));
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    push_long(m, r, 0x0A8C28u);                    /* 0x0A8C24 jsr $43b2.w */
    s_43b2(m, r);

    d0 = set_word(r->d[0], 0u);                    /* 0x0A8C28 moveq #0,d0 */
    if (bftst_b(m, a4, 5)) {                       /* 0x0A8C2A beq $a8c36 */
        d0 = set_word(d0, 4u);                     /* 0x0A8C32 */
    } else if ((rd8(m, a0 + 0x0010u) & 0x01u) == 0u) { /* 0x0A8C36 bne $a8c40 */
        d0 = set_word(d0, 2u);                     /* 0x0A8C3E */
    }
    d1 = set_word(r->d[1], (uint16_t)((rd8(m, a0 + 0x0010u) >> 1) & 0x01u)); /* 0x0A8C40 */
    d2 = set_word(r->d[2], rd16(m, a4 + 0x00ACu)); /* 0x0A8C4A */
    d2 = set_word(d2, (uint16_t)(d2 ^ d1));        /* 0x0A8C4E eor.w d1,d2 */
    if ((uint16_t)d2 != 0u)                        /* 0x0A8C50 beq $a8c54 */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 1u)); /* 0x0A8C52 */
    wr16(m, a4 + 0x0062u, (uint16_t)d0);           /* 0x0A8C54 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;

    if (rd16(m, a4 + 0x0056u) != 0u) {             /* 0x0A8C58 bne $a8cbe */
        wr16(m, a0 + 0x0010u, 0u);                 /* 0x0A8CBE */
        push_word(m, r, 0x0056u);                  /* 0x0A8CC2 */
        push_long(m, r, 0x0A8CCCu);                /* 0x0A8CC6 jsr $2f3a.l */
        s_2f3a(m, r);
        r->a[7] += 2u;                             /* 0x0A8CCC */
        wr8(m, a4 + 0x005Eu, (uint8_t)(rd8(m, a4 + 0x005Eu) & ~0x04u)); /* 0x0A8CD0 */
        d0 = rd32(m, 0x000A8D4Eu + (uint32_t)(uint16_t)r->d[0] * 4u); /* 0x0A8CD6 */
        wr32(m, a4 + 0x001Cu, d0);                 /* 0x0A8CDE */
        r->a[0] = a4 + 0x0034u;                    /* 0x0A8CE2 */
        wr32(m, a4 + 0x0020u, r->a[0]);
        wr16(m, a4 + 0x0044u, 0u);
        goto L8D4A;
    }

    push_long(m, r, 0x0A8C64u);                    /* 0x0A8C60 jsr $4a50.w */
    (void)Ea_004A50(m, r);
    push_long(m, r, 0x0A8C68u);                    /* 0x0A8C64 jsr $4cb0.w */
    s_4cb0(m, r);
    wr16(m, a0 + 0x0010u, 0u);                     /* 0x0A8C68 */
    wr16(m, a4 + 0x0056u, 0xFFFFu);                /* 0x0A8C6C */
    push_long(m, r, r->d[0]);                      /* 0x0A8C72 movem.l d0,-(a7) */
    push_long(m, r, 0x0A8C7Cu);                    /* 0x0A8C76 jsr $4db4.l */
    s_4db4(m, r);
    r->d[0] = rd32(m, r->a[7]);                    /* 0x0A8C7C movem.l (a7)+,d0 */
    r->a[7] += 4u;
    bfset_b(m, a4, 0);                             /* 0x0A8C80 bfset $5e{0:1} */
    push_long(m, r, 0x0A8C8Au);                    /* 0x0A8C86 jsr $4cfc.w */
    s_4cfc(m, r);
    d0 = rd32(m, 0x000A8CA6u + (uint32_t)(uint16_t)r->d[0] * 4u); /* 0x0A8C8A */
    wr32(m, a4 + 0x001Cu, d0);                     /* 0x0A8C92 */
    r->a[0] = a4 + 0x0034u;                        /* 0x0A8C96 */
    wr32(m, a4 + 0x0020u, r->a[0]);
    wr16(m, a4 + 0x0044u, 0u);

L8D4A:
    push_long(m, r, 0x00003FEEu);                  /* 0x0A8D4A jmp $3fea: bsr $3ff4 */
    (void)Ea_003FF4(m, r);
    wr32(m, a4 + 0x0000u, 0x00003FBEu);            /* 0x003FB6 lea $3fbe(pc),a6 */
    r->a[6] = 0x00003FBEu;
    r->a[7] = entry_sp + 4u;                       /* 0x003FB6 rts */
    return 0;
}

int Ea_0A87A6(const f3mem_t *m, f3regs_t *r)
{
    ea_callee_bailed = 0;
    uint32_t a4 = r->a[4];
    uint32_t d0, d1, a0, target;

    push_long(m, r, 0x0A87AAu);                   /* 0x0A87A6 bsr.w $a8392 */
    s_a8392(m, r);
    d0 = r->d[0];
    d1 = r->d[1];

    if ((uint16_t)d0 != 0u) {                     /* 0x0A87AA tst.w d0 ; beq $a87dc */
        if ((uint16_t)d1 == 0xFFFFu) {            /* 0x0A87AE cmpi.w #$ffff,d1 */
            wr8(m, a4 + 0x00ADu,                  /* 0x0A87B4 bchg.b #$0,$ad(a4) */
                (uint8_t)(rd8(m, a4 + 0x00ADu) ^ 0x01u));
            push_long(m, r, 0x0A87BEu);           /* 0x0A87BA bsr.w $a8392 */
            s_a8392(m, r);
            d0 = r->d[0];
            d1 = r->d[1];
            if ((uint16_t)d0 == 0u)               /* 0x0A87BE beq */
                goto idle;
            if ((uint16_t)d1 == 0xFFFFu) {        /* 0x0A87C2 */
                wr32(m, a4 + 0x001Cu, 0x000A8F74u); /* 0x0A87C8 */
                goto arm;
            }
        }
        wr32(m, a4 + 0x001Cu, 0x000A8DC0u);       /* 0x0A87D2 */
        goto arm;
    }
idle:
    wr32(m, a4 + 0x001Cu, 0x000A8D9Cu);           /* 0x0A87DC */
arm:
    a0 = a4 + 0x0034u;                            /* 0x0A87E4 lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, a0);                    /* 0x0A87E8 */
    wr16(m, a4 + 0x0044u, 0u);                    /* 0x0A87EC */

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;

    /* 0x0A87F0 jmp $3fde.w: through the object's vtable stubs
     * (0x03FDE = jmp ([$14,a4]), 0x03FE4 = jmp ([$18,a4])). */
    if (rd32(m, a4 + 0x0014u) != 0x00003FE4u)
        return -1;
    target = rd32(m, a4 + 0x0018u);
    if (target == 0x000A8BA4u)
        { int ea_rc = (s_a8ba4(m, r)); return ea_callee_bailed ? -1 : ea_rc; }                     /* it rts's to our caller */
    return -1;
}
