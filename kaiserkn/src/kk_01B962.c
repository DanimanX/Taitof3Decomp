/* ROM 0x01B962: object state init/update: set bit2 of flags at A2+3, clear several fields,
 * call sub-routines, check bit5 of A2+1 to decide whether to deactivate or reset a timer. */
#include "kk_auto.h"

int Kk_01B962(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01B9DAu: goto L_01B9DA;
    default: goto L_01B962;
    }
L_01B962:
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) | 0x04u));         /* 0x01B962 bset.b #$2, $3(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01B968 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01B96C clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01B970 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01B974 clr.l $40(a2) */
    wr16(m, a2 + 0xA2u, 0u);                                           /* 0x01B978 clr.w $a2(a2) */
    wr16(m, a2 + 0x5Au, 0x0047u);                                      /* 0x01B97C move.w #$47, $5a(a2) */
    push_long(m, r, 0x01B986u);                                        /* 0x01B982 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01B986 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                      /* 0x01B98A move.w #$a, $10(a2) */
    push_long(m, r, 0x01B994u);                                        /* 0x01B990 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
L_01B994:
    wr8(m, a2, (uint8_t)(rd8(m, a2) & 0x7Fu));                         /* 0x01B994 bclr.b #$7, $0(a2) */
    push_long(m, r, 0x01B99Eu);                                        /* 0x01B99A jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    wr8(m, a2, (uint8_t)(rd8(m, a2) | 0x80u));                         /* 0x01B99E bset.b #$7, $0(a2) */
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01B9BC;             /* 0x01B9A4..0x01B9AA btst.b #$5, $1(a2) ; beq.b $1b9bc */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01B9AC bclr.b #$5, $1(a2) */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFBu));         /* 0x01B9B2 bclr.b #$2, $3(a2) */
    r->d[0] = 0x0u;                                                    /* 0x01B9B8 moveq #$0, d0 */
    r->pc = rd32(m, r->a[7]);                                          /* 0x01B9BA rts */
    r->a[7] += 4u;
    return 0;
L_01B9BC:
    if (rd16(m, a2 + 0x5Eu) == 0u) goto L_01B9D0;                      /* 0x01B9BC..0x01B9C0 tst.w $5e(a2) ; beq.b $1b9d0 */
    wr8(m, a2, (uint8_t)(rd8(m, a2) & 0x7Fu));                         /* 0x01B9C2 bclr.b #$7, $0(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x01B9C8 clr.w $5e(a2) */
    r->d[0] = 0xFFFFFFFFu;                                             /* 0x01B9CC moveq #$ff, d0 */
    r->pc = rd32(m, r->a[7]);                                          /* 0x01B9CE rts */
    r->a[7] += 4u;
    return 0;
L_01B9D0:
    wr8(m, a2 + 0x67u, (uint8_t)(rd8(m, a2 + 0x67u) | 0x0Fu));         /* 0x01B9D0 ori.b #$f, $67(a2) */
    push_long(m, r, 0x01B9DAu);                                        /* 0x01B9D6 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01B9DA:
    goto L_01B994;                                                     /* 0x01B9DA bra.b $1b994 */
}
