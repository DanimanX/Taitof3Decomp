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

int Kk_06804A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x06804Au: goto L_06804A;
    case 0x0680C4u: goto L_0680C4;
    case 0x068122u: goto L_068122;
    case 0x068140u: goto L_068140;
    default: return -1;
    }

L_06804A:
    r->d[2] = set_byte(r->d[2], (uint8_t)((uint8_t)r->d[2] | 0x6Fu)); /* 0x06804A ori.b #$6f, d2 */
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
    push_long(m, r, 0x00068152u);                                   /* 0x06814E jsr $b56.w (never returns) */
    r->pc = 0x00000B56u;
    return 0;
}
