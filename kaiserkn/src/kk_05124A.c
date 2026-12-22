/* DATA 0x0512DC-0x0512E5: string printed by the jsr $22b2 before it (0x0022B2 reads it at its return address) */
/* ROM 0x05124A: unused effect of the fight (nothing refers to it): a damage number near x = D2.h that stays 20 frames, then its text is cleared */
#include "kk_auto.h"

/* ROM 0x0022B2: print the string that follows the call (letters in the low byte, colors in the high byte of D6), from right to left before A0 */
static int sKk_0022B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, r->a[7]);                                    /* 0x0022B2 movea.l (a7), a1 */
    for (;;) {
        r->d[6] = (r->d[6] & 0xFFFFFF00u) | rd8(m, a1);                /* 0x0022B4 move.b (a1)+, d6 */
        a1 += 1u;
        if ((uint8_t)r->d[6] == 0u) break;                             /* 0x0022B6 beq.b $22bc */
        r->a[0] -= 2u;                                                 /* 0x0022B8 move.w d6, -(a0) */
        wr16(m, r->a[0], (uint16_t)r->d[6]);
    }
    r->a[1] = r->d[6];                                                 /* 0x0022BC exg.l d6, a1 */
    a1 = (a1 + 1u) & ~1u;                                              /* 0x0022BE addq.l #$1, d6 ; 0x0022C0 bclr.b #$0, d6 */
    wr32(m, r->a[7], a1);                                              /* 0x0022C4 move.l d6, (a7) */
    r->d[6] = r->a[1]; r->a[1] = a1;                                   /* 0x0022C6 exg.l d6, a1 */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x0022C8 rts */
    return 0;
}

int Kk_05124A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x0005124Au: goto L_05124A;
    case 0x00051292u: goto L_051292;
    case 0x000512C0u: goto L_0512C0;
    case 0x000512C8u: goto L_0512C8;
    default: return -1;
    }

L_05124A:
    push_long(m, r, 0x0005124Eu);                                      /* 0x05124A jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x003Fu)); /* 0x05124E andi.w #$3f, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                    /* 0x051252 move.w d0, d1 */
    push_long(m, r, 0x00051258u);                                      /* 0x051254 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x003Fu)); /* 0x051258 andi.w #$3f, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));   /* 0x05125C neg.w d0 */
    r->d[2] = (r->d[2] >> 16) | (r->d[2] << 16);                       /* 0x05125E swap d2 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[2])); /* 0x051260 add.w d2, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[2])); /* 0x051262 add.w d2, d1 */
    r->d[2] = (r->d[2] >> 16) | (r->d[2] << 16);                       /* 0x051264 swap d2 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                       /* 0x051266 swap d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                    /* 0x051268 move.w d0, d1 */
    r->d[0] = 0u;                                                      /* 0x05126A moveq #$0, d0 */
    r->d[1] = r->d[2];                                                 /* 0x05126C move.l d2, d1 */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                       /* 0x05126E swap d1 */
    push_long(m, r, r->d[6]);                                          /* 0x051270 movem.l d0-d1/d6, -(a7) */
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    r->a[0] = 0x0061C3BEu;                                             /* 0x051274 lea.l $61c3be.l, a0 */
    r->d[6] = set_word(r->d[6], 0x8900u);                              /* 0x05127A move.w #$8900, d6 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);                    /* 0x05127E move.w d1, d0 */
    push_long(m, r, 0x00051284u);                                      /* 0x051280 jsr $2370.w */
    if (Kk_002370(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x051284 movem.l (a7)+, d0-d1/d6 */
    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[6] = rd32(m, r->a[7]); r->a[7] += 4u;
    push_long(m, r, r->d[1]);                                          /* 0x051288 movem.l d0-d1, -(a7) */
    push_long(m, r, r->d[0]);
    push_long(m, r, 0x00051292u);                                      /* 0x05128C jsr $4d7d6.l */
    r->pc = 0x0004D7D6u;
    return 0;
L_051292:
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x051292 movem.l (a7)+, d0-d1 */
    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);                    /* 0x051296 move.w d1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0030u)); /* 0x051298 subi.w #$30, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x616Au))); /* 0x05129C sub.w $616a(a5), d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                       /* 0x0512A0 swap d0 */
    r->d[0] = set_word(r->d[0], 0x0060u);                              /* 0x0512A2 move.w #$60, d0 */
    r->d[1] = 0u;                                                      /* 0x0512A6 moveq #$0, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x616Eu))); /* 0x0512A8 sub.w $616e(a5), d1 */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                       /* 0x0512AC swap d1 */
    r->d[1] = set_word(r->d[1], 0x0001u);                              /* 0x0512AE move.w #$1, d1 */
    r->d[4] = 0x3Eu;                                                   /* 0x0512B2 moveq #$3e, d4 */
    r->d[3] = 0x13u;                                                   /* 0x0512B4 moveq #$13, d3 */
L_0512B6:
    push_long(m, r, r->d[1]);                                          /* 0x0512B6 movem.l d0-d1, -(a7) */
    push_long(m, r, r->d[0]);
    push_long(m, r, 0x000512C0u);                                      /* 0x0512BA jsr $3d630.l */
    r->pc = 0x0003D630u;
    return 0;
L_0512C0:
    push_word(m, r, 0x0001u);                                          /* 0x0512C0 move.w #$1, -(a7) */
    push_long(m, r, 0x000512C8u);                                      /* 0x0512C4 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0512C8:
    r->a[7] += 2u;                                                     /* 0x0512C8 addq.l #$2, a7 */
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x0512CA movem.l (a7)+, d0-d1 */
    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - 1u));             /* 0x0512CE dbra d3, $512b6 */
    if ((uint16_t)r->d[3] != 0xFFFFu) goto L_0512B6;
    r->a[0] = 0x0061C3BEu;                                             /* 0x0512D2 lea.l $61c3be.l, a0 */
    push_long(m, r, 0x000512DCu);                                      /* 0x0512D8 jsr $22b2.w */
    if (sKk_0022B2(m, r) < 0) return -1;
    { r->pc = 0x000510A2u; return 0; }                                 /* 0x0512E6 bra.w $510a2 */
}
