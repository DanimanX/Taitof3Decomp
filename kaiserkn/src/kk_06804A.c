/* ROM 0x06804A: scripted screen task: spawn sprites 0x6F..0x74, start a motion path and effect tasks, wait on the A5+0x67C2 flags, then end.
 * The table address is inside the first instruction (move.l #$2006f,d0 starts at 0x068048), so entry here runs ori.b #$6f,d2. */
#include "kk_auto.h"

static uint32_t set_byte(uint32_t reg, uint8_t byte)
{
    return (reg & 0xFFFFFF00u) | byte;
}

/* dbra: decrement the low word, true while the loop goes on */
static int dbra(uint32_t *reg)
{
    *reg = set_word(*reg, (uint16_t)(*reg - 1u));
    return (uint16_t)*reg != 0xFFFFu;
}

/* jsr: push the return address, run the callee */
static int call(const f3mem_t *m, f3regs_t *r, uint32_t ret, int (*fn)(const f3mem_t *, f3regs_t *))
{
    push_long(m, r, ret);
    return fn(m, r);
}

/* move.w #frames,-(a7) ; jsr $a86.w: end of the segment, the task goes on at resume */
static int yield(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t resume)
{
    push_word(m, r, frames);
    push_long(m, r, resume);
    r->pc = 0x00000A86u;
    return 0;
}

/* move.l #entry,-(a7) ; move.w #type,-(a7) ; jsr $c56.w ; addq.l #6,a7: start a task */
static int spawn(const f3mem_t *m, f3regs_t *r, uint32_t entry, uint16_t type, uint32_t ret)
{
    push_long(m, r, entry);
    push_word(m, r, type);
    if (call(m, r, ret, Kk_000C56) < 0) return -1;
    r->a[7] += 6u;
    return 0;
}

static void pop_long(const f3mem_t *m, f3regs_t *r, uint32_t *reg)
{
    *reg = rd32(m, r->a[7]);
    r->a[7] += 4u;
}

/* jsr to a routine that can yield inside: r->pc is 0xA86 afterwards when it did */
static int enter(const f3mem_t *m, f3regs_t *r, uint32_t ret, uint32_t entry, int (*fn)(const f3mem_t *, f3regs_t *))
{
    push_long(m, r, ret);
    r->pc = entry;
    return fn(m, r);
}

int Kk_06804A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x0681AEu: goto L_0681AE;
    case 0x06804Au: goto L_06804A;
    case 0x06804Eu: goto L_06804E;
    case 0x0680C4u: goto L_0680C4;
    case 0x068122u: goto L_068122;
    case 0x068140u: goto L_068140;
    case 0x068152u: goto L_068152;
    case 0x0681E6u: goto L_0681E6;
    case 0x0681FCu: goto L_0681FC;
    case 0x06821Au: goto L_06821A;
    case 0x068224u: goto L_068224;
    default: return -1;
    }

L_06804A:
    r->d[2] = set_byte(r->d[2], (uint8_t)((uint8_t)r->d[2] | 0x6Fu)); /* 0x06804A ori.b #$6f, d2 */
