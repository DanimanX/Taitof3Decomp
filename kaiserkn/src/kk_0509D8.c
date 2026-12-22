/* ROM 0x0509D8: entry of a new pair of fighters: 0x04CCD6, wakes the tasks 0x4E, 0x53, 0x54, 0xC, 0xD, 0x52, 0x57, 0x5A, 0x28 and 0x29 and draws the text layer */
#include "kk_auto.h"

int Kk_0509D8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x000509D8u: goto L_0509D8;
    case 0x000509DEu: goto L_0509DE;
    case 0x000509E6u: goto L_0509E6;
    case 0x00050A16u: goto L_050A16;
    case 0x00050A66u: goto L_050A66;
    case 0x00050A74u: goto L_050A74;
    default: return -1;
    }

L_0509D8:
    push_long(m, r, 0x000509DEu);                                      /* 0x0509D8 jsr $4ccd6.l */
    r->pc = 0x0004CCD6u;
    return 0;
L_0509DE:
    push_word(m, r, 0x0001u);                                          /* 0x0509DE move.w #$1, -(a7) */
    push_long(m, r, 0x000509E6u);                                      /* 0x0509E2 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0509E6:
    r->a[7] += 2u;                                                     /* 0x0509E6 addq.l #$2, a7 */
    wr32(m, a5 + 0x615Au, 0x10000000u);                                /* 0x0509E8 move.l #$10000000, $615a(a5) */
    push_word(m, r, 0x004Eu);                                          /* 0x0509F0 move.w #$4e, -(a7) */
    push_long(m, r, 0x000509F8u);                                      /* 0x0509F4 jsr $bea.w */
    if (Kk_000BEA(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x0509F8 addq.l #$2, a7 */
    push_word(m, r, 0x0053u);                                          /* 0x0509FA move.w #$53, -(a7) */
    push_long(m, r, 0x00050A02u);                                      /* 0x0509FE jsr $bea.w */
    if (Kk_000BEA(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x050A02 addq.l #$2, a7 */
    push_word(m, r, 0x0054u);                                          /* 0x050A04 move.w #$54, -(a7) */
    push_long(m, r, 0x00050A0Cu);                                      /* 0x050A08 jsr $bea.w */
    if (Kk_000BEA(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x050A0C addq.l #$2, a7 */
    push_word(m, r, 0x0002u);                                          /* 0x050A0E move.w #$2, -(a7) */
    push_long(m, r, 0x00050A16u);                                      /* 0x050A12 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_050A16:
    r->a[7] += 2u;                                                     /* 0x050A16 addq.l #$2, a7 */
    push_word(m, r, 0x000Cu);                                          /* 0x050A18 move.w #$c, -(a7) */
    push_long(m, r, 0x00050A20u);                                      /* 0x050A1C jsr $bea.w */
    if (Kk_000BEA(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x050A20 addq.l #$2, a7 */
    push_word(m, r, 0x000Du);                                          /* 0x050A22 move.w #$d, -(a7) */
    push_long(m, r, 0x00050A2Au);                                      /* 0x050A26 jsr $bea.w */
    if (Kk_000BEA(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x050A2A addq.l #$2, a7 */
    push_word(m, r, 0x0052u);                                          /* 0x050A2C move.w #$52, -(a7) */
    push_long(m, r, 0x00050A34u);                                      /* 0x050A30 jsr $bea.w */
    if (Kk_000BEA(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x050A34 addq.l #$2, a7 */
    push_word(m, r, 0x0057u);                                          /* 0x050A36 move.w #$57, -(a7) */
    push_long(m, r, 0x00050A3Eu);                                      /* 0x050A3A jsr $bea.w */
    if (Kk_000BEA(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x050A3E addq.l #$2, a7 */
    push_word(m, r, 0x005Au);                                          /* 0x050A40 move.w #$5a, -(a7) */
    push_long(m, r, 0x00050A48u);                                      /* 0x050A44 jsr $bea.w */
    if (Kk_000BEA(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x050A48 addq.l #$2, a7 */
    push_word(m, r, 0x0028u);                                          /* 0x050A4A move.w #$28, -(a7) */
    push_long(m, r, 0x00050A52u);                                      /* 0x050A4E jsr $bea.w */
    if (Kk_000BEA(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x050A52 addq.l #$2, a7 */
    push_word(m, r, 0x0029u);                                          /* 0x050A54 move.w #$29, -(a7) */
    push_long(m, r, 0x00050A5Cu);                                      /* 0x050A58 jsr $bea.w */
    if (Kk_000BEA(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x050A5C addq.l #$2, a7 */
    push_word(m, r, 0x0001u);                                          /* 0x050A5E move.w #$1, -(a7) */
    push_long(m, r, 0x00050A66u);                                      /* 0x050A62 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_050A66:
    r->a[7] += 2u;                                                     /* 0x050A66 addq.l #$2, a7 */
    wr8(m, a5 + 0x6176u, 0xFFu);                                       /* 0x050A68 st.b $6176(a5) */
    push_word(m, r, 0x0001u);                                          /* 0x050A6C move.w #$1, -(a7) */
    push_long(m, r, 0x00050A74u);                                      /* 0x050A70 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_050A74:
    r->a[7] += 2u;                                                     /* 0x050A74 addq.l #$2, a7 */
    wr8(m, a5 + 0x6176u, 0u);                                          /* 0x050A76 sf.b $6176(a5) */
    wr32(m, a5 + 0x615Au, 0x00030000u);                                /* 0x050A7A move.l #$30000, $615a(a5) */
    push_word(m, r, 0xC464u);                                          /* 0x050A82 move.w #$c464, -(a7) */
    push_long(m, r, 0x00611000u);                                      /* 0x050A86 pea.l $611000.l */
    push_long(m, r, 0x0010884Eu);                                      /* 0x050A8C pea.l $10884e.l */
    push_long(m, r, 0x00050A96u);                                      /* 0x050A92 jsr $3fbe.w */
    if (Kk_003FBE(m, r) < 0) return -1;
    r->a[7] += 0xAu;                                                   /* 0x050A96 lea.l $a(a7), a7 */
    push_word(m, r, 0xC464u);                                          /* 0x050A9A move.w #$c464, -(a7) */
    push_long(m, r, 0x00610FD0u);                                      /* 0x050A9E pea.l $610fd0.l */
    push_long(m, r, 0x0010884Eu);                                      /* 0x050AA4 pea.l $10884e.l */
    push_long(m, r, 0x00050AAEu);                                      /* 0x050AAA jsr $3fbe.w */
    if (Kk_003FBE(m, r) < 0) return -1;
    r->a[7] += 0xAu;                                                   /* 0x050AAE lea.l $a(a7), a7 */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x050AB2 rts  */
    return 0;
}
