/* ROM 0x04DCAA: reset stage object (A2) script cursor to entry offset at A6+0x0C and dispatch handler ([A4]). */
#include "kk_auto.h"

/* ROM 0x001FFA: advance 16-bit PRNG state at (A5-0x1E40) and return new word in D0.w. */
static int helper_001FFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = rd16(m, a5 - 0x1E40u);                          /* 0x001FFA move.w -$1e40(a5),d0 */

    d0w ^= 0x9630u;                                                /* 0x001FFE eori.w #$9630,d0 */
    d0w = (uint16_t)(d0w - 0x6553u);                               /* 0x002002 subi.w #$6553,d0 */
    d0w = (uint16_t)((d0w << 2) | (d0w >> 14));                    /* 0x002006 rol.w #$2,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a5 - 0x1E40u, d0w);                                    /* 0x002008 move.w d0,-$1e40(a5) */
    r->a[7] += 4u;                                                 /* 0x00200C rts */
    return 0;
}

/* ROM 0x04DAB2: initialize static script cursor in A2+4 from A0 and A6. */
static int helper_04DAB2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a1 = a2 + 4u;                                         /* 0x04DAB2 lea.l $4(a2),a1 */
    uint32_t d0 = r->a[0] - r->a[6];                               /* 0x04DAB6..0x04DAB8 move.l a0,d0 ; sub.l a6,d0 */

    r->a[1] = a1;
    wr16(m, a1, (uint16_t)d0);                                     /* 0x04DABA move.w d0,(a1) */
    r->a[0] += 2u;                                                 /* 0x04DABC addq.l #2,a0 */
    d0 = set_word(d0, (uint16_t)(d0 + 2u));                        /* 0x04DABE addq.w #2,d0 */
    r->d[0] = d0;
    wr16(m, a2 + 2u, (uint16_t)d0);                                /* 0x04DAC0 move.w d0,$2(a2) */
    r->a[7] += 4u;                                                 /* 0x04DAC4 rts */
    return 0;
}

/* ROM 0x04DAD0: init script cursor at A2+4 from A0 and scan forward to end-of-table negative word. */
static int helper_04DAD0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a0 = r->a[0];
    uint32_t a6 = r->a[6];
    uint32_t a1 = a2 + 4u;                                         /* 0x04DAD0 lea.l $4(a2),a1 */
    uint32_t d0 = a0 - a6;                                         /* 0x04DAD4..0x04DAD6 move.l a0,d0 ; sub.l a6,d0 */
    int16_t w;

    r->a[1] = a1;
    wr16(m, a1, (uint16_t)d0);                                     /* 0x04DAD8 move.w d0,(a1) */
    wr8(m, a1 + 4u, rd8(m, a0 + 1u));                              /* 0x04DADA move.b $1(a0),$4(a1) */
    wr8(m, a1 + 5u, 0u);                                           /* 0x04DAE0 clr.b $5(a1) */
    wr16(m, a1 + 2u, 0u);                                          /* 0x04DAE4 clr.w $2(a1) */
    do {
        w = (int16_t)rd16(m, a0);                                  /* 0x04DAE8 tst.w (a0)+ */
        a0 += 2u;
    } while (w >= 0);                                              /* 0x04DAEA bpl.b $4dae8 */
    r->a[0] = a0;
    d0 = a0 - a6;                                                  /* 0x04DAEC..0x04DAEE move.l a0,d0 ; sub.l a6,d0 */
    r->d[0] = d0;
    wr16(m, a2 + 2u, (uint16_t)d0);                                /* 0x04DAF0 move.w d0,$2(a2) */
    r->a[7] += 4u;                                                 /* 0x04DAF4 rts */
    return 0;
}

