/* ROM 0x03B942: AI handlers 0x03B942-0x03B9EB (targets of the weight table 0x03B736), ending in 0x03B6E0, 0x03B856 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03B942(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03B98Eu: goto L_03B98E;   /* other entry of this span */
    case 0x03B9D4u: goto L_03B9D4;   /* other entry of this span */
    case 0x03B960u: goto L_03B960;
    case 0x03B980u: goto L_03B980;
    case 0x03B98Au: goto L_03B98A;
    case 0x03B9BCu: goto L_03B9BC;
    case 0x03B9D0u: goto L_03B9D0;
    case 0x03B9E8u: goto L_03B9E8;
    default: goto L_03B942;
    }

L_03B942:
    if (rd16(m, r->a[3] + 0x1Au) != 0u) return leave(r, 0x03B856u);    /* 0x03B942 tst.w $1a(a3); 0x03B946 bne.w $3b856 */
    push_long(m, r, 0x03B94Eu);                                        /* 0x03B94A jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x03B94E andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 4));   /* 0x03B952 lsl.w #$4, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x03B954 swap d0 */
    r->d[0] = set_word(r->d[0], 0x48u);                                /* 0x03B956 move.w #$48, d0 */
    push_long(m, r, 0x03B960u);                                        /* 0x03B95A jsr $2ac2e.l */
    if ((r->pc = 0x02AC2Eu, Kk_02AC2E(m, r)) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03B960:
    if ((r->sr & 4u) != 0u) return leave(r, 0x03B6E0u);                /* 0x03B960 beq.w $3b6e0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;                         /* 0x03B964 move.b #$fb, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) {                       /* 0x03B968 btst.b #$0, $c(a2); 0x03B96E beq.b $3b974 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xF7u;                     /* 0x03B970 move.b #$f7, d0 */
    }
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x03B974 swap d0 */
    r->d[0] = set_word(r->d[0], 9u);                                   /* 0x03B976 move.w #$9, d0 */
    push_long(m, r, 0x03B980u);                                        /* 0x03B97A jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03B980:
    r->d[0] = set_word(r->d[0], 6u);                                   /* 0x03B980 move.w #$6, d0 */
    push_long(m, r, 0x03B98Au);                                        /* 0x03B984 jsr $2aa3c.l */
    return leave(r, 0x02AA3Cu);
L_03B98A:
    return leave(r, 0x03B6E0u);                                        /* 0x03B98A bra.w $3b6e0 */
L_03B98E:
    if ((r->d[6] & 0x4000000u) != 0u) return leave(r, 0x03B856u);      /* 0x03B98E btst.b #$1a, d6; 0x03B992 bne.w $3b856 */
    if ((r->d[6] & 0x40000000u) != 0u) goto L_03B942;                  /* 0x03B996 btst.b #$1e, d6; 0x03B99A bne.b $3b942 */
    wr8(m, r->a[2] + 0x67u, 0xFBu);                                    /* 0x03B99C move.b #$fb, $67(a2) */
    r->d[0] = 0x22u;                                                   /* 0x03B9A2 moveq #$22, d0 */
    r->d[0] = r->d[0] | 0x50000u;                                      /* 0x03B9A4 ori.l #$50000, d0 */
    r->d[1] = 0x900030u;                                               /* 0x03B9AA move.l #$900030, d1 */
    r->d[4] = 0x740048u;                                               /* 0x03B9B0 move.l #$740048, d4 */
    push_long(m, r, 0x03B9BCu);                                        /* 0x03B9B6 jsr $2aab8.l */
    return (r->pc = 0x02AAB8u, Kk_02AAB8(m, r));
L_03B9BC:
    if ((r->sr & 4u) != 0u) return leave(r, 0x03B6E0u);                /* 0x03B9BC beq.w $3b6e0 */
    if ((int32_t)r->d[6] < 0) return leave(r, 0x03B6E0u);              /* 0x03B9C0 tst.l d6; 0x03B9C2 bmi.w $3b6e0 */
    r->d[0] = set_word(r->d[0], 0x18u);                                /* 0x03B9C6 move.w #$18, d0 */
    push_long(m, r, 0x03B9D0u);                                        /* 0x03B9CA jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03B9D0:
    return leave(r, 0x03B6E0u);                                        /* 0x03B9D0 bra.w $3b6e0 */
L_03B9D4:
    push_long(m, r, 0x03B9D8u);                                        /* 0x03B9D4 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x03B9D8 andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));        /* 0x03B9DC add.w d0, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x03B9ECu + (uint32_t)(int16_t)r->d[0])); /* 0x03B9DE move.w $3b9ec(pc, d0.w), d0 */
    push_long(m, r, 0x03B9E8u);                                        /* 0x03B9E2 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03B9E8:
    return leave(r, 0x03B6E0u);                                        /* 0x03B9E8 bra.w $3b6e0 */
}