L_06804E:
    if (call(m, r, 0x00068054u, Kk_05FB48) < 0) return -1;          /* 0x06804E jsr $5fb48.l */
    r->d[0] = 0x00030070u;                                          /* 0x068054 move.l #$30070, d0 */
    if (call(m, r, 0x00068060u, Kk_05FB48) < 0) return -1;          /* 0x06805A jsr $5fb48.l */
    r->d[0] = 0x00040071u;                                          /* 0x068060 move.l #$40071, d0 */
    if (call(m, r, 0x0006806Cu, Kk_05FB48) < 0) return -1;          /* 0x068066 jsr $5fb48.l */
    r->d[0] = 0x00050072u;                                          /* 0x06806C move.l #$50072, d0 */
    if (call(m, r, 0x00068078u, Kk_05FB48) < 0) return -1;          /* 0x068072 jsr $5fb48.l */
    r->d[0] = 0x00060073u;                                          /* 0x068078 move.l #$60073, d0 */
    if (call(m, r, 0x00068084u, Kk_05FB48) < 0) return -1;          /* 0x06807E jsr $5fb48.l */
    r->d[0] = 0x00070074u;                                          /* 0x068084 move.l #$70074, d0 */
    if (call(m, r, 0x00068090u, Kk_05FB48) < 0) return -1;          /* 0x06808A jsr $5fb48.l */
    wr32(m, a5 + 0x6A48u, 0x00000000u);                             /* 0x068090 move.l #$0, $6a48(a5) */
    wr32(m, a5 + 0x6A4Cu, 0x00000000u);                             /* 0x068098 move.l #$0, $6a4c(a5) */
    r->d[0] = 0xFF100001u;                                          /* 0x0680A0 move.l #$ff100001, d0 */
    if (call(m, r, 0x000680ACu, Kk_05DE70) < 0) return -1;          /* 0x0680A6 jsr $5de70.l */
    if (spawn(m, r, 0x00064050u, 0x002Bu, 0x000680BAu) < 0) return -1; /* 0x0680AC..0x0680BA move.l #$64050, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
L_0680BC:
    return yield(m, r, 0x0001u, 0x000680C4u);                       /* 0x0680BC..0x0680C0 move.w #$1, -(a7) ; jsr $a86.w */
L_0680C4:
    r->a[7] += 2u;                                                  /* 0x0680C4 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x40u) != 0u) goto L_0680BC;        /* 0x0680C6..0x0680CC btst.b #$6, $67c2(a5) ; bne.w $680bc */
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x40u));  /* 0x0680D0 bset.b #$6, $67c2(a5) */
    if (spawn(m, r, 0x000683E8u, 0x002Bu, 0x000680E4u) < 0) return -1; /* 0x0680D6..0x0680E4 move.l #$683e8, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x00068318u, 0x002Bu, 0x000680F4u) < 0) return -1; /* 0x0680E6..0x0680F4 move.l #$68318, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x00068366u, 0x002Bu, 0x00068104u) < 0) return -1; /* 0x0680F6..0x068104 move.l #$68366, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x000682C2u, 0x002Bu, 0x00068114u) < 0) return -1; /* 0x068106..0x068114 move.l #$682c2, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    r->d[0] = set_word(r->d[0], 0x008Bu);                           /* 0x068116 move.w #$8b, d0 */
L_06811A:
    return yield(m, r, 0x0001u, 0x00068122u);                       /* 0x06811A..0x06811E move.w #$1, -(a7) ; jsr $a86.w */
L_068122:
    r->a[7] += 2u;                                                  /* 0x068122 addq.l #$2, a7 */
    if (dbra(&r->d[0])) goto L_06811A;                              /* 0x068124 dbra d0, $6811a */
    if (spawn(m, r, 0x00064074u, 0x002Bu, 0x00068136u) < 0) return -1; /* 0x068128..0x068136 move.l #$64074, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
L_068138:
    return yield(m, r, 0x0001u, 0x00068140u);                       /* 0x068138..0x06813C move.w #$1, -(a7) ; jsr $a86.w */
L_068140:
    r->a[7] += 2u;                                                  /* 0x068140 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_068138;        /* 0x068142..0x068148 btst.b #$5, $67c2(a5) ; bne.b $68138 */
    push_word(m, r, 0x002Bu);                                       /* 0x06814A move.w #$2b, -(a7) */
    push_long(m, r, 0x00068152u);                                   /* 0x06814E jsr $b56.w: segment end, goes on at 0x068152 */
    r->pc = 0x00000B56u;
    return 0;
