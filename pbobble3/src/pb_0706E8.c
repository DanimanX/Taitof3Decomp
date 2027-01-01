/* ROM 0x0706E8: UNVERIFIED (unreferenced in unver_ok.tsv; active path calls mid-insn 0x000D2E, 0x006EF0, data 0x132948, zeros 0x0032BE, default path only rts): task yield/cleanup loop checking A5-0x7F4F bits 4/3. */
#include "pb_auto.h"

static void trap2_0706E8(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t a5 = r->a[5];
    uint32_t sp, save_sp;
    uint32_t d0;
    uint16_t d1w;

    push_word(m, r, 0x0088u);                       /* trap #2 exception frame (vec 34 -> 0x000F9E) */
    push_long(m, r, ret_pc);
    push_word(m, r, r->sr);
    sp = r->a[7];
    r->sr |= 0x0700u;
    save_sp = sp - 8u;
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);

    d0 = rd32(m, sp + 8u);
    d1w = rd16(m, a5 - 0x29BAu);
    d0 &= ~(1u << (d1w & 31u));
    d0 &= 0xFFFFFFFEu;
    d0 = ~d0;
    wr32(m, a5 - 0x29B8u, rd32(m, a5 - 0x29B8u) & d0);

    r->d[0] = rd32(m, save_sp + 0u);
    r->d[1] = rd32(m, save_sp + 4u);
    r->sr = rd16(m, sp);
    r->pc = rd32(m, sp + 2u);
    r->a[7] = sp + 8u;
}

int Pb_0706E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    switch (r->pc) {
    case 0x0007072Eu: goto L_07072E;
    case 0x00070748u: goto L_070748;
    default: goto L_0706E8;
    }

L_0706E8:
    if ((rd8(m, a5 - 0x7F4Fu) & 0x10u) != 0u) {     /* 0x0706E8..0x0706EE btst.b #$4, -$7f4f(a5) ; bne.b $706fa */
        goto L_0706FA;
    }
    if ((rd8(m, a5 - 0x7F4Fu) & 0x08u) != 0u) {     /* 0x0706F0..0x0706F6 btst.b #$3, -$7f4f(a5) ; bne.b $706fa */
        goto L_0706FA;
    }
    r->a[7] += 4u;                                  /* 0x0706F8 bra.b $7074a ; 0x07074A rts */
    return 0;

L_0706FA:
    push_long(m, r, 0x00070700u);                   /* 0x0706FA jsr $d2e.l */
    r->pc = 0x00000D2Eu;                            /* 0x000D2E is mid-instruction ($796e) of 0x000D2A move.b d0, $40796e.l */
    return 0;

    push_long(m, r, 0x00007FFEu);                   /* 0x070700 move.l #$7ffe, -(a7) */
    trap2_0706E8(m, r, 0x00070708u);                /* 0x070706 trap #$2 */
    r->a[7] += 4u;                                  /* 0x070708 addq.l #$4, a7 */

    push_long(m, r, 0x00000001u);                   /* 0x07070A move.l #$1, -(a7) */
    push_long(m, r, 0x00175148u);                   /* 0x070710 pea.l $175148.l */
    push_word(m, r, 0x0084u);                       /* 0x070716 trap #$1 (vec 33 -> 0x001006) */
    push_long(m, r, 0x00070718u);
    push_word(m, r, r->sr);
    rc = Pb_001006(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 8u;                                  /* 0x070718 addq.l #$8, a7 */

    wr8(m, a5 - 0x7F33u, 0xFFu);                    /* 0x07071A move.b #$ff, -$7f33(a5) */
    wr8(m, a5 - 0x7F38u, 0x00u);                    /* 0x070720 move.b #$0, -$7f38(a5) */
    wr8(m, a5 - 0x7EB0u, 0x00u);                    /* 0x070726 move.b #$0, -$7eb0(a5) */
    r->pc = 0x0007072Cu;                            /* 0x07072C trap #$5 */
    return 0;

L_07072E:
    push_long(m, r, 0x00070732u);                   /* 0x07072E jsr $4f34.w */
    rc = Pb_004F34(m, r);
    if (rc < 0) {
        return rc;
    }

    push_long(m, r, 0x00070736u);                   /* 0x070732 jsr $6ef0.w */
    r->pc = 0x00006EF0u;                            /* 0x006EF0 is mid-instruction ($000a) of 0x006EEE bge.w $6efa */
    return 0;

    push_long(m, r, 0x0007073Cu);                   /* 0x070736 jsr $132948.l */
    r->pc = 0x00132948u;                            /* 0x132948 holds data table (0007 40ea...) */
    return 0;

    push_long(m, r, 0x00070740u);                   /* 0x07073C jsr $b4e.w */
    rc = Pb_000B4E(m, r);
    if (rc < 0) {
        return rc;
    }

    push_long(m, r, 0x00070746u);                   /* 0x070740 jsr $32be.l */
    r->pc = 0x000032BEu;                            /* 0x0032BE holds zero padding (0000 0000...) */
    return 0;

L_070748:
    r->pc = 0x00070746u;                            /* 0x070746 trap #$5 ; 0x070748 bra.b $70746 */
    return 0;
}
