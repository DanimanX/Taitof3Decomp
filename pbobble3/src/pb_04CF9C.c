/* ROM 0x04CF9C: UNVERIFIED (unreferenced in unver_ok.tsv; calls mid-instruction 0x00280E and data table 0x12BFE4, inj.py gives 0 pairs): format status lines for players 0..A5-0x68A via 0x005AB0/0x04D008/0x04D032 and draw via 0x12BFE4. */
#include "pb_auto.h"

/* partial 0x04D008: format P1 status via mid-insn 0x00280E, Pb_04D05C, and Pb_005AB0. */
static int sub_04D008(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d5w;
    int rc;

    push_long(m, r, 0x0004D00Eu);                   /* 0x04D008 jsr $280e.l */
    r->pc = 0x0000280Eu;                            /* 0x00280E is mid-instruction (dbf2) of 0x00280C move.w -$240e(a5), d0 */
    return 0;

    d5w = (uint16_t)(int16_t)(int8_t)r->d[0];       /* 0x04D00E..0x04D010 move.b d0, d5 ; ext.w d5 */
    r->d[5] = set_word(r->d[5], d5w);
    r->d[6] = set_word(r->d[6], rd16(m, a5 - 0x240Cu)); /* 0x04D012 move.w -$240c(a5), d6 */
    push_long(m, r, 0x0004D01Au);                   /* 0x04D016 bsr.w $4d05c */
    if ((rc = Pb_04D05C(m, r)) < 0) return rc;

    push_word(m, r, 0x0000u);                       /* 0x04D01A clr.w -(a7) */
    push_long(m, r, r->a[0]);                       /* 0x04D01C move.l a0, -(a7) */
    push_long(m, r, 0x0012EAA3u);                   /* 0x04D01E move.l #$12eaa3, -(a7) */
    push_long(m, r, 0x0004D02Au);                   /* 0x04D024 jsr $5ab0.l */
    if ((rc = Pb_005AB0(m, r)) < 0) return rc;
    r->a[7] += 10u;                                 /* 0x04D02A lea.l $a(a7), a7 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[0])); /* 0x04D02E add.w d0, d3 */
    r->a[7] += 4u;                                  /* 0x04D030 rts */
    return 0;
}

/* partial 0x04D032: format P2 status via Pb_002838, Pb_04D05C, and Pb_005AB0. */
static int sub_04D032(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d5w;
    int rc;

    push_long(m, r, 0x0004D038u);                   /* 0x04D032 jsr $2838.l */
    if ((rc = Pb_002838(m, r)) < 0) return rc;

    d5w = (uint16_t)(int16_t)(int8_t)r->d[0];       /* 0x04D038..0x04D03A move.b d0, d5 ; ext.w d5 */
    r->d[5] = set_word(r->d[5], d5w);
    r->d[6] = set_word(r->d[6], rd16(m, a5 - 0x2408u)); /* 0x04D03C move.w -$2408(a5), d6 */
    push_long(m, r, 0x0004D044u);                   /* 0x04D040 bsr.w $4d05c */
    if ((rc = Pb_04D05C(m, r)) < 0) return rc;

    push_word(m, r, 0x0000u);                       /* 0x04D044 clr.w -(a7) */
    push_long(m, r, r->a[0]);                       /* 0x04D046 move.l a0, -(a7) */
    push_long(m, r, 0x0012EA88u);                   /* 0x04D048 move.l #$12ea88, -(a7) */
    push_long(m, r, 0x0004D054u);                   /* 0x04D04E jsr $5ab0.l */
    if ((rc = Pb_005AB0(m, r)) < 0) return rc;
    r->a[7] += 10u;                                 /* 0x04D054 lea.l $a(a7), a7 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[0])); /* 0x04D058 add.w d0, d3 */
    r->a[7] += 4u;                                  /* 0x04D05A rts */
    return 0;
}

