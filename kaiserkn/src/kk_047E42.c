/* ROM 0x047E42: update scrolling background layer A2 and enqueue newly revealed tilemap columns. */
#include "kk_auto.h"

/* 68020 divs.w: quotient in the low word, remainder in the high word; returns 1 (register kept) on overflow. */
static int divs_w(uint32_t *d, uint16_t by)
{
    int64_t n = (int32_t)*d, q = n / (int16_t)by;
    if (q < -32768 || q > 32767) return 1;
    *d = ((uint32_t)(n % (int16_t)by) << 16) | (uint16_t)q;
    return 0;
}


/* ROM 0x047F78: queue the tilemap columns D0..D1 of every row of layer A0. */
static int tail_047F78(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[2]);                                           /* 0x047F78 move.l a2,-(a7) */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x6u));               /* 0x047F7A move.w $6(a4),d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] - 0x0001u)); /* 0x047F7E subq.w #1,d4 */
    r->d[7] = set_word(r->d[7], rd16(m, r->a[4] + 0x4u));               /* 0x047F80 move.w $4(a4),d7 */
    r->d[6] = 0u;                                                       /* 0x047F84 moveq #$0,d6 */
    r->a[6] = r->a[0];                                                  /* 0x047F86 movea.l a0,a6 */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[1]);                     /* 0x047F88 move.w d1,d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] - (uint16_t)r->d[0])); /* 0x047F8A sub.w d0,d3 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[1]);                     /* 0x047F8C move.w d1,d5 */
    r->d[6] = set_word(r->d[6], (uint16_t)r->d[1]);                     /* 0x047F8E move.w d1,d6 */
    divs_w(&r->d[6], (uint16_t)r->d[7]);                          /* 0x047F90 divs.w d7,d6 */
    r->d[6] = (r->d[6] >> 16) | (r->d[6] << 16);                        /* 0x047F92 swap d6 */
    if ((int32_t)r->d[6] >= 0) goto L_047F98;                           /* 0x047F94 bpl $47f98 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + (uint16_t)r->d[7])); /* 0x047F96 add.w d7,d6 */
L_047F98:
    r->d[4] = (r->d[4] >> 16) | (r->d[4] << 16);                        /* 0x047F98 swap d4 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[6]);                     /* 0x047F9A move.w d6,d2 */
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[3]);                     /* 0x047F9C move.w d3,d4 */
    r->a[2] = rd32(m, r->a[6]);                                         /* 0x047F9E movea.l (a6),a2 */
    r->a[3] = r->a[6] + 0x8u + (uint32_t)(int32_t)(int16_t)r->d[2] * 4u; /* 0x047FA0 lea $8(a6,d2.w*4),a3 */
    goto L_047FB0;                                                      /* 0x047FA4 bra $47fb0 */
L_047FA6:
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - 0x0001u)); /* 0x047FA6 subq.w #1,d2 */
    if ((int16_t)(uint16_t)r->d[2] >= 0) goto L_047FB0;                 /* 0x047FA8 bpl $47fb0 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[7])); /* 0x047FAA add.w d7,d2 */
    r->a[3] = r->a[6] + 0x8u + (uint32_t)(int32_t)(int16_t)r->d[2] * 4u; /* 0x047FAC lea $8(a6,d2.w*4),a3 */
L_047FB0:
    r->a[3] -= 4u; r->d[0] = rd32(m, r->a[3]);                          /* 0x047FB0 move.l -(a3),d0 */
    if (r->d[0] == 0u) goto L_047FC4;                                   /* 0x047FB2 beq $47fc4 */
    r->a[1] = r->d[0];                                                  /* 0x047FB4 movea.l d0,a1 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] & 0x000Fu)); /* 0x047FB6 andi.w #$f,d5 */
    r->a[0] = r->a[2] + 0x8u + (uint32_t)(int32_t)(int16_t)r->d[5] * 8u; /* 0x047FBA lea $8(a2,d5.w*8),a0 */
    push_long(m, r, 0x00047FC4u); if (Kk_00407A(m, r) < 0) return -1;   /* 0x047FBE jsr $407a.l */
