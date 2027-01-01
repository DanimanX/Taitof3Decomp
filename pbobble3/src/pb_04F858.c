/* ROM 0x04F858: (0x04F858 is mid-instruction of 0x04F856 move.w #$19e, -(a7) in routine 0x04F84E..0x04F8DA): queue fade-from-palette slots for A4+0x00..0x08 via 0x0030E8 and four 4-slot groups at A4+0x0C..0x18 via 0x04F8DC. */
#include "pb_auto.h"

/* partial 0x003180: interpolate D2.w palette colors at (A1) between D0 and D1 weighted by luminance table 0x33FA into 0x405CA4. */
static int sub_003180(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a2 = 0x00405CA4u;                      /* 0x003180 lea.l $405ca4.l, a2 */
    uint32_t a3 = 0x000033FAu;                      /* 0x003186 lea.l $33fa.l, a3 */
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t d3 = r->d[3];
    uint32_t d4 = r->d[4];
    uint32_t d5 = r->d[5];
    uint32_t d6 = r->d[6];
    uint32_t d7 = set_word(r->d[7], (uint16_t)((uint16_t)d2 - 1u)); /* 0x00318C..0x00318E */

    for (;;) {
        uint16_t lum;
        d2 = 0u;                                    /* 0x003190 moveq #$0, d2 */
        d3 = 0u;                                    /* 0x003192 moveq #$0, d3 */
        d4 = 0u;                                    /* 0x003194 moveq #$0, d4 */
        d5 = 0u;                                    /* 0x003196 moveq #$0, d5 */

        a1 += 1u;                                   /* 0x003198 addq.w #$1, a1 */
        d3 = (uint32_t)rd8(m, a1++) << 3;           /* 0x00319A,0x0031A0 */
        d4 = (uint32_t)rd8(m, a1++) << 3;           /* 0x00319C,0x0031A2 */
        d5 = (uint32_t)rd8(m, a1++) << 3;           /* 0x00319E,0x0031A4 */

        lum = rd16(m, a3 + d3);                     /* 0x0031A6 move.w (a3, d3.w), d2 */
        lum = (uint16_t)(lum + rd16(m, a3 + 2u + d4)); /* 0x0031AA add.w $2(a3, d4.w), d2 */
        lum = (uint16_t)(lum + rd16(m, a3 + 4u + d5)); /* 0x0031AE add.w $4(a3, d5.w), d2 */
        lum >>= 8;                                  /* 0x0031B2 lsr.w #$8, d2 */
        d2 = lum;

        d5 = (uint32_t)(uint8_t)d1;                 /* 0x0031B4..0x0031B6 */
        d6 = (uint32_t)(uint8_t)d0;                 /* 0x0031B8..0x0031BA */
        d5 = set_word(d5, (uint16_t)((uint16_t)d5 - (uint16_t)d6)); /* 0x0031BC */
        d5 = (uint32_t)((int32_t)(int16_t)d2 * (int32_t)(int16_t)d5); /* 0x0031BE muls.w d2, d5 */
        d5 = set_word(d5, (uint16_t)((int16_t)(uint16_t)d5 >> 8)); /* 0x0031C0 asr.w #$8, d5 */
        d5 = set_word(d5, (uint16_t)((uint16_t)d5 + (uint16_t)d6)); /* 0x0031C2 add.w d6, d5 */

        d4 = set_word(d4, (uint16_t)((uint16_t)d1 >> 8)); /* 0x0031C4..0x0031C6 */
        d6 = set_word(d6, (uint16_t)((uint16_t)d0 >> 8)); /* 0x0031C8..0x0031CA */
        d4 = set_word(d4, (uint16_t)((uint16_t)d4 - (uint16_t)d6)); /* 0x0031CC */
        d4 = (uint32_t)((int32_t)(int16_t)d2 * (int32_t)(int16_t)d4); /* 0x0031CE muls.w d2, d4 */
        d4 = set_word(d4, (uint16_t)((int16_t)(uint16_t)d4 >> 8)); /* 0x0031D0 asr.w #$8, d4 */
        d4 = set_word(d4, (uint16_t)((uint16_t)d4 + (uint16_t)d6)); /* 0x0031D2 add.w d6, d4 */

        d3 = (d1 >> 16) | (d1 << 16);               /* 0x0031D4..0x0031D6 */
        d3 = set_word(d3, (uint16_t)(d3 & 0xFFu));  /* 0x0031D8 */
        d6 = (d0 >> 16) | (d0 << 16);               /* 0x0031DC..0x0031DE */
        d6 = set_word(d6, (uint16_t)(d6 & 0xFFu));  /* 0x0031E0 */
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 - (uint16_t)d6)); /* 0x0031E4 */
        d3 = (uint32_t)((int32_t)(int16_t)d2 * (int32_t)(int16_t)d3); /* 0x0031E6 muls.w d2, d3 */
        d3 = set_word(d3, (uint16_t)((int16_t)(uint16_t)d3 >> 8)); /* 0x0031E8 asr.w #$8, d3 */
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 + (uint16_t)d6)); /* 0x0031EA add.w d6, d3 */

        a2 += 1u;                                   /* 0x0031EC addq.w #$1, a2 */
        wr8(m, a2++, (uint8_t)d3);                  /* 0x0031EE move.b d3, (a2)+ */
        wr8(m, a2++, (uint8_t)d4);                  /* 0x0031F0 move.b d4, (a2)+ */
        wr8(m, a2++, (uint8_t)d5);                  /* 0x0031F2 move.b d5, (a2)+ */

        d7 = set_word(d7, (uint16_t)((uint16_t)d7 - 1u)); /* 0x0031F4 dbra d7, $3190 */
        if ((uint16_t)d7 == 0xFFFFu) {
            break;
        }
    }

    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = d6;
    r->d[7] = d7;
    r->a[7] += 4u;                                  /* 0x0031F8 rts */
    return 0;
}