/* ROM 0x04DB6C: randomize delay word (A1+2) and loop count byte (A1+5) from descriptor A4 via 0x001FFA. */
static int helper_04DB6C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a4 = r->a[4];
    uint32_t prod;
    uint16_t d0w, d1w;

    push_long(m, r, r->d[1]);                                      /* 0x04DB6C movem.l d0-d1,-(a7) */
    push_long(m, r, r->d[0]);

    push_long(m, r, 0x0004DB74u);                                  /* 0x04DB70 jsr $1ffa.w */
    helper_001FFA(m, r);
    d0w = (uint16_t)(r->d[0] & 0xFFFFu);
    d1w = rd16(m, a4 + 4u);                                        /* 0x04DB74 move.w $4(a4),d1 */
    prod = (uint32_t)d0w * (uint32_t)d1w;                         /* 0x04DB78 mulu.w d1,d0 */
    prod = (prod >> 16) | (prod << 16);                            /* 0x04DB7A swap d0 */
    d1w = rd16(m, a4 + 6u);                                        /* 0x04DB7C move.w $6(a4),d1 */
    d0w = (uint16_t)((prod & 0xFFFFu) + d1w);                      /* 0x04DB80 add.w d1,d0 */
    r->d[0] = set_word(prod, d0w);
    wr16(m, a1 + 2u, d0w);                                         /* 0x04DB82 move.w d0,$2(a1) */

    push_long(m, r, 0x0004DB8Au);                                  /* 0x04DB86 jsr $1ffa.w */
    helper_001FFA(m, r);
    d0w = (uint16_t)(r->d[0] & 0xFFFFu);
    d1w = (uint16_t)rd8(m, a4 + 8u);                               /* 0x04DB8A..0x04DB8C moveq #0,d1 ; move.b $8(a4),d1 */
    prod = (uint32_t)d0w * (uint32_t)d1w;                         /* 0x04DB90 mulu.w d1,d0 */
    prod = (prod >> 16) | (prod << 16);                            /* 0x04DB92 swap d0 */
    d1w = (uint16_t)rd8(m, a4 + 9u);                               /* 0x04DB94 move.b $9(a4),d1 */
    d0w = (uint16_t)((prod & 0xFFFFu) + d1w);                      /* 0x04DB98 add.w d1,d0 */
    wr8(m, a1 + 5u, (uint8_t)d0w);                                 /* 0x04DB9A move.b d0,$5(a1) */

    r->d[0] = rd32(m, r->a[7]);                                    /* 0x04DB9E movem.l (a7)+,d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                                 /* 0x04DBA2 rts */
    return 0;
}

/* jmp (a1): the next step of the script. Kk_04DCAA contains the starts 0x04DD50, 0x04DEAC, 0x04DECA and 0x04DF2C only behind its own
 * jump, so a step without an entry of its own leaves with r->pc = its address.
 * The steps 0x04DEAC and 0x04DF2C never get here: Kk_04DCAA runs them itself */
static int script_step(const f3mem_t *m, f3regs_t *r, uint32_t a1)
{
    const uint32_t sp = r->a[7];
    int rc;

    r->pc = a1;
    switch (a1) {
    case 0x04DCD8u: rc = Kk_04DCD8(m, r); break;
    case 0x04DCF0u: rc = Kk_04DCF0(m, r); break;
    case 0x04DD08u: rc = Kk_04DD08(m, r); break;
    case 0x04DD2Cu: rc = Kk_04DD2C(m, r); break;
    case 0x04DD7Cu: rc = Kk_04DD7C(m, r); break;
    case 0x04DDB0u: rc = Kk_04DDB0(m, r); break;
    case 0x04DDD2u: rc = Kk_04DDD2(m, r); break;
    case 0x04DE6Au: rc = Kk_04DE6A(m, r); break;
    case 0x04DE88u: rc = Kk_04DE88(m, r); break;
    case 0x04DF04u: rc = Kk_04DF04(m, r); break;
    default: return 0;
    }
    if (rc == 0 && r->pc == a1 && r->a[7] == sp + 4u) r->pc = rd32(m, sp); /* that step ended with an rts */
    return rc;
}

int Kk_04DCAA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a6 = rd32(m, a2 - 8u);                                /* 0x04DCAA movea.l -$8(a2),a6 */
    uint32_t a4, a1, d0;
    int rc;

    const uint32_t ret = r->pc == 0x0004DBA4u || r->pc == 0x0004DECAu ? rd32(m, r->a[7]) : 0u; /* started inside: its rts sets the pc */

    if (r->pc == 0x0004DBA4u) { rc = Kk_04DBA4(m, r); if (rc >= 0) r->pc = ret; return rc; } /* bra.w from 0x04E0D8, 0x04E298, 0x04E29C */
    if (r->pc == 0x0004DECAu) { a6 = r->a[6]; a1 = 0x0004DECAu; goto step; } /* jmp ([a4]) of the other handlers */
    r->a[6] = a6;
    wr16(m, a2 - 4u, 0x000Au);                                     /* 0x04DCAE move.w #$a,-$4(a2) */
    a4 = a6 + 0x0Cu;                                               /* 0x04DCB4 lea.l $c(a6),a4 */
    a4 = (uint32_t)((int32_t)a4 + (int32_t)(int16_t)rd16(m, a4));  /* 0x04DCB8 adda.w (a4),a4 */
    r->a[4] = a4;
    r->a[0] = a4 + 4u;                                             /* 0x04DCBA lea.l $4(a4),a0 */
    d0 = a4 - a6;                                                  /* 0x04DCBE..0x04DCC0 move.l a4,d0 ; sub.l a6,d0 */
    wr16(m, a2, (uint16_t)d0);                                     /* 0x04DCC2 move.w d0,(a2) */
    d0 = set_word(d0, (uint16_t)(d0 + 4u));                        /* 0x04DCC4 addq.w #$4,d0 */
    r->d[0] = d0;
    wr16(m, a2 + 2u, (uint16_t)d0);                                /* 0x04DCC6 move.w d0,$2(a2) */
    a1 = rd32(m, a4);                                              /* 0x04DCCA jmp ([a4]) */

