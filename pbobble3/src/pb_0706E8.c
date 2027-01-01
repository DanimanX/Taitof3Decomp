/* ROM 0x0706E8: dead task yield/cleanup loop checking A5-0x7F4F bits 4/3 (unreferenced in unver_ok.tsv; captured segment-by-segment). */
#include "pb_auto.h"

/* Local helper for TRAP #2 at 0x000F9E (not counted here). */
static void trap2_0706E8(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t a5 = r->a[5];
    uint32_t sp, save_sp;
    uint32_t d0;
    uint16_t d1w;

    push_word(m, r, 0x0088u);
    push_long(m, r, ret_pc);
    push_word(m, r, (uint16_t)r->sr);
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
    uint32_t saved_pc;
    int rc;

    switch (r->pc) {
    case 0x00070700u: goto L_070700;
    case 0x0007072Eu: goto L_07072E;
    case 0x00070732u: goto L_070732;
    case 0x00070736u: goto L_070736;
    case 0x0007073Cu: goto L_07073C;
    case 0x00070748u: goto L_070748;
    default: break;
    }

    if ((rd8(m, a5 - 0x7F4Fu) & 0x10u) != 0u) {     /* 0x0706E8..0x0706EE btst.b #$4, -$7f4f(a5) ; bne.b $706fa */
        goto L_0706FA;
    }
    if ((rd8(m, a5 - 0x7F4Fu) & 0x08u) != 0u) {     /* 0x0706F0..0x0706F6 btst.b #$3, -$7f4f(a5) ; bne.b $706fa */
        goto L_0706FA;
    }
    r->pc = rd32(m, r->a[7]);                       /* 0x0706F8 bra.b $7074a ; 0x07074A rts */
    r->a[7] += 4u;
    return 0;

L_0706FA:
    push_long(m, r, 0x00070700u);                   /* 0x0706FA jsr $d2e.l (mid-insn 0x796E of 0x000D2A) */
    r->pc = 0x00000D2Eu;
    return 0;

L_070700:
    push_long(m, r, 0x00007FFEu);                   /* 0x070700 move.l #$7ffe, -(a7) */
    r->sr &= ~0x000Fu;
    trap2_0706E8(m, r, 0x00070708u);                /* 0x070706 trap #$2 */
    r->a[7] += 4u;                                  /* 0x070708 addq.l #$4, a7 */

    push_long(m, r, 0x00000001u);                   /* 0x07070A move.l #$1, -(a7) */
    r->sr &= ~0x000Fu;
    push_long(m, r, 0x00175148u);                   /* 0x070710 pea.l $175148.l */
    push_word(m, r, 0x0084u);                       /* 0x070716 trap #$1 (vec 33 -> 0x001006) */
    push_long(m, r, 0x00070718u);
    push_word(m, r, (uint16_t)r->sr);
    if ((rc = Pb_001006(m, r)) < 0) return rc;
    r->a[7] += 8u;                                  /* 0x070718 addq.l #$8, a7 */

    wr8(m, a5 - 0x7F33u, 0xFFu);                    /* 0x07071A move.b #$ff, -$7f33(a5) */
    wr8(m, a5 - 0x7F38u, 0x00u);                    /* 0x070720 move.b #$0, -$7f38(a5) */
    wr8(m, a5 - 0x7EB0u, 0x00u);                    /* 0x070726 move.b #$0, -$7eb0(a5) */
    r->sr = (uint16_t)((r->sr & ~0x000Fu) | 0x0004u);
    r->pc = 0x0007072Cu;                            /* 0x07072C trap #$5 */
    return 0;

L_07072E:
    saved_pc = r->pc;
    push_long(m, r, 0x00070732u);                   /* 0x07072E jsr $4f34.w */
    if ((rc = Pb_004F34(m, r)) < 0) return rc;
    if (r->pc != saved_pc) return 0;

L_070732:
    push_long(m, r, 0x00070736u);                   /* 0x070732 jsr $6ef0.w (mid-insn 0x000A of 0x006EEE) */
    r->pc = 0x00006EF0u;
    return 0;

L_070736:
    push_long(m, r, 0x0007073Cu);                   /* 0x070736 jsr $132948.l (data table) */
    r->pc = 0x00132948u;
    return 0;

L_07073C:
    push_long(m, r, 0x00070740u);                   /* 0x07073C jsr $b4e.w */
    if ((rc = Pb_000B4E(m, r)) < 0) return rc;

    push_long(m, r, 0x00070746u);                   /* 0x070740 jsr $32be.l (zero padding) */
    r->pc = 0x000032BEu;
    return 0;

L_070748:
    r->pc = 0x00070746u;                            /* 0x070746 trap #$5 ; 0x070748 bra.b $70746 */
    return 0;
}
