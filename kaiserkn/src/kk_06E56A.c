/* ROM 0x06E56A: high-score name entry. D0.w >= 0: player D0.b finished; D0.w < 0, D0.b >= 0: same without setting A5+0x6A7C;
 * D0.w and D0.b < 0: both players. Finds each rank (0x06F21A) and, if any score enters the table, runs the entry task
 * (three letters per player, 0x4B0 frames, state at A5+0x6A6C..0x6AAA) and stores the names in the table. */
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

int Kk_06E56A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x06E56Au: goto L_06E56A;
    case 0x06E718u: goto L_06E718;
    case 0x06E790u: goto L_06E790;
    case 0x06E7CCu: goto L_06E7CC;
    case 0x06E840u: goto L_06E840;
    case 0x06E8B2u: goto L_06E8B2;
    case 0x06E95Cu: goto L_06E95C;
    case 0x06E9A2u: goto L_06E9A2;
    case 0x06E9E8u: goto L_06E9E8;
    case 0x06EB72u: goto L_06EB72;
    case 0x06EC1Au: goto L_06EC1A;
    case 0x06E6CEu: goto L_06E6CE;                                  /* region 1 only, see below */
    default: goto L_06E56A;
    }

L_06E56A:
    push_long(m, r, r->a[4]);                                       /* 0x06E56A movem.l d0-d7/a0-a4, -(a7) */
    push_long(m, r, r->a[3]);
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[7]);
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    wr8(m, a5 + 0x6A6Cu, 0x00u);                                    /* 0x06E56E move.b #$0, $6a6c(a5) */
    wr8(m, a5 + 0x6A6Eu, 0x00u);                                    /* 0x06E574 move.b #$0, $6a6e(a5) */
    wr16(m, a5 + 0x6A7Eu, 0x0000u);                                 /* 0x06E57A move.w #$0, $6a7e(a5) */
    wr16(m, a5 + 0x6A80u, 0x0000u);                                 /* 0x06E580 move.w #$0, $6a80(a5) */
    wr8(m, a5 + 0x6AA8u, 0x00u);                                    /* 0x06E586 move.b #$0, $6aa8(a5) */
    wr8(m, a5 + 0x6AA9u, 0x00u);                                    /* 0x06E58C move.b #$0, $6aa9(a5) */
    wr16(m, a5 + 0x6A70u, 0x04B0u);                                 /* 0x06E592 move.w #$4b0, $6a70(a5) */
    wr16(m, a5 + 0x6A82u, 0xFFFFu);                                 /* 0x06E598 move.w #$ffff, $6a82(a5) */
    wr32(m, a5 + 0x6A86u, 0xFFFFFFFFu);                             /* 0x06E59E move.l #$ffffffff, $6a86(a5) */
    wr8(m, a5 + 0x6A72u, 0xFFu);                                    /* 0x06E5A6 move.b #$ff, $6a72(a5) */
    wr16(m, a5 + 0x6A84u, 0xFFFFu);                                 /* 0x06E5AC move.w #$ffff, $6a84(a5) */
    wr32(m, a5 + 0x6A8Au, 0xFFFFFFFFu);                             /* 0x06E5B2 move.l #$ffffffff, $6a8a(a5) */
    wr8(m, a5 + 0x6A77u, 0xFFu);                                    /* 0x06E5BA move.b #$ff, $6a77(a5) */
    wr32(m, a5 + 0x6A96u, 0x00000000u);                             /* 0x06E5C0 move.l #$0, $6a96(a5) */
    wr32(m, a5 + 0x6A9Eu, 0x00000000u);                             /* 0x06E5C8 move.l #$0, $6a9e(a5) */
    wr16(m, a5 + 0x6A8Eu, 0x0000u);                                 /* 0x06E5D0 move.w #$0, $6a8e(a5) */
    wr16(m, a5 + 0x6A92u, 0x0000u);                                 /* 0x06E5D6 move.w #$0, $6a92(a5) */
    wr8(m, a5 + 0x6A7Cu, 0x01u);                                    /* 0x06E5DC move.b #$1, $6a7c(a5) */
    if ((int16_t)(uint16_t)r->d[0] < 0) goto L_06E636;              /* 0x06E5E2..0x06E5E4 tst.w d0 ; bmi.b $6e636 */
    wr8(m, a5 + 0x6A7Cu, 0x00u); goto L_06E648;                     /* 0x06E5E6 move.b #$0, $6a7c(a5) ; 0x06E5EC bra.b $6e648 */
L_06E636:
    if ((int8_t)(uint8_t)r->d[0] < 0) goto L_06E69C;                /* 0x06E636..0x06E638 tst.b d0 ; bmi.b $6e69c */
    /* DATA 0x06E5EE-0x06E635: four 18-byte descriptors {state byte, 00, player struct, addresses for state, table entry, rank},
     * reached only by the lea.l (pc) of 0x06E63A..0x06E650 and read with (a1), $2(a1), $6(a1), $a(a1), $e(a1) */
    r->a[1] = 0x0006E5EEu;                                          /* 0x06E63A lea.l $6e5ee(pc), a1 */
    if ((uint8_t)r->d[0] == 0u) goto L_06E654;                      /* 0x06E63E..0x06E640 tst.b d0 ; beq.b $6e654 */
    r->a[1] = 0x0006E600u; goto L_06E654;                           /* 0x06E642 lea.l $6e600(pc), a1 ; 0x06E646 bra.b $6e654 */
L_06E648:
    r->a[1] = 0x0006E612u;                                          /* 0x06E648 lea.l $6e612(pc), a1 */
    if ((uint8_t)r->d[0] == 0u) goto L_06E654;                      /* 0x06E64C..0x06E64E tst.b d0 ; beq.b $6e654 */
    r->a[1] = 0x0006E624u;                                          /* 0x06E650 lea.l $6e624(pc), a1 */
