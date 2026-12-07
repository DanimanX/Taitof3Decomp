/* ROM 0x03020A: update player lock-on fire trigger and spawn dummy lock laser on empty fire */
#include "gl_auto.h"

/* 0x03024E: helper to spawn a lock-on laser slot when firing with 0 locks */
static void spawn_dummy_lock(const f3mem_t *m, f3regs_t *r)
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
        return;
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
            return;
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
        /* 0x0302BC (no capture reaches it yet, not counted) */
        wr32(m, a0 + 0x3Cu, rd32(m, a5 + 0x45F0u));
        wr32(m, a0 + 0x40u, rd32(m, a5 + 0x45F4u));
        wr32(m, a0 + 0x44u, rd32(m, a5 + 0x45F8u));
        wr32(m, a0 + 0x34u, 0x0040C5FCu);
    }
    r->a[7] += 4u;                                      /* 0x0302BA / 0x0302D6 rts */
}

int Gl_03020A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint16_t d0w;

    wr8(m, a4 + 0x92u, 0u);                             /* 0x03020A sf.b $92(a4) */
    if ((uint8_t)r->d[6] == 0u ||                       /* 0x03020E tst.b d6 ; beq.b $30236 */
        rd8(m, a4 + 0x29u) != 0u ||                     /* 0x030212 tst.b $29(a4) ; bne.b $30236 */
        ((uint8_t)r->d[7] & 0x20u) != 0u) {             /* 0x030218 btst.b #$5, d7 ; bne.b $30236 */
        r->a[7] += 4u;                                  /* 0x030236 rts */
        return 0;
    }

    wr8(m, a4 + 0x92u, 0xFFu);                          /* 0x03021E st.b $92(a4) */
    d0w = rd16(m, a4 + 0x8Cu);                          /* 0x030222 move.w $8c(a4), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w != 0u) {                                    /* 0x030226 beq.b $30238 */
        wr16(m, a4 + 0x94u, d0w);                       /* 0x030228 move.w d0, $94(a4) */
        wr16(m, a4 + 0x8Cu, 0u);                        /* 0x03022C clr.w $8c(a4) */
        wr16(m, a4 + 0x96u, rd16(m, a5 - 0x7F09u));     /* 0x030230 move.w -$7f09(a5), $96(a4) */
        r->a[7] += 4u;                                  /* 0x030236 rts */
        return 0;
    }

    push_long(m, r, 0x0003023Cu);                       /* 0x030238 jsr $3024e(pc) */
    spawn_dummy_lock(m, r);
    wr16(m, a4 + 0x94u, 0u);                            /* 0x03023E clr.w $94(a4) */
    wr16(m, a4 + 0x8Cu, 0u);                            /* 0x030242 clr.w $8c(a4) */
    wr16(m, a4 + 0x96u, rd16(m, a5 - 0x7F09u));         /* 0x030246 move.w -$7f09(a5), $96(a4) */
    r->a[7] += 4u;                                      /* 0x03024C rts */
    return 0;
}
