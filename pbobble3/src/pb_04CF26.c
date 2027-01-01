/* ROM 0x04CF26: UNVERIFIED (in unver_ok.tsv; calls 0x12BFE4 which holds ROM data, not code): draw status header and per-player credit strings via 0x12BFE4 when 0x1FFFFE != 1. */
#include "pb_auto.h"

/* Helper 0x00280E: add (A2, D6.w*8) to A5, subtract A5-0x241E from D0.w, and clear D0 if signed <= 0 or A5-0x2420 != 0. */
static int sub_00280E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t dst, src, diff;

    r->a[5] += rd32(m, r->a[2] + (uint32_t)((int32_t)(int16_t)r->d[6] * 8)); /* 0x00280E adda.l (a2, d6.w * 8), a5 */
    dst = (uint16_t)r->d[0];
    src = rd16(m, r->a[5] - 0x241Eu);
    diff = (uint16_t)(dst - src);
    r->d[0] = set_word(r->d[0], diff);             /* 0x002812 sub.w -$241e(a5), d0 */

    if ((int16_t)dst <= (int16_t)src ||             /* 0x002816 ble.b $281e */
        rd16(m, r->a[5] - 0x2420u) != 0u) {         /* 0x002818..0x00281C tst.w -$2420(a5) ; beq.b $2820 */
        r->d[0] = 0u;                               /* 0x00281E moveq #$0, d0 */
    }
    r->a[7] += 4u;                                  /* 0x002820..0x002828 bra.b $2828 ; rts */
    return 0;
}

