/* ROM 0x04D966: stage object (stage lists 0x083CDC, 0x083E0E): colour cycle of a palette. 0x04D966 copies the $4(a6)+1 colours at (a6) to $6(a2); 0x04D9A0 adds the next (frames, colour step) of the list $8(a6) to all of them and hands them to 0x002CC2 */
#include "kk_auto.h"

/* go on at another ROM address (branch out of this piece, or a jsr whose return address is already pushed) */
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

int Kk_04D966(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x04D9A0u: goto L_04D9A0;
    default: goto L_04D966;
    }
L_04D966:
    wr32(m, r->a[2] - 0xCu, 0x0004D9A0u);                               /* 0x04D966 move.l #$4d9a0, -$c(a2) */
    r->a[6] = rd32(m, r->a[2] - 8u);                                    /* 0x04D96E movea.l -$8(a2), a6 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] + 4u));                 /* 0x04D972 move.w $4(a6), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 1u));              /* 0x04D976 addq.w #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));         /* 0x04D978 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));         /* 0x04D97A add.w d0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 6u));              /* 0x04D97C addq.w #$6, d0 */
    wr16(m, r->a[2] - 4u, (uint16_t)r->d[0]);                           /* 0x04D97E move.w d0, -$4(a2) */
    r->a[0] = rd32(m, r->a[6]);                                         /* 0x04D982 movea.l (a6), a0 */
    r->a[1] = r->a[2] + 6u;                                             /* 0x04D984 lea.l $6(a2), a1 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] + 4u));                 /* 0x04D988 move.w $4(a6), d0 */
L_04D98C:
    wr32(m, r->a[1], rd32(m, r->a[0]));                                 /* 0x04D98C move.l (a0)+, (a1)+ */
    r->a[0] += 4u;
    r->a[1] += 4u;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));              /* 0x04D98E dbra d0, $4d98c */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_04D98C;
    r->a[0] = r->a[6] + 8u;                                             /* 0x04D992 lea.l $8(a6), a0 */
    wr32(m, r->a[2] + 2u, r->a[0]);                                     /* 0x04D996 move.l a0, $2(a2) */
    wr16(m, r->a[2], 1u);                                               /* 0x04D99A move.w #$1, (a2) */
L_04D99E:
    return rts(m, r);                                                   /* 0x04D99E rts */
L_04D9A0:
    if (rd8(m, r->a[5] + 0x5796u) != 0u) goto L_04D99E;                 /* 0x04D9A0 tst.b $5796(a5) ; 0x04D9A4 bne.b $4d99e */
    if ((rd8(m, r->a[5] + 0x13A9u) & 1u) != 0u) goto L_04D99E;          /* 0x04D9A6 btst.b #$0, $13a9(a5) ; 0x04D9AC bne.b $4d99e */
    r->a[6] = rd32(m, r->a[2] - 8u);                                    /* 0x04D9AE movea.l -$8(a2), a6 */
    r->d[0] = rd8(m, r->a[5] + 0x5EA1u);                                /* 0x04D9B2 moveq #$0, d0 ; 0x04D9B4 move.b $5ea1(a5), d0 */
    if ((rd8(m, r->a[6] + 7u) & (1u << (r->d[0] & 7u))) == 0u) goto L_04D99E;/* 0x04D9B8 btst.b d0, $7(a6) ; 0x04D9BC beq.b $4d99e */
    wr16(m, r->a[2], (uint16_t)(rd16(m, r->a[2]) - 1u));                /* 0x04D9BE subq.w #$1, (a2) */
    if (rd16(m, r->a[2]) != 0u) goto L_04D99E;                          /* 0x04D9C0 bne.b $4d99e */
    r->a[0] = rd32(m, r->a[2] + 2u);                                    /* 0x04D9C2 movea.l $2(a2), a0 */
    wr16(m, r->a[2], rd16(m, r->a[0]));                                 /* 0x04D9C6 move.w (a0)+, (a2) */
    r->a[0] += 2u;
    if (rd16(m, r->a[2]) != 0u) goto L_04D9D0;                          /* 0x04D9C8 bne.b $4d9d0 */
    r->a[0] = r->a[6] + 8u;                                             /* 0x04D9CA lea.l $8(a6), a0 */
    wr16(m, r->a[2], rd16(m, r->a[0]));                                 /* 0x04D9CE move.w (a0)+, (a2) */
    r->a[0] += 2u;
L_04D9D0:
    r->d[1] = rd32(m, r->a[0]);                                         /* 0x04D9D0 move.l (a0)+, d1 */
    r->a[0] += 4u;
    wr32(m, r->a[2] + 2u, r->a[0]);                                     /* 0x04D9D2 move.l a0, $2(a2) */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (r->d[1] & 0xFFu);              /* 0x04D9D6 move.b d1, d2 */
    r->d[1] >>= 8;                                                      /* 0x04D9D8 lsr.l #$8, d1 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (r->d[1] & 0xFFu);              /* 0x04D9DA move.b d1, d3 */
    r->d[1] = set_word(r->d[1], (uint16_t)((r->d[1] & 0xFFFFu) >> 8));  /* 0x04D9DC lsr.w #$8, d1 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (r->d[1] & 0xFFu);              /* 0x04D9DE move.b d1, d4 */
    r->a[1] = r->a[2] + 6u;                                             /* 0x04D9E0 lea.l $6(a2), a1 */
    r->a[3] = rd32(m, r->a[6]);                                         /* 0x04D9E4 movea.l (a6), a3 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] + 4u));                 /* 0x04D9E6 move.w $4(a6), d0 */
L_04D9EA:
    wr8(m, r->a[1] + 3u, (uint8_t)(rd8(m, r->a[1] + 3u) + r->d[2]));    /* 0x04D9EA add.b d2, $3(a1) */
    wr8(m, r->a[1] + 2u, (uint8_t)(rd8(m, r->a[1] + 2u) + r->d[3]));    /* 0x04D9EE add.b d3, $2(a1) */
    wr8(m, r->a[1] + 1u, (uint8_t)(rd8(m, r->a[1] + 1u) + r->d[4]));    /* 0x04D9F2 add.b d4, $1(a1) */
    r->a[1] += 4u;                                                      /* 0x04D9F6 addq.l #$4, a1 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));              /* 0x04D9F8 dbra d0, $4d9ea */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_04D9EA;
    r->d[0] = rd16(m, r->a[6] + 4u);                                    /* 0x04D9FC moveq #$0, d0 ; 0x04D9FE move.w $4(a6), d0 */
    r->a[0] = r->a[2] + 6u;                                             /* 0x04DA02 lea.l $6(a2), a0 */
    r->a[1] = rd32(m, r->a[6]);                                         /* 0x04DA06 movea.l (a6), a1 */
    return leave(r, 0x00002CC2u);                                       /* 0x04DA08 jmp $2cc2.w */
}
