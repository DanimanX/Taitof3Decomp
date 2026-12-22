/* ROM 0x037E76: AI attack check; exit to 0x037D20 if A3+0x1A!=0, else set A2+0x67=0xFB, load D0=0x00050022/D1=0x00900030/D4=0x00740048, and call 0x02AAB8 (which saves args, stores 5 to A2+0x58, sets D1=7, and yields at 0x000A86). */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

/* 0x02A8A2 up to its jsr $A86.w: give the frame back to the scheduler */
static int yield_02A8A2(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x02A8AAu);                                    /* 0x02A8A6 jsr $a86.w */
    return leave(r, 0x000A86u);
}

/* ROM 0x02AA22 up to its first yield: action D0.w to A2+0x58, 8-frame counter in D1. */
static int s_02AA22(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[2] + 0x58u, (uint16_t)r->d[0]);                       /* 0x02AA22 move.w d0, $58(a2) */
    r->d[1] = 7u;                                                      /* 0x02AA26 moveq #$8, d1; 0x02AA28 subq.w #$1, d1 */
    push_long(m, r, 0x02AA32u);                                        /* 0x02AA2E jsr $2a8a2(pc) */
    return yield_02A8A2(m, r);
}

/* ROM 0x02AAB8 up to its first yield: save D0.w/D1/D4 and start the action in D0's high word. */
static int s_02AAB8(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, (uint16_t)r->d[0]);                                /* 0x02AAB8 move.w d0, -(a7) */
    push_long(m, r, r->d[1]);                                          /* 0x02AABA move.l d1, -(a7) */
    push_long(m, r, r->d[4]);                                          /* 0x02AABC move.l d4, -(a7) */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x02AABE swap d0 */
    push_long(m, r, 0x02AAC4u);                                        /* 0x02AAC0 jsr $2aa22(pc) */
    return s_02AA22(m, r);
}

int Kk_037E76(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x037EC8u: goto L_037EC8;   /* other entry of this span */
    case 0x037E9Eu: goto L_037E9E;
    case 0x037EC4u: goto L_037EC4;
    case 0x037EF6u: goto L_037EF6;
    default: goto L_037E76;
    }

L_037E76:
    if (rd16(m, r->a[3] + 0x1Au) != 0u) return leave(r, 0x037D20u);    /* 0x037E76 tst.w $1a(a3); 0x037E7A bne.w $37d20 */
    wr8(m, r->a[2] + 0x67u, 0xFBu);                                    /* 0x037E7E move.b #$fb, $67(a2) */
    r->d[0] = 0x22u;                                                   /* 0x037E84 moveq #$22, d0 */
    r->d[0] = r->d[0] | 0x50000u;                                      /* 0x037E86 ori.l #$50000, d0 */
    r->d[1] = 0x900030u;                                               /* 0x037E8C move.l #$900030, d1 */
    r->d[4] = 0x740048u;                                               /* 0x037E92 move.l #$740048, d4 */
    push_long(m, r, 0x037E9Eu);                                        /* 0x037E98 jsr $2aab8.l */
    return s_02AAB8(m, r);
L_037E9E:
    if ((r->sr & 4u) != 0u) return leave(r, 0x037B98u);                /* 0x037E9E beq.w $37b98 */
    if ((int32_t)r->d[6] < 0) return leave(r, 0x037B98u);              /* 0x037EA2 tst.l d6; 0x037EA4 bmi.w $37b98 */
    push_long(m, r, 0x037EAEu);                                        /* 0x037EA8 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x037B98u);           /* 0x037EAE beq.w $37b98 */
    push_long(m, r, 0x037EB6u);                                        /* 0x037EB2 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x037EB6 andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x1Cu));          /* 0x037EBA addi.w #$1c, d0 */
    push_long(m, r, 0x037EC4u);                                        /* 0x037EBE jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_037EC4:
    return leave(r, 0x037B98u);                                        /* 0x037EC4 bra.w $37b98 */
L_037EC8:
    if ((uint16_t)r->d[2] >= 0x80u) return leave(r, 0x037D20u);        /* 0x037EC8 cmpi.w #$80, d2; 0x037ECC bcc.w $37d20 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[2] + 1u);          /* 0x037ED0 move.b $1(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] & 3u);       /* 0x037ED4 andi.b #$3, d0 */
    if ((uint8_t)r->d[0] != 0u) return leave(r, 0x037B98u);            /* 0x037ED8 bne.w $37b98 */
    r->d[0] = 0x22u;                                                   /* 0x037EDC moveq #$22, d0 */
    r->d[0] = r->d[0] | 0x60000u;                                      /* 0x037EDE ori.l #$60000, d0 */
    r->d[1] = 0x900030u;                                               /* 0x037EE4 move.l #$900030, d1 */
    r->d[4] = 0x740048u;                                               /* 0x037EEA move.l #$740048, d4 */
    push_long(m, r, 0x037EF6u);                                        /* 0x037EF0 jsr $2aab8.l */
    return s_02AAB8(m, r);
L_037EF6:
    return leave(r, 0x037B98u);                                        /* 0x037EF6 bra.w $37b98 */
}
