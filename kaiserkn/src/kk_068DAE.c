/* ROM 0x068DAE: task segment: pick random offset D5, draw two sprite animations (0x0A007F, 0x030078) via 0x05FB8A with offset at A5+0x677E/0x6782, yield 1 frame, loop via Kk_068E3C, then exit via 0x000CFE. */
#include "kk_auto.h"

/* 0x001FF4: call Kk_001FFA twice to produce a 32-bit random value in D0. */
static int sKk_001FF4(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00001FF8u);                                  /* 0x001FF4 jsr $1ffa(pc) */
    if (Kk_001FFA(m, r) < 0)
        return -1;
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x001FF8 swap d0 */
    return Kk_001FFA(m, r);                                        /* 0x001FFA..0x00200C */
}

int Kk_068DAE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x068DAEu: goto L_068DAE;
    case 0x068E2Eu: goto L_068E2E;
    default: return -1;
    }

L_068DAE:
    r->d[7] = 0x000A007Fu;                                         /* 0x068DAE move.l #$a007f, d7 */
    r->d[6] = 0x00030078u;                                         /* 0x068DB4 move.l #$30078, d6 */
    push_long(m, r, r->d[7]);                                      /* 0x068DBA movem.l d7, -(a7) */
    push_long(m, r, r->d[6]);                                      /* 0x068DBE movem.l d6, -(a7) */
    do {
        push_long(m, r, 0x00068DC8u);                              /* 0x068DC2 jsr $1ff4.l */
        if (sKk_001FF4(m, r) < 0)
            return -1;
    } while (r->d[0] == 0u);                                       /* 0x068DC8 beq.b $68dc2 */
    r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 3u) << 3));  /* 0x068DCA..0x068DCE */
    push_long(m, r, r->d[0]);                                      /* 0x068DD0 movem.l d0, -(a7) */
    push_long(m, r, 0x00068DDAu);                                  /* 0x068DD4 jsr $1ff4.l */
    if (sKk_001FF4(m, r) < 0)
        return -1;
    r->d[5] = rd32(m, r->a[7]);                                    /* 0x068DDA movem.l (a7)+, d5 */
    r->a[7] += 4u;
    if ((r->d[0] & 1u) != 0u)                                      /* 0x068DDE..0x068DE2 */
        r->d[5] = (uint32_t)(-(int32_t)r->d[5]);                   /* 0x068DE4 neg.l d5 */
    r->d[7] = rd32(m, r->a[7]);                                    /* 0x068DE6 movem.l (a7)+, d7 */
    r->a[7] += 4u;
    r->d[6] = rd32(m, r->a[7]);                                    /* 0x068DEA movem.l (a7)+, d6 */
    r->a[7] += 4u;
    r->d[4] = 0x0000FFFFu;                                         /* 0x068DEE move.l #$ffff, d4 */

L_068DF4:
    push_long(m, r, r->d[5]);                                      /* 0x068DF4 movem.l d4-d5, -(a7) */
    push_long(m, r, r->d[4]);
    wr16(m, a5 + 0x677Eu, (uint16_t)r->d[5]);                      /* 0x068DF8 move.w d5, $677e(a5) */
    wr16(m, a5 + 0x6782u, (uint16_t)r->d[5]);                      /* 0x068DFC move.w d5, $6782(a5) */
    r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);                   /* 0x068E00 swap d4 */
    r->d[0] = r->d[7];                                             /* 0x068E02 move.l d7, d0 */
    r->d[1] = set_word(r->d[1], 8u);                               /* 0x068E04 move.w #$8, d1 */
    push_long(m, r, 0x00068E0Eu);                                  /* 0x068E08 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0)
        return -1;
    r->d[0] = r->d[6];                                             /* 0x068E0E move.l d6, d0 */
    push_long(m, r, 0x00068E16u);                                  /* 0x068E10 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0)
        return -1;
    r->d[4] = rd32(m, r->a[7]);                                    /* 0x068E16 movem.l (a7)+, d4-d5 */
    r->d[5] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    wr16(m, a5 + 0x677Eu, 0u);                                     /* 0x068E1A move.w #$0, $677e(a5) */
    wr16(m, a5 + 0x6782u, 0u);                                     /* 0x068E20 move.w #$0, $6782(a5) */
    push_word(m, r, 1u);                                           /* 0x068E26 move.w #$1, -(a7) */
    push_long(m, r, 0x00068E2Eu);                                  /* 0x068E2A jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_068E2E:
    r->a[7] += 2u;                                                 /* 0x068E2E addq.l #$2, a7 */
    push_long(m, r, 0x00068E34u);                                  /* 0x068E30 jsr $68e3c(pc) */
    if (Kk_068E3C(m, r) < 0)
        return -1;
    if (r->d[4] != 0u)                                             /* 0x068E34 bne.w $68df4 */
        goto L_068DF4;
    push_long(m, r, 0x00068E3Cu);                                  /* 0x068E38 jsr $cfe.w */
    r->a[6] = rd32(m, 0x0040E162u);                                /* 0x000CFE movea.l $40e162.l, a6 */
    wr16(m, r->a[6] - 2u, 0u);                                     /* 0x000D04 clr.w -$2(a6) */
    r->pc = 0x000A92u;                                             /* 0x000D08 bra.w $a92 */
    return 0;
}