step:
    switch (a1) {
    case 0x0004DD50u:                                              /* 0x04DD50 */
        wr32(m, a2 - 0x0Cu, 0x0004DD5Eu);                          /* 0x04DD50 move.l #$4dd5e,-$c(a2) */
        push_long(m, r, 0x0004DD5Cu);                              /* 0x04DD58 jsr $4dab2(pc) */
        rc = helper_04DAB2(m, r);
        if (rc < 0) {
            return rc;
        }
        r->d[2] = 0u;                                              /* 0x04DD6A moveq #0,d2 */
        r->d[3] = 0u;                                              /* 0x04DD6C moveq #0,d3 */
        r->d[4] = (uint32_t)rd16(m, a6 + 8u);                      /* 0x04DD6E..0x04DD70 */
        r->d[5] = set_word(r->d[5], rd16(m, a6 + 0x0Au));          /* 0x04DD74 move.w $a(a6),d5 */
        return Kk_04DBA4(m, r);                                /* 0x04DD78 bra.w $4dba4 */

    case 0x0004DEACu:                                              /* 0x04DEAC */
        return Kk_04DEAC(m, r);

    case 0x0004DECAu:                                              /* 0x04DECA */
        wr32(m, a2 - 0x0Cu, 0x0004DED8u);                          /* 0x04DECA move.l #$4ded8,-$c(a2) */
        push_long(m, r, 0x0004DED6u);                              /* 0x04DED2 jsr $4dad0(pc) */
        rc = helper_04DAD0(m, r);
        if (rc < 0) {
            return rc;
        }
        r->d[2] = 0u;                                              /* 0x04DEE4 moveq #0,d2 */
        r->d[3] = 0u;                                              /* 0x04DEE6 moveq #0,d3 */
        r->d[4] = (uint32_t)rd16(m, a6 + 8u);                      /* 0x04DEE8..0x04DEEA */
        r->d[5] = set_word(r->d[5], rd16(m, a6 + 0x0Au));          /* 0x04DEEE move.w $a(a6),d5 */
        if ((rd8(m, a5 + 0x13A9u) & 1u) == 0u) {                   /* 0x04DEF2..0x04DEF8 btst.b #0,$13a9(a5) ; bne */
            push_long(m, r, 0x0004DF00u);                          /* 0x04DEFC jsr $4daf6(pc) */
            rc = Kk_04DAF6(m, r);
            if (rc < 0) {
                return rc;
            }
        }
        rc = Kk_04DBA4(m, r);
        if (ret != 0u && rc >= 0) r->pc = ret;
        return rc;                                /* 0x04DF00 bra.w $4dba4 */

    case 0x0004DF2Cu:                                              /* 0x04DF2C */
        wr32(m, a2 - 0x0Cu, 0x0004DF3Eu);                          /* 0x04DF2C move.l #$4df3e,-$c(a2) */
        r->a[0] += 6u;                                             /* 0x04DF34 lea.l $6(a0),a0 */
        push_long(m, r, 0x0004DF3Cu);                              /* 0x04DF38 jsr $4dac6(pc) */
        push_long(m, r, 0x0004DACAu);                              /* 0x04DAC6 jsr $4dad0(pc) */
        helper_04DAD0(m, r);
        push_long(m, r, 0x0004DACEu);                              /* 0x04DACA jsr $4db6c(pc) */
        helper_04DB6C(m, r);
        r->a[7] += 4u;                                             /* 0x04DACE rts */
        r->d[2] = 0u;                                              /* 0x04DF4A moveq #0,d2 */
        r->d[3] = 0u;                                              /* 0x04DF4C moveq #0,d3 */
        r->d[4] = (uint32_t)rd16(m, a6 + 8u);                      /* 0x04DF4E..0x04DF50 */
        r->d[5] = set_word(r->d[5], rd16(m, a6 + 0x0Au));          /* 0x04DF54 move.w $a(a6),d5 */
        if ((rd8(m, a5 + 0x13A9u) & 1u) == 0u) {                   /* 0x04DF58..0x04DF5E btst.b #0,$13a9(a5) ; bne */
            push_long(m, r, 0x0004DF66u);                          /* 0x04DF62 jsr $4db2c(pc) */
            rc = Kk_04DB2C(m, r);
            if (rc < 0) {
                return rc;
            }
        }
        return Kk_04DBA4(m, r);                                /* 0x04DF66 bra.w $4dba4 */

    default:
        return script_step(m, r, a1);
    }
}
