/* ROM 0x03024E: allocate and initialise a dummy lock-on laser slot when firing with 0 locks */
#include "gl_auto.h"

int Gl_03024E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t a0;
    uint16_t d0w;

    if (rd16(m, a4) == 0u) {                            /* 0x03024E tst.w (a4) ; bne.b $30258 */
        a0 = a5 + 0x4600u;                              /* 0x030252 lea.l $4600(a5), a0 */
    } else {
        a0 = a5 + 0x5400u;                              /* 0x030258 lea.l $5400(a5), a0 */
    }
    r->a[0] = a0;

    d0w = (uint16_t)(rd16(m, a4 + 0x8Eu) - 1u);         /* 0x03025C move.w $8e(a4), d0 ; subq.w #$1, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if ((int16_t)d0w < 0) {                             /* 0x030262 bmi.b $3027a */
        r->a[7] += 4u;                                  /* 0x03027A rts */
        return 0;
    }
    if (d0w > 7u) {                                     /* 0x030264 cmpi.w #$7, d0 ; bls.b $3026c */
        d0w = 7u;                                       /* 0x03026A moveq #$7, d0 */
        r->d[0] = 7u;
    }
    for (;;) {
        if (rd16(m, a0 + 0x30u) == 0u) {                /* 0x03026C tst.w $30(a0) ; beq.b $3027c */
            break;
        }
        a0 += 0x1C0u;                                   /* 0x030272 lea.l $1c0(a0), a0 */
        r->a[0] = a0;
        d0w = (uint16_t)(d0w - 1u);                     /* 0x030276 dbra d0, $3026c */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == 0xFFFFu) {
            r->a[7] += 4u;                              /* 0x03027A rts */
            return 0;
        }
    }

    wr16(m, a0 + 0x30u, 1u);                            /* 0x03027C move.w #$1, $30(a0) */
    wr16(m, a0 + 0x32u, 0u);                            /* 0x030282 clr.w $32(a0) */
    wr32(m, a0 + 0x34u, 0x0040E200u);                   /* 0x030286 move.l #$40e200, $34(a0) */
    wr16(m, a0 + 0x38u, 0x0100u);                       /* 0x03028E move.w #$100, $38(a0) */
    wr16(m, a0 + 0x3Au, 0x0100u);                       /* 0x030294 move.w #$100, $3a(a0) */
    wr32(m, a0 + 0x3Cu, rd32(m, a4 + 8u));              /* 0x03029A move.l $8(a4), $3c(a0) */
    wr32(m, a0 + 0x40u, 0x000A0000u);                   /* 0x0302A0 move.l #$a0000, $40(a0) */
    wr32(m, a0 + 0x44u, 0x00004000u);                   /* 0x0302A8 move.l #$4000, $44(a0) */
    wr8(m, a0 + 0x22u, 0xFFu);                          /* 0x0302B0 st.b $22(a0) */
    if ((int8_t)rd8(m, a5 + 0x45ECu) < 0) {             /* 0x0302B4 tst.b $45ec(a5) ; bmi.b $302bc */
        wr32(m, a0 + 0x3Cu, rd32(m, a5 + 0x45F0u));     /* 0x0302BC move.l $45f0(a5), $3c(a0) */
        wr32(m, a0 + 0x40u, rd32(m, a5 + 0x45F4u));     /* 0x0302C2 move.l $45f4(a5), $40(a0) */
        wr32(m, a0 + 0x44u, rd32(m, a5 + 0x45F8u));     /* 0x0302C8 move.l $45f8(a5), $44(a0) */
        wr32(m, a0 + 0x34u, 0x0040C5FCu);               /* 0x0302CE move.l #$40c5fc, $34(a0) */
    }
    r->a[7] += 4u;                                      /* 0x0302BA / 0x0302D6 rts */
    return 0;
}
