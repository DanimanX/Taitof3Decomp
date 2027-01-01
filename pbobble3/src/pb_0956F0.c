/* partial 0x0956F0: run mode-select coroutine sequence (Pb_09570A, Pb_09577C, Pb_0957AC, Pb_095838, Pb_0958B4, Pb_095948); first call yields at 0x095710 trap #$5 -> 0x001108. */
#include "pb_auto.h"

int Pb_0956F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp;
    int rc;

    switch (r->pc) {
    case 0x000956F0u:
        goto L_0956F0;
    default:
        return -1;
    }

L_0956F0:
    push_long(m, r, 0x000956F4u);                   /* 0x0956F0 bsr.w $9570a */
    r->pc = 0x0009570Au;
    if ((rc = Pb_09570A(m, r)) < 0) {
        return rc;
    }
    if (r->pc == 0x00095710u) {
        sp = r->a[7];                               /* 0x095710 trap #$5 -> 0x001108 */
        r->sr &= 0xFFF0u;                           /* 0x09570A move.w #$293, -$3f4(a5) clears N/Z/V/C */
        wr16(m, sp - 2u, 0x0094u);
        wr32(m, sp - 6u, 0x00095712u);
        wr16(m, sp - 8u, r->sr);
        r->a[7] = sp - 8u;
        r->sr = (r->sr & 0x3FFFu) | 0x2000u;
        r->pc = 0x00001108u;
        return 0;
    }
    r->a[7] += 4u;                                  /* 0x09577A rts (no capture reaches it yet, not counted) */

    push_long(m, r, 0x000956F8u);                   /* 0x0956F4 bsr.w $9577c (no capture reaches it yet, not counted) */
    r->pc = 0x0009577Cu;
    if ((rc = Pb_09577C(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 4u;

    push_long(m, r, 0x000956FCu);                   /* 0x0956F8 bsr.w $957ac (no capture reaches it yet, not counted) */
    r->pc = 0x000957ACu;
    if ((rc = Pb_0957AC(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 4u;

    push_long(m, r, 0x00095700u);                   /* 0x0956FC bsr.w $95838 (no capture reaches it yet, not counted) */
    r->pc = 0x00095838u;
    if ((rc = Pb_095838(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 4u;

    push_long(m, r, 0x00095704u);                   /* 0x095700 bsr.w $958b4 (no capture reaches it yet, not counted) */
    r->pc = 0x000958B4u;
    if ((rc = Pb_0958B4(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 4u;

    push_long(m, r, 0x00095708u);                   /* 0x095704 bsr.w $95948 (no capture reaches it yet, not counted) */
    if ((rc = Pb_095948(m, r)) < 0) {
        return rc;
    }

    r->pc = 0x00095708u;                            /* 0x095708 rts (no capture reaches it yet, not counted) */
    return 0;
}
