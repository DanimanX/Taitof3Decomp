/* ROM 0x08D4CE: main attract-mode loop task; clears A5+0x2FC8 via Pb_08D53C then cycles warning, title, demo, and rankings screens (yields inside callees via trap #5). */
#include "pb_auto.h"

typedef int (*pb_seg_fn_t)(const f3mem_t *m, f3regs_t *r);

/* Call a segment-based coroutine callee and check whether it yielded before reaching rts_pc. */
static int call_seg(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc,
                    uint32_t entry_pc, uint32_t rts_pc, pb_seg_fn_t fn)
{
    int rc;

    push_long(m, r, ret_pc);
    r->pc = entry_pc;
    if ((rc = fn(m, r)) < 0) return rc;
    if (r->pc != rts_pc) {
        if (r->pc != 0x00001108u) {
            /* Callee returned the trap #5 PC without pushing the exception frame
             * or updating CCR from its final stores. */
            if (r->pc == 0x00090100u) {
                r->sr &= 0xFFF0u;                   /* 0900E4/0900F0 end with move.l #..., $2fee(a5) */
            } else if (r->pc == 0x0008F632u) {
                r->sr = (uint16_t)((r->sr & 0xFFF0u) | 0x0004u); /* 08F608/08F61E end with clr.w $41f772 */
            } else if (r->pc == 0x0008D548u) {
                uint16_t v = rd16(m, 0x00C00480u);  /* 08D542 -> 003F14 ends with add.w d1,d1 ; move.w d1,$480(a1) */
                uint16_t ccr = ((v & 0x8000u) ? 0x0008u : 0u) | (v == 0u ? 0x0004u : 0u);
                r->sr = (uint16_t)((r->sr & 0xFFE0u) | ccr);
            }
            uint32_t sp = r->a[7];
            wr16(m, sp - 2u, 0x0094u);
            wr32(m, sp - 6u, r->pc + 2u);
            wr16(m, sp - 8u, r->sr);
            r->a[7] = sp - 8u;
            r->sr = (r->sr & 0x3FFFu) | 0x2000u;
            r->pc = 0x00001108u;
        }
        return 0;                                   /* yielded via trap #4/#5 */
    }
    r->a[7] += 4u;                                  /* callee rts pops return address */
    return 1;
}