L_06E654:
    r->a[0] = rd32(m, r->a[1] + 0x0002u);                           /* 0x06E654 movea.l $2(a1), a0 */
    push_long(m, r, r->a[1]);                                       /* 0x06E658 movem.l a1, -(a7) */
    r->d[0] = rd32(m, r->a[0] + 0x00E0u);                           /* 0x06E65C move.l $e0(a0), d0 */
    wr8(m, r->a[0] + 0x00F3u, (uint8_t)~rd8(m, r->a[0] + 0x00F3u)); /* 0x06E660 not.b $f3(a0) */
    wr8(m, r->a[0] + 0x00F4u, (uint8_t)~rd8(m, r->a[0] + 0x00F4u)); /* 0x06E664 not.b $f4(a0) */
    if (call(m, r, 0x0006E66Cu, Kk_06E824) < 0) return -1;          /* 0x06E668 jsr $6e824(pc) */
    if (call(m, r, 0x0006E670u, Kk_06F21A) < 0) return -1;          /* 0x06E66C jsr $6f21a(pc) */
    pop_long(m, r, &r->a[1]);                                       /* 0x06E670 movem.l (a7)+, a1 */
    if ((int16_t)(uint16_t)r->d[1] < 0) goto L_06EC58;              /* 0x06E674..0x06E676 tst.w d1 ; bmi.w $6ec58 */
    r->a[2] = rd32(m, r->a[1] + 0x0006u);                           /* 0x06E67A movea.l $6(a1), a2 */
    wr8(m, r->a[2], rd8(m, r->a[1]));                               /* 0x06E67E move.b (a1), (a2) */
    wr8(m, r->a[2] + 0x0001u, 0x00u);                               /* 0x06E680 move.b #$0, $1(a2) */
    r->a[2] = rd32(m, r->a[1] + 0x000Au);                           /* 0x06E686 movea.l $a(a1), a2 */
    wr32(m, r->a[2], r->a[0]);                                      /* 0x06E68A move.l a0, (a2) */
    r->a[2] = rd32(m, r->a[1] + 0x000Eu);                           /* 0x06E68C movea.l $e(a1), a2 */
    wr16(m, r->a[2], (uint16_t)r->d[1]);                            /* 0x06E690 move.w d1, (a2) */
    r->a[0] = 0x00000000u; goto L_06E838;                           /* 0x06E692 movea.l #$0, a0 ; 0x06E698 bra.w $6e838 */
L_06E69C:
    /* ROM word 0x1FFFFE is the region (3 in this set): 0x06E6CE is verified by injecting there */
    if (rd16(m, 0x001FFFFEu) == 0x0001u) goto L_06E6CE;             /* 0x06E69C..0x06E6A4 cmpi.w #$1, $1ffffe.l ; beq.b $6e6ce */
    r->d[0] = rd32(m, a5 + 0x32BEu);                                /* 0x06E6A6 move.l $32be(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0])); /* 0x06E6AA neg.w d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0xFF00u)); /* 0x06E6AC andi.w #$ff00, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                    /* 0x06E6B0 swap d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(0u - (uint8_t)r->d[0]));  /* 0x06E6B2 neg.b d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                    /* 0x06E6B4 swap d0 */
    r->d[1] = rd32(m, a5 + 0x34BEu);                                /* 0x06E6B6 move.l $34be(a5), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(0u - (uint16_t)r->d[1])); /* 0x06E6BA neg.w d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0xFF00u)); /* 0x06E6BC andi.w #$ff00, d1 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);                    /* 0x06E6C0 swap d1 */
    r->d[1] = set_byte(r->d[1], (uint8_t)(0u - (uint8_t)r->d[1]));  /* 0x06E6C2 neg.b d1 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);                    /* 0x06E6C4 swap d1 */
    if ((int32_t)r->d[1] > (int32_t)r->d[0]) goto L_06E752; else goto L_06E6DA; /* 0x06E6C6..0x06E6CC cmp.l d0, d1 ; bgt.w $6e752 ; bra.b $6e6da */
L_06E6CE:
    r->d[0] = rd32(m, a5 + 0x34ACu);                                /* 0x06E6CE move.l $34ac(a5), d0 */
    if ((int32_t)r->d[0] > (int32_t)rd32(m, a5 + 0x32ACu)) goto L_06E752; /* 0x06E6D2..0x06E6D6 cmp.l $32ac(a5), d0 ; bgt.w $6e752 */
L_06E6DA:
    r->d[0] = set_word(r->d[0], 0x0000u);                           /* 0x06E6DA move.w #$0, d0 */
    push_long(m, r, r->d[0]);                                       /* 0x06E6DE movem.l d0, -(a7) */
    r->d[0] = rd32(m, a5 + 0x32ACu);                                /* 0x06E6E2 move.l $32ac(a5), d0 */
    r->a[0] = a5 + 0x31CCu;                                         /* 0x06E6E6 lea.l $31cc(a5), a0 */
    wr8(m, r->a[0] + 0x00F3u, (uint8_t)~rd8(m, r->a[0] + 0x00F3u)); /* 0x06E6EA not.b $f3(a0) */
    wr8(m, r->a[0] + 0x00F4u, (uint8_t)~rd8(m, r->a[0] + 0x00F4u)); /* 0x06E6EE not.b $f4(a0) */
    if (call(m, r, 0x0006E6F6u, Kk_06E824) < 0) return -1;          /* 0x06E6F2 jsr $6e824(pc) */
    if (call(m, r, 0x0006E6FAu, Kk_06F21A) < 0) return -1;          /* 0x06E6F6 jsr $6f21a(pc) */
    pop_long(m, r, &r->d[0]);                                       /* 0x06E6FA movem.l (a7)+, d0 */
    if ((int16_t)(uint16_t)r->d[1] < 0) goto L_06E710;              /* 0x06E6FE..0x06E700 tst.w d1 ; bmi.b $6e710 */
    wr16(m, a5 + 0x6A72u, (uint16_t)r->d[1]);                       /* 0x06E702 move.w d1, $6a72(a5) */
    wr32(m, a5 + 0x6A86u, r->a[0]);                                 /* 0x06E706 move.l a0, $6a86(a5) */
    if (call(m, r, 0x0006E70Eu, Kk_06E882) < 0) return -1;          /* 0x06E70A jsr $6e882(pc) */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0001u)); /* 0x06E70E addq.w #$1, d0 */
L_06E710:
    return yield(m, r, 0x0001u, 0x0006E718u);                       /* 0x06E710..0x06E714 move.w #$1, -(a7) ; jsr $a86.w */
