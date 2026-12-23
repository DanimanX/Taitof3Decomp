/* ROM 0x036A66: AI branch on A3+0x1A: if non-zero and D2.w < 0x80 with (A2+1 & 3) != 0 exit to 0x0367D6, else yield via 0x02AAB8 -> 0x000A86. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_036A66(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x036AA4u: goto L_036AA4;   /* entry: handler in the weight table 0x036832 */
    case 0x036A8Cu: goto L_036A8C;
    case 0x036AA0u: goto L_036AA0;
    case 0x036AD2u: goto L_036AD2;
    default: goto L_036A66;
    }

L_036A66:
    if (rd16(m, r->a[3] + 0x1Au) != 0u) goto L_036AA4;                 /* 0x036A66 tst.w $1a(a3); 0x036A6A bne.b $36aa4 */
    wr8(m, r->a[2] + 0x67u, 0xFBu);                                    /* 0x036A6C move.b #$fb, $67(a2) */
    r->d[0] = 0x22u;                                                   /* 0x036A72 moveq #$22, d0 */
    r->d[0] = r->d[0] | 0x50000u;                                      /* 0x036A74 ori.l #$50000, d0 */
    r->d[1] = 0x900030u;                                               /* 0x036A7A move.l #$900030, d1 */
    r->d[4] = 0x740048u;                                               /* 0x036A80 move.l #$740048, d4 */
    push_long(m, r, 0x036A8Cu);                                        /* 0x036A86 jsr $2aab8.l */
    return leave(r, 0x02AAB8u);
L_036A8C:
    if ((r->sr & 4u) != 0u) return leave(r, 0x0367D6u);                /* 0x036A8C beq.w $367d6 */
    if ((int32_t)r->d[6] < 0) return leave(r, 0x0367D6u);              /* 0x036A90 tst.l d6; 0x036A92 bmi.w $367d6 */
    r->d[0] = set_word(r->d[0], 0x1Du);                                /* 0x036A96 move.w #$1d, d0 */
    push_long(m, r, 0x036AA0u);                                        /* 0x036A9A jsr $2a96a.l */
    return leave(r, 0x02A96Au);
L_036AA0:
    return leave(r, 0x0367D6u);                                        /* 0x036AA0 bra.w $367d6 */
L_036AA4:
    if ((uint16_t)r->d[2] >= 0x80u) return leave(r, 0x03697Au);        /* 0x036AA4 cmpi.w #$80, d2; 0x036AA8 bcc.w $3697a */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[2] + 1u);          /* 0x036AAC move.b $1(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] & 3u);       /* 0x036AB0 andi.b #$3, d0 */
    if ((uint8_t)r->d[0] != 0u) return leave(r, 0x0367D6u);            /* 0x036AB4 bne.w $367d6 */
    r->d[0] = 0x22u;                                                   /* 0x036AB8 moveq #$22, d0 */
    r->d[0] = r->d[0] | 0x60000u;                                      /* 0x036ABA ori.l #$60000, d0 */
    r->d[1] = 0x900030u;                                               /* 0x036AC0 move.l #$900030, d1 */
    r->d[4] = 0x740048u;                                               /* 0x036AC6 move.l #$740048, d4 */
    push_long(m, r, 0x036AD2u);                                        /* 0x036ACC jsr $2aab8.l */
    return leave(r, 0x02AAB8u);
L_036AD2:
    return leave(r, 0x0367D6u);                                        /* 0x036AD2 bra.w $367d6 */
}
