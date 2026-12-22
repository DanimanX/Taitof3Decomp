/* ROM 0x06848A: letter task: picks its drawing routine from 0x068476 with the counter A5+0x6A48, slides it in by 8.5 pixels a frame
 * to -102, then by 2.5 to -120, starts the tasks 0x068564 and 0x04F57C and drifts right by half a pixel a frame for ever. */
#include "kk_auto.h"

static void pop_long(const f3mem_t *m, f3regs_t *r, uint32_t *reg)
{
    *reg = rd32(m, r->a[7]);
    r->a[7] += 4u;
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

/* The five drawing routines of the pointer table at 0x068476 */
static int slot(const f3mem_t *m, f3regs_t *r)
{
    switch (r->a[0]) {
    case 0x0687E4u: return Kk_0687E4(m, r);
    case 0x0687FAu: return Kk_0687FA(m, r);
    case 0x068810u: return Kk_068810(m, r);
    case 0x068826u: return Kk_068826(m, r);
    case 0x06883Cu: return Kk_06883C(m, r);
    default: return -1;
    }
}

/* DATA 0x068476-0x068489: the five pointers (0x0687E4, 0x0687FA, 0x068810, 0x068826, 0x06883C) read with the letter number by this routine. */
int Kk_06848A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x06848Au: goto L_06848A;
    case 0x0684C4u: goto L_0684C4;
    case 0x0684FEu: goto L_0684FE;
    case 0x068512u: goto L_068512;
    case 0x06855Eu: goto L_06855E;
    default: return -1;
    }

L_06848A:
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x6A48u));             /* 0x06848A move.w $6a48(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 2)); /* 0x06848E lsl.w #$2, d0 */
    r->a[0] = rd32(m, 0x00068476u + (uint32_t)(int32_t)(int16_t)r->d[0]); /* 0x068490 movea.l $68476(pc, d0.w), a0 */
    wr16(m, a5 + 0x6A48u, (uint16_t)(rd16(m, a5 + 0x6A48u) + 0x0001u)); /* 0x068494 addq.w #$1, $6a48(a5) */
    r->d[7] = 0x00000000u;                                          /* 0x068498 moveq #$0, d7 */
L_06849A:
    r->d[7] = r->d[7] - 0x00088000u;                                /* 0x06849A subi.l #$88000, d7 */
    push_long(m, r, r->a[0]);                                       /* 0x0684A0 movem.l d7/a0, -(a7) */
    push_long(m, r, r->d[7]);
    r->d[7] = (r->d[7] << 16) | (r->d[7] >> 16);                    /* 0x0684A4 swap d7 */
    wr16(m, a5 + 0x677Eu, (uint16_t)r->d[7]);                       /* 0x0684A6 move.w d7, $677e(a5) */
    r->d[1] = set_word(r->d[1], 0x0000u);                           /* 0x0684AA move.w #$0, d1 */
    if (call(m, r, 0x000684B0u, slot) < 0) return -1;               /* 0x0684AE jsr (a0) */
    wr32(m, a5 + 0x677Eu, 0x00000000u);                             /* 0x0684B0 move.l #$0, $677e(a5) */
    pop_long(m, r, &r->d[7]);                                       /* 0x0684B8 movem.l (a7)+, d7/a0 */
    pop_long(m, r, &r->a[0]);
    return yield(m, r, 0x0001u, 0x000684C4u);                       /* 0x0684BC..0x0684C0 move.w #$1, -(a7) ; jsr $a86.w */
L_0684C4:
    r->a[7] += 2u;                                                  /* 0x0684C4 addq.l #$2, a7 */
    if (r->d[7] != 0xFF9A0000u) goto L_06849A;                      /* 0x0684C6..0x0684CC cmpi.l #$ff9a0000, d7 ; bne.w $6849a */
L_0684D0:
    r->d[7] = r->d[7] - 0x00028000u;                                /* 0x0684D0 subi.l #$28000, d7 */
    push_long(m, r, r->a[0]);                                       /* 0x0684D6 movem.l d7/a0, -(a7) */
    push_long(m, r, r->d[7]);
    r->d[7] = (r->d[7] << 16) | (r->d[7] >> 16);                    /* 0x0684DA swap d7 */
    wr16(m, a5 + 0x677Eu, (uint16_t)r->d[7]);                       /* 0x0684DC move.w d7, $677e(a5) */
    r->d[1] = set_word(r->d[1], 0x0001u);                           /* 0x0684E0 move.w #$1, d1 */
    if (call(m, r, 0x000684E6u, slot) < 0) return -1;               /* 0x0684E4 jsr (a0) */
    if (call(m, r, 0x000684EAu, Kk_068882) < 0) return -1;          /* 0x0684E6 jsr $68882(pc) */
    wr32(m, a5 + 0x677Eu, 0x00000000u);                             /* 0x0684EA move.l #$0, $677e(a5) */
    pop_long(m, r, &r->d[7]);                                       /* 0x0684F2 movem.l (a7)+, d7/a0 */
    pop_long(m, r, &r->a[0]);
    return yield(m, r, 0x0001u, 0x000684FEu);                       /* 0x0684F6..0x0684FA move.w #$1, -(a7) ; jsr $a86.w */
L_0684FE:
    r->a[7] += 2u;                                                  /* 0x0684FE addq.l #$2, a7 */
    r->d[0] = r->d[7];                                              /* 0x068500 move.l d7, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                    /* 0x068502 swap d0 */
    if ((uint16_t)r->d[0] != 0xFF88u) goto L_0684D0;                /* 0x068504..0x068508 cmpi.w #$ff88, d0 ; bne.b $684d0 */
    return yield(m, r, 0x0001u, 0x00068512u);                       /* 0x06850A..0x06850E move.w #$1, -(a7) ; jsr $a86.w */
L_068512:
    r->a[7] += 2u;                                                  /* 0x068512 addq.l #$2, a7 */
    if (spawn(m, r, 0x00068564u, 0x0003u, 0x00068522u) < 0) return -1; /* 0x068514..0x068522 move.l #$68564, -(a7) ; move.w #$3, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x0004F57Cu, 0x002Bu, 0x00068532u) < 0) return -1; /* 0x068524..0x068532 move.l #$4f57c, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
L_068534:
    r->d[7] = r->d[7] + 0x00008000u;                                /* 0x068534 addi.l #$8000, d7 */
    push_long(m, r, r->a[0]);                                       /* 0x06853A movem.l d7/a0, -(a7) */
    push_long(m, r, r->d[7]);
    r->d[7] = (r->d[7] << 16) | (r->d[7] >> 16);                    /* 0x06853E swap d7 */
    wr16(m, a5 + 0x677Eu, (uint16_t)r->d[7]);                       /* 0x068540 move.w d7, $677e(a5) */
    r->d[1] = set_word(r->d[1], 0x0001u);                           /* 0x068544 move.w #$1, d1 */
    if (call(m, r, 0x0006854Au, slot) < 0) return -1;               /* 0x068548 jsr (a0) */
    wr32(m, a5 + 0x677Eu, 0x00000000u);                             /* 0x06854A move.l #$0, $677e(a5) */
    pop_long(m, r, &r->d[7]);                                       /* 0x068552 movem.l (a7)+, d7/a0 */
    pop_long(m, r, &r->a[0]);
    return yield(m, r, 0x0001u, 0x0006855Eu);                       /* 0x068556..0x06855A move.w #$1, -(a7) ; jsr $a86.w */
L_06855E:
    r->a[7] += 2u; goto L_068534;                                   /* 0x06855E addq.l #$2, a7 ; 0x068560 bra.w $68534 */
}