L_06E718:
    r->a[7] += 2u;                                                  /* 0x06E718 addq.l #$2, a7 */
    push_long(m, r, r->d[0]);                                       /* 0x06E71A movem.l d0, -(a7) */
    r->d[0] = rd32(m, a5 + 0x34ACu);                                /* 0x06E71E move.l $34ac(a5), d0 */
    r->a[0] = a5 + 0x33CCu;                                         /* 0x06E722 lea.l $33cc(a5), a0 */
    wr8(m, r->a[0] + 0x00F3u, (uint8_t)~rd8(m, r->a[0] + 0x00F3u)); /* 0x06E726 not.b $f3(a0) */
    wr8(m, r->a[0] + 0x00F4u, (uint8_t)~rd8(m, r->a[0] + 0x00F4u)); /* 0x06E72A not.b $f4(a0) */
    if (call(m, r, 0x0006E732u, Kk_06E824) < 0) return -1;          /* 0x06E72E jsr $6e824(pc) */
    if (call(m, r, 0x0006E736u, Kk_06F21A) < 0) return -1;          /* 0x06E732 jsr $6f21a(pc) */
    pop_long(m, r, &r->d[0]);                                       /* 0x06E736 movem.l (a7)+, d0 */
    if ((int16_t)(uint16_t)r->d[1] < 0) goto L_06E7C4;              /* 0x06E73A..0x06E73C tst.w d1 ; bmi.w $6e7c4 */
    wr16(m, a5 + 0x6A77u, (uint16_t)r->d[1]);                       /* 0x06E740 move.w d1, $6a77(a5) */
    wr32(m, a5 + 0x6A8Au, r->a[0]);                                 /* 0x06E744 move.l a0, $6a8a(a5) */
    if (call(m, r, 0x0006E74Cu, Kk_06E858) < 0) return -1;          /* 0x06E748 jsr $6e858(pc) */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0002u)); goto L_06E7C4; /* 0x06E74C addq.w #$2, d0 ; 0x06E74E bra.w $6e7c4 */
L_06E752:
    r->d[0] = set_word(r->d[0], 0x0000u);                           /* 0x06E752 move.w #$0, d0 */
    push_long(m, r, r->d[0]);                                       /* 0x06E756 movem.l d0, -(a7) */
    r->d[0] = rd32(m, a5 + 0x34ACu);                                /* 0x06E75A move.l $34ac(a5), d0 */
    r->a[0] = a5 + 0x33CCu;                                         /* 0x06E75E lea.l $33cc(a5), a0 */
    wr8(m, r->a[0] + 0x00F3u, (uint8_t)~rd8(m, r->a[0] + 0x00F3u)); /* 0x06E762 not.b $f3(a0) */
    wr8(m, r->a[0] + 0x00F4u, (uint8_t)~rd8(m, r->a[0] + 0x00F4u)); /* 0x06E766 not.b $f4(a0) */
    if (call(m, r, 0x0006E76Eu, Kk_06E824) < 0) return -1;          /* 0x06E76A jsr $6e824(pc) */
    if (call(m, r, 0x0006E772u, Kk_06F21A) < 0) return -1;          /* 0x06E76E jsr $6f21a(pc) */
    pop_long(m, r, &r->d[0]);                                       /* 0x06E772 movem.l (a7)+, d0 */
    if ((int16_t)(uint16_t)r->d[1] < 0) goto L_06E788;              /* 0x06E776..0x06E778 tst.w d1 ; bmi.b $6e788 */
    wr16(m, a5 + 0x6A77u, (uint16_t)r->d[1]);                       /* 0x06E77A move.w d1, $6a77(a5) */
    wr32(m, a5 + 0x6A8Au, r->a[0]);                                 /* 0x06E77E move.l a0, $6a8a(a5) */
    if (call(m, r, 0x0006E786u, Kk_06E858) < 0) return -1;          /* 0x06E782 jsr $6e858(pc) */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0002u)); /* 0x06E786 addq.w #$2, d0 */
L_06E788:
    return yield(m, r, 0x0001u, 0x0006E790u);                       /* 0x06E788..0x06E78C move.w #$1, -(a7) ; jsr $a86.w */
L_06E790:
    r->a[7] += 2u;                                                  /* 0x06E790 addq.l #$2, a7 */
    push_long(m, r, r->d[0]);                                       /* 0x06E792 movem.l d0, -(a7) */
    r->d[0] = rd32(m, a5 + 0x32ACu);                                /* 0x06E796 move.l $32ac(a5), d0 */
    r->a[0] = a5 + 0x31CCu;                                         /* 0x06E79A lea.l $31cc(a5), a0 */
    wr8(m, r->a[0] + 0x00F3u, (uint8_t)~rd8(m, r->a[0] + 0x00F3u)); /* 0x06E79E not.b $f3(a0) */
    wr8(m, r->a[0] + 0x00F4u, (uint8_t)~rd8(m, r->a[0] + 0x00F4u)); /* 0x06E7A2 not.b $f4(a0) */
    if (call(m, r, 0x0006E7AAu, Kk_06E824) < 0) return -1;          /* 0x06E7A6 jsr $6e824(pc) */
    if (call(m, r, 0x0006E7AEu, Kk_06F21A) < 0) return -1;          /* 0x06E7AA jsr $6f21a(pc) */
    pop_long(m, r, &r->d[0]);                                       /* 0x06E7AE movem.l (a7)+, d0 */
    if ((int16_t)(uint16_t)r->d[1] < 0) goto L_06E7C4;              /* 0x06E7B2..0x06E7B4 tst.w d1 ; bmi.b $6e7c4 */
    wr16(m, a5 + 0x6A72u, (uint16_t)r->d[1]);                       /* 0x06E7B6 move.w d1, $6a72(a5) */
    wr32(m, a5 + 0x6A86u, r->a[0]);                                 /* 0x06E7BA move.l a0, $6a86(a5) */
    if (call(m, r, 0x0006E7C2u, Kk_06E882) < 0) return -1;          /* 0x06E7BE jsr $6e882(pc) */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0001u)); /* 0x06E7C2 addq.w #$1, d0 */
L_06E7C4:
    return yield(m, r, 0x0001u, 0x0006E7CCu);                       /* 0x06E7C4..0x06E7C8 move.w #$1, -(a7) ; jsr $a86.w */
