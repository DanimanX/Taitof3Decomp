/* ROM 0x02874C: Draw the task's successive sprite animations and yield between frames. */

/*
 * Capture recipe for every entry PC below:
 * seg.py cap 02874C <PC> N=8 MAXF=80 STATES=P_play2500 EXIT=000A86,000A92
 *     F3_INJECT=<PC> F3_INJECT_AT=000276 F3_INJECT_ABORT=1 F3_NOIRQ=1
 * Start with F3_POKE8=40E16E=00, appending the phase byte where listed.
 * PC      F3_INJECT_REGS                              F3_POKE8 suffix  F3_POKEA0B
 * 02874C  (none)
 * 02879E  D6=2F000|1C00,A0=41FFFE|4140EC               ,4140EC=00       0=01
 * 0287EA  D6=01|08|09|03,A0=41FFFE|41FFFE|4140EC|4140EC ,4140EC=01      0=02
 * 028824  D6=02|03|04|01,A0=41FFFE|41FFFE|41FFFE|4140EC ,4140EC=02      0=03
 * 028866  D6=01|02|04|01,A0=41FFFE|41FFFE|41FFFE|4140EC ,4140EC=03      0=04
 * 0288A6  D6=01|08|0B|0C
 * 0288D8  D7=2C|D4|E4|EC
 */
#include "kk_auto.h"

static int draw(const f3mem_t *m, f3regs_t *r, uint32_t next)
{
    push_long(m, r, next);
    return Kk_003E3C(m, r);
}

static int yield_frame(const f3mem_t *m, f3regs_t *r, uint32_t next)
{
    push_word(m, r, 1u);
    push_long(m, r, next);
    r->pc = 0x000A86u;
    return 0;
}

int Kk_02874C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t phase = r->a[5] + 0x40ECu;
    switch (r->pc) {
    case 0x02874Cu: goto L_02874C;
    case 0x02879Eu: goto L_02879E;
    case 0x0287EAu: goto L_0287EA;
    case 0x028824u: goto L_028824;
    case 0x028866u: goto L_028866;
    case 0x0288A6u: goto L_0288A6;
    case 0x0288D8u: goto L_0288D8;
    default: return -1;
    }

L_02874C:
    r->d[6] = 0;                                                      /* 0x02874C */
L_02874E:
    r->d[6] += 0x1C00u;                                               /* 0x02874E */
    if (r->d[6] >= 0x30000u)                                          /* 0x028754, 0x02875A */
        r->d[6] -= 0x30000u;                                          /* 0x02875C */
    r->d[0] = r->d[6];                                                /* 0x028762 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                      /* 0x028764 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x14A5u));       /* 0x028766 */
    r->d[2] = set_word(r->d[2], 0xA0u);                               /* 0x02876A */
    r->d[3] = set_word(r->d[3], 0x20u);                               /* 0x02876E */
    r->d[4] = 0x200u;                                                 /* 0x028772 */
    r->d[5] = set_word(r->d[5], 0x320u);                              /* 0x028778 */
    if (draw(m, r, 0x028782u) != 0) return -1;                        /* 0x02877C */
    r->d[0] = set_word(r->d[0], 0x14B5u);                             /* 0x028782 */
    r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] + 8u));            /* 0x028786 */
    r->d[4] = set_word(r->d[4], 0x8044u);                             /* 0x028788 */
    r->d[5] = set_word(r->d[5], 0x322u);                              /* 0x02878C */
    if (draw(m, r, 0x028796u) != 0) return -1;                        /* 0x028790 */
    return yield_frame(m, r, 0x02879Eu);                              /* 0x028796, 0x02879A */

L_02879E:
    r->a[7] += 2u;                                                    /* 0x02879E */
    if (rd8(m, phase) == 0) goto L_02874E;                            /* 0x0287A0, 0x0287A4 */
    r->d[6] = 0;                                                      /* 0x0287A6 */
L_0287A8:
    r->d[0] = set_word(r->d[0], 0x14A8u);                             /* 0x0287A8 */
    if ((uint16_t)r->d[6] >= 8u)                                      /* 0x0287AC, 0x0287B0 */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 1u));        /* 0x0287B2 */
    r->d[2] = set_word(r->d[2], 0xA0u);                               /* 0x0287B4 */
    r->d[3] = set_word(r->d[3], 0x20u);                               /* 0x0287B8 */
    r->d[4] = 0x200u;                                                 /* 0x0287BC */
    r->d[5] = set_word(r->d[5], 0x320u);                              /* 0x0287C2 */
    if (draw(m, r, 0x0287CCu) != 0) return -1;                        /* 0x0287C6 */
    r->d[0] = set_word(r->d[0], 0x14B5u);                             /* 0x0287CC */
    r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] + 8u));            /* 0x0287D0 */
    r->d[4] = set_word(r->d[4], 0x8044u);                             /* 0x0287D2 */
    r->d[5] = set_word(r->d[5], 0x322u);                              /* 0x0287D6 */
    if (draw(m, r, 0x0287E0u) != 0) return -1;                        /* 0x0287DA */
    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] + 1u));            /* 0x0287E0 */
    return yield_frame(m, r, 0x0287EAu);                              /* 0x0287E2, 0x0287E6 */

