/* ROM 0x0136E2: run fighter action 0x62, signal the linked object once and play its two sounds. */
#include "kk_auto.h"

/* Captures from kaiserkn/work/tools
 * inj.py 0136E2 P_s11_22000 000276 N=12 MAXF=60 F3_NOIRQ=1 F3_EXITPC=1 F3_EXIT=000A86,012384 F3_INJECT_ABORT=1 'F3_INJECT_REGS=A2=4131CC|4133CC' F3_POKE32=4131F0=000BAE4E,4133F0=000BAE4E F3_POKE8=41322A=00,41322B=00,41342A=FF,41342B=FF
 * seg.py cap 0136E2 013774 N=60 MAXF=1200 STATES=P_s11_22000 EXIT=000A86,012384
 */

/* 0x0066DE adapted from kk_0066DE.c to stop at the scheduler call.
 * Return 1 for a yield, 0 for the animation terminator, -1 on an unsupported path. */
static int advance_frame(const f3mem_t *m, f3regs_t *r)
{
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    return r->pc == 0x000A86u;   /* 1 = the frame wait was reached */
}

int Kk_0136E2(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];
    int rc;

    switch (r->pc) {
    case 0x0136EAu: goto L_0136EA;
    case 0x0136E2u: goto L_0136E2;
    case 0x013774u: goto L_013774;
    default: return -1;
    }

L_0136E2:
    wr16(m, a2 + 0x5Au, 0x62u);                  /* 0x0136E2 move.w */
    r->d[7] = 5u;                                /* 0x0136E8 moveq */
L_0136EA:
    push_long(m, r, 0x0136EEu);                  /* 0x0136EA jsr $66d0 */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr32(m, a2 + 0x34u, 0u);                    /* 0x0136EE clr.l */
    wr32(m, a2 + 0x38u, 0u);                    /* 0x0136F2 clr.l */
    wr32(m, a2 + 0x3Cu, 0u);                    /* 0x0136F6 clr.l */
    wr32(m, a2 + 0x40u, 0u);                    /* 0x0136FA clr.l */
    wr16(m, a2 + 0x62u, 0u);                    /* 0x0136FE clr.w */
    wr16(m, a2 + 0x9Au, 0u);                    /* 0x013702 clr.w */
    wr16(m, a2 + 0x10u, 11u);                   /* 0x013706 move.w */
    wr16(m, a2 + 0x54u, 0u);                    /* 0x01370C clr.w */
    push_long(m, r, 0x013714u);                  /* 0x013710 jsr $76f0 */
    if (Kk_0076F0(m, r) < 0) return -1;
    r->d[6] = 0u;                                /* 0x013714 moveq */

    while (!rd16(m, a2 + 0x5Eu)) {               /* 0x013716..0x01371A */
        if (!(rd8(m, a2 + 3u) & 8u) &&           /* 0x01371C..0x013722 */
            rd8(m, r->a[4] + 6u) == 4u) {        /* 0x013724..0x01372A */
            push_long(m, r, r->d[0]);            /* 0x01372C movem.l */
            r->d[0] = set_word(r->d[0], 5u);     /* 0x013730 move.w */
            push_long(m, r, 0x01373Au);          /* 0x013734 jsr $7c16 */
            if (Kk_007C16(m, r) < 0) return -1;
            r->d[0] = rd32(m, r->a[7]);          /* 0x01373A movem.l */
            r->a[7] += 4u;
            push_long(m, r, r->d[0]);            /* 0x01373E movem.l */
            r->d[0] = set_word(r->d[0], 0x8Au);  /* 0x013742 move.w */
            push_long(m, r, 0x01374Cu);          /* 0x013746 jsr $7c16 */
            if (Kk_007C16(m, r) < 0) return -1;
            r->d[0] = rd32(m, r->a[7]);          /* 0x01374C movem.l */
            r->a[7] += 4u;
            wr8(m, a2 + 3u, rd8(m, a2 + 3u) | 8u); /* 0x013750 bset */
        }
        if (!(uint16_t)r->d[6] &&                /* 0x013756..0x013758 */
            rd8(m, r->a[4] + 6u) == 1u) {        /* 0x01375A..0x013760 */
            wr16(m, rd32(m, a2 + 0x2Cu) + 0x58u, (uint16_t)r->d[7]); /* 0x013762 */
            r->d[6] = 0xFFFFFFFFu;               /* 0x01376A moveq #-1 */
        }
        push_long(m, r, r->d[6]);                /* 0x01376C movem.l */
        push_long(m, r, 0x013774u);              /* 0x013770 jsr $66de */
        rc = advance_frame(m, r);
        if (rc != 0) return rc < 0 ? -1 : 0;
L_013774:
        r->d[6] = rd32(m, r->a[7]);              /* 0x013774 movem.l */
        r->a[7] += 4u;
    }                                            /* 0x013778 bra $13716 */
    wr8(m, a2 + 3u, rd8(m, a2 + 3u) & 0xF7u);   /* 0x01377A bclr */
    wr16(m, a2 + 0x5Cu, 0u);                     /* 0x013780 clr.w */
    wr16(m, a2 + 0x5Eu, 0u);                     /* 0x013784 clr.w */
    r->pc = 0x012384u;                           /* 0x013788 bra.w */
    return 0;
}