L_047FC4:
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] - 0x0001u)); /* 0x047FC4 subq.w #1,d5 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] - 1u));              /* 0x047FC6 dbra d4,$47fa6 */
    if ((uint16_t)r->d[4] != 0xFFFFu) goto L_047FA6;                    /* dbra taken */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] + (uint16_t)r->d[3])); /* 0x047FCA add.w d3,d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] + 0x0001u)); /* 0x047FCC addq.w #1,d5 */
    r->a[6] = r->a[6] + 0x4u + (uint32_t)(int32_t)(int16_t)r->d[7] * 4u; /* 0x047FCE lea $4(a6,d7.w*4),a6 */
    r->d[4] = (r->d[4] >> 16) | (r->d[4] << 16);                        /* 0x047FD2 swap d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] - 1u));              /* 0x047FD4 dbra d4,$47f98 */
    if ((uint16_t)r->d[4] != 0xFFFFu) goto L_047F98;                    /* dbra taken */
    r->a[2] = rd32(m, r->a[7]); r->a[7] += 4u;                          /* 0x047FD8 movea.l (a7)+,a2 */
    r->d[0] = 0u;                                                       /* 0x047FDA moveq #$0,d0 */
    r->a[7] += 4u; return 0;                                            /* 0x047FDC rts */
}

/* ROM 0x047F3C: new scroll position D0: redraw only the columns that became visible. */
static int tail_047F3C(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x8u));               /* 0x047F3C move.w $8(a4),d1 */
    wr16(m, r->a[4] + 0x8u, (uint16_t)r->d[0]);                         /* 0x047F40 move.w d0,$8(a4) */
    if ((int16_t)r->d[0] < (int16_t)r->d[1]) goto L_047F68;             /* 0x047F44 cmp.w d1,d0; 0x047F46 blt $47f68 */
    if ((uint16_t)r->d[0] != (uint16_t)r->d[1]) goto L_047F52;          /* 0x047F48 bne $47f52 */
L_047F4A:
    wr32(m, r->a[4], 0x7FFF8000u);                                      /* 0x047F4A move.l #$7fff8000,(a4) */
    r->a[7] += 4u; return 0;                                            /* 0x047F50 rts */
L_047F52:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x013Fu)); /* 0x047F52 addi.w #$13f,d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x013Fu)); /* 0x047F56 addi.w #$13f,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)r->d[0] >> 5));     /* 0x047F5A asr.w #5,d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((int16_t)r->d[1] >> 5));     /* 0x047F5C asr.w #5,d1 */
    if ((uint16_t)r->d[0] == (uint16_t)r->d[1]) goto L_047F4A;          /* 0x047F5E cmp.w d1,d0; 0x047F60 beq $47f4a */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0001u)); /* 0x047F62 addq.w #1,d1 */
    { uint32_t v = r->d[0]; r->d[0] = r->d[1]; r->d[1] = v; }           /* 0x047F64 exg d0,d1 */
    goto L_047F72;                                                      /* 0x047F66 bra $47f72 */
L_047F68:
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)r->d[0] >> 5));     /* 0x047F68 asr.w #5,d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((int16_t)r->d[1] >> 5));     /* 0x047F6A asr.w #5,d1 */
    if ((uint16_t)r->d[1] == (uint16_t)r->d[0]) goto L_047F4A;          /* 0x047F6C cmp.w d0,d1; 0x047F6E beq $47f4a */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 0x0001u)); /* 0x047F70 subq.w #1,d1 */
L_047F72:
    wr16(m, r->a[4], (uint16_t)r->d[0]);                                /* 0x047F72 move.w d0,(a4) */
    wr16(m, r->a[4] + 0x2u, (uint16_t)r->d[1]);                         /* 0x047F74 move.w d1,$2(a4) */
    return tail_047F78(m, r);
}

/* ROM 0x047E24: full redraw from the scroll script. */
static int tail_047E24(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], 0u);                                    /* 0x047E24 clr.w d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[5] + 0x5EA1u);      /* 0x047E26 move.b $5ea1(a5),d0 */
    r->a[0] = rd32(m, r->a[4] + 0xAu);                                  /* 0x047E2A movea.l $a(a4),a0 */
    r->a[1] = rd32(m, r->a[2] - 0x8u);                                  /* 0x047E2E movea.l -$8(a2),a1 */
    push_long(m, r, 0x00047E36u); if (Kk_047FDE(m, r) < 0) return -1;   /* 0x047E32 jsr $47fde(pc) */
    push_long(m, r, 0x00047E3Au); if (Kk_047EF2(m, r) < 0) return -1;   /* 0x047E36 jsr $47ef2(pc) */
    r->a[0] = rd32(m, r->a[4] + 0xAu);                                  /* 0x047E3A movea.l $a(a4),a0 */
    return Kk_047F2A(m, r);                                           /* 0x047E3E bra $47f2a */
}