int Pb_08D4CE(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    switch (r->pc) {
    case 0x0008D4CEu: goto L_08D4CE;
    case 0x0008D4D2u: goto L_08D4D2;
    case 0x0008D4D8u: goto L_08D4D8;
    case 0x0008D4DCu: goto L_08D4DC;
    case 0x0008D4E2u: goto L_08D4E2;
    case 0x0008D4E8u: goto L_08D4E8;
    case 0x0008D4EEu: goto L_08D4EE;
    case 0x0008D4F4u: goto L_08D4F4;
    case 0x0008D4FAu: goto L_08D4FA;
    case 0x0008D500u: goto L_08D500;
    case 0x0008D504u: goto L_08D504;
    case 0x0008D50Au: goto L_08D50A;
    case 0x0008D50Eu: goto L_08D50E;
    case 0x0008D514u: goto L_08D514;
    case 0x0008D51Au: goto L_08D51A;
    case 0x0008D520u: goto L_08D520;
    case 0x0008D526u: goto L_08D526;
    case 0x0008D52Cu: goto L_08D52C;
    case 0x0008D532u: goto L_08D532;
    case 0x0008D536u: goto L_08D536;
    case 0x0008D53Au: goto L_08D4D2;                /* 0x08D53A bra.b $8d4d2 */
    default: return -1;
    }

L_08D4CE:
    push_long(m, r, 0x0008D4D2u);                   /* 0x08D4CE bsr.w $8d53c */
    if ((rc = Pb_08D53C(m, r)) < 0) return rc;
    r->sr = (uint16_t)((r->sr & ~0x000Fu) | 0x0004u); /* clr.w $2fc8(a5) sets Z=1, N=V=C=0 */

    for (;;) {
    L_08D4D2:
        rc = call_seg(m, r, 0x0008D4D8u, 0x0008DE54u, 0x0008DF6Cu, Pb_08DE54); /* 0x08D4D2 jsr $8de54.l */
        if (rc <= 0) return rc;
    L_08D4D8:
        rc = call_seg(m, r, 0x0008D4DCu, 0x0008D57Cu, 0x0008D65Au, Pb_08D57C); /* 0x08D4D8 bsr.w $8d57c */
        if (rc <= 0) return rc;
    L_08D4DC:
        rc = call_seg(m, r, 0x0008D4E2u, 0x000900E4u, 0xFFFFFFFFu, Pb_0900E4); /* 0x08D4DC jsr $900e4.l */
        if (rc <= 0) return rc;
    L_08D4E2:
        rc = call_seg(m, r, 0x0008D4E8u, 0x0008E344u, 0x0008E3CEu, Pb_08E344); /* 0x08D4E2 jsr $8e344.l */
        if (rc <= 0) return rc;
    L_08D4E8:
        rc = call_seg(m, r, 0x0008D4EEu, 0x0008F69Eu, 0x0008F72Cu, Pb_08F69E); /* 0x08D4E8 jsr $8f69e.l */
        if (rc <= 0) return rc;
    L_08D4EE:
        rc = call_seg(m, r, 0x0008D4F4u, 0x000900F0u, 0x00090130u, Pb_0900F0); /* 0x08D4EE jsr $900f0.l */
        if (rc <= 0) return rc;
    L_08D4F4:
        rc = call_seg(m, r, 0x0008D4FAu, 0x0008E344u, 0x0008E3CEu, Pb_08E344); /* 0x08D4F4 jsr $8e344.l */
        if (rc <= 0) return rc;
    L_08D4FA:
        rc = call_seg(m, r, 0x0008D500u, 0x0008F608u, 0xFFFFFFFFu, Pb_08F608); /* 0x08D4FA jsr $8f608.l */
        if (rc <= 0) return rc;
    L_08D500:
        rc = call_seg(m, r, 0x0008D504u, 0x0008D65Cu, 0x0008D740u, Pb_08D65C); /* 0x08D500 bsr.w $8d65c */
        if (rc <= 0) return rc;

    L_08D504:
        rc = call_seg(m, r, 0x0008D50Au, 0x0008DE54u, 0x0008DF6Cu, Pb_08DE54); /* 0x08D504 jsr $8de54.l */
        if (rc <= 0) return rc;
    L_08D50A:
        rc = call_seg(m, r, 0x0008D50Eu, 0x0008D57Cu, 0x0008D65Au, Pb_08D57C); /* 0x08D50A bsr.w $8d57c */
        if (rc <= 0) return rc;
    L_08D50E:
        rc = call_seg(m, r, 0x0008D514u, 0x000900E4u, 0xFFFFFFFFu, Pb_0900E4); /* 0x08D50E jsr $900e4.l */
        if (rc <= 0) return rc;
    L_08D514:
        rc = call_seg(m, r, 0x0008D51Au, 0x0008E344u, 0x0008E3CEu, Pb_08E344); /* 0x08D514 jsr $8e344.l */
        if (rc <= 0) return rc;
    L_08D51A:
        rc = call_seg(m, r, 0x0008D520u, 0x0008F69Eu, 0x0008F72Cu, Pb_08F69E); /* 0x08D51A jsr $8f69e.l */
        if (rc <= 0) return rc;
    L_08D520:
        rc = call_seg(m, r, 0x0008D526u, 0x000900F0u, 0x00090130u, Pb_0900F0); /* 0x08D520 jsr $900f0.l */
        if (rc <= 0) return rc;
    L_08D526:
        rc = call_seg(m, r, 0x0008D52Cu, 0x0008E344u, 0x0008E3CEu, Pb_08E344); /* 0x08D526 jsr $8e344.l */
        if (rc <= 0) return rc;
    L_08D52C:
        rc = call_seg(m, r, 0x0008D532u, 0x0008F61Eu, 0x0008F69Cu, Pb_08F61E); /* 0x08D52C jsr $8f61e.l */
        if (rc <= 0) return rc;
    L_08D532:
        rc = call_seg(m, r, 0x0008D536u, 0x0008D65Cu, 0x0008D740u, Pb_08D65C); /* 0x08D532 bsr.w $8d65c */
        if (rc <= 0) return rc;
    L_08D536:
        rc = call_seg(m, r, 0x0008D53Au, 0x0008D542u, 0x0008D57Au, Pb_08D542); /* 0x08D536 bsr.w $8d542 */
        if (rc <= 0) return rc;
        /* 0x08D53A bra.b $8d4d2 */
    }
}
