/* ROM 0x043FA4: mirror-fill a sprite tile row: for each of D7 rows, compute a
 * signed offset D1 = D4 - D3 (clamped to [-1, D5]), then fill D6 cells between
 * D3 and D6-1 with a tile index from the table at A3 and a flag byte at +0x388. */
#include "kk_auto.h"

/* 68020 divs.w: quotient in the low word, remainder in the high word; returns 1 (register kept) on overflow. */
static int divs_w(uint32_t *d, uint16_t by)
{
    int64_t n = (int32_t)*d, q = n / (int16_t)by;
    if (q < -32768 || q > 32767) return 1;
    *d = ((uint32_t)(n % (int16_t)by) << 16) | (uint16_t)q;
    return 0;
}


int Kk_043FA4(const f3mem_t *m, f3regs_t *r)
{
    int ovf;

L_043FA4:
    if ((int16_t)r->d[1] <= (int16_t)r->d[4]) goto L_043FB0;            /* 0x043FA4 cmp.w d4,d1; 0x043FA6 ble $43fb0 */
    r->d[1] = set_word(r->d[1], 0x00E0u);                               /* 0x043FA8 move.w #$e0,d1 */
    goto L_043FC8;                                                      /* 0x043FAC bra $43fc8 */
L_043FB0:
    r->d[1] = 0xFFFFFFFFu;                                              /* 0x043FB0 moveq #$ff,d1 */
    goto L_043FC8;                                                      /* 0x043FB2 bra $43fc8 */
L_043FB6:
    goto L_04402A;                                                      /* 0x043FB6 bra $4402a */
L_043FBA:
    r->d[1] = rd32(m, r->a[4]); r->a[4] += 4u;                          /* 0x043FBA move.l (a4)+,d1 */
    r->d[1] = r->d[1] - r->a[1];                                        /* 0x043FBC sub.l a1,d1 */
    ovf = divs_w(&r->d[1], rd16(m, r->a[4])); r->a[4] += 2u;            /* 0x043FBE divs.w (a4)+,d1 */
    if (ovf != 0) goto L_043FB6;                                        /* 0x043FC0 bvs $43fb6 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[4])); /* 0x043FC2 add.w d4,d1 */
    if ((uint16_t)r->d[1] >= (uint16_t)r->d[5]) goto L_043FA4;          /* 0x043FC4 cmp.w d5,d1; 0x043FC6 bcc $43fa4 */
L_043FC8:
    if ((uint16_t)r->d[1] == (uint16_t)r->d[3]) goto L_04401E;          /* 0x043FC8 cmp.w d3,d1; 0x043FCA beq $4401e */
    if ((int16_t)r->d[1] < (int16_t)r->d[3]) goto L_043FF6;             /* 0x043FCC blt $43ff6 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4])); r->a[4] += 2u;       /* 0x043FCE move.w (a4)+,d2 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[6]);                     /* 0x043FD0 move.w d6,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - (uint16_t)r->d[3])); /* 0x043FD2 sub.w d3,d0 */
    r->a[0] = r->a[2] + (uint32_t)(int32_t)(int16_t)r->d[3] * 2u;       /* 0x043FD4 lea $0(a2,d3.w*2),a0 */
L_043FD8:
    wr8(m, r->a[0] + 0x388u, (uint8_t)r->d[2]);                         /* 0x043FD8 move.b d2,$388(a0) */
    wr16(m, r->a[0] + 0x1C4u, rd16(m, r->a[3] + (uint32_t)(int32_t)(int16_t)r->d[2] * 2u)); /* 0x043FDC move.w $0(a3,d2.w*2),$1c4(a0) */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                 /* 0x043FE2 move.w d0,(a0)+ */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0001u)); /* 0x043FE4 subq.w #1,d0 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x0001u)); /* 0x043FE6 addq.w #1,d3 */
    if ((uint16_t)r->d[3] != (uint16_t)r->d[1]) goto L_043FD8;          /* 0x043FE8 cmp.w d1,d3; 0x043FEA bne $43fd8 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] - 0x0001u)); /* 0x043FEC subq.w #1,d6 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));              /* 0x043FEE dbra d7,$43fba */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_043FBA;                    /* dbra taken */
    goto L_04402A;                                                      /* 0x043FF2 bra $4402a */
L_043FF6:
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4])); r->a[4] += 2u;       /* 0x043FF6 move.w (a4)+,d2 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[6]);                     /* 0x043FF8 move.w d6,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - (uint16_t)r->d[3])); /* 0x043FFA sub.w d3,d0 */
    r->a[0] = r->a[2] + 0x2u + (uint32_t)(int32_t)(int16_t)r->d[3] * 2u; /* 0x043FFC lea $2(a2,d3.w*2),a0 */
L_044000:
    { uint16_t v = (uint16_t)r->d[0];  r->a[0] -= 2u; wr16(m, r->a[0], v); } /* 0x044000 move.w d0,-(a0) */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0001u)); /* 0x044002 addq.w #1,d0 */
    wr8(m, r->a[0] + 0x388u, (uint8_t)r->d[2]);                         /* 0x044004 move.b d2,$388(a0) */
    wr16(m, r->a[0] + 0x1C4u, rd16(m, r->a[3] + (uint32_t)(int32_t)(int16_t)r->d[2] * 2u)); /* 0x044008 move.w $0(a3,d2.w*2),$1c4(a0) */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] - 0x0001u)); /* 0x04400E subq.w #1,d3 */
    if ((uint16_t)r->d[3] != (uint16_t)r->d[1]) goto L_044000;          /* 0x044010 cmp.w d1,d3; 0x044012 bne $44000 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] - 0x0001u)); /* 0x044014 subq.w #1,d6 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));              /* 0x044016 dbra d7,$43fba */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_043FBA;                    /* dbra taken */
    goto L_04402A;                                                      /* 0x04401A bra $4402a */
L_04401E:
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] - 0x0001u)); /* 0x04401E subq.w #1,d6 */
    r->a[4] += 2u;                                                      /* 0x044020 addq.l #2,a4 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));              /* 0x044022 dbra d7,$43fba */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_043FBA;                    /* dbra taken */
    goto L_04402A;                                                      /* 0x044026 bra $4402a */
L_04402A:
    r->a[7] += 4u; return 0;                                            /* 0x04402A rts */
}