L_06E7CC:
    r->a[7] += 2u;                                                  /* 0x06E7CC addq.l #$2, a7 */
    if ((uint16_t)r->d[0] == 0u) goto L_06EC58;                     /* 0x06E7CE..0x06E7D0 tst.w d0 ; beq.w $6ec58 */
    wr8(m, a5 + 0x6A82u, 0x02u);                                    /* 0x06E7D4 move.b #$2, $6a82(a5) */
    wr8(m, a5 + 0x6A83u, 0x00u);                                    /* 0x06E7DA move.b #$0, $6a83(a5) */
    wr16(m, a5 + 0x6A84u, 0xFFFFu);                                 /* 0x06E7E0 move.w #$ffff, $6a84(a5) */
    if ((uint16_t)r->d[0] == 0x0001u) goto L_06E8AA;                /* 0x06E7E6..0x06E7EA cmpi.w #$1, d0 ; beq.w $6e8aa */
    wr8(m, a5 + 0x6A84u, 0x03u);                                    /* 0x06E7EE move.b #$3, $6a84(a5) */
    wr8(m, a5 + 0x6A85u, 0x00u);                                    /* 0x06E7F4 move.b #$0, $6a85(a5) */
    wr16(m, a5 + 0x6A82u, 0xFFFFu);                                 /* 0x06E7FA move.w #$ffff, $6a82(a5) */
    if ((uint16_t)r->d[0] == 0x0002u) goto L_06E8AA;                /* 0x06E800..0x06E804 cmpi.w #$2, d0 ; beq.w $6e8aa */
    wr8(m, a5 + 0x6A82u, 0x02u);                                    /* 0x06E808 move.b #$2, $6a82(a5) */
    wr8(m, a5 + 0x6A83u, 0x00u);                                    /* 0x06E80E move.b #$0, $6a83(a5) */
    wr8(m, a5 + 0x6A84u, 0x03u);                                    /* 0x06E814 move.b #$3, $6a84(a5) */
    wr8(m, a5 + 0x6A85u, 0x00u); goto L_06E8AA;                     /* 0x06E81A move.b #$0, $6a85(a5) ; 0x06E820 bra.w $6e8aa */
L_06E838:
    return yield(m, r, 0x0001u, 0x0006E840u);                       /* 0x06E838..0x06E83C move.w #$1, -(a7) ; jsr $a86.w */
L_06E840:
    r->a[7] += 2u;                                                  /* 0x06E840 addq.l #$2, a7 */
    if ((int8_t)rd8(m, a5 + 0x6A82u) < 0) goto L_06E84C;            /* 0x06E842..0x06E846 tst.b $6a82(a5) ; bmi.b $6e84c */
    if (call(m, r, 0x0006E84Cu, Kk_06E882) < 0) return -1;          /* 0x06E848 jsr $6e882(pc) */
L_06E84C:
    if ((int8_t)rd8(m, a5 + 0x6A84u) < 0) goto L_06E8AA;            /* 0x06E84C..0x06E850 tst.b $6a84(a5) ; bmi.b $6e8aa */
    if (call(m, r, 0x0006E856u, Kk_06E858) < 0) return -1; else goto L_06E8AA; /* 0x06E852 jsr $6e858(pc) ; 0x06E856 bra.b $6e8aa */
L_06E8AA:
    return yield(m, r, 0x0001u, 0x0006E8B2u);                       /* 0x06E8AA..0x06E8AE move.w #$1, -(a7) ; jsr $a86.w */
L_06E8B2:
    r->a[7] += 2u;                                                  /* 0x06E8B2 addq.l #$2, a7 */
    if ((int8_t)rd8(m, a5 + 0x6A82u) < 0) goto L_06E8DE;            /* 0x06E8B4..0x06E8B8 tst.b $6a82(a5) ; bmi.b $6e8de */
    wr8(m, a5 + 0x6A96u, 0x41u);                                    /* 0x06E8BA move.b #$41, $6a96(a5) */
    wr8(m, a5 + 0x6A97u, 0x20u);                                    /* 0x06E8C0 move.b #$20, $6a97(a5) */
    wr8(m, a5 + 0x6A98u, 0x20u);                                    /* 0x06E8C6 move.b #$20, $6a98(a5) */
    wr8(m, a5 + 0x6A99u, 0x2Fu);                                    /* 0x06E8CC move.b #$2f, $6a99(a5) */
    wr8(m, a5 + 0x6A9Au, 0x00u);                                    /* 0x06E8D2 move.b #$0, $6a9a(a5) */
    wr8(m, a5 + 0x6A90u, 0x03u);                                    /* 0x06E8D8 move.b #$3, $6a90(a5) */
L_06E8DE:
    if ((int8_t)rd8(m, a5 + 0x6A84u) < 0) goto L_06E908;            /* 0x06E8DE..0x06E8E2 tst.b $6a84(a5) ; bmi.b $6e908 */
    wr8(m, a5 + 0x6A9Eu, 0x41u);                                    /* 0x06E8E4 move.b #$41, $6a9e(a5) */
    wr8(m, a5 + 0x6A9Fu, 0x20u);                                    /* 0x06E8EA move.b #$20, $6a9f(a5) */
    wr8(m, a5 + 0x6AA0u, 0x20u);                                    /* 0x06E8F0 move.b #$20, $6aa0(a5) */
    wr8(m, a5 + 0x6AA1u, 0x2Fu);                                    /* 0x06E8F6 move.b #$2f, $6aa1(a5) */
    wr8(m, a5 + 0x6AA2u, 0x00u);                                    /* 0x06E8FC move.b #$0, $6aa2(a5) */
    wr8(m, a5 + 0x6A94u, 0x03u);                                    /* 0x06E902 move.b #$3, $6a94(a5) */
L_06E908:
    if ((int8_t)rd8(m, a5 + 0x6A82u) <= (int8_t)0x01u) goto L_06E91C; /* 0x06E908..0x06E90E cmpi.b #$1, $6a82(a5) ; ble.b $6e91c */
    r->d[6] = set_word(r->d[6], rd16(m, a5 + 0x6A72u));             /* 0x06E910 move.w $6a72(a5), d6 */
    r->a[0] = a5 + 0x6A7Eu;                                         /* 0x06E914 lea.l $6a7e(a5), a0 */
    if (call(m, r, 0x0006E91Cu, Kk_06F32E) < 0) return -1;          /* 0x06E918 jsr $6f32e(pc) */
L_06E91C:
    if ((int8_t)rd8(m, a5 + 0x6A84u) <= (int8_t)0x01u) goto L_06E930; /* 0x06E91C..0x06E922 cmpi.b #$1, $6a84(a5) ; ble.b $6e930 */
    r->d[6] = set_word(r->d[6], rd16(m, a5 + 0x6A77u));             /* 0x06E924 move.w $6a77(a5), d6 */
    r->a[0] = a5 + 0x6A80u;                                         /* 0x06E928 lea.l $6a80(a5), a0 */
    if (call(m, r, 0x0006E930u, Kk_06F32E) < 0) return -1;          /* 0x06E92C jsr $6f32e(pc) */
L_06E930:
    if ((int8_t)rd8(m, a5 + 0x6A82u) < 0) goto L_06E942;            /* 0x06E930..0x06E934 tst.b $6a82(a5) ; bmi.b $6e942 */
    r->d[6] = set_word(r->d[6], rd16(m, a5 + 0x6A72u));             /* 0x06E936 move.w $6a72(a5), d6 */
    r->a[0] = a5 + 0x6A72u;                                         /* 0x06E93A lea.l $6a72(a5), a0 */
    if (call(m, r, 0x0006E942u, Kk_06F262) < 0) return -1;          /* 0x06E93E jsr $6f262(pc) */