L_0287EA:
    r->a[7] += 2u;                                                    /* 0x0287EA */
    if (rd8(m, phase) == 1u) goto L_0287A8;                           /* 0x0287EC, 0x0287F2 */
    r->d[6] = 0;                                                      /* 0x0287F4 */
L_0287F6:
    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] & 3u));            /* 0x0287F6 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[6]);                   /* 0x0287FA */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] >> 1);              /* 0x0287FC */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x14A9u));       /* 0x0287FE */
    r->d[2] = set_word(r->d[2], 0xA0u);                               /* 0x028802 */
    r->d[3] = set_word(r->d[3], 0x20u);                               /* 0x028806 */
    r->d[4] = 0x200u;                                                 /* 0x02880A */
    r->d[5] = set_word(r->d[5], 0x320u);                              /* 0x028810 */
    if (draw(m, r, 0x02881Au) != 0) return -1;                        /* 0x028814 */
    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] + 1u));            /* 0x02881A */
    return yield_frame(m, r, 0x028824u);                              /* 0x02881C, 0x028820 */

L_028824:
    r->a[7] += 2u;                                                    /* 0x028824 */
    if (rd8(m, phase) == 2u) goto L_0287F6;                           /* 0x028826, 0x02882C */
    r->d[6] = 0;                                                      /* 0x02882E */
L_028830:
    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] & 3u));            /* 0x028830 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[6]);                   /* 0x028834 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] >> 1);              /* 0x028836 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x14ABu));       /* 0x028838 */
    r->d[2] = set_word(r->d[2], 0xA0u);                               /* 0x02883C */
    r->d[3] = set_word(r->d[3], 0x20u);                               /* 0x028840 */
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - rd16(m, r->a[5] - 0x7ED4u))); /* 0x028844 */
    r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - rd16(m, r->a[5] - 0x7EDCu))); /* 0x028848 */
    r->d[4] = 0x200u;                                                 /* 0x02884C */
    r->d[5] = set_word(r->d[5], 0x320u);                              /* 0x028852 */
    if (draw(m, r, 0x02885Cu) != 0) return -1;                        /* 0x028856 */
    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] + 1u));            /* 0x02885C */
    return yield_frame(m, r, 0x028866u);                              /* 0x02885E, 0x028862 */

L_028866:
    r->a[7] += 2u;                                                    /* 0x028866 */
    if (rd8(m, phase) == 3u) goto L_028830;                           /* 0x028868, 0x02886E */
    r->d[6] = 0;                                                      /* 0x028870 */
    goto L_028872;
L_0288A6:
    r->a[7] += 2u;                                                    /* 0x0288A6..0x0288A8 addq.l #$2, a7 ; bra.b $28872 */
L_028872:
    r->d[0] = set_word(r->d[0], 0x14AFu);                             /* 0x028872 */
    if ((uint16_t)r->d[6] >= 8u) {                                    /* 0x028876, 0x02887A */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 1u));        /* 0x02887C */
        if ((uint16_t)r->d[6] >= 12u) goto L_0288AA;                  /* 0x02887E, 0x028882 */
    }
    r->d[2] = set_word(r->d[2], 0xA0u);                               /* 0x028884 */
    r->d[3] = set_word(r->d[3], 0x20u);                               /* 0x028888 */
    r->d[4] = 0x200u;                                                 /* 0x02888C */
    r->d[5] = set_word(r->d[5], 0x320u);                              /* 0x028892 */
    if (draw(m, r, 0x02889Cu) != 0) return -1;                        /* 0x028896 */
    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] + 1u));            /* 0x02889C */
    return yield_frame(m, r, 0x0288A6u);                              /* 0x02889E, 0x0288A2 */

L_0288AA:
    r->d[7] = 0x20u;                                                  /* 0x0288AA */
    goto L_0288AC;
L_0288D8:
    r->a[7] += 2u;                                                    /* 0x0288D8, 0x0288DA */
L_0288AC:
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] + 12u));           /* 0x0288AC */
    r->d[0] = set_word(r->d[0], 0x14B1u);                             /* 0x0288B0 */
    r->d[2] = set_word(r->d[2], 0xA0u);                               /* 0x0288B4 */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[7]);                   /* 0x0288B8 */
    r->d[4] = 0x200u;                                                 /* 0x0288BA */
    r->d[5] = set_word(r->d[5], 0x320u);                              /* 0x0288C0 */
    if (draw(m, r, 0x0288CAu) != 0) return -1;                        /* 0x0288C4 */
    if ((int16_t)r->d[7] < 0xF0)                                      /* 0x0288CA, 0x0288CE */
        return yield_frame(m, r, 0x0288D8u);                          /* 0x0288D0, 0x0288D4 */

    push_long(m, r, 0x0288E0u);                                       /* 0x0288DC */
    /* ROM 0x000CFE: deactivate the current task before switching contexts. */
    r->a[6] = rd32(m, 0x40E162u);                                     /* 0x000CFE */
    wr16(m, r->a[6] - 2u, 0u);                                        /* 0x000D04 */
    r->pc = 0x000A92u;                                                /* 0x000D08 */
    return 0;
}