/* partial 0x0030E8: mid-function entry of 0x0030A4; interpolate colors (0x003180), pop saved regs, call Pb_002F56, and unwind A6 frame. */
static int sub_0030E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t d1w, d5w;
    uint32_t sh;

    push_long(m, r, 0x000030ECu);                   /* 0x0030E8 jsr $3180(pc) */
    sub_003180(m, r);

    r->a[1] = rd32(m, r->a[7]);                     /* 0x0030EC movem.l (a7)+, a1 */
    r->a[7] += 4u;

    r->d[2] = rd32(m, r->a[7] + 0u);                /* 0x0030F0 movem.l (a7)+, d2/d6/a3 */
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->a[3] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;

    d1w = rd16(m, a6 + 0x12u);                      /* 0x0030F4 move.w $12(a6), d1 */
    r->d[1] = set_word(r->d[1], d1w);
    sh = d1w & 63u;                                 /* 0x0030F8..0x0030FA moveq #1,d5 ; lsl.w d1,d5 */
    d5w = (sh < 16u) ? (uint16_t)(1u << sh) : 0u;
    r->d[5] = d5w;
    wr16(m, r->a[3] + 2u, d5w);                     /* 0x0030FC move.w d5, $2(a3) */

    r->a[0] = r->a[1];                              /* 0x003100 movea.l a1, a0 */
    r->a[1] = 0x00405CA4u;                          /* 0x003102 lea.l $405ca4.l, a1 */
    push_long(m, r, 0x0000310Cu);                   /* 0x003108 jsr $2f56(pc) */
    if (Pb_002F56(m, r) < 0) {
        return -1;
    }

    /* 0x00310C movem.l (a7)+, d0-d7/a0-a4 */
    for (int i = 0; i < 8; i++) {
        r->d[i] = rd32(m, r->a[7] + (uint32_t)(i * 4));
    }
    for (int i = 0; i < 5; i++) {
        r->a[i] = rd32(m, r->a[7] + 32u + (uint32_t)(i * 4));
    }
    r->a[7] = a6;                                   /* 0x003110 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->sr &= 0xF0FFu;                               /* 0x003112 andi.w #$f0ff, sr */
    r->a[7] += 4u;                                  /* 0x003116 rts */
    return 0;
}