L_06E942:
    if ((int8_t)rd8(m, a5 + 0x6A84u) < 0) goto L_06E954;            /* 0x06E942..0x06E946 tst.b $6a84(a5) ; bmi.b $6e954 */
    r->d[6] = set_word(r->d[6], rd16(m, a5 + 0x6A77u));             /* 0x06E948 move.w $6a77(a5), d6 */
    r->a[0] = a5 + 0x6A77u;                                         /* 0x06E94C lea.l $6a77(a5), a0 */
    if (call(m, r, 0x0006E954u, Kk_06F262) < 0) return -1;          /* 0x06E950 jsr $6f262(pc) */
L_06E954:
    return yield(m, r, 0x0001u, 0x0006E95Cu);                       /* 0x06E954..0x06E958 move.w #$1, -(a7) ; jsr $a86.w */
L_06E95C:
    r->a[7] += 2u;                                                  /* 0x06E95C addq.l #$2, a7 */
    if ((int8_t)rd8(m, a5 + 0x6A82u) < 0) goto L_06E97C;            /* 0x06E95E..0x06E962 tst.b $6a82(a5) ; bmi.b $6e97c */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x6A72u));             /* 0x06E964 move.w $6a72(a5), d0 */
    if (call(m, r, 0x0006E96Eu, Kk_056C86) < 0) return -1;          /* 0x06E968 jsr $56c86.l */
    if (call(m, r, 0x0006E972u, Kk_06F3B6) < 0) return -1;          /* 0x06E96E jsr $6f3b6(pc) */
    wr32(m, a5 + 0x6A72u, r->d[0]);                                 /* 0x06E972 move.l d0, $6a72(a5) */
    wr8(m, a5 + 0x6A72u, 0x00u);                                    /* 0x06E976 move.b #$0, $6a72(a5) */
L_06E97C:
    if ((int8_t)rd8(m, a5 + 0x6A84u) < 0) goto L_06E99A;            /* 0x06E97C..0x06E980 tst.b $6a84(a5) ; bmi.b $6e99a */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x6A77u));             /* 0x06E982 move.w $6a77(a5), d0 */
    if (call(m, r, 0x0006E98Cu, Kk_056C86) < 0) return -1;          /* 0x06E986 jsr $56c86.l */
    if (call(m, r, 0x0006E990u, Kk_06F3B6) < 0) return -1;          /* 0x06E98C jsr $6f3b6(pc) */
    wr32(m, a5 + 0x6A77u, r->d[0]);                                 /* 0x06E990 move.l d0, $6a77(a5) */
    wr8(m, a5 + 0x6A77u, 0x00u);                                    /* 0x06E994 move.b #$0, $6a77(a5) */
L_06E99A:
    return yield(m, r, 0x0001u, 0x0006E9A2u);                       /* 0x06E99A..0x06E99E move.w #$1, -(a7) ; jsr $a86.w */
L_06E9A2:
    r->a[7] += 2u;                                                  /* 0x06E9A2 addq.l #$2, a7 */
    if ((int8_t)rd8(m, a5 + 0x6AAAu) < 0) goto L_06E9E0;            /* 0x06E9A4..0x06E9A8 tst.b $6aaa(a5) ; bmi.b $6e9e0 */
    r->a[0] = 0x0006D5C2u;                                          /* 0x06E9AA lea.l $6d5c2.l, a0 */
    r->d[0] = 0x05E0001Fu;                                          /* 0x06E9B0 move.l #$5e0001f, d0 */
    if (call(m, r, 0x0006E9BCu, Kk_0027FA) < 0) return -1;          /* 0x06E9B6 jsr $27fa.l */
    r->a[0] = 0x0006D5C2u;                                          /* 0x06E9BC lea.l $6d5c2.l, a0 */
    r->d[0] = 0x05C0001Fu;                                          /* 0x06E9C2 move.l #$5c0001f, d0 */
    if (call(m, r, 0x0006E9CEu, Kk_0027FA) < 0) return -1;          /* 0x06E9C8 jsr $27fa.l */
    r->a[0] = 0x0006D602u;                                          /* 0x06E9CE lea.l $6d602.l, a0 */
    r->d[0] = 0x15A0001Fu;                                          /* 0x06E9D4 move.l #$15a0001f, d0 */
    if (call(m, r, 0x0006E9E0u, Kk_0027FA) < 0) return -1;          /* 0x06E9DA jsr $27fa.l */
L_06E9E0:
    return yield(m, r, 0x0001u, 0x0006E9E8u);                       /* 0x06E9E0..0x06E9E4 move.w #$1, -(a7) ; jsr $a86.w */
L_06E9E8:
    r->a[7] += 2u;                                                  /* 0x06E9E8 addq.l #$2, a7 */
L_06E9EA:
    if ((int8_t)rd8(m, a5 + 0x6A82u) < 0) goto L_06EAA6;            /* 0x06E9EA..0x06E9EE tst.b $6a82(a5) ; bmi.w $6eaa6 */
    if (call(m, r, 0x0006E9F6u, Kk_06ECEA) < 0) return -1;          /* 0x06E9F2 jsr $6ecea(pc) */
    if (call(m, r, 0x0006E9FAu, Kk_06ECFC) < 0) return -1;          /* 0x06E9F6 jsr $6ecfc(pc) */
    if (rd8(m, a5 + 0x6AAAu) != 0u) goto L_06EAA2;                  /* 0x06E9FA..0x06E9FE tst.b $6aaa(a5) ; bne.w $6eaa2 */
    if ((int8_t)rd8(m, a5 + 0x6A83u) < 0) goto L_06EAA2;            /* 0x06EA02..0x06EA06 tst.b $6a83(a5) ; bmi.w $6eaa2 */
    if (rd16(m, a5 + 0x6A70u) != 0x0384u) goto L_06EA1A;            /* 0x06EA0A..0x06EA10 cmpi.w #$384, $6a70(a5) ; bne.b $6ea1a */
    if (rd8(m, a5 + 0x6AA8u) == 0u) goto L_06EA8E;                  /* 0x06EA12..0x06EA16 tst.b $6aa8(a5) ; beq.w $6ea8e */
