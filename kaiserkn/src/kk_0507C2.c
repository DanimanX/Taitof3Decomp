/* ROM 0x0507C2: stage background setup, a task body: load the palettes, reset the camera and start the stage tasks */
#include "kk_auto.h"

/* ROM 0x000C34: end the tasks with the word argument's id, then allocate a slot from the front (0x000C3E). */
static int sKk_000C34(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, rd16(m, r->a[7] + 4u));                            /* 0x000C34 move.w $4(a7), -(a7) */
    push_long(m, r, 0x00000C3Cu);                                      /* 0x000C38 jsr $b56(pc) */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    return Kk_000C3C(m, r);                                            /* 0x000C3C */
}

int Kk_0507C2(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x000507C2u: goto L_0507C2;
    case 0x000507D8u: goto L_0507D8;
    case 0x000507E0u: goto L_0507E0;
    case 0x00050888u: goto L_050888;
    case 0x00050896u: goto L_050896;
    default: return -1;
    }

L_0507C2:
    if (rd16(m, a5 + 0x45ACu) != 0x0002u) goto L_0507D8;               /* 0x0507C2..0x0507C8 cmpi.w #$2, $45ac(a5) ; bne.b $507d8 */
    if (rd16(m, a5 + 0x13A4u) <= 0x0001u) goto L_0507D8;               /* 0x0507CA..0x0507D0 cmpi.w #$1, $13a4(a5) ; bls.b $507d8 */
    push_long(m, r, 0x000507D8u);                                      /* 0x0507D2 jsr $4ccc4.l */
    r->pc = 0x0004CCC4u;
    if (Kk_04CCC4(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_0507D8:
    push_word(m, r, 0x0002u);                                          /* 0x0507D8 move.w #$2, -(a7) */
    push_long(m, r, 0x000507E0u);                                      /* 0x0507DC jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0507E0:
    r->a[7] += 2u;                                                     /* 0x0507E0 addq.l #$2, a7 */
    push_long(m, r, 0x000507E6u);                                      /* 0x0507E2 jsr $268e.w */
    if (Kk_00268E(m, r) < 0) return -1;
    push_long(m, r, 0x000507EAu);                                      /* 0x0507E6 jsr $25da.w */
    if (Kk_0025DA(m, r) < 0) return -1;
    r->a[2] = a5 + 0x31CCu;                                            /* 0x0507EA lea.l $31cc(a5), a2 */
    r->a[3] = a5 + 0x33CCu;                                            /* 0x0507EE lea.l $33cc(a5), a3 */
    push_long(m, r, 0x000507F6u);                                      /* 0x0507F2 jsr $50b10(pc) */
    if (Kk_050B10(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0u);                                   /* 0x0507F6 clr.w d0 */
    wr32(m, a5 + 0x615Eu, r->d[0]);                                    /* 0x0507F8 move.l d0, $615e(a5) */
    wr32(m, a5 + 0x6162u, 0u);                                         /* 0x0507FC clr.l $6162(a5) */
    wr32(m, a5 + 0x616Au, r->d[0]);                                    /* 0x050800 move.l d0, $616a(a5) */
    wr32(m, a5 + 0x616Eu, 0xFFD80000u);                                /* 0x050804 move.l #$ffd80000, $616e(a5) */
    wr32(m, a5 + 0x6166u, 0u);                                         /* 0x05080C clr.l $6166(a5) */
    wr8(m, a5 + 0x6174u, 0u);                                          /* 0x050810 sf.b $6174(a5) */
    wr32(m, a5 + 0x615Au, 0x10000000u);                                /* 0x050814 move.l #$10000000, $615a(a5) */
    push_word(m, r, 0x004Eu);                                          /* 0x05081C move.w #$4e, -(a7) */
    push_long(m, r, 0x00050824u);                                      /* 0x050820 jsr $bea.w */
    if (Kk_000BEA(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x050824 addq.l #$2, a7 */
    push_word(m, r, 0x000Cu);                                          /* 0x050826 move.w #$c, -(a7) */
    push_long(m, r, 0x0005082Eu);                                      /* 0x05082A jsr $bea.w */
    if (Kk_000BEA(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x05082E addq.l #$2, a7 */
    push_word(m, r, 0x000Du);                                          /* 0x050830 move.w #$d, -(a7) */
    push_long(m, r, 0x00050838u);                                      /* 0x050834 jsr $bea.w */
    if (Kk_000BEA(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x050838 addq.l #$2, a7 */
    push_word(m, r, 0x0052u);                                          /* 0x05083A move.w #$52, -(a7) */
    push_long(m, r, 0x00050842u);                                      /* 0x05083E jsr $bea.w */
    if (Kk_000BEA(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x050842 addq.l #$2, a7 */
    push_word(m, r, 0x0053u);                                          /* 0x050844 move.w #$53, -(a7) */
    push_long(m, r, 0x0005084Cu);                                      /* 0x050848 jsr $bea.w */
    if (Kk_000BEA(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x05084C addq.l #$2, a7 */
    push_word(m, r, 0x0054u);                                          /* 0x05084E move.w #$54, -(a7) */
    push_long(m, r, 0x00050856u);                                      /* 0x050852 jsr $bea.w */
    if (Kk_000BEA(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x050856 addq.l #$2, a7 */
    push_word(m, r, 0x0057u);                                          /* 0x050858 move.w #$57, -(a7) */
    push_long(m, r, 0x00050860u);                                      /* 0x05085C jsr $bea.w */
    if (Kk_000BEA(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x050860 addq.l #$2, a7 */
    push_word(m, r, 0x005Au);                                          /* 0x050862 move.w #$5a, -(a7) */
    push_long(m, r, 0x0005086Au);                                      /* 0x050866 jsr $bea.w */
    if (Kk_000BEA(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x05086A addq.l #$2, a7 */
    push_word(m, r, 0x0028u);                                          /* 0x05086C move.w #$28, -(a7) */
    push_long(m, r, 0x00050874u);                                      /* 0x050870 jsr $c4c.w */
    if (Kk_000C4C(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x050874 addq.l #$2, a7 */
    push_word(m, r, 0x0029u);                                          /* 0x050876 move.w #$29, -(a7) */
    push_long(m, r, 0x0005087Eu);                                      /* 0x05087A jsr $c34.w */
    if (sKk_000C34(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                     /* 0x05087E addq.l #$2, a7 */
    push_word(m, r, 0x0001u);                                          /* 0x050880 move.w #$1, -(a7) */
    push_long(m, r, 0x00050888u);                                      /* 0x050884 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_050888:
    r->a[7] += 2u;                                                     /* 0x050888 addq.l #$2, a7 */
    wr8(m, a5 + 0x6176u, 0xFFu);                                       /* 0x05088A st.b $6176(a5) */
    push_word(m, r, 0x0001u);                                          /* 0x05088E move.w #$1, -(a7) */
    push_long(m, r, 0x00050896u);                                      /* 0x050892 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_050896:
    r->a[7] += 2u;                                                     /* 0x050896 addq.l #$2, a7 */
    wr8(m, a5 + 0x6176u, 0u);                                          /* 0x050898 sf.b $6176(a5) */
    wr32(m, a5 + 0x615Au, 0x00030000u);                                /* 0x05089C move.l #$30000, $615a(a5) */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x0508A4 rts  */
    return 0;
}