/* Helper 0x04D008 (unverified): format coin/credit string via 0x00280E, Pb_04D05C, and Pb_005AB0. */
static int sub_04D008(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x0004D00Eu);                   /* 0x04D008 jsr $280e.l */
    if ((rc = sub_00280E(m, r)) < 0) {
        return rc;
    }
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (r->d[0] & 0xFFu); /* 0x04D00E move.b d0, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(int16_t)(int8_t)r->d[5]); /* 0x04D010 ext.w d5 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[5] - 0x240Cu)); /* 0x04D012 move.w -$240c(a5), d6 */
    push_long(m, r, 0x0004D01Au);                   /* 0x04D016 bsr.w $4d05c */
    if ((rc = Pb_04D05C(m, r)) < 0) {
        return rc;
    }
    push_word(m, r, 0x0000u);                       /* 0x04D01A clr.w -(a7) */
    push_long(m, r, r->a[0]);                       /* 0x04D01C move.l a0, -(a7) */
    push_long(m, r, 0x0012EAA3u);                   /* 0x04D01E move.l #$12eaa3, -(a7) */
    push_long(m, r, 0x0004D02Au);                   /* 0x04D024 jsr $5ab0.l */
    if ((rc = Pb_005AB0(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 10u;                                 /* 0x04D02A lea.l $a(a7), a7 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[0])); /* 0x04D02E add.w d0, d3 */
    r->a[7] += 4u;                                  /* 0x04D030 rts */
    return 0;
}

/* Helper 0x04D032 (unverified): format free-play/credit string via Pb_002838, Pb_04D05C, and Pb_005AB0. */
static int sub_04D032(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x0004D038u);                   /* 0x04D032 jsr $2838.l */
    if ((rc = Pb_002838(m, r)) < 0) {
        return rc;
    }
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (r->d[0] & 0xFFu); /* 0x04D038 move.b d0, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(int16_t)(int8_t)r->d[5]); /* 0x04D03A ext.w d5 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[5] - 0x2408u)); /* 0x04D03C move.w -$2408(a5), d6 */
    push_long(m, r, 0x0004D044u);                   /* 0x04D040 bsr.w $4d05c */
    if ((rc = Pb_04D05C(m, r)) < 0) {
        return rc;
    }
    push_word(m, r, 0x0000u);                       /* 0x04D044 clr.w -(a7) */
    push_long(m, r, r->a[0]);                       /* 0x04D046 move.l a0, -(a7) */
    push_long(m, r, 0x0012EA88u);                   /* 0x04D048 move.l #$12ea88, -(a7) */
    push_long(m, r, 0x0004D054u);                   /* 0x04D04E jsr $5ab0.l */
    if ((rc = Pb_005AB0(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 10u;                                 /* 0x04D054 lea.l $a(a7), a7 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[0])); /* 0x04D058 add.w d0, d3 */
    r->a[7] += 4u;                                  /* 0x04D05A rts */
    return 0;
}

/* Helper 0x04CF70 (unverified, calls data table 0x12BFE4). */
static int sub_04CF70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d2w = rd16(m, a5 + 0x2F28u);           /* 0x04CF70 move.w $2f28(a5), d2 */
    uint16_t d3w;
    int rc;

    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = 0u;                                   /* 0x04CF74 moveq #$0, d3 */
    r->a[0] = a5 + 0x2F2Au;                         /* 0x04CF76 lea.l $2f2a(a5), a0 */
    push_long(m, r, 0x0004CF7Eu);                   /* 0x04CF7A bsr.w $4d032 */
    if ((rc = sub_04D032(m, r)) < 0) {
        return rc;
    }
    d3w = (uint16_t)(-(int16_t)(uint16_t)r->d[3]);  /* 0x04CF7E neg.w d3 */
    d3w = (uint16_t)(d3w + 0x0028u);                /* 0x04CF80 addi.w #$28, d3 */
    d3w = (uint16_t)(d3w << 3);                     /* 0x04CF84 lsl.w #$3, d3 */
    d3w = (uint16_t)(d3w >> 1);                     /* 0x04CF86 lsr.w #$1, d3 */
    r->d[3] = set_word(r->d[3], d3w);
    r->a[0] = a5 + 0x2F2Au;                         /* 0x04CF88 lea.l $2f2a(a5), a0 */
    r->d[0] = set_word(r->d[0], d3w);               /* 0x04CF8C move.w d3, d0 */
    r->d[1] = set_word(r->d[1], d2w);               /* 0x04CF8E move.w d2, d1 */
    r->d[2] = set_word(r->d[2], 0x0126u);           /* 0x04CF90 move.w #$126, d2 */
    push_long(m, r, 0x0004CF9Au);                   /* 0x04CF94 jsr $12bfe4.l (ROM data, not code) */
    r->pc = 0x0012BFE4u;
    return 0;

    r->a[7] += 4u;                                  /* 0x04CF9A rts */
    return 0;
}

/* Helper 0x04CF9C (unverified, calls data table 0x12BFE4). */
static int sub_04CF9C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d2w = rd16(m, a5 + 0x2F28u);           /* 0x04CF9C move.w $2f28(a5), d2 */
    uint16_t d7w = 0u;                              /* 0x04CFA0 moveq #$0, d7 */
    int rc;

    r->d[2] = set_word(r->d[2], d2w);
    r->d[7] = 0u;

    do {
        uint16_t d3w;
        uint32_t loop_sp;

        r->d[3] = 0u;                               /* 0x04CFA2 moveq #$0, d3 */
        r->a[0] = 0x001223B2u;                      /* 0x04CFA4 lea.l $1223b2.l, a0 */
        push_word(m, r, 0x0000u);                   /* 0x04CFAA clr.w -(a7) */
        push_long(m, r, 0x0040AF2Au);               /* 0x04CFAC move.l #$40af2a, -(a7) */
        push_long(m, r, rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)d7w * 4))); /* 0x04CFB2 move.l (a0, d7.w * 4), -(a7) */
        push_long(m, r, 0x0004CFBCu);               /* 0x04CFB6 jsr $5ab0.l */
        if ((rc = Pb_005AB0(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 10u;                             /* 0x04CFBC lea.l $a(a7), a7 */
        r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[0])); /* 0x04CFC0 add.w d0, d3 */

        if ((rd8(m, 0x0041F84Eu) & (uint8_t)(1u << (d7w & 7u))) != 0u) { /* 0x04CFC2..0x04CFC8 btst.l d7, $41f84e.l ; beq.b $4cfd0 */
            push_long(m, r, 0x0004CFCEu);           /* 0x04CFCA bsr.w $4d032 */
            if ((rc = sub_04D032(m, r)) < 0) {
                return rc;
            }
            /* 0x04CFCE bra.b $4cfd4 */
        } else {
            push_long(m, r, 0x0004CFD4u);           /* 0x04CFD0 bsr.w $4d008 */
            if ((rc = sub_04D008(m, r)) < 0) {
                return rc;
            }
        }

        d3w = (uint16_t)(-(int16_t)(uint16_t)r->d[3]); /* 0x04CFD4 neg.w d3 */
        d3w = (uint16_t)(d3w + 0x0028u);            /* 0x04CFD6 addi.w #$28, d3 */
        d3w = (uint16_t)(d3w << 3);                 /* 0x04CFDA lsl.w #$3, d3 */
        d3w = (uint16_t)(d3w >> 1);                 /* 0x04CFDC lsr.w #$1, d3 */
        r->d[3] = set_word(r->d[3], d3w);

        loop_sp = r->a[7] - 16u;                    /* 0x04CFDE movem.l d0-d2/a0, -(a7) */
        r->a[7] = loop_sp;
        wr32(m, loop_sp + 0u, r->d[0]);
        wr32(m, loop_sp + 4u, r->d[1]);
        wr32(m, loop_sp + 8u, r->d[2]);
        wr32(m, loop_sp + 12u, r->a[0]);

        r->a[0] = a5 + 0x2F2Au;                     /* 0x04CFE2 lea.l $2f2a(a5), a0 */
        r->d[0] = set_word(r->d[0], d3w);           /* 0x04CFE6 move.w d3, d0 */
        r->d[1] = set_word(r->d[1], d2w);           /* 0x04CFE8 move.w d2, d1 */
        r->d[2] = set_word(r->d[2], 0x0126u);       /* 0x04CFEA move.w #$126, d2 */
        push_long(m, r, 0x0004CFF4u);               /* 0x04CFEE jsr $12bfe4.l (ROM data, not code) */
        r->pc = 0x0012BFE4u;
        return 0;

        r->d[0] = rd32(m, loop_sp + 0u);            /* 0x04CFF4 movem.l (a7)+, d0-d2/a0 */
        r->d[1] = rd32(m, loop_sp + 4u);
        r->d[2] = rd32(m, loop_sp + 8u);
        r->a[0] = rd32(m, loop_sp + 12u);
        r->a[7] = loop_sp + 16u;

        d2w = (uint16_t)((uint16_t)r->d[2] + 0x0010u); /* 0x04CFF8 addi.w #$10, d2 */
        r->d[2] = set_word(r->d[2], d2w);
        r->a[1] += 1u;                              /* 0x04CFFC addq.w #$1, a1 */
        d7w = (uint16_t)(d7w + 1u);                 /* 0x04CFFE addq.w #$1, d7 */
        r->d[7] = set_word(r->d[7], d7w);
    } while ((int16_t)d7w < (int16_t)rd16(m, a5 - 0x068Au)); /* 0x04D000..0x04D004 cmp.w -$68a(a5), d7 ; blt.b $4cfa2 */

    r->a[7] += 4u;                                  /* 0x04D006 rts */
    return 0;
}