L_06EA1A:
    r->d[0] = set_byte(r->d[0], 0x00u);                             /* 0x06EA1A move.b #$0, d0 */
    if (call(m, r, 0x0006EA22u, Kk_06F17E) < 0) return -1;          /* 0x06EA1E jsr $6f17e(pc) */
    if ((uint8_t)r->d[0] == 0u) goto L_06EA52;                      /* 0x06EA22..0x06EA24 tst.b d0 ; beq.b $6ea52 */
    if ((int8_t)(uint8_t)r->d[0] >= 0) goto L_06EA48;               /* 0x06EA26 bpl.b $6ea48 */
    r->d[0] = set_byte(r->d[0], rd8(m, a5 + 0x138Bu));              /* 0x06EA28 move.b $138b(a5), d0 */
    if (call(m, r, 0x0006EA30u, Kk_06F1F6) < 0) return -1;          /* 0x06EA2C jsr $6f1f6(pc) */
    r->a[0] = a5 + 0x6A96u;                                         /* 0x06EA30 lea.l $6a96(a5), a0 */
    r->a[1] = a5 + 0x6A8Eu;                                         /* 0x06EA34 lea.l $6a8e(a5), a1 */
    if (call(m, r, 0x0006EA3Cu, Kk_06F0A8) < 0) return -1;          /* 0x06EA38 jsr $6f0a8(pc) */
    wr16(m, a5 + 0x6A8Eu, 0u);                                      /* 0x06EA3C clr.w $6a8e(a5) */
    wr8(m, a5 + 0x6AA8u, 0x2Fu); goto L_06EA5C;                     /* 0x06EA40 move.b #$2f, $6aa8(a5) ; 0x06EA46 bra.b $6ea5c */
L_06EA48:
    r->a[0] = a5 + 0x6A8Eu;                                         /* 0x06EA48 lea.l $6a8e(a5), a0 */
    if (call(m, r, 0x0006EA50u, Kk_06F34E) < 0) return -1; else goto L_06EA5C; /* 0x06EA4C jsr $6f34e(pc) ; 0x06EA50 bra.b $6ea5c */
L_06EA52:
    wr8(m, a5 + 0x6AA8u, 0x2Fu);                                    /* 0x06EA52 move.b #$2f, $6aa8(a5) */
    wr16(m, a5 + 0x6A8Eu, 0u);                                      /* 0x06EA58 clr.w $6a8e(a5) */
L_06EA5C:
    r->a[0] = a5 + 0x138Au;                                         /* 0x06EA5C lea.l $138a(a5), a0 */
    r->a[1] = a5 + 0x138Eu;                                         /* 0x06EA60 lea.l $138e(a5), a1 */
    if (call(m, r, 0x0006EA6Au, Kk_06F376) < 0) return -1;          /* 0x06EA64 jsr $6f376.l */
    if ((int8_t)r->d[0] < 0) goto L_06EAA2;                         /* 0x06EA6A bmi.b $6eaa2 (N of the final move.b #$ff/#0, d0) */
    wr8(m, a5 + 0x6AA8u, 0x2Fu);                                    /* 0x06EA6C move.b #$2f, $6aa8(a5) */
    if ((rd8(m, a5 + 0x138Bu) & 0x80u) == 0u) goto L_06EA8E;        /* 0x06EA72..0x06EA78 btst.b #$7, $138b(a5) ; beq.b $6ea8e */
    r->a[0] = a5 + 0x6A8Eu;                                         /* 0x06EA7A lea.l $6a8e(a5), a0 */
    r->a[1] = a5 + 0x6A96u;                                         /* 0x06EA7E lea.l $6a96(a5), a1 */
    if (call(m, r, 0x0006EA86u, Kk_06ED56) < 0) return -1;          /* 0x06EA82 jsr $6ed56(pc) */
    wr16(m, a5 + 0x6A8Eu, 0u);                                      /* 0x06EA86 clr.w $6a8e(a5) */
    if ((uint8_t)r->d[0] != 0u) goto L_06EAA2;                      /* 0x06EA8A..0x06EA8C tst.b d0 ; bne.b $6eaa2 */
L_06EA8E:
    wr16(m, a5 + 0x6A8Eu, 0u);                                      /* 0x06EA8E clr.w $6a8e(a5) */
    wr8(m, a5 + 0x6A83u, 0xFFu);                                    /* 0x06EA92 move.b #$ff, $6a83(a5) */
    wr8(m, a5 + 0x6A99u, 0x20u);                                    /* 0x06EA98 move.b #$20, $6a99(a5) */
    if (call(m, r, 0x0006EAA2u, Kk_06EC90) < 0) return -1;          /* 0x06EA9E jsr $6ec90(pc) */
L_06EAA2:
    if (call(m, r, 0x0006EAA6u, Kk_06ED0E) < 0) return -1;          /* 0x06EAA2 jsr $6ed0e(pc) */
L_06EAA6:
    if ((int8_t)rd8(m, a5 + 0x6A84u) < 0) goto L_06EB6A;            /* 0x06EAA6..0x06EAAA tst.b $6a84(a5) ; bmi.w $6eb6a */
    if (call(m, r, 0x0006EAB2u, Kk_06ED20) < 0) return -1;          /* 0x06EAAE jsr $6ed20(pc) */
    if (call(m, r, 0x0006EAB6u, Kk_06ED32) < 0) return -1;          /* 0x06EAB2 jsr $6ed32(pc) */
    if (rd8(m, a5 + 0x6AAAu) != 0u) goto L_06EB66;                  /* 0x06EAB6..0x06EABA tst.b $6aaa(a5) ; bne.w $6eb66 */
    if (rd16(m, a5 + 0x6A70u) != 0x0384u) goto L_06EACE;            /* 0x06EABE..0x06EAC4 cmpi.w #$384, $6a70(a5) ; bne.b $6eace */
    if (rd8(m, a5 + 0x6AA9u) == 0u) goto L_06EB46;                  /* 0x06EAC6..0x06EACA tst.b $6aa9(a5) ; beq.w $6eb46 */
