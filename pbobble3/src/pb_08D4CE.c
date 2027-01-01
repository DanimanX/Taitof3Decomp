/* partial 0x08D4CE: main attract-mode loop task; clears A5+0x2FC8 via Pb_08D53C then cycles warning, title, demo, and rankings screens (yields inside callees via trap #5). */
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
    if (r->pc != rts_pc) return 0;                  /* yielded via trap #4/#5 */
    r->a[7] += 4u;                                  /* callee rts pops return address */
    return 1;
}

int Pb_08D4CE(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    if (r->pc != 0x08D4CEu) return -1;

    push_long(m, r, 0x0008D4D2u);                   /* 0x08D4CE bsr.w $8d53c */
    if ((rc = Pb_08D53C(m, r)) < 0) return rc;
    r->sr = (uint16_t)((r->sr & ~0x000Fu) | 0x0004u); /* clr.w $2fc8(a5) sets Z=1, N=V=C=0 */

    for (;;) {
        rc = call_seg(m, r, 0x0008D4D8u, 0x0008DE54u, 0x0008DF6Cu, Pb_08DE54); /* 0x08D4D2 jsr $8de54.l */
        if (rc <= 0) return rc;

        /* 0x08D4D8..0x08D53A (no capture reaches it yet, not counted) */
        rc = call_seg(m, r, 0x0008D4DCu, 0x0008D57Cu, 0x0008D65Au, Pb_08D57C); /* 0x08D4D8 bsr.w $8d57c (no capture reaches it yet, not counted) */
        if (rc <= 0) return rc;
        rc = call_seg(m, r, 0x0008D4E2u, 0x000900E4u, 0xFFFFFFFFu, Pb_0900E4); /* 0x08D4DC jsr $900e4.l (no capture reaches it yet, not counted) */
        if (rc <= 0) return rc;
        rc = call_seg(m, r, 0x0008D4E8u, 0x0008E344u, 0x0008E3CEu, Pb_08E344); /* 0x08D4E2 jsr $8e344.l (no capture reaches it yet, not counted) */
        if (rc <= 0) return rc;
        rc = call_seg(m, r, 0x0008D4EEu, 0x0008F69Eu, 0x0008F72Cu, Pb_08F69E); /* 0x08D4E8 jsr $8f69e.l (no capture reaches it yet, not counted) */
        if (rc <= 0) return rc;
        rc = call_seg(m, r, 0x0008D4F4u, 0x000900F0u, 0x00090130u, Pb_0900F0); /* 0x08D4EE jsr $900f0.l (no capture reaches it yet, not counted) */
        if (rc <= 0) return rc;
        rc = call_seg(m, r, 0x0008D4FAu, 0x0008E344u, 0x0008E3CEu, Pb_08E344); /* 0x08D4F4 jsr $8e344.l (no capture reaches it yet, not counted) */
        if (rc <= 0) return rc;
        rc = call_seg(m, r, 0x0008D500u, 0x0008F608u, 0xFFFFFFFFu, Pb_08F608); /* 0x08D4FA jsr $8f608.l (no capture reaches it yet, not counted) */
        if (rc <= 0) return rc;
        rc = call_seg(m, r, 0x0008D504u, 0x0008D65Cu, 0x0008D740u, Pb_08D65C); /* 0x08D500 bsr.w $8d65c (no capture reaches it yet, not counted) */
        if (rc <= 0) return rc;

        rc = call_seg(m, r, 0x0008D50Au, 0x0008DE54u, 0x0008DF6Cu, Pb_08DE54); /* 0x08D504 jsr $8de54.l (no capture reaches it yet, not counted) */
        if (rc <= 0) return rc;
        rc = call_seg(m, r, 0x0008D50Eu, 0x0008D57Cu, 0x0008D65Au, Pb_08D57C); /* 0x08D50A bsr.w $8d57c (no capture reaches it yet, not counted) */
        if (rc <= 0) return rc;
        rc = call_seg(m, r, 0x0008D514u, 0x000900E4u, 0xFFFFFFFFu, Pb_0900E4); /* 0x08D50E jsr $900e4.l (no capture reaches it yet, not counted) */
        if (rc <= 0) return rc;
        rc = call_seg(m, r, 0x0008D51Au, 0x0008E344u, 0x0008E3CEu, Pb_08E344); /* 0x08D514 jsr $8e344.l (no capture reaches it yet, not counted) */
        if (rc <= 0) return rc;
        rc = call_seg(m, r, 0x0008D520u, 0x0008F69Eu, 0x0008F72Cu, Pb_08F69E); /* 0x08D51A jsr $8f69e.l (no capture reaches it yet, not counted) */
        if (rc <= 0) return rc;
        rc = call_seg(m, r, 0x0008D526u, 0x000900F0u, 0x00090130u, Pb_0900F0); /* 0x08D520 jsr $900f0.l (no capture reaches it yet, not counted) */
        if (rc <= 0) return rc;
        rc = call_seg(m, r, 0x0008D52Cu, 0x0008E344u, 0x0008E3CEu, Pb_08E344); /* 0x08D526 jsr $8e344.l (no capture reaches it yet, not counted) */
        if (rc <= 0) return rc;
        rc = call_seg(m, r, 0x0008D532u, 0x0008F61Eu, 0x0008F69Cu, Pb_08F61E); /* 0x08D52C jsr $8f61e.l (no capture reaches it yet, not counted) */
        if (rc <= 0) return rc;
        rc = call_seg(m, r, 0x0008D536u, 0x0008D65Cu, 0x0008D740u, Pb_08D65C); /* 0x08D532 bsr.w $8d65c (no capture reaches it yet, not counted) */
        if (rc <= 0) return rc;
        rc = call_seg(m, r, 0x0008D53Au, 0x0008D542u, 0x0008D57Au, Pb_08D542); /* 0x08D536 bsr.w $8d542 (no capture reaches it yet, not counted) */
        if (rc <= 0) return rc;
        /* 0x08D53A bra.b $8d4d2 */
    }
}