int Pb_04CF9C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d2w, d3w, d7w;
    uint32_t a0;
    int rc;

    d2w = rd16(m, a5 + 0x2F28u);                    /* 0x04CF9C move.w $2f28(a5), d2 */
    r->d[2] = set_word(r->d[2], d2w);
    d7w = 0u;                                       /* 0x04CFA0 moveq #$0, d7 */
    r->d[7] = 0u;

    for (;;) {
        d3w = 0u;                                   /* 0x04CFA2 moveq #$0, d3 */
        r->d[3] = 0u;
        a0 = 0x001223B2u;                           /* 0x04CFA4 lea.l $1223b2.l, a0 */
        r->a[0] = a0;
        push_word(m, r, 0x0000u);                   /* 0x04CFAA clr.w -(a7) */
        push_long(m, r, 0x0040AF2Au);               /* 0x04CFAC move.l #$40af2a, -(a7) */
        push_long(m, r, rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d7w * 4))); /* 0x04CFB2 move.l (a0, d7.w * 4), -(a7) */
        push_long(m, r, 0x0004CFBCu);               /* 0x04CFB6 jsr $5ab0.l */
        if ((rc = Pb_005AB0(m, r)) < 0) return rc;
        r->a[7] += 10u;                             /* 0x04CFBC lea.l $a(a7), a7 */
        d3w = (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[0]); /* 0x04CFC0 add.w d0, d3 */
        r->d[3] = set_word(r->d[3], d3w);

        if ((rd8(m, 0x0041F84Eu) & (uint8_t)(1u << (d7w & 7u))) != 0u) { /* 0x04CFC2..0x04CFC8 btst.b d7, $41f84e.l ; beq.b $4cfd0 */
            push_long(m, r, 0x0004CFCEu);           /* 0x04CFCA bsr.w $4d032 */
            if ((rc = sub_04D032(m, r)) < 0) return rc;
            /* 0x04CFCE bra.b $4cfd4 */
        } else {
            push_long(m, r, 0x0004CFD4u);           /* 0x04CFD0 bsr.w $4d008 */
            if ((rc = sub_04D008(m, r)) < 0) return rc;
        }

        d3w = (uint16_t)(0u - (uint16_t)r->d[3]);   /* 0x04CFD4 neg.w d3 */
        d3w = (uint16_t)(d3w + 0x0028u);            /* 0x04CFD6 addi.w #$28, d3 */
        d3w = (uint16_t)(d3w << 3);                 /* 0x04CFDA lsl.w #$3, d3 */
        d3w = (uint16_t)(d3w >> 1);                 /* 0x04CFDC lsr.w #$1, d3 */
        r->d[3] = set_word(r->d[3], d3w);

        {
            uint32_t sp = r->a[7] - 16u;            /* 0x04CFDE movem.l d0-d2/a0, -(a7) */
            r->a[7] = sp;
            wr32(m, sp + 0u, r->d[0]);
            wr32(m, sp + 4u, r->d[1]);
            wr32(m, sp + 8u, r->d[2]);
            wr32(m, sp + 12u, r->a[0]);
        }
        r->a[0] = a5 + 0x2F2Au;                     /* 0x04CFE2 lea.l $2f2a(a5), a0 */
        r->d[0] = set_word(r->d[0], d3w);           /* 0x04CFE6 move.w d3, d0 */
        r->d[1] = set_word(r->d[1], d2w);           /* 0x04CFE8 move.w d2, d1 */
        r->d[2] = set_word(r->d[2], 0x0126u);       /* 0x04CFEA move.w #$126, d2 */
        push_long(m, r, 0x0004CFF4u);               /* 0x04CFEE jsr $12bfe4.l */
        r->pc = 0x0012BFE4u;                        /* 0x12BFE4 holds data table (0420 0003 0006 0088...) */
        return 0;

        r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x04CFF4 movem.l (a7)+, d0-d2/a0 */
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->d[2] = rd32(m, r->a[7] + 8u);
        r->a[0] = rd32(m, r->a[7] + 12u);
        r->a[7] += 16u;

        d2w = (uint16_t)(d2w + 0x0010u);            /* 0x04CFF8 addi.w #$10, d2 */
        r->d[2] = set_word(r->d[2], d2w);
        r->a[1] += 1u;                              /* 0x04CFFC addq.w #$1, a1 */
        d7w = (uint16_t)(d7w + 1u);                 /* 0x04CFFE addq.w #$1, d7 */
        r->d[7] = set_word(r->d[7], d7w);
        if ((int16_t)d7w >= (int16_t)rd16(m, a5 - 0x068Au)) { /* 0x04D000..0x04D004 cmp.w -$68a(a5), d7 ; blt.b $4cfa2 */
            break;
        }
    }

    r->a[7] += 4u;                                  /* 0x04D006 rts */
    return 0;
}