/* ROM 0x047EA8: load the layer again from the position byte A5+0x5EA1 */
static int tail_047EA8(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], 0u);                                    /* 0x047EA8 clr.w d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[5] + 0x5EA1u);      /* 0x047EAA move.b $5ea1(a5),d0 */
    r->a[0] = rd32(m, r->a[4] + 0xAu);                                  /* 0x047EAE movea.l $a(a4),a0 */
    r->a[1] = rd32(m, r->a[2] - 0x8u);                                  /* 0x047EB2 movea.l -$8(a2),a1 */
    push_long(m, r, 0x00047EBAu); if (Kk_047FDE(m, r) < 0) return -1;   /* 0x047EB6 jsr $47fde(pc) */
    r->d[0] = set_word(r->d[0], rd16(m, rd32(m, r->a[4] + 0xEu)));      /* 0x047EBA move.w ([$e,a4],$0),d0 */
    r->d[1] = set_word(r->d[1], rd16(m, rd32(m, r->a[4] + 0x12u)));     /* 0x047EC0 move.w ([$12,a4],$0),d1 */
    r->a[0] = rd32(m, r->a[4] + 0xAu);                                  /* 0x047EC6 movea.l $a(a4),a0 */
    return Kk_047F2A(m, r);                                           /* 0x047ECA bra $47f2a */
}

/* ROM 0x047ECE: frame handler of the layer set up at 0x047E66: positions from the variables of the record instead of the scroll */
static int sKk_047ECE(const f3mem_t *m, f3regs_t *r)
{
    r->a[4] = rd32(m, r->a[2]);                                         /* 0x047ECE movea.l (a2),a4 */
    if ((int16_t)rd16(m, r->a[5] + 0x5EA0u) < 0) return tail_047EA8(m, r); /* 0x047ED0 tst.w $5ea0(a5); 0x047ED4 bmi $47ea8 */
    r->d[0] = set_word(r->d[0], rd16(m, rd32(m, r->a[4] + 0xEu)));      /* 0x047ED6 move.w ([$e,a4],$0),d0 */
    r->d[1] = set_word(r->d[1], rd16(m, rd32(m, r->a[4] + 0x12u)));     /* 0x047EDC move.w ([$12,a4],$0),d1 */
    r->a[0] = rd32(m, r->a[4] + 0xAu);                                  /* 0x047EE2 movea.l $a(a4),a0 */
    if (rd8(m, r->a[5] + 0x6176u) != 0u) return Kk_047F2A(m, r);      /* 0x047EE6 tst.b $6176(a5); 0x047EEA bne $47f2a */
    return tail_047F3C(m, r);                                           /* 0x047EEE bra $47f3c */
}

/* 0x047E56..0x047E62: two more entry stubs like 0x047E66 (tables 0x047DAA, 0x047DBA); no pointer or branch in the ROM
 * reaches them (dead code, not counted) */
int Kk_047E42(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x00047ECEu) {
        const uint32_t ret = rd32(m, r->a[7]);
        const int rc = sKk_047ECE(m, r);
        if (rc == 0) r->pc = ret;
        return rc;
    }
    r->a[4] = rd32(m, r->a[2]);                                         /* 0x047E42 movea.l (a2),a4 */
    if ((int16_t)rd16(m, r->a[5] + 0x5EA0u) < 0) return tail_047E24(m, r); /* 0x047E44 tst.w $5ea0(a5); 0x047E48 bmi $47e24 */
    push_long(m, r, 0x00047E4Eu); if (Kk_047EF2(m, r) < 0) return -1;   /* 0x047E4A jsr $47ef2(pc) */
    r->a[0] = rd32(m, r->a[4] + 0xAu);                                  /* 0x047E4E movea.l $a(a4),a0 */
    return tail_047F3C(m, r);                                           /* 0x047E52 bra $47f3c */
}