L_06EACE:
    if ((int8_t)rd8(m, a5 + 0x6A85u) < 0) goto L_06EB66;            /* 0x06EACE..0x06EAD2 tst.b $6a85(a5) ; bmi.w $6eb66 */
    r->d[0] = set_byte(r->d[0], 0x01u);                             /* 0x06EAD6 move.b #$1, d0 */
    if (call(m, r, 0x0006EADEu, Kk_06F17E) < 0) return -1;          /* 0x06EADA jsr $6f17e(pc) */
    if ((uint8_t)r->d[0] == 0u) goto L_06EB0A;                      /* 0x06EADE..0x06EAE0 tst.b d0 ; beq.b $6eb0a */
    if ((int8_t)(uint8_t)r->d[0] >= 0) goto L_06EB00;               /* 0x06EAE2 bpl.b $6eb00 */
    r->d[0] = set_byte(r->d[0], rd8(m, a5 + 0x138Du));              /* 0x06EAE4 move.b $138d(a5), d0 */
    if (call(m, r, 0x0006EAECu, Kk_06F1F6) < 0) return -1;          /* 0x06EAE8 jsr $6f1f6(pc) */
    r->a[0] = a5 + 0x6A9Eu;                                         /* 0x06EAEC lea.l $6a9e(a5), a0 */
    r->a[1] = a5 + 0x6A92u;                                         /* 0x06EAF0 lea.l $6a92(a5), a1 */
    if (call(m, r, 0x0006EAF8u, Kk_06F0A8) < 0) return -1;          /* 0x06EAF4 jsr $6f0a8(pc) */
    wr8(m, a5 + 0x6AA9u, 0x2Fu); goto L_06EB0A;                     /* 0x06EAF8 move.b #$2f, $6aa9(a5) ; 0x06EAFE bra.b $6eb0a */
L_06EB00:
    r->a[0] = a5 + 0x6A92u;                                         /* 0x06EB00 lea.l $6a92(a5), a0 */
    if (call(m, r, 0x0006EB08u, Kk_06F34E) < 0) return -1; else goto L_06EB14; /* 0x06EB04 jsr $6f34e(pc) ; 0x06EB08 bra.b $6eb14 */
L_06EB0A:
    wr8(m, a5 + 0x6AA9u, 0x2Fu);                                    /* 0x06EB0A move.b #$2f, $6aa9(a5) */
    wr16(m, a5 + 0x6A92u, 0u);                                      /* 0x06EB10 clr.w $6a92(a5) */
L_06EB14:
    r->a[0] = a5 + 0x138Cu;                                         /* 0x06EB14 lea.l $138c(a5), a0 */
    r->a[1] = a5 + 0x1390u;                                         /* 0x06EB18 lea.l $1390(a5), a1 */
    if (call(m, r, 0x0006EB22u, Kk_06F376) < 0) return -1;          /* 0x06EB1C jsr $6f376.l */
    if ((int8_t)r->d[0] < 0) goto L_06EB66;                         /* 0x06EB22 bmi.b $6eb66 */
    wr8(m, a5 + 0x6AA9u, 0x2Fu);                                    /* 0x06EB24 move.b #$2f, $6aa9(a5) */
    if ((rd8(m, a5 + 0x138Du) & 0x80u) == 0u) goto L_06EB46;        /* 0x06EB2A..0x06EB30 btst.b #$7, $138d(a5) ; beq.b $6eb46 */
    r->a[0] = a5 + 0x6A92u;                                         /* 0x06EB32 lea.l $6a92(a5), a0 */
    r->a[1] = a5 + 0x6A9Eu;                                         /* 0x06EB36 lea.l $6a9e(a5), a1 */
    if (call(m, r, 0x0006EB3Eu, Kk_06ED56) < 0) return -1;          /* 0x06EB3A jsr $6ed56(pc) */
    wr16(m, a5 + 0x6A92u, 0u);                                      /* 0x06EB3E clr.w $6a92(a5) */
    if ((int8_t)(uint8_t)r->d[0] < 0) goto L_06EB66;                /* 0x06EB42..0x06EB44 tst.b d0 ; bmi.b $6eb66 */
L_06EB46:
    wr8(m, a5 + 0x6A85u, 0xFFu);                                    /* 0x06EB46 move.b #$ff, $6a85(a5) */
    wr8(m, a5 + 0x6AA1u, 0x20u);                                    /* 0x06EB4C move.b #$20, $6aa1(a5) */
    r->a[0] = 0x0006D542u;                                          /* 0x06EB52 lea.l $6d542.l, a0 */
    r->d[0] = 0x05C0001Fu;                                          /* 0x06EB58 move.l #$5c0001f, d0 */
    if (call(m, r, 0x0006EB62u, Kk_06EC90) < 0) return -1;          /* 0x06EB5E jsr $6ec90(pc) */
    wr16(m, a5 + 0x6A92u, 0u);                                      /* 0x06EB62 clr.w $6a92(a5) */
L_06EB66:
    if (call(m, r, 0x0006EB6Au, Kk_06ED44) < 0) return -1;          /* 0x06EB66 jsr $6ed44(pc) */
L_06EB6A:
    return yield(m, r, 0x0001u, 0x0006EB72u);                       /* 0x06EB6A..0x06EB6E move.w #$1, -(a7) ; jsr $a86.w */
L_06EB72:
    r->a[7] += 2u;                                                  /* 0x06EB72 addq.l #$2, a7 */
    if ((int8_t)rd8(m, a5 + 0x6A83u) >= 0) goto L_06EB80;           /* 0x06EB74..0x06EB78 tst.b $6a83(a5) ; bpl.b $6eb80 */
    if ((int8_t)rd8(m, a5 + 0x6A85u) < 0) goto L_06EB8A;            /* 0x06EB7A..0x06EB7E tst.b $6a85(a5) ; bmi.b $6eb8a */
L_06EB80:
    wr16(m, a5 + 0x6A70u, (uint16_t)(rd16(m, a5 + 0x6A70u) - 0x0001u)); /* 0x06EB80 subq.w #$1, $6a70(a5) */
    if (rd16(m, a5 + 0x6A70u) != 0u) goto L_06E9EA;                 /* 0x06EB84..0x06EB86 beq.b $6eb8a ; bra.w $6e9ea */
L_06EB8A:
    r->a[0] = 0x0006D542u;                                          /* 0x06EB8A lea.l $6d542.l, a0 */
    r->d[0] = 0x05C0001Fu;                                          /* 0x06EB90 move.l #$5c0001f, d0 */
    if (call(m, r, 0x0006EB9Cu, Kk_0027FA) < 0) return -1;          /* 0x06EB96 jsr $27fa.l */
    r->a[0] = 0x0006D542u;                                          /* 0x06EB9C lea.l $6d542.l, a0 */
    r->d[0] = 0x05E0001Fu;                                          /* 0x06EBA2 move.l #$5e0001f, d0 */
    if (call(m, r, 0x0006EBAEu, Kk_0027FA) < 0) return -1;          /* 0x06EBA8 jsr $27fa.l */
    r->a[0] = 0x0006D582u;                                          /* 0x06EBAE lea.l $6d582.l, a0 */
    r->d[0] = 0x15A0001Fu;                                          /* 0x06EBB4 move.l #$15a0001f, d0 */
    if (call(m, r, 0x0006EBC0u, Kk_0027FA) < 0) return -1;          /* 0x06EBBA jsr $27fa.l */
    if ((int8_t)rd8(m, a5 + 0x6A82u) < 0) goto L_06EBCE;            /* 0x06EBC0..0x06EBC4 tst.b $6a82(a5) ; bmi.b $6ebce */
    r->a[0] = a5 + 0x6A96u;                                         /* 0x06EBC6 lea.l $6a96(a5), a0 */
    if (call(m, r, 0x0006EBCEu, Kk_06EDE6) < 0) return -1;          /* 0x06EBCA jsr $6ede6(pc) */
