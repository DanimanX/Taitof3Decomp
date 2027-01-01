/* ROM 0x063ED2: object scheduler task (init via 0x0A6B0E/0x063F1C/0x063F70/0x16BE7E, then yield via trap #$5 and run active object list at A5-0x60BC each frame). */
#include "pb_auto.h"

int Pb_063ED2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0, a6;
    int rc;

    switch (r->pc) {
    case 0x00063ED2u: goto L_063ED2;
    case 0x00063EE8u: goto L_063EE8;
    default: return -1;
    }

L_063ED2:
    /* 0x063ED2..0x063EE4 (no capture reaches it yet, not counted):
     *   0x063ED2 jsr $0A6B0E.l (mid-instruction 0xF776 inside 0x0A6B06)
     *   0x063ED8 bsr.w $063F1C (Pb_063F1C)
     *   0x063EDC bsr.w $063F70 (Pb_063F70)
     *   0x063EE0 jsr $16BE7E.l (data, not translated)
     */
    return -1;

L_063EE8:
    push_long(m, r, 0x00063EECu);                   /* 0x063EE8 bsr.w $64324 */
    if ((rc = Pb_064324(m, r)) < 0) return rc;

    d0 = rd32(m, a5 - 0x60BCu);                     /* 0x063EEC move.l -$60bc(a5), d0 */
    r->d[0] = d0;
    if (d0 == 0u) {                                 /* 0x063EF0 beq.b $63ee6 */
        goto L_063EE6;
    }
    r->a[4] = d0;                                   /* 0x063EF2 movea.l d0, a4 */

L_063EF4:
    a6 = rd32(m, r->a[4]);                          /* 0x063EF4 tst.l (a4) */
    if (a6 != 0u) {                                 /* 0x063EF6 beq.w $63f0e */
        uint32_t save_sp = r->a[7] - 12u;           /* 0x063EFA movem.l d1-d3, -(a7) */
        wr32(m, save_sp + 0u, r->d[1]);
        wr32(m, save_sp + 4u, r->d[2]);
        wr32(m, save_sp + 8u, r->d[3]);
        r->a[7] = save_sp;

        r->a[6] = a6;                               /* 0x063EFE movea.l (a4), a6 */
        push_long(m, r, 0x00063F02u);               /* 0x063F00 jsr (a6) */
        switch (a6) {
        case 0x000A6B66u:
            rc = Pb_0A6B66(m, r);
            break;
        default:
            /* (no capture reaches it yet, not counted) */
            return -1;
        }
        if (rc < 0) return rc;

        r->d[1] = rd32(m, save_sp + 0u);            /* 0x063F02 movem.l (a7)+, d1-d3 */
        r->d[2] = rd32(m, save_sp + 4u);
        r->d[3] = rd32(m, save_sp + 8u);
        r->a[7] = save_sp + 12u;

        if (rd32(m, r->a[4]) == 0u) {               /* 0x063F06..0x063F08 tst.l (a4) ; bne.b $63f0e */
            /* 0x063F0A (no capture reaches it yet, not counted) */
            push_long(m, r, 0x00063F0Eu);           /* 0x063F0A bsr.w $64034 */
            if ((rc = Pb_064034(m, r)) < 0) return rc;
        }
    }

    d0 = rd32(m, r->a[4] + 0x38u);                  /* 0x063F0E move.l $38(a4), d0 */
    r->d[0] = d0;
    if (d0 != 0u) {                                 /* 0x063F12 beq.b $63f18 */
        r->a[4] = d0;                               /* 0x063F14 movea.l d0, a4 */
        goto L_063EF4;                              /* 0x063F16 bra.b $63ef4 */
    }

L_063EE6:
    r->pc = 0x00063EE6u;                            /* 0x063EE6 trap #$5 (and 0x063F18 bra.b $63ee6) */
    return 0;
    /* 0x063F1A rts (unreachable; 0x063F18 loops to 0x063EE6) */
}
