/* ROM 0x01B9F8: if A2+0 bit 7 is set, jump directly to 0x0058B8; else run 0x01B962 (yields at 0x000A86 inside 0x0066DE), exit to 0x01B8B8 if D0.w >= 0, or set A2+0x58 = 5 and jump to 0x0058B8. */
#include "kk_auto.h"

/* ROM 0x01B962: initialize A2 state, call Kk_0066D0/Kk_0076F0, loop Kk_006A32 and Kk_0066DE (yielding via 0x000A86). */
static int sKk_01B962(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) | 0x04u));           /* 0x01B962 bset.b #$2, $3(a2) */
    wr32(m, a2 + 0x34u, 0u);                                       /* 0x01B968 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x01B96C clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x01B970 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x01B974 clr.l $40(a2) */
    wr16(m, a2 + 0xA2u, 0u);                                       /* 0x01B978 clr.w $a2(a2) */
    wr16(m, a2 + 0x5Au, 0x0047u);                                  /* 0x01B97C move.w #$47, $5a(a2) */

    push_long(m, r, 0x0001B986u);                                  /* 0x01B982 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;

    wr16(m, a2 + 0x62u, 0u);                                       /* 0x01B986 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                  /* 0x01B98A move.w #$a, $10(a2) */

    push_long(m, r, 0x0001B994u);                                  /* 0x01B990 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;

    for (;;) {
        wr8(m, a2, (uint8_t)(rd8(m, a2) & ~0x80u));                /* 0x01B994 bclr.b #$7, $0(a2) */
        push_long(m, r, 0x0001B99Eu);                              /* 0x01B99A jsr $6a32.w */
        if (Kk_006A32(m, r) < 0) return -1;
        wr8(m, a2, (uint8_t)(rd8(m, a2) | 0x80u));                 /* 0x01B99E bset.b #$7, $0(a2) */

        if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                     /* 0x01B9A4 btst.b #$5, $1(a2) (no capture reaches it yet) */
            wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));  /* 0x01B9AC bclr.b #$5, $1(a2) */
            wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x04u));  /* 0x01B9B2 bclr.b #$2, $3(a2) */
            r->d[0] = 0u;                                          /* 0x01B9B8 moveq #$0, d0 */
            r->a[7] += 4u;                                         /* 0x01B9BA rts */
            return 0;
        }
        if (rd16(m, a2 + 0x5Eu) != 0u) {                           /* 0x01B9BC tst.w $5e(a2) (no capture reaches it yet) */
            wr8(m, a2, (uint8_t)(rd8(m, a2) & ~0x80u));            /* 0x01B9C2 bclr.b #$7, $0(a2) */
            wr16(m, a2 + 0x5Eu, 0u);                               /* 0x01B9C8 clr.w $5e(a2) */
            r->d[0] = 0xFFFFFFFFu;                                 /* 0x01B9CC moveq #$ff, d0 */
            r->a[7] += 4u;                                         /* 0x01B9CE rts */
            return 0;
        }
        wr8(m, a2 + 0x67u, (uint8_t)(rd8(m, a2 + 0x67u) | 0x0Fu)); /* 0x01B9D0 ori.b #$f, $67(a2) */

        push_long(m, r, 0x0001B9DAu);                              /* 0x01B9D6 jsr $66de.w */
        r->pc = 0x0066DEu;
        if (Kk_0066DE(m, r) < 0) return -1;
        if (r->pc == 0x000A86u) return 1;          /* yielded: the task resumes at the return address */
    }
}

int Kk_01B9F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    int rc;

    switch (r->pc) {
    case 0x01B9F8u:
        goto L_01B9F8;
    case 0x01BA04u:
        goto L_01BA04;                                             /* the task comes back from the yield */
    default:
        return -1;
    }

L_01B9F8:
    if ((rd8(m, a2) & 0x80u) != 0u) {                              /* 0x01B9F8..0x01B9FE btst.b #$7, $0(a2) ; bne.b $1ba10 */
        r->pc = 0x0058B8u;                                         /* 0x01BA10 jmp $58b8.w */
        return 0;
    }

    push_long(m, r, 0x0001BA04u);                                  /* 0x01BA00 jsr $1b962(pc) */
    rc = sKk_01B962(m, r);
    if (rc < 0) return -1;
    if (rc > 0) return 0;                                          /* yielded at 0x000A86 inside 0x0066DE */
L_01BA04:

    /* 0x01BA04..0x01BA0A (no capture reaches it yet, not counted) */
    if ((int16_t)(uint16_t)r->d[0] >= 0) {                         /* 0x01BA04..0x01BA06 tst.w d0 ; bpl.w $1b8b8 */
        r->pc = 0x01B8B8u;
        return 0;
    }
    wr16(m, a2 + 0x58u, 0x0005u);                                  /* 0x01BA0A move.w #$5, $58(a2) */
    r->pc = 0x0058B8u;                                             /* 0x01BA10 jmp $58b8.w */
    return 0;
}
