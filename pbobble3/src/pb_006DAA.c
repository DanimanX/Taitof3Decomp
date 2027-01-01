/* ROM 0x006DAA: service-mode input test submenu task (KEY/BUTTON/OFF TIME/ON TIME/EXIT) yielding via trap #$5. */
#include "pb_auto.h"

/* Forward exception frame to 0x001108 when a trap #$5 occurs inside a callee. */
static int yield_callee_trap5(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    wr16(m, sp - 2u, 0x0094u);
    wr32(m, sp - 6u, r->pc + 2u);
    wr16(m, sp - 8u, r->sr);
    r->a[7] = sp - 8u;
    r->sr = (r->sr & 0x3FFFu) | 0x2000u;
    r->pc = 0x00001108u;
    return 0;
}

/* partial 0x006EB4: entry of KEY submenu up to first trap #$5 yield. */
static int sub_006EB4_entry(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[5] - 0x04B0u, 0u);                 /* 0x006EB4 clr.w -$4b0(a5) */
    r->sr = (r->sr & ~0x000Fu) | 0x0004u;
    r->pc = 0x00006EB8u;                            /* 0x006EB8 trap #$5 */
    return 0;
}

int Pb_006DAA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, a4;
    uint16_t d0w;
    uint32_t d0;
    int rc;

    switch (r->pc) {
    case 0x00006DAAu: goto L_006DAA;
    case 0x00006DE8u: goto L_006DE8;
    case 0x00006E5Au: goto L_006E5A;
    default: return -1;
    }

L_006DAA:
    if ((rd8(m, a5 - 0x06ABu) & 0x10u) == 0u) {     /* 0x006DAA..0x006DB0 btst.b #$4, -$6ab(a5) ; beq.w $6e5a */
        goto L_006E5A;
    }
    wr8(m, a5 - 0x053Au, 0xFFu);                    /* 0x006DB4 st.b -$53a(a5) */
    d0w = rd16(m, a5 - 0x04B6u);                    /* 0x006DB8 move.w -$4b6(a5), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    a0 = rd32(m, a5 - 0x0562u) + 4u;                /* 0x006DBC..0x006DC0 movea.l -$562(a5), a0 ; addq.w #$4, a0 */
    wr32(m, a0, rd32(m, a0 - 4u));                  /* 0x006DC2 move.l -$4(a0), (a0) */
    wr16(m, a0, (uint16_t)(rd16(m, a0) + 1u));      /* 0x006DC6 addq.w #$1, (a0) */
    wr16(m, a0 + 2u, (uint16_t)(rd16(m, a0 + 2u) + 1u + d0w)); /* 0x006DC8..0x006DCC */
    wr32(m, a5 - 0x0562u, a0);                      /* 0x006DD0 move.l a0, -$562(a5) */
    r->a[0] = a0;

    a4 = a5 - 0x0538u;                              /* 0x006DD4 lea.l -$538(a5), a4 */
    d0 = (uint32_t)d0w * 0x10u;                     /* 0x006DD8 mulu.w #$10, d0 */
    r->d[0] = d0;
    a4 += (uint32_t)(int32_t)(int16_t)(uint16_t)d0; /* 0x006DDC adda.w d0, a4 */
    r->a[4] = a4;
    wr32(m, a5 - 0x04B4u, a4);                      /* 0x006DDE move.l a4, -$4b4(a5) */
    wr16(m, a5 - 0x04B8u, 0u);                      /* 0x006DE2 clr.w -$4b8(a5) */

L_006DE6:
    r->pc = 0x00006DE6u;                            /* 0x006DE6 trap #$5 */
    return 0;