L_06EBCE:
    if ((int8_t)rd8(m, a5 + 0x6A84u) < 0) goto L_06EBDC;            /* 0x06EBCE..0x06EBD2 tst.b $6a84(a5) ; bmi.b $6ebdc */
    r->a[0] = a5 + 0x6A9Eu;                                         /* 0x06EBD4 lea.l $6a9e(a5), a0 */
    if (call(m, r, 0x0006EBDCu, Kk_06EDE6) < 0) return -1;          /* 0x06EBD8 jsr $6ede6(pc) */
L_06EBDC:
    wr16(m, a5 + 0x6A8Eu, 0u);                                      /* 0x06EBDC clr.w $6a8e(a5) */
    wr16(m, a5 + 0x6A92u, 0u);                                      /* 0x06EBE0 clr.w $6a92(a5) */
    r->d[0] = set_word(r->d[0], 0x003Cu);                           /* 0x06EBE4 move.w #$3c, d0 */
L_06EBE8:
    push_long(m, r, r->d[0]);                                       /* 0x06EBE8 movem.l d0, -(a7) */
    if ((int8_t)rd8(m, a5 + 0x6A82u) < 0) goto L_06EC00;            /* 0x06EBEC..0x06EBF0 tst.b $6a82(a5) ; bmi.w $6ec00 */
    if (call(m, r, 0x0006EBF8u, Kk_06ECEA) < 0) return -1;          /* 0x06EBF4 jsr $6ecea(pc) */
    if (call(m, r, 0x0006EBFCu, Kk_06ECFC) < 0) return -1;          /* 0x06EBF8 jsr $6ecfc(pc) */
    if (call(m, r, 0x0006EC00u, Kk_06ED0E) < 0) return -1;          /* 0x06EBFC jsr $6ed0e(pc) */
L_06EC00:
    if ((int8_t)rd8(m, a5 + 0x6A84u) < 0) goto L_06EC12;            /* 0x06EC00..0x06EC04 tst.b $6a84(a5) ; bmi.b $6ec12 */
    if (call(m, r, 0x0006EC0Au, Kk_06ED20) < 0) return -1;          /* 0x06EC06 jsr $6ed20(pc) */
    if (call(m, r, 0x0006EC0Eu, Kk_06ED32) < 0) return -1;          /* 0x06EC0A jsr $6ed32(pc) */
    if (call(m, r, 0x0006EC12u, Kk_06ED44) < 0) return -1;          /* 0x06EC0E jsr $6ed44(pc) */
L_06EC12:
    return yield(m, r, 0x0001u, 0x0006EC1Au);                       /* 0x06EC12..0x06EC16 move.w #$1, -(a7) ; jsr $a86.w */
L_06EC1A:
    r->a[7] += 2u;                                                  /* 0x06EC1A addq.l #$2, a7 */
    pop_long(m, r, &r->d[0]);                                       /* 0x06EC1C movem.l (a7)+, d0 */
    if (dbra(&r->d[0])) goto L_06EBE8;                              /* 0x06EC20 dbra d0, $6ebe8 */
    if ((int8_t)rd8(m, a5 + 0x6A82u) < 0) goto L_06EC3E;            /* 0x06EC24..0x06EC28 tst.b $6a82(a5) ; bmi.b $6ec3e */
    r->a[0] = rd32(m, a5 + 0x6A86u);                                /* 0x06EC2A movea.l $6a86(a5), a0 */
    wr8(m, r->a[0], rd8(m, a5 + 0x6A96u));                          /* 0x06EC2E move.b $6a96(a5), (a0) */
    wr8(m, r->a[0] + 0x0001u, rd8(m, a5 + 0x6A97u));                /* 0x06EC32 move.b $6a97(a5), $1(a0) */
    wr8(m, r->a[0] + 0x0002u, rd8(m, a5 + 0x6A98u));                /* 0x06EC38 move.b $6a98(a5), $2(a0) */
L_06EC3E:
    if ((int8_t)rd8(m, a5 + 0x6A84u) < 0) goto L_06EC58;            /* 0x06EC3E..0x06EC42 tst.b $6a84(a5) ; bmi.b $6ec58 */
    r->a[0] = rd32(m, a5 + 0x6A8Au);                                /* 0x06EC44 movea.l $6a8a(a5), a0 */
    wr8(m, r->a[0], rd8(m, a5 + 0x6A9Eu));                          /* 0x06EC48 move.b $6a9e(a5), (a0) */
    wr8(m, r->a[0] + 0x0001u, rd8(m, a5 + 0x6A9Fu));                /* 0x06EC4C move.b $6a9f(a5), $1(a0) */
    wr8(m, r->a[0] + 0x0002u, rd8(m, a5 + 0x6AA0u));                /* 0x06EC52 move.b $6aa0(a5), $2(a0) */
L_06EC58:
    wr8(m, a5 + 0x6AAAu, 0x00u);                                    /* 0x06EC58 move.b #$0, $6aaa(a5) */
    pop_long(m, r, &r->d[0]);                                       /* 0x06EC5E movem.l (a7)+, d0-d7/a0-a4 */
    pop_long(m, r, &r->d[1]);
    pop_long(m, r, &r->d[2]);
    pop_long(m, r, &r->d[3]);
    pop_long(m, r, &r->d[4]);
    pop_long(m, r, &r->d[5]);
    pop_long(m, r, &r->d[6]);
    pop_long(m, r, &r->d[7]);
    pop_long(m, r, &r->a[0]);
    pop_long(m, r, &r->a[1]);
    pop_long(m, r, &r->a[2]);
    pop_long(m, r, &r->a[3]);
    pop_long(m, r, &r->a[4]);
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                        /* 0x06EC62 rts */
    return 0;
}