L_068152:
    r->a[7] += 2u;                                                  /* 0x068152 addq.l #$2, a7 */
    r->d[0] = 0x0000000Cu;                                          /* 0x068154 moveq #$c, d0 */
    if (call(m, r, 0x0006815Cu, Kk_05FB48) < 0) return -1;          /* 0x068156 jsr $5fb48.l */
    r->d[0] = 0x00010008u;                                          /* 0x06815C move.l #$10008, d0 */
    if (call(m, r, 0x00068168u, Kk_05FB48) < 0) return -1;          /* 0x068162 jsr $5fb48.l */
    r->d[0] = 0x00020009u;                                          /* 0x068168 move.l #$20009, d0 */
    if (call(m, r, 0x00068174u, Kk_05FB48) < 0) return -1;          /* 0x06816E jsr $5fb48.l */
    r->d[0] = 0x0003006Cu;                                          /* 0x068174 move.l #$3006c, d0 */
    if (call(m, r, 0x00068180u, Kk_05FB48) < 0) return -1;          /* 0x06817A jsr $5fb48.l */
    r->a[0] = 0x0006556Eu;                                          /* 0x068180 lea.l $6556e.l, a0 */
    r->d[0] = set_word(r->d[0], 0x0002u);                           /* 0x068186 move.w #$2, d0 */
    if (call(m, r, 0x00068190u, Kk_065640) < 0) return -1;          /* 0x06818A jsr $65640.l */
    wr32(m, a5 - 0x7ED4u, 0x00000000u);                             /* 0x068190 move.l #$0, -$7ed4(a5) */
    wr32(m, a5 - 0x7EDCu, 0x00000000u);                             /* 0x068198 move.l #$0, -$7edc(a5) */
    r->d[0] = set_word(r->d[0], 0xFF76u);                           /* 0x0681A0 move.w #$ff76, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x0681A4 move.w #$3, d1 */
    if (call(m, r, 0x000681AEu, Kk_05C6D8) < 0) return -1;          /* 0x0681A8 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                             /* start call (D0.w < 0): it never waits, only step calls can */
L_0681AE:
    if (spawn(m, r, 0x00064050u, 0x002Bu, 0x000681BCu) < 0) return -1; /* 0x0681AE..0x0681BC move.l #$64050, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x0006863Eu, 0x002Bu, 0x000681CCu) < 0) return -1; /* 0x0681BE..0x0681CC move.l #$6863e, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x00068228u, 0x002Bu, 0x000681DCu) < 0) return -1; /* 0x0681CE..0x0681DC move.l #$68228, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
L_0681DE:
    return yield(m, r, 0x0001u, 0x000681E6u);                       /* 0x0681DE..0x0681E2 move.w #$1, -(a7) ; jsr $a86.w */
L_0681E6:
    r->a[7] += 2u;                                                  /* 0x0681E6 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_0681DE;        /* 0x0681E8..0x0681EE btst.b #$5, $67c2(a5) ; bne.w $681de */
    wr8(m, a5 + 0x6A62u, (uint8_t)(rd8(m, a5 + 0x6A62u) | 0x01u));  /* 0x0681F2 bset.b #$0, $6a62(a5) */
    if (enter(m, r, 0x000681FCu, 0x0006AB72u, Kk_06AB44) < 0) return -1; /* 0x0681F8 jsr $6ab72(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_0681FC:
    r->d[1] = set_word(r->d[1], 0x000Fu);                           /* 0x0681FC move.w #$f, d1 */
L_068200:
    push_long(m, r, r->d[1]);                                       /* 0x068200 movem.l d1, -(a7) */
    r->d[0] = set_word(r->d[0], 0x0000u);                           /* 0x068204 move.w #$0, d0 */
    if (call(m, r, 0x0006820Eu, Kk_05C496) < 0) return -1;          /* 0x068208 jsr $5c496.l */
    pop_long(m, r, &r->d[1]);                                       /* 0x06820E movem.l (a7)+, d1 */
    return yield(m, r, 0x0001u, 0x0006821Au);                       /* 0x068212..0x068216 move.w #$1, -(a7) ; jsr $a86.w */
L_06821A:
    r->a[7] += 2u;                                                  /* 0x06821A addq.l #$2, a7 */
    if (dbra(&r->d[1])) goto L_068200;                              /* 0x06821C dbra d1, $68200 */
    if (enter(m, r, 0x00068224u, 0x0006AB44u, Kk_06AB44) < 0) return -1; /* 0x068220 jsr $6ab44(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_068224:
    r->pc = 0x0006AB12u; return Kk_06AB12(m, r);                    /* 0x068224 bra.w $6ab12 */
}
