/* ROM 0x036A18: AI branch on A3+0x1A: if non-zero and D2.w < 0x80 with (A2+1 & 3) != 0 exit to 0x0367D6, else yield via 0x02AAB8/0x02A902 -> 0x000A86. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_036A18(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x036A38u: goto L_036A38;
    case 0x036A58u: goto L_036A58;
    case 0x036A62u: goto L_036A62;
    case 0x036AD2u: goto L_036AD2;
    default: goto L_036A18;
    }

L_036A18:
    if (rd16(m, r->a[3] + 0x1Au) != 0u) goto L_036AA4;                 /* 0x036A18 tst.w $1a(a3); 0x036A1C bne.w $36aa4 */
    push_long(m, r, 0x036A24u);                                        /* 0x036A20 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x036A24 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_036A18;                        /* 0x036A28 beq.b $36a18 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 4));   /* 0x036A2A lsl.w #$4, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x036A2C swap d0 */
    r->d[0] = set_word(r->d[0], 0x3Eu);                                /* 0x036A2E move.w #$3e, d0 */
    push_long(m, r, 0x036A38u);                                        /* 0x036A32 jsr $2ac2e.l */
    return leave(r, 0x02AC2Eu);
L_036A38:
    if ((r->sr & 4u) != 0u) return leave(r, 0x0367D6u);                /* 0x036A38 beq.w $367d6 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;                         /* 0x036A3C move.b #$fb, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) {                       /* 0x036A40 btst.b #$0, $c(a2); 0x036A46 beq.b $36a4c */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xF7u;                     /* 0x036A48 move.b #$f7, d0 */
    }
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x036A4C swap d0 */
    r->d[0] = set_word(r->d[0], 0x17u);                                /* 0x036A4E move.w #$17, d0 */
    push_long(m, r, 0x036A58u);                                        /* 0x036A52 jsr $2a902.l */
    return leave(r, 0x02A902u);
L_036A58:
    r->d[0] = set_word(r->d[0], 6u);                                   /* 0x036A58 move.w #$6, d0 */
    push_long(m, r, 0x036A62u);                                        /* 0x036A5C jsr $2aa3c.l */
    return leave(r, 0x02AA3Cu);
L_036A62:
    return leave(r, 0x0367D6u);                                        /* 0x036A62 bra.w $367d6 */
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
