/* ROM 0x034E16: AI handlers 0x034E16-0x034ED1 (targets of the weight table 0x03493E), ending in 0x0337C8, 0x034CBC, 0x034CF0 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_034E16(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x034E2Au: goto L_034E2A;   /* other entry of this span */
    case 0x034E5Au: goto L_034E5A;   /* other entry of this span */
    case 0x034E76u: goto L_034E76;   /* other entry of this span */
    case 0x034E9Cu: goto L_034E9C;   /* other entry of this span */
    case 0x034EB8u: goto L_034EB8;   /* other entry of this span */
    case 0x034E22u: goto L_034E22;
    case 0x034E36u: goto L_034E36;
    case 0x034E56u: goto L_034E56;
    case 0x034E66u: goto L_034E66;
    case 0x034E82u: goto L_034E82;
    case 0x034E90u: goto L_034E90;
    case 0x034EA2u: goto L_034EA2;
    case 0x034EACu: goto L_034EAC;
    case 0x034EBEu: goto L_034EBE;
    case 0x034ECCu: goto L_034ECC;
    default: goto L_034E16;
    }

L_034E16:
    wr16(m, r->a[2] + 0x134u, 0x3Cu);                                  /* 0x034E16 move.w #$3c, $134(a2) */
    push_long(m, r, 0x034E22u);                                        /* 0x034E1C jsr $34eb8.l */
    return leave(r, 0x034EB8u);
L_034E22:
    if ((r->sr & 4u) != 0u) return leave(r, 0x034CF0u);                /* 0x034E22 beq.w $34cf0 */
    return leave(r, 0x0337C8u);                                        /* 0x034E26 bra.w $337c8 */
L_034E2A:
    wr16(m, r->a[2] + 0x134u, 0x41u);                                  /* 0x034E2A move.w #$41, $134(a2) */
    push_long(m, r, 0x034E36u);                                        /* 0x034E30 jsr $34e9c.l */
    return leave(r, 0x034E9Cu);
L_034E36:
    if ((r->sr & 4u) != 0u) return leave(r, 0x034CF0u);                /* 0x034E36 beq.w $34cf0 */
    if ((uint16_t)r->d[2] > 0x55u) return leave(r, 0x0337C8u);         /* 0x034E3A cmpi.w #$55, d2; 0x034E3E bhi.w $337c8 */
    push_long(m, r, 0x034E48u);                                        /* 0x034E42 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0337C8u);           /* 0x034E48 beq.w $337c8 */
    r->d[0] = set_word(r->d[0], 0x37u);                                /* 0x034E4C move.w #$37, d0 */
    push_long(m, r, 0x034E56u);                                        /* 0x034E50 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_034E56:
    return leave(r, 0x0337C8u);                                        /* 0x034E56 bra.w $337c8 */
L_034E5A:
    wr16(m, r->a[2] + 0x134u, 0x41u);                                  /* 0x034E5A move.w #$41, $134(a2) */
    push_long(m, r, 0x034E66u);                                        /* 0x034E60 jsr $34eb8.l */
    return leave(r, 0x034EB8u);
L_034E66:
    if ((r->sr & 4u) != 0u) return leave(r, 0x034CF0u);                /* 0x034E66 beq.w $34cf0 */
    if ((uint16_t)r->d[2] < 0x70u) return leave(r, 0x034CBCu);         /* 0x034E6A cmpi.w #$70, d2; 0x034E6E bcs.w $34cbc */
    return leave(r, 0x0337C8u);                                        /* 0x034E72 bra.w $337c8 */
L_034E76:
    wr16(m, r->a[2] + 0x134u, 0x41u);                                  /* 0x034E76 move.w #$41, $134(a2) */
    push_long(m, r, 0x034E82u);                                        /* 0x034E7C jsr $34eb8.l */
    return leave(r, 0x034EB8u);
L_034E82:
    if ((r->sr & 4u) != 0u) return leave(r, 0x034CF0u);                /* 0x034E82 beq.w $34cf0 */
    r->d[0] = set_word(r->d[0], 0x1Fu);                                /* 0x034E86 move.w #$1f, d0 */
    push_long(m, r, 0x034E90u);                                        /* 0x034E8A jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_034E90:
    if ((uint16_t)r->d[2] > 0x70u) return leave(r, 0x0337C8u);         /* 0x034E90 cmpi.w #$70, d2; 0x034E94 bhi.w $337c8 */
    return leave(r, 0x034CBCu);                                        /* 0x034E98 bra.w $34cbc */
L_034E9C:
    push_long(m, r, 0x034EA2u);                                        /* 0x034E9C jsr $34ed2.l */
    return leave(r, 0x034ED2u);
L_034EA2:
    if ((r->sr & 4u) != 0u) goto L_034ED0;                             /* 0x034EA2 beq.w $34ed0 */
    push_long(m, r, 0x034EACu);                                        /* 0x034EA6 jsr $34bea.l */
    return leave(r, 0x034BEAu);
L_034EAC:
    if ((r->sr & 4u) != 0u) return leave(r, 0x0337C8u);                /* 0x034EAC beq.w $337c8 */
    r->d[1] = set_word(r->d[1], 0xFFFFu);                              /* 0x034EB0 move.w #$ffff, d1 */
    goto L_034EC2;                                                     /* 0x034EB4 bra.w $34ec2 */
L_034EB8:
    push_long(m, r, 0x034EBEu);                                        /* 0x034EB8 jsr $34ed2.l */
    return leave(r, 0x034ED2u);
L_034EBE:
    if ((r->sr & 4u) != 0u) goto L_034ED0;                             /* 0x034EBE beq.w $34ed0 */
L_034EC2:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x134u));            /* 0x034EC2 move.w $134(a2), d0 */
    push_long(m, r, 0x034ECCu);                                        /* 0x034EC6 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_034ECC:
    r->d[1] = set_word(r->d[1], 0xFFFFu);                              /* 0x034ECC move.w #$ffff, d1 */
    r->sr = (uint16_t)((r->sr & 0xFFF0u) | 8u);                         /* its flags: a beq after the rts reads them */
L_034ED0:
    return rts(m, r);                                                  /* 0x034ED0 rts */
}