/* ROM 0x04F8DC: start 4 sequential palette-fade slots via mid-entry 0x0030E8, advancing A0 by $40 and D1.w by 1 between calls. */
static int sub_04F8DC(const f3mem_t *m, f3regs_t *r)
{
    static const uint32_t ret_pcs[4] = {
        0x0004F8ECu, 0x0004F906u, 0x0004F920u, 0x0004F93Au
    };
    uint32_t i;
    int rc;

    for (i = 0u; i < 4u; i++) {
        push_word(m, r, 0x0010u);                   /* 0x04F8DC / 0x04F8F6 / 0x04F910 / 0x04F92A move.w #$10, -(a7) */
        push_word(m, r, (uint16_t)r->d[2]);         /* 0x04F8E0 / 0x04F8FA / 0x04F914 / 0x04F92E move.w d2, -(a7) */
        push_word(m, r, (uint16_t)r->d[1]);         /* 0x04F8E2 / 0x04F8FC / 0x04F916 / 0x04F930 move.w d1, -(a7) */
        push_long(m, r, r->a[0]);                   /* 0x04F8E4 / 0x04F8FE / 0x04F918 / 0x04F932 move.l a0, -(a7) */
        push_long(m, r, ret_pcs[i]);                /* 0x04F8E6 / 0x04F900 / 0x04F91A / 0x04F934 jsr $30e8.l */
        if ((rc = sub_0030E8(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 10u;                             /* 0x04F8EC / 0x04F906 / 0x04F920 / 0x04F93A lea.l $a(a7), a7 */
        if (i < 3u) {
            r->a[0] += 0x40u;                       /* 0x04F8F0 / 0x04F90A / 0x04F924 adda.w #$40, a0 */
            r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 1u)); /* 0x04F8F4 / 0x04F90E / 0x04F928 addq.w #$1, d1 */
        }
    }

    r->a[7] += 4u;                                  /* 0x04F93E rts */
    return 0;
}

int Pb_04F858(const f3mem_t *m, f3regs_t *r)
{
    static const struct {
        uint8_t a4_off;
        uint16_t slot_id;
        uint32_t ret_pc;
    } singles[3] = {
        { 0x00u, 0x019Eu, 0x0004F862u },            /* 0x04F84E..0x04F862 (0x04F858 is the #$19e word of 0x04F856) */
        { 0x04u, 0x019Fu, 0x0004F87Cu },            /* 0x04F866..0x04F87C */
        { 0x08u, 0x01A0u, 0x0004F896u }             /* 0x04F880..0x04F896 */
    };
    static const struct {
        uint8_t a4_off;
        uint16_t d1_val;
        uint32_t ret_pc;
    } groups[4] = {
        { 0x0Cu, 0x0020u, 0x0004F8AAu },            /* 0x04F89A..0x04F8A6 */
        { 0x10u, 0x0024u, 0x0004F8BAu },            /* 0x04F8AA..0x04F8B6 */
        { 0x14u, 0x0028u, 0x0004F8CAu },            /* 0x04F8BA..0x04F8C6 */
        { 0x18u, 0x002Cu, 0x0004F8DAu }             /* 0x04F8CA..0x04F8D6 */
    };
    int i;
    int rc;

    for (i = 0; i < 3; i++) {
        uint32_t a4 = r->a[4];
        push_word(m, r, 0x0010u);                   /* 0x04F84E / 0x04F866 / 0x04F880 move.w #$10, -(a7) */
        push_word(m, r, 0x0006u);                   /* 0x04F852 / 0x04F86A / 0x04F884 move.w #$6, -(a7) */
        push_word(m, r, singles[i].slot_id);        /* 0x04F856 / 0x04F86E / 0x04F888 move.w #slot_id, -(a7) (0x04F858 is the #$19e word) */
        push_long(m, r, rd32(m, a4 + singles[i].a4_off)); /* 0x04F85A / 0x04F872 / 0x04F88C move.l off(a4), -(a7) */
        push_long(m, r, singles[i].ret_pc);         /* 0x04F85C / 0x04F876 / 0x04F890 jsr $30e8.l */
        if ((rc = sub_0030E8(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 10u;                             /* 0x04F862 / 0x04F87C / 0x04F896 lea.l $a(a7), a7 */
    }

    for (i = 0; i < 4; i++) {
        uint32_t a4 = r->a[4];
        r->a[0] = rd32(m, a4 + groups[i].a4_off);   /* 0x04F89A / 0x04F8AA / 0x04F8BA / 0x04F8CA movea.l off(a4), a0 */
        r->d[1] = set_word(r->d[1], groups[i].d1_val); /* 0x04F89E / 0x04F8AE / 0x04F8BE / 0x04F8CE move.w #d1, d1 */
        r->d[2] = set_word(r->d[2], 0x0006u);       /* 0x04F8A2 / 0x04F8B2 / 0x04F8C2 / 0x04F8D2 move.w #$6, d2 */
        push_long(m, r, groups[i].ret_pc);          /* 0x04F8A6 / 0x04F8B6 / 0x04F8C6 / 0x04F8D6 bsr.w $4f8dc */
        if ((rc = sub_04F8DC(m, r)) < 0) {
            return rc;
        }
    }

    r->a[7] += 4u;                                  /* 0x04F8DA rts */
    return 0;
}
