/* ROM 0x0956F0: run mode-select coroutine sequence (Pb_09570A, Pb_09577C, Pb_0957AC, Pb_095838, Pb_0958B4, Pb_095948); each coroutine yields via trap #$5 -> 0x001108. */
#include "pb_auto.h"

static int yield_trap5(const f3mem_t *m, f3regs_t *r, uint32_t resume_pc, uint16_t sr_mask)
{
    uint32_t sp = r->a[7];

    r->sr &= sr_mask;
    wr16(m, sp - 2u, 0x0094u);
    wr32(m, sp - 6u, resume_pc);
    wr16(m, sp - 8u, r->sr);
    r->a[7] = sp - 8u;
    r->sr = (r->sr & 0x3FFFu) | 0x2000u;
    r->pc = 0x00001108u;
    return 0;
}

int Pb_0956F0(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    switch (r->pc) {
    case 0x000956F0u:
        goto L_0956F0;
    case 0x000956F4u:
        goto L_0956F4;
    case 0x000956F8u:
        goto L_0956F8;
    case 0x000956FCu:
        goto L_0956FC;
    case 0x00095700u:
        goto L_095700;
    case 0x00095704u:
        goto L_095704;
    default:
        return -1;
    }

L_0956F0:
    push_long(m, r, 0x000956F4u);                   /* 0x0956F0 bsr.w $9570a */
    r->pc = 0x0009570Au;
    if ((rc = Pb_09570A(m, r)) < 0) {
        return rc;
    }
    if (r->pc == 0x00095710u) {                     /* 0x095710 trap #$5 -> 0x001108 (0x09570A move.w clears N/Z/V/C) */
        return yield_trap5(m, r, 0x00095712u, 0xFFF0u);
    }
    r->a[7] += 4u;                                  /* 0x09577A rts (not reached in segment) */

L_0956F4:
    push_long(m, r, 0x000956F8u);                   /* 0x0956F4 bsr.w $9577c */
    r->pc = 0x0009577Cu;
    if ((rc = Pb_09577C(m, r)) < 0) {
        return rc;
    }
    if (r->pc == 0x00095782u) {                     /* 0x095782 trap #$5 -> 0x001108 (0x09577C move.w clears N/Z/V/C) */
        return yield_trap5(m, r, 0x00095784u, 0xFFF0u);
    }
    r->a[7] += 4u;                                  /* 0x0957AA rts (not reached in segment) */

L_0956F8:
    push_long(m, r, 0x000956FCu);                   /* 0x0956F8 bsr.w $957ac */
    r->pc = 0x000957ACu;
    if ((rc = Pb_0957AC(m, r)) < 0) {
        return rc;
    }
    if (r->pc == 0x000957ACu) {                     /* 0x0957AC trap #$5 -> 0x001108 */
        return yield_trap5(m, r, 0x000957AEu, 0xFFFFu);
    }
    r->a[7] += 4u;                                  /* 0x095836 rts (not reached in segment) */

L_0956FC:
    push_long(m, r, 0x00095700u);                   /* 0x0956FC bsr.w $95838 */
    r->pc = 0x00095838u;
    if ((rc = Pb_095838(m, r)) < 0) {
        return rc;
    }
    if (r->pc == 0x0009585Cu) {                     /* 0x09585C trap #$5 -> 0x001108 (0x095856 move.w clears N/Z/V/C) */
        return yield_trap5(m, r, 0x0009585Eu, 0xFFF0u);
    }
    r->a[7] += 4u;                                  /* 0x0958B2 rts (not reached in segment) */

L_095700:
    push_long(m, r, 0x00095704u);                   /* 0x095700 bsr.w $958b4 */
    r->pc = 0x000958B4u;
    if ((rc = Pb_0958B4(m, r)) < 0) {
        return rc;
    }
    if (r->pc == 0x000958BAu) {                     /* 0x0958BA trap #$5 -> 0x001108 (0x0958B4 move.w clears N/Z/V/C) */
        return yield_trap5(m, r, 0x000958BCu, 0xFFF0u);
    }
    r->a[7] += 4u;                                  /* 0x0958E8 rts (not reached in segment) */

L_095704:
    push_long(m, r, 0x00095708u);                   /* 0x095704 bsr.w $95948 */
    if ((rc = Pb_095948(m, r)) < 0) {
        return rc;
    }

    r->pc = 0x00095708u;                            /* 0x095708 rts */
    return 0;
}