L_006DE8:
    a0 = rd32(m, a5 - 0x0562u);                     /* 0x006DE8 movea.l -$562(a5), a0 */
    r->a[0] = a0;
    push_long(m, r, a0);                            /* 0x006DEC move.l a0, -(a7) */
    push_word(m, r, 6u);                            /* 0x006DEE move.w #$6, -(a7) */
    push_word(m, r, 7u);                            /* 0x006DF2 move.w #$7, -(a7) */
    push_word(m, r, 0x0Eu);                         /* 0x006DF6 move.w #$e, -(a7) */
    push_long(m, r, 0x00006E00u);                   /* 0x006DFA jsr $5f96.l */
    if ((rc = Pb_005F96(m, r)) < 0) return rc;
    r->a[7] += 10u;                                 /* 0x006E00 lea.l $a(a7), a7 */

    push_long(m, r, 0x00006E5Cu);                   /* 0x006E04 move.l #$6e5c, -(a7) */
    push_long(m, r, r->a[0]);                       /* 0x006E0A move.l a0, -(a7) */
    push_word(m, r, 5u);                            /* 0x006E0C move.w #$5, -(a7) */
    push_word(m, r, 8u);                            /* 0x006E10 move.w #$8, -(a7) */
    push_word(m, r, 5u);                            /* 0x006E14 move.w #$5, -(a7) */
    push_long(m, r, 0x00006E1Eu);                   /* 0x006E18 jsr $6088.l */
    if ((rc = Pb_006088(m, r)) < 0) return rc;
    r->a[7] += 14u;                                 /* 0x006E1E lea.l $e(a7), a7 */

    if (r->d[0] != 0u) {                            /* 0x006E22..0x006E24 tst.l d0 ; beq.w $6e34 */
        uint32_t target = r->d[0];
        uint32_t new_sp = rd32(m, a5 - 0x0562u) + 4u;
        wr32(m, a5 - 0x0562u, new_sp);              /* 0x006E28 addq.l #$4, -$562(a5) */
        r->sr = (r->sr & ~0x001Fu) | ((new_sp == 0u) ? 0x0004u : ((new_sp & 0x80000000u) ? 0x0008u : 0u));
        r->a[0] = target;                           /* 0x006E2C movea.l d0, a0 */
        push_long(m, r, 0x00006E30u);               /* 0x006E2E jsr (a0) */
        switch (target) {
        case 0x00006EB4u:
            if ((rc = sub_006EB4_entry(m, r)) < 0) return rc;
            return yield_callee_trap5(m, r);
        case 0x00006FCEu:
            r->pc = target;
            if ((rc = Pb_006FCE(m, r)) < 0) return rc;
            if (r->pc == 0x00006FD2u || r->pc == 0x000070D0u) {
                r->sr = (r->sr & ~0x000Fu) | 0x0004u; /* 0x006FCE clr.w -$4b0(a5) */
                return yield_callee_trap5(m, r);
            }
            break;
        case 0x000070E0u:
            r->pc = target;
            if ((rc = Pb_0070E0(m, r)) < 0) return rc;
            if (r->pc == 0x000070EEu) {
                uint16_t v = rd16(m, a5 - 0x04B0u);
                r->sr = (r->sr & ~0x001Fu) | ((v == 0u) ? 0x0015u : ((v & 0x8000u) ? 0x0008u : 0u));
                return yield_callee_trap5(m, r);
            }
            if (r->pc == 0x000071FEu) {
                return yield_callee_trap5(m, r);
            }
            break;
        case 0x00007210u:
            r->pc = target;
            if ((rc = Pb_007210(m, r)) < 0) return rc;
            if (r->pc == 0x00007226u) {
                uint16_t v = rd16(m, a5 - 0x04B0u);
                if (rd16(m, rd32(m, a5 - 0x04B4u) + 0x0Eu) == 0u) {
                    r->sr = (r->sr & ~0x001Fu) | 0x0014u; /* subq.w #1 from 0 sets X=1, then clr.w sets Z=1 */
                } else {
                    r->sr = (r->sr & ~0x001Fu) | ((v == 0u) ? 0x0004u : ((v & 0x8000u) ? 0x0008u : 0u));
                }
                return yield_callee_trap5(m, r);
            }
            if (r->pc == 0x00007314u) {
                return yield_callee_trap5(m, r);
            }
            break;
        case 0x00007318u:
            r->pc = target;
            if ((rc = Pb_007318(m, r)) < 0) return rc;
            if (r->pc == 0x00007326u) {
                uint16_t v = rd16(m, a5 - 0x04B0u);
                r->sr = (r->sr & ~0x001Fu) | ((v == 0u) ? 0x0015u : ((v & 0x8000u) ? 0x0008u : 0u));
                return yield_callee_trap5(m, r);
            }
            if (r->pc == 0x00007432u) {
                return yield_callee_trap5(m, r);
            }
            break;
        default:
            return -1;
        }
        /* 0x006E30 subq.l #$4, -$562(a5) (no capture reaches it yet, not counted) */
        wr32(m, a5 - 0x0562u, rd32(m, a5 - 0x0562u) - 4u);
    }

    if ((rd8(m, a5 - 0x06ABu) & 0x20u) == 0u) {     /* 0x006E34..0x006E3A btst.b #$5, -$6ab(a5) ; beq.b $6de6 */
        goto L_006DE6;
    }

    a0 = rd32(m, a5 - 0x0562u);                     /* 0x006E3C movea.l -$562(a5), a0 */
    r->a[0] = a0;
    push_long(m, r, a0);                            /* 0x006E40 move.l a0, -(a7) */
    push_word(m, r, 7u);                            /* 0x006E42 move.w #$7, -(a7) */
    push_word(m, r, 0x0Eu);                         /* 0x006E46 move.w #$e, -(a7) */
    push_long(m, r, 0x00006E50u);                   /* 0x006E4A jsr $604a.l */
    if ((rc = Pb_00604A(m, r)) < 0) return rc;
    r->a[7] += 8u;                                  /* 0x006E50 lea.l $8(a7), a7 */
    wr32(m, a5 - 0x0562u, rd32(m, a5 - 0x0562u) - 4u); /* 0x006E54 subq.l #$4, -$562(a5) */
    r->pc = 0x00006E58u;                            /* 0x006E58 trap #$5 */
    return 0;

L_006E5A:
    r->pc = 0x00006E5Au;                            /* 0x006E5A rts */
    return 0;
}