int Pb_04CF26(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 52u;
    int rc;

    r->a[7] = save_sp;                              /* 0x04CF26 movem.l d0-d7/a0-a4, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[5]);
    wr32(m, save_sp + 24u, r->d[6]);
    wr32(m, save_sp + 28u, r->d[7]);
    wr32(m, save_sp + 32u, r->a[0]);
    wr32(m, save_sp + 36u, r->a[1]);
    wr32(m, save_sp + 40u, r->a[2]);
    wr32(m, save_sp + 44u, r->a[3]);
    wr32(m, save_sp + 48u, r->a[4]);

    if (rd16(m, 0x001FFFFEu) != 1u) {               /* 0x04CF2A..0x04CF32 cmpi.w #$1, $1ffffe.l ; beq.w $4cf6a */
        r->a[0] = 0x0012EABEu;                      /* 0x04CF36 lea.l $12eabe.l, a0 */
        r->d[0] = set_word(r->d[0], 0x003Cu);       /* 0x04CF3C move.w #$3c, d0 */
        r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a5 + 0x2F28u) + 0x0028u)); /* 0x04CF40..0x04CF44 */
        r->d[2] = set_word(r->d[2], 0x0126u);       /* 0x04CF48 move.w #$126, d2 */
        push_long(m, r, 0x0004CF52u);               /* 0x04CF4C jsr $12bfe4.l (ROM data, not code) */
        r->pc = 0x0012BFE4u;
        return 0;

        if (rd16(m, 0x0041F76Cu) == 2u) {           /* 0x04CF52..0x04CF5A cmpi.w #$2, $41f76c.l ; beq.w $4cf66 */
            push_long(m, r, 0x0004CF6Au);           /* 0x04CF66 bsr.w $4cf70 */
            if ((rc = sub_04CF70(m, r)) < 0) {
                return rc;
            }
        } else {
            push_long(m, r, 0x0004CF62u);           /* 0x04CF5E bsr.w $4cf9c */
            if ((rc = sub_04CF9C(m, r)) < 0) {
                return rc;
            }
            /* 0x04CF62 bra.w $4cf6a */
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x04CF6A movem.l (a7)+, d0-d7/a0-a4 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[5] = rd32(m, save_sp + 20u);
    r->d[6] = rd32(m, save_sp + 24u);
    r->d[7] = rd32(m, save_sp + 28u);
    r->a[0] = rd32(m, save_sp + 32u);
    r->a[1] = rd32(m, save_sp + 36u);
    r->a[2] = rd32(m, save_sp + 40u);
    r->a[3] = rd32(m, save_sp + 44u);
    r->a[4] = rd32(m, save_sp + 48u);
    r->a[7] = sp + 4u;                              /* 0x04CF6E rts */
    return 0;
}
