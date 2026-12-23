/* ROM 0x04435C: task: animation and pattern viewer with the menu HIT / ATK / 2DISP / CROSS (nothing in the ROM starts it; checked by setting the PC). 0x044B84 ("dx:", "dy:") and 0x044DBC ("ANM-COUNT:", "A4=") are parts that nothing calls */
#include "kk_auto.h"

/* DATA 0x04469E-0x0446AD: 4 addresses, base of the jmp ([$4469e,pc,d7.w*4]) at 0x0446AE */
/* DATA 0x044E1A-0x044E31: 4 rows of 3 cells of the menu frame, read through lea at 0x044EA0, 0x044EA6, 0x044EAC and 0x044EB2 */
/* 68020 divu.w: quotient in the low word, remainder in the high word; returns 1 (register kept) on overflow. */
static int divu_w(uint32_t *d, uint16_t by)
{
    uint32_t q = *d / by;
    if (q > 0xFFFFu) return 1;
    *d = ((*d % by) << 16) | q;
    return 0;
}


/* ROM 0x03D534: emit horizontal box edge sprites (D0=(x,w-1), D1.w=y, D4.b=attr) advancing A0; restores D0 from D5. */
static int sKk_03D534(const f3mem_t *m, f3regs_t *r)
{
    int cy;

    r->d[5] = r->d[0];                                                  /* 0x03D534 move.l d0,d5 */
L_03D536:
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x03D536 swap d0 */
    cy = (uint16_t)r->d[0] < 0x0010u;                                   /* flag before the write */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0010u)); /* 0x03D538 subi.w #$10,d0 */
    if (cy != 0) goto L_03D562;                                         /* 0x03D53C bcs $3d562 */
    wr16(m, r->a[0], rd16(m, r->a[5] + 0x4544u));                       /* 0x03D53E move.w $4544(a5),(a0) */
    wr16(m, r->a[0] + 0x8u, (uint16_t)r->d[4]);                         /* 0x03D542 move.w d4,$8(a0) */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x03D546 swap d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0FFFu)); /* 0x03D548 andi.w #$fff,d0 */
    wr16(m, r->a[0] + 0x4u, (uint16_t)r->d[0]);                         /* 0x03D54C move.w d0,$4(a0) */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x0FFFu)); /* 0x03D550 andi.w #$fff,d1 */
    wr16(m, r->a[0] + 0x6u, (uint16_t)r->d[1]);                         /* 0x03D554 move.w d1,$6(a0) */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0010u)); /* 0x03D558 addi.w #$10,d0 */
    r->a[0] = r->a[0] + 0x10u;                                          /* 0x03D55C lea $10(a0),a0 */
    goto L_03D536;                                                      /* 0x03D560 bra $3d536 */
L_03D562:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0010u)); /* 0x03D562 addi.w #$10,d0 */
    wr16(m, r->a[0], rd16(m, r->a[5] + 0x4508u + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u)); /* 0x03D566 move.w ($4508,a5,d0.w*4),(a0) */
    wr16(m, r->a[0] + 0x8u, (uint16_t)r->d[4]);                         /* 0x03D56C move.w d4,$8(a0) */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x03D570 swap d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0FFFu)); /* 0x03D572 andi.w #$fff,d0 */
    wr16(m, r->a[0] + 0x4u, (uint16_t)r->d[0]);                         /* 0x03D576 move.w d0,$4(a0) */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x0FFFu)); /* 0x03D57A andi.w #$fff,d1 */
    wr16(m, r->a[0] + 0x6u, (uint16_t)r->d[1]);                         /* 0x03D57E move.w d1,$6(a0) */
    r->a[0] = r->a[0] + 0x10u;                                          /* 0x03D582 lea $10(a0),a0 */
    r->d[0] = r->d[5];                                                  /* 0x03D586 move.l d5,d0 */
    r->a[7] += 4u; return 0;                                            /* 0x03D588 rts */
}

/* ROM 0x03D58A: emit vertical box edge sprites (D0.w=x, D1=(y,h-1), D4.b=attr) advancing A0; restores D1 from D5. */
static int sKk_03D58A(const f3mem_t *m, f3regs_t *r)
{
    int cy;

    r->d[5] = r->d[1];                                                  /* 0x03D58A move.l d1,d5 */
L_03D58C:
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                        /* 0x03D58C swap d1 */
    cy = (uint16_t)r->d[1] < 0x0010u;                                   /* flag before the write */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 0x0010u)); /* 0x03D58E subi.w #$10,d1 */
    if (cy != 0) goto L_03D5B8;                                         /* 0x03D592 bcs $3d5b8 */
    wr16(m, r->a[0], rd16(m, r->a[5] + 0x4546u));                       /* 0x03D594 move.w $4546(a5),(a0) */
    wr16(m, r->a[0] + 0x8u, (uint16_t)r->d[4]);                         /* 0x03D598 move.w d4,$8(a0) */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                        /* 0x03D59C swap d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0FFFu)); /* 0x03D59E andi.w #$fff,d0 */
    wr16(m, r->a[0] + 0x4u, (uint16_t)r->d[0]);                         /* 0x03D5A2 move.w d0,$4(a0) */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x0FFFu)); /* 0x03D5A6 andi.w #$fff,d1 */
    wr16(m, r->a[0] + 0x6u, (uint16_t)r->d[1]);                         /* 0x03D5AA move.w d1,$6(a0) */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0010u)); /* 0x03D5AE addi.w #$10,d1 */
    r->a[0] = r->a[0] + 0x10u;                                          /* 0x03D5B2 lea $10(a0),a0 */
    goto L_03D58C;                                                      /* 0x03D5B6 bra $3d58c */
L_03D5B8:
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0010u)); /* 0x03D5B8 addi.w #$10,d1 */
    wr16(m, r->a[0], rd16(m, r->a[5] + 0x450Au + (uint32_t)(int32_t)(int16_t)r->d[1] * 4u)); /* 0x03D5BC move.w ($450a,a5,d1.w*4),(a0) */
    wr16(m, r->a[0] + 0x8u, (uint16_t)r->d[4]);                         /* 0x03D5C2 move.w d4,$8(a0) */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                        /* 0x03D5C6 swap d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0FFFu)); /* 0x03D5C8 andi.w #$fff,d0 */
    wr16(m, r->a[0] + 0x4u, (uint16_t)r->d[0]);                         /* 0x03D5CC move.w d0,$4(a0) */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x0FFFu)); /* 0x03D5D0 andi.w #$fff,d1 */
    wr16(m, r->a[0] + 0x6u, (uint16_t)r->d[1]);                         /* 0x03D5D4 move.w d1,$6(a0) */
    r->a[0] = r->a[0] + 0x10u;                                          /* 0x03D5D8 lea $10(a0),a0 */
    r->d[1] = r->d[5];                                                  /* 0x03D5DC move.l d5,d1 */
    r->a[7] += 4u; return 0;                                            /* 0x03D5DE rts */
}

/* ROM 0x03D502: draw four edges of a w x h box at (D0.hi, D1.hi) with attr D4.b using A0 sprite cursor. */
static int sKk_03D502(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0001u)); /* 0x03D502 subq.w #1,d0 */
    if ((int16_t)(uint16_t)r->d[0] < 0) goto L_03D532;                  /* 0x03D504 bmi $3d532 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 0x0001u)); /* 0x03D506 subq.w #1,d1 */
    if ((int16_t)(uint16_t)r->d[1] < 0) goto L_03D532;                  /* 0x03D508 bmi $3d532 */
    push_long(m, r, r->d[5]);                                           /* 0x03D50A move.l d5,-(a7) */
    push_word(m, r, (uint16_t)r->d[0]);                                 /* 0x03D50C move.w d0,-(a7) */
    push_word(m, r, (uint16_t)r->d[1]);                                 /* 0x03D50E move.w d1,-(a7) */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x03D510 swap d0 */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                        /* 0x03D512 swap d1 */
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] & 0x00FFu)); /* 0x03D514 andi.w #$ff,d4 */
    push_long(m, r, 0x0003D51Cu); if (sKk_03D534(m, r) < 0) return -1;  /* 0x03D518 jsr $3d534(pc) */
    push_long(m, r, 0x0003D520u); if (sKk_03D58A(m, r) < 0) return -1;  /* 0x03D51C jsr $3d58a(pc) */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + rd16(m, r->a[7]))); /* 0x03D520 add.w (a7),d1 */
    push_long(m, r, 0x0003D526u); if (sKk_03D534(m, r) < 0) return -1;  /* 0x03D522 jsr $3d534(pc) */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - rd16(m, r->a[7]))); r->a[7] += 2u; /* 0x03D526 sub.w (a7)+,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[7]))); /* 0x03D528 add.w (a7),d0 */
    push_long(m, r, 0x0003D52Eu); if (sKk_03D58A(m, r) < 0) return -1;  /* 0x03D52A jsr $3d58a(pc) */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, r->a[7]))); r->a[7] += 2u; /* 0x03D52E sub.w (a7)+,d0 */
    r->d[5] = rd32(m, r->a[7]); r->a[7] += 4u;                          /* 0x03D530 move.l (a7)+,d5 */
L_03D532:
    r->a[7] += 4u; return 0;                                            /* 0x03D532 rts */
}

/* ROM 0x03D630: reserve sprite buffer space at A5+0x4548 for box (D0.w x D1.w) and draw via 0x03D502. */
static int sKk_03D630(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, r->a[5] - 0x1E92u) != 0u) goto L_03D66A;                 /* 0x03D630 tst.b -$1e92(a5); 0x03D634 bne $3d66a */
    if ((int16_t)(uint16_t)r->d[0] <= 0) goto L_03D66A;                 /* 0x03D636 tst.w d0; 0x03D638 ble $3d66a */
    if ((int16_t)(uint16_t)r->d[1] <= 0) goto L_03D66A;                 /* 0x03D63A tst.w d1; 0x03D63C ble $3d66a */
    r->a[0] = rd32(m, r->a[5] + 0x4548u);                               /* 0x03D63E movea.l $4548(a5),a0 */
    push_word(m, r, (uint16_t)r->d[0]);                                 /* 0x03D642 move.w d0,-(a7) */
    push_word(m, r, (uint16_t)r->d[1]);                                 /* 0x03D644 move.w d1,-(a7) */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x000Fu)); /* 0x03D646 addi.w #$f,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0xFFF0u)); /* 0x03D64A andi.w #$fff0,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x03D64E add.w d0,d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x000Fu)); /* 0x03D650 addi.w #$f,d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0xFFF0u)); /* 0x03D654 andi.w #$fff0,d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1])); /* 0x03D658 add.w d1,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[1])); /* 0x03D65A add.w d1,d0 */
    r->a[0] -= (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];           /* 0x03D65C suba.w d0,a0 */
    wr32(m, r->a[5] + 0x4548u, r->a[0]);                                /* 0x03D65E move.l a0,$4548(a5) */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[7])); r->a[7] += 2u;       /* 0x03D662 move.w (a7)+,d1 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7])); r->a[7] += 2u;       /* 0x03D664 move.w (a7)+,d0 */
    push_long(m, r, 0x0003D66Au); if (sKk_03D502(m, r) < 0) return -1;  /* 0x03D666 jsr $3d502(pc) */
L_03D66A:
    r->a[7] += 4u; return 0;                                            /* 0x03D66A rts */
}

/* ROM 0x000478: fill one line table with D0, A1 += 0x200 */
static int sKk_000478(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = set_word(r->d[1], 0x00DFu);                               /* 0x000478 move.w #$df,d1 */
L_00047C:
    wr16(m, r->a[1], (uint16_t)r->d[0]); r->a[1] += 2u;                 /* 0x00047C move.w d0,(a1)+ */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));              /* 0x00047E dbra d1,$47c */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_00047C;                    /* dbra taken */
    r->a[1] = r->a[1] + 0x40u;                                          /* 0x000482 lea $40(a1),a1 */
    r->a[7] += 4u; return 0;                                            /* 0x000486 rts */
}

/* ROM 0x00041A: reset the line tables and the row tables of the layers */
static int sKk_00041A(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00000488u;                                              /* 0x00041A lea $488(pc),a0 */
    r->a[1] = 0x00624000u;                                              /* 0x00041E movea.l #$624000,a1 */
    r->d[3] = 7u;                                                       /* 0x000424 moveq #$7,d3 */
    r->d[0] = 2u;                                                       /* 0x000426 moveq #$2,d0 */
    if (rd8(m, r->a[5] - 0x7EFAu) != 0u) goto L_000430;                 /* 0x000428 tst.b -$7efa(a5); 0x00042C bne $430 */
    r->d[0] = 0x0000003Eu;                                              /* 0x00042E moveq #$3e,d0 */
L_000430:
    r->a[1] += r->d[0];                                                 /* 0x000430 adda.l d0,a1 */
    wr16(m, r->a[5] - 0x7EF8u, (uint16_t)r->d[0]);                      /* 0x000432 move.w d0,-$7ef8(a5) */
L_000436:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0])); r->a[0] += 2u;       /* 0x000436 move.w (a0)+,d0 */
    push_long(m, r, 0x0000043Au); if (sKk_000478(m, r) < 0) return -1;  /* 0x000438 bsr $478 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0])); r->a[0] += 2u;       /* 0x00043A move.w (a0)+,d0 */
    push_long(m, r, 0x0000043Eu); if (sKk_000478(m, r) < 0) return -1;  /* 0x00043C bsr $478 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0])); r->a[0] += 2u;       /* 0x00043E move.w (a0)+,d0 */
    push_long(m, r, 0x00000442u); if (sKk_000478(m, r) < 0) return -1;  /* 0x000440 bsr $478 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0])); r->a[0] += 2u;       /* 0x000442 move.w (a0)+,d0 */
    push_long(m, r, 0x00000446u); if (sKk_000478(m, r) < 0) return -1;  /* 0x000444 bsr $478 */
    r->a[1] = r->a[1] + 0x800u;                                         /* 0x000446 lea $800(a1),a1 */
    r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - 1u));              /* 0x00044A dbra d3,$436 */
    if ((uint16_t)r->d[3] != 0xFFFFu) goto L_000436;                    /* dbra taken */
    r->a[1] = 0x00620000u;                                              /* 0x00044E movea.l #$620000,a1 */
    r->d[3] = 7u;                                                       /* 0x000454 moveq #$7,d3 */
    r->d[0] = set_word(r->d[0], 0x100Fu);                               /* 0x000456 move.w #$100f,d0 */
L_00045A:
    r->d[1] = set_word(r->d[1], 0x00FFu);                               /* 0x00045A move.w #$ff,d1 */
L_00045E:
    wr16(m, r->a[1], (uint16_t)r->d[0]); r->a[1] += 2u;                 /* 0x00045E move.w d0,(a1)+ */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));              /* 0x000460 dbra d1,$45e */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_00045E;                    /* dbra taken */
    r->d[2] = (r->d[2] >> 4) | (r->d[2] << 28);                         /* 0x000464 ror.l #4,d2 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0400u)); /* 0x000466 addi.w #$400,d0 */
    r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - 1u));              /* 0x00046A dbra d3,$45a */
    if ((uint16_t)r->d[3] != 0xFFFFu) goto L_00045A;                    /* dbra taken */
    wr16(m, 0x00626000u, 0x0800u);                                      /* 0x00046E move.w #$800,$626000.l */
    r->a[7] += 4u; return 0;                                            /* 0x000476 rts */
}

static int sKk_0453AE(const f3mem_t *m, f3regs_t *r);
static int sKk_044A7A(const f3mem_t *m, f3regs_t *r);
static int sKk_044AB4(const f3mem_t *m, f3regs_t *r);
static int sKk_044526(const f3mem_t *m, f3regs_t *r);
static int sKk_04453A(const f3mem_t *m, f3regs_t *r);
static int sKk_044718(const f3mem_t *m, f3regs_t *r);
static int sKk_04498C(const f3mem_t *m, f3regs_t *r);
static int sKk_0449BA(const f3mem_t *m, f3regs_t *r);
static int sKk_044B6C(const f3mem_t *m, f3regs_t *r);
static int sKk_044BC4(const f3mem_t *m, f3regs_t *r);
static int sKk_044C9E(const f3mem_t *m, f3regs_t *r);
static int sKk_044DBE(const f3mem_t *m, f3regs_t *r);
static int sKk_044EB6(const f3mem_t *m, f3regs_t *r);
static int sKk_044EA0(const f3mem_t *m, f3regs_t *r);
static int sKk_044EA6(const f3mem_t *m, f3regs_t *r);
static int sKk_044EAC(const f3mem_t *m, f3regs_t *r);
static int sKk_044EB2(const f3mem_t *m, f3regs_t *r);
static int sKk_044ED4(const f3mem_t *m, f3regs_t *r);
static int sKk_044FA6(const f3mem_t *m, f3regs_t *r);
static int sKk_044FBA(const f3mem_t *m, f3regs_t *r);
static int sKk_044FD8(const f3mem_t *m, f3regs_t *r);
static int sKk_045320(const f3mem_t *m, f3regs_t *r);

/* ROM 0x0022B2: copy the NUL-terminated string after the call (address s) to words going down from A0 (attribute in the high byte of D6);
 * the return address on the stack is moved behind the string. */
static void sKk_0022B2(const f3mem_t *m, f3regs_t *r, uint32_t s)
{
    uint32_t a1 = rd32(m, r->a[7]);                                     /* 0x0022B2 movea.l (a7),a1 */
    uint8_t c;

    (void)s;
    while ((c = rd8(m, a1++)) != 0u) {                                  /* 0x0022B4 move.b (a1)+,d6 ; 0x0022B6 beq $22bc */
        r->d[6] = (r->d[6] & 0xFFFFFF00u) | c;
        r->a[0] -= 2u; wr16(m, r->a[0], (uint16_t)r->d[6]);             /* 0x0022B8 move.w d6,-(a0) ; 0x0022BA bra $22b4 */
    }
    r->d[6] &= 0xFFFFFF00u;
    a1 = (a1 + 1u) & ~1u;                                               /* 0x0022BC exg d6,a1 ; 0x0022BE addq.l #1,d6 ; 0x0022C0 bclr #0,d6 */
    wr32(m, r->a[7], a1);                                               /* 0x0022C4 move.l d6,(a7) */
    r->a[1] = a1;                                                       /* 0x0022C6 exg d6,a1 */
    r->a[7] += 4u;                                                      /* 0x0022C8 rts */
}

/* ROM 0x0453AE: print D0 (at most 999) as 3 decimal digits */
static int sKk_0453AE(const f3mem_t *m, f3regs_t *r)
{
    if ((uint16_t)r->d[0] <= 0x03E7u) goto L_0453B8;                    /* 0x0453AE cmpi.w #$3e7,d0; 0x0453B2 bls $453b8 */
    r->d[0] = set_word(r->d[0], 0x03E7u);                               /* 0x0453B4 move.w #$3e7,d0 */
L_0453B8:
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x0453B8 swap d0 */
    r->d[0] = set_word(r->d[0], 0u);                                    /* 0x0453BA clr.w d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x0453BC swap d0 */
    divu_w(&r->d[0], 0x0064u);                                    /* 0x0453BE divu.w #$64,d0 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | (uint8_t)r->d[0];               /* 0x0453C2 move.b d0,d6 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[6] + 0x30u); /* 0x0453C4 addi.b #$30,d6 */
    { uint16_t v = (uint16_t)r->d[6];  r->a[0] -= 2u; wr16(m, r->a[0], v); } /* 0x0453C8 move.w d6,-(a0) */
    r->d[0] = set_word(r->d[0], 0u);                                    /* 0x0453CA clr.w d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x0453CC swap d0 */
    divu_w(&r->d[0], 0x000Au);                                    /* 0x0453CE divu.w #$a,d0 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | (uint8_t)r->d[0];               /* 0x0453D2 move.b d0,d6 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[6] + 0x30u); /* 0x0453D4 addi.b #$30,d6 */
    { uint16_t v = (uint16_t)r->d[6];  r->a[0] -= 2u; wr16(m, r->a[0], v); } /* 0x0453D8 move.w d6,-(a0) */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x0453DA swap d0 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | (uint8_t)r->d[0];               /* 0x0453DC move.b d0,d6 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[6] + 0x30u); /* 0x0453DE addi.b #$30,d6 */
    { uint16_t v = (uint16_t)r->d[6];  r->a[0] -= 2u; wr16(m, r->a[0], v); } /* 0x0453E2 move.w d6,-(a0) */
    r->a[7] += 4u; return 0;                                            /* 0x0453E4 rts */
}

/* ROM 0x044A7A: look up the action table of character $18(a2), side $1e(a2) */
static int sKk_044A7A(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x0008B058u;                                              /* 0x044A7A lea $8b058.l,a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x18u));              /* 0x044A80 move.w $18(a2),d0 */
    r->d[0] = (uint32_t)(uint16_t)r->d[0] * 0x002Au;                    /* 0x044A84 mulu.w #$2a,d0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];           /* 0x044A88 adda.w d0,a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x18u));              /* 0x044A8A move.w $18(a2),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x044A8E add.w d0,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x044A90 add.w d0,d0 */
    wr16(m, r->a[2] + 0x14u, (uint16_t)r->d[0]);                        /* 0x044A92 move.w d0,$14(a2) */
    wr16(m, r->a[2] + 0xCu, rd16(m, r->a[0] + 0x24u));                  /* 0x044A96 move.w $24(a0),$c(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x1Eu));              /* 0x044A9C move.w $1e(a2),d0 */
    r->a[1] = rd32(m, r->a[0] + 0x1Cu + (uint32_t)(int32_t)(int16_t)r->d[0]); /* 0x044AA0 movea.l $1c(a0,d0.w),a1 */
    wr32(m, r->a[2] + 0x1Au, r->a[1]);                                  /* 0x044AA4 move.l a1,$1a(a2) */
    wr16(m, r->a[2] + 0x10u, rd16(m, r->a[1] - 0x2u));                  /* 0x044AA8 move.w -$2(a1),$10(a2) */
    wr16(m, r->a[2] + 0xEu, 0u);                                        /* 0x044AAE clr.w $e(a2) */
    r->a[7] += 4u; return 0;                                            /* 0x044AB2 rts */
}

/* ROM 0x044AB4: reset a player record of the viewer */
static int sKk_044AB4(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[2] + 0x4u, 0u);                                        /* 0x044AB4 clr.l $4(a2) */
    wr32(m, r->a[2] + 0x8u, 0u);                                        /* 0x044AB8 clr.l $8(a2) */
    wr16(m, r->a[2] + 0x16u, 0x0300u);                                  /* 0x044ABC move.w #$300,$16(a2) */
    wr16(m, r->a[2] + 0xEu, 0u);                                        /* 0x044AC2 clr.w $e(a2) */
    wr16(m, r->a[2] + 0x20u, 0u);                                       /* 0x044AC6 clr.w $20(a2) */
    wr16(m, r->a[2] + 0x1Eu, 0u);                                       /* 0x044ACA clr.w $1e(a2) */
    r->a[7] += 4u; return 0;                                            /* 0x044ACE rts */
}

/* ROM 0x044526: draw pattern D7 at D2,D3 with colour and flips D5 */
static int sKk_044526(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[7]);                     /* 0x044526 move.w d7,d0 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x00A0u)); /* 0x044528 addi.w #$a0,d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x0030u)); /* 0x04452C addi.w #$30,d3 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] ^ 0x0300u)); /* 0x044530 eori.w #$300,d5 */
    r->d[4] = 0u;                                                       /* 0x044534 moveq #$0,d4 */
    return Kk_003E3C(m, r);                                             /* 0x044536 jmp $3e3c.w */
}

/* ROM 0x04453A: print name, pattern number, offset, colour and flips */
static int sKk_04453A(const f3mem_t *m, f3regs_t *r)
{
    r->d[6] = set_word(r->d[6], 0x8300u);                               /* 0x04453A move.w #$8300,d6 */
    r->a[0] = 0x0061CE26u;                                              /* 0x04453E lea $61ce26.l,a0 */
    r->a[1] = r->a[4] + (uint32_t)(int32_t)(int16_t)r->d[4];            /* 0x044544 lea $0(a4,d4.w),a1 */
    r->d[0] = 7u;                                                       /* 0x044548 moveq #$7,d0 */
L_04454A:
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | rd8(m, r->a[1]); r->a[1] += 1u; /* 0x04454A move.b (a1)+,d6 */
    { uint16_t v = (uint16_t)r->d[6];  r->a[0] -= 2u; wr16(m, r->a[0], v); } /* 0x04454C move.w d6,-(a0) */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));              /* 0x04454E dbra d0,$4454a */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_04454A;                    /* dbra taken */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | 0x3Au;                          /* 0x044552 move.b #$3a,d6 */
    { uint16_t v = (uint16_t)r->d[6];  r->a[0] -= 2u; wr16(m, r->a[0], v); } /* 0x044556 move.w d6,-(a0) */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[7]);                     /* 0x044558 move.w d7,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, r->a[4] + 0xAu + (uint32_t)(int32_t)(int16_t)r->d[4]))); /* 0x04455A sub.w $a(a4,d4.w),d0 */
    push_long(m, r, 0x00044564u); if (Kk_0022DE(m, r) < 0) return -1;   /* 0x04455E jsr $22de.l */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | 0x28u;                          /* 0x044564 move.b #$28,d6 */
    { uint16_t v = (uint16_t)r->d[6];  r->a[0] -= 2u; wr16(m, r->a[0], v); } /* 0x044568 move.w d6,-(a0) */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[7]);                     /* 0x04456A move.w d7,d0 */
    push_long(m, r, 0x00044572u); if (Kk_0022DE(m, r) < 0) return -1;   /* 0x04456C jsr $22de.l */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | 0x29u;                          /* 0x044572 move.b #$29,d6 */
    { uint16_t v = (uint16_t)r->d[6];  r->a[0] -= 2u; wr16(m, r->a[0], v); } /* 0x044576 move.w d6,-(a0) */
    r->a[0] = 0x0061CDA6u;                                              /* 0x044578 lea $61cda6.l,a0 */
    push_long(m, r, 0x00044582u); sKk_0022B2(m, r, 0x00044582u);        /* 0x04457E jsr $22b2.w */
    /* DATA 0x044582-0x044589: inline string 'OFFSET ' read by the call above */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]);                     /* 0x04458A move.w d2,d0 */
    push_long(m, r, 0x00044590u); if (Kk_002370(m, r) < 0) return -1;   /* 0x04458C jsr $2370.w */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | 0x2Fu;                          /* 0x044590 move.b #$2f,d6 */
    { uint16_t v = (uint16_t)r->d[6];  r->a[0] -= 2u; wr16(m, r->a[0], v); } /* 0x044594 move.w d6,-(a0) */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[3]);                     /* 0x044596 move.w d3,d0 */
    push_long(m, r, 0x0004459Cu); if (Kk_002370(m, r) < 0) return -1;   /* 0x044598 jsr $2370.w */
    r->a[0] = 0x0061CD26u;                                              /* 0x04459C lea $61cd26.l,a0 */
    push_long(m, r, 0x000445A6u); sKk_0022B2(m, r, 0x000445A6u);        /* 0x0445A2 jsr $22b2.w */
    /* DATA 0x0445A6-0x0445AD: inline string 'COLOR  ' read by the call above */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[5]);                     /* 0x0445AE move.w d5,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x00FFu)); /* 0x0445B0 andi.w #$ff,d0 */
    push_long(m, r, 0x000445B8u); if (Kk_002370(m, r) < 0) return -1;   /* 0x0445B4 jsr $2370.w */
    r->a[0] = 0x0061CCA6u;                                              /* 0x0445B8 lea $61cca6.l,a0 */
    push_long(m, r, 0x000445C2u); sKk_0022B2(m, r, 0x000445C2u);        /* 0x0445BE jsr $22b2.w */
    /* DATA 0x0445C2-0x0445C9: inline string 'INVERT ' read by the call above */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[5]);                     /* 0x0445CA move.w d5,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0xFF00u)); /* 0x0445CC andi.w #$ff00,d0 */
    return Kk_002370(m, r);                                             /* 0x0445D0 jmp $2370.w */
}

/* ROM 0x044718: one frame of the player record A2: buttons D0, texts, pattern, boxes */
static int sKk_044718(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[0]);                                           /* 0x044718 move.l d0,-(a7) */
    push_long(m, r, 0x0004471Eu); if (Kk_04473A(m, r) < 0) return -1;   /* 0x04471A jsr $4473a(pc) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x16Cu));             /* 0x04471E move.w $16c(a2),d0 */
    r->a[4] = rd32(m, r->a[2] + 0x26u);                                 /* 0x044722 movea.l $26(a2),a4 */
    r->a[4] += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[2] + 0x2Au + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u); /* 0x044726 adda.w $2a(a2,d0.w*2),a4 */
    push_long(m, r, 0x0004472Eu); if (sKk_044C9E(m, r) < 0) return -1;  /* 0x04472A jsr $44c9e(pc) */
    push_long(m, r, 0x00044732u); if (sKk_04498C(m, r) < 0) return -1;  /* 0x04472E jsr $4498c(pc) */
    push_long(m, r, 0x00044736u); if (sKk_0449BA(m, r) < 0) return -1;  /* 0x044732 jsr $449ba(pc) */
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;                          /* 0x044736 move.l (a7)+,d0 */
    r->a[7] += 4u; return 0;                                            /* 0x044738 rts */
}

/* ROM 0x04498C: draw the pattern of the frame A4 */
static int sKk_04498C(const f3mem_t *m, f3regs_t *r)
{
    r->d[2] = set_word(r->d[2], rd16(m, r->a[2] + 0x4u));               /* 0x04498C move.w $4(a2),d2 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[2] + 0x8u));               /* 0x044990 move.w $8(a2),d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x00A0u)); /* 0x044994 addi.w #$a0,d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x0030u)); /* 0x044998 addi.w #$30,d3 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[2] + 0x12u));              /* 0x04499C move.w $12(a2),d4 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[2] + 0x14u));              /* 0x0449A0 move.w $14(a2),d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] + rd16(m, r->a[2] + 0x16u))); /* 0x0449A4 add.w $16(a2),d5 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x4u));               /* 0x0449A8 move.w $4(a4),d0 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] ^ (uint16_t)r->d[0])); /* 0x0449AC eor.w d0,d5 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0xCu));               /* 0x0449AE move.w $c(a2),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[4] + 0x2u))); /* 0x0449B2 add.w $2(a4),d0 */
    return Kk_003E3C(m, r);                                             /* 0x0449B6 jmp $3e3c.w */
}

/* ROM 0x0449BA: draw the hit boxes ($c(a4)) and the attack boxes ($8(a4)) of the frame when they are on ($45d8(a5)) */
static int sKk_0449BA(const f3mem_t *m, f3regs_t *r)
{
    r->d[5] = set_word(r->d[5], rd16(m, r->a[2] + 0x16u));              /* 0x0449BA move.w $16(a2),d5 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[2] + 0x4u));               /* 0x0449BE move.w $4(a2),d2 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[2] + 0x8u));               /* 0x0449C2 move.w $8(a2),d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x00A0u)); /* 0x0449C6 addi.w #$a0,d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x0030u)); /* 0x0449CA addi.w #$30,d3 */
    if ((rd8(m, r->a[5] + 0x45D8u) & 0x02u) == 0u) goto L_044A12;       /* 0x0449CE btst #1,$45d8(a5); 0x0449D4 beq $44a12 */
    r->d[0] = rd32(m, r->a[4] + 0xCu);                                  /* 0x0449D6 move.l $c(a4),d0 */
    if (r->d[0] == 0u) goto L_044A12;                                   /* 0x0449DA beq $44a12 */
    r->a[6] = r->d[0];                                                  /* 0x0449DC movea.l d0,a6 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[6])); r->a[6] += 2u;       /* 0x0449DE move.w (a6)+,d6 */
L_0449E0:
    r->d[0] = rd32(m, r->a[6]); r->a[6] += 4u;                          /* 0x0449E0 move.l (a6)+,d0 */
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]);                     /* 0x0449E2 move.w d0,d4 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x0449E4 swap d0 */
    if ((r->d[5] & 0x00000100u) != 0u) goto L_0449F2;                   /* 0x0449E6 btst #8,d5; 0x0449EA bne $449f2 */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));    /* 0x0449EC neg.w d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0001u)); /* 0x0449EE subq.w #1,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[4])); /* 0x0449F0 add.w d4,d0 */
L_0449F2:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - (uint16_t)r->d[4])); /* 0x0449F2 sub.w d4,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[2])); /* 0x0449F4 add.w d2,d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x0449F6 swap d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0001u)); /* 0x0449F8 addq.w #1,d0 */
    r->d[1] = rd32(m, r->a[6]); r->a[6] += 4u;                          /* 0x0449FA move.l (a6)+,d1 */
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[1]);                     /* 0x0449FC move.w d1,d4 */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                        /* 0x0449FE swap d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - (uint16_t)r->d[4])); /* 0x044A00 sub.w d4,d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[3])); /* 0x044A02 add.w d3,d1 */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                        /* 0x044A04 swap d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0001u)); /* 0x044A06 addq.w #1,d1 */
    r->d[4] = 0x0000003Cu;                                              /* 0x044A08 moveq #$3c,d4 */
    push_long(m, r, 0x00044A0Eu); if (sKk_03D630(m, r) < 0) return -1;  /* 0x044A0A jsr $3d630(pc) */
    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] - 1u));              /* 0x044A0E dbra d6,$449e0 */
    if ((uint16_t)r->d[6] != 0xFFFFu) goto L_0449E0;                    /* dbra taken */
L_044A12:
    if ((rd8(m, r->a[5] + 0x45D8u) & 0x01u) == 0u) goto L_044A4A;       /* 0x044A12 btst #0,$45d8(a5); 0x044A18 beq $44a4a */
    r->d[0] = rd32(m, r->a[4] + 0x8u);                                  /* 0x044A1A move.l $8(a4),d0 */
    if (r->d[0] == 0u) goto L_044A4A;                                   /* 0x044A1E beq $44a4a */
    r->a[6] = r->d[0];                                                  /* 0x044A20 movea.l d0,a6 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[6])); r->a[6] += 2u;       /* 0x044A22 move.w (a6)+,d6 */
L_044A24:
    r->d[0] = rd32(m, r->a[6]); r->a[6] += 4u;                          /* 0x044A24 move.l (a6)+,d0 */
    r->d[1] = rd32(m, r->a[6]); r->a[6] += 4u;                          /* 0x044A26 move.l (a6)+,d1 */
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]);                     /* 0x044A28 move.w d0,d4 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x044A2A swap d0 */
    if ((r->d[5] & 0x00000100u) != 0u) goto L_044A36;                   /* 0x044A2C btst #8,d5; 0x044A30 bne $44a36 */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));    /* 0x044A32 neg.w d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - (uint16_t)r->d[4])); /* 0x044A34 sub.w d4,d0 */
L_044A36:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[2])); /* 0x044A36 add.w d2,d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x044A38 swap d0 */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                        /* 0x044A3A swap d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[3])); /* 0x044A3C add.w d3,d1 */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                        /* 0x044A3E swap d1 */
    r->d[4] = 0x00000064u;                                              /* 0x044A40 moveq #$64,d4 */
    push_long(m, r, 0x00044A46u); if (sKk_03D630(m, r) < 0) return -1;  /* 0x044A42 jsr $3d630(pc) */
    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] - 1u));              /* 0x044A46 dbra d6,$44a24 */
    if ((uint16_t)r->d[6] != 0xFFFFu) goto L_044A24;                    /* dbra taken */
L_044A4A:
    r->a[7] += 4u; return 0;                                            /* 0x044A4A rts */
}

/* ROM 0x044B6C: clear D1+1 rows of D0+1 cells going down from A0 */
static int sKk_044B6C(const f3mem_t *m, f3regs_t *r)
{
L_044B6C:
    push_long(m, r, r->a[0]);                                           /* 0x044B6C move.l a0,-(a7) */
    push_word(m, r, (uint16_t)r->d[0]);                                 /* 0x044B6E move.w d0,-(a7) */
L_044B70:
    r->a[0] -= 2u; wr16(m, r->a[0], 0u);                                /* 0x044B70 clr.w -(a0) */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));              /* 0x044B72 dbra d0,$44b70 */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_044B70;                    /* dbra taken */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7])); r->a[7] += 2u;       /* 0x044B76 move.w (a7)+,d0 */
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;                          /* 0x044B78 movea.l (a7)+,a0 */
    r->a[0] = r->a[0] - 0x80u;                                          /* 0x044B7A lea -$80(a0),a0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));              /* 0x044B7E dbra d1,$44b6c */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_044B6C;                    /* dbra taken */
    r->a[7] += 4u; return 0;                                            /* 0x044B82 rts */
}

/* ROM 0x044BC4: list of up to 16 steps of the action around the current one */
static int sKk_044BC4(const f3mem_t *m, f3regs_t *r)
{
    int ovf;

    r->a[0] = 0x0061CB50u;                                              /* 0x044BC4 lea $61cb50.l,a0 */
    r->d[0] = 0x00000038u;                                              /* 0x044BCA moveq #$38,d0 */
    if (rd16(m, r->a[2] + 0x22u) == 0u) goto L_044BD4;                  /* 0x044BCC tst.w $22(a2); 0x044BD0 beq $44bd4 */
    r->a[0] -= (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];           /* 0x044BD2 suba.w d0,a0 */
L_044BD4:
    if (rd16(m, r->a[2] + 0x20u) != 0x0004u) goto L_044BEE;             /* 0x044BD4 cmpi.w #$4,$20(a2); 0x044BDA bne $44bee */
    r->d[6] = set_word(r->d[6], 0x8900u);                               /* 0x044BDC move.w #$8900,d6 */
    push_long(m, r, 0x00044BE4u); sKk_0022B2(m, r, 0x00044BE4u);        /* 0x044BE0 jsr $22b2.w */
    /* DATA 0x044BE4-0x044BEB: inline string ':EDIT:' read by the call above */
    goto L_044BF4;                                                      /* 0x044BEC bra $44bf4 */
L_044BEE:
    r->a[0] -= 4u; wr32(m, r->a[0], 0u);                                /* 0x044BEE clr.l -(a0) */
    r->a[0] -= 4u; wr32(m, r->a[0], 0u);                                /* 0x044BF0 clr.l -(a0) */
    r->a[0] -= 4u; wr32(m, r->a[0], 0u);                                /* 0x044BF2 clr.l -(a0) */
L_044BF4:
    r->a[0] = r->a[0] - 0x74u;                                          /* 0x044BF4 lea -$74(a0),a0 */
    r->d[5] = 0x0000000Fu;                                              /* 0x044BF8 moveq #$f,d5 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[2] + 0x16Cu));             /* 0x044BFA move.w $16c(a2),d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - (uint16_t)r->d[5])); /* 0x044BFE sub.w d5,d2 */
    if ((int16_t)(uint16_t)r->d[2] >= 0) goto L_044C04;                 /* 0x044C00 bpl $44c04 */
    r->d[2] = 0u;                                                       /* 0x044C02 moveq #$0,d2 */
L_044C04:
    push_long(m, r, r->a[0]);                                           /* 0x044C04 move.l a0,-(a7) */
    r->d[6] = set_word(r->d[6], 0x8300u);                               /* 0x044C06 move.w #$8300,d6 */
    if ((uint16_t)r->d[2] != rd16(m, r->a[2] + 0x16Cu)) goto L_044C14;  /* 0x044C0A cmp.w $16c(a2),d2; 0x044C0E bne $44c14 */
    r->d[6] = set_word(r->d[6], 0x8900u);                               /* 0x044C10 move.w #$8900,d6 */
L_044C14:
    r->d[3] = set_word(r->d[3], rd16(m, r->a[2] + 0xCAu + (uint32_t)(int32_t)(int16_t)r->d[2] * 2u)); /* 0x044C14 move.w ($ca,a2,d2.w*2),d3 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[2] + 0xCCu + (uint32_t)(int32_t)(int16_t)r->d[2] * 2u)); /* 0x044C1A move.w ($cc,a2,d2.w*2),d4 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[4]);                     /* 0x044C20 move.w d4,d0 */
    push_long(m, r, 0x00044C26u); if (sKk_0453AE(m, r) < 0) return -1;  /* 0x044C22 jsr $453ae(pc) */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | 0x3Au;                          /* 0x044C26 move.b #$3a,d6 */
    if (rd16(m, r->a[2] + 0x20u) != 0x0004u) goto L_044C36;             /* 0x044C2A cmpi.w #$4,$20(a2); 0x044C30 bne $44c36 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | 0x3Eu;                          /* 0x044C32 move.b #$3e,d6 */
L_044C36:
    { uint16_t v = (uint16_t)r->d[6];  r->a[0] -= 2u; wr16(m, r->a[0], v); } /* 0x044C36 move.w d6,-(a0) */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[4]);                     /* 0x044C38 move.w d4,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - (uint16_t)r->d[3])); /* 0x044C3A sub.w d3,d0 */
    push_long(m, r, 0x00044C40u); if (sKk_0453AE(m, r) < 0) return -1;  /* 0x044C3C jsr $453ae(pc) */
    if ((uint16_t)r->d[2] != rd16(m, r->a[2] + 0x16Cu)) goto L_044C56;  /* 0x044C40 cmp.w $16c(a2),d2; 0x044C44 bne $44c56 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | 0x3Cu;                          /* 0x044C46 move.b #$3c,d6 */
    { uint16_t v = (uint16_t)r->d[6];  r->a[0] -= 2u; wr16(m, r->a[0], v); } /* 0x044C4A move.w d6,-(a0) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x16Au));             /* 0x044C4C move.w $16a(a2),d0 */
    push_long(m, r, 0x00044C54u); if (sKk_0453AE(m, r) < 0) return -1;  /* 0x044C50 jsr $453ae(pc) */
    goto L_044C5A;                                                      /* 0x044C54 bra $44c5a */
L_044C56:
    r->a[0] -= 4u; wr32(m, r->a[0], 0u);                                /* 0x044C56 clr.l -(a0) */
    r->a[0] -= 4u; wr32(m, r->a[0], 0u);                                /* 0x044C58 clr.l -(a0) */
L_044C5A:
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;                          /* 0x044C5A movea.l (a7)+,a0 */
    r->a[0] = r->a[0] - 0x80u;                                          /* 0x044C5C lea -$80(a0),a0 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x0001u)); /* 0x044C60 addq.w #1,d2 */
    if ((uint16_t)r->d[2] <= rd16(m, r->a[2] + 0x16Eu)) {               /* 0x044C62 cmp.w $16e(a2),d2 */
        r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - 1u));          /* 0x044C66 dbhi d5,$44c04 */
        if ((uint16_t)r->d[5] != 0xFFFFu) goto L_044C04;                
    }                                                                   
    r->d[5] = 0x0000000Fu;                                              /* 0x044C6A moveq #$f,d5 */
    ovf = (int16_t)(uint16_t)r->d[5] <= (int16_t)rd16(m, r->a[2] + 0x16Eu); /* the condition of the ble, before the subtraction */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] - rd16(m, r->a[2] + 0x16Eu))); /* 0x044C6C sub.w $16e(a2),d5 */
    if (ovf != 0) goto L_044C86;                                        /* 0x044C70 ble $44c86 */
L_044C72:
    r->a[0] -= 4u; wr32(m, r->a[0], 0u);                                /* 0x044C72 clr.l -(a0) */
    r->a[0] -= 4u; wr32(m, r->a[0], 0u);                                /* 0x044C74 clr.l -(a0) */
    r->a[0] -= 4u; wr32(m, r->a[0], 0u);                                /* 0x044C76 clr.l -(a0) */
    r->a[0] -= 4u; wr32(m, r->a[0], 0u);                                /* 0x044C78 clr.l -(a0) */
    r->a[0] -= 4u; wr32(m, r->a[0], 0u);                                /* 0x044C7A clr.l -(a0) */
    r->a[0] -= 2u; wr16(m, r->a[0], 0u);                                /* 0x044C7C clr.w -(a0) */
    r->a[0] = r->a[0] - 0x6Au;                                          /* 0x044C7E lea -$6a(a0),a0 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - 1u));              /* 0x044C82 dbra d5,$44c72 */
    if ((uint16_t)r->d[5] != 0xFFFFu) goto L_044C72;                    /* dbra taken */
L_044C86:
    r->d[6] = set_word(r->d[6], 0x8300u);                               /* 0x044C86 move.w #$8300,d6 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | 0x56u;                          /* 0x044C8A move.b #$56,d6 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - 0x0001u)); /* 0x044C8E subq.w #1,d2 */
    if ((uint16_t)r->d[2] > rd16(m, r->a[2] + 0x16Eu)) goto L_044C98;   /* 0x044C90 cmp.w $16e(a2),d2; 0x044C94 bhi $44c98 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | 0u;                             /* 0x044C96 clr.b d6 */
L_044C98:
    wr16(m, r->a[0] - 0x8u, (uint16_t)r->d[6]);                         /* 0x044C98 move.w d6,-$8(a0) */
    r->a[7] += 4u; return 0;                                            /* 0x044C9C rts */
}

/* ROM 0x044C9E: texts of the player record A2 */
static int sKk_044C9E(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00044CA2u); if (sKk_044BC4(m, r) < 0) return -1;  /* 0x044C9E jsr $44bc4(pc) */
    r->a[0] = 0x0061CE4Eu;                                              /* 0x044CA2 lea $61ce4e.l,a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[2] + 0x22u);    /* 0x044CA8 adda.w $22(a2),a0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0x01u;                          /* 0x044CAC move.b #$1,d0 */
    push_long(m, r, 0x00044CB4u); if (sKk_044DBE(m, r) < 0) return -1;  /* 0x044CB0 jsr $44dbe(pc) */
    push_long(m, r, 0x00044CB8u); sKk_0022B2(m, r, 0x00044CB8u);        /* 0x044CB4 jsr $22b2.w */
    /* DATA 0x044CB8-0x044CBF: inline string '  OBJ:' read by the call above */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | rd8(m, r->a[2] + 0x19u);        /* 0x044CC0 move.b $19(a2),d6 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[6] + 0x30u); /* 0x044CC4 addi.b #$30,d6 */
    { uint16_t v = (uint16_t)r->d[6];  r->a[0] -= 2u; wr16(m, r->a[0], v); } /* 0x044CC8 move.w d6,-(a0) */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | 0x2Du;                          /* 0x044CCA move.b #$2d,d6 */
    { uint16_t v = (uint16_t)r->d[6];  r->a[0] -= 2u; wr16(m, r->a[0], v); } /* 0x044CCE move.w d6,-(a0) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x2u));               /* 0x044CD0 move.w $2(a4),d0 */
    push_long(m, r, 0x00044CD8u); if (sKk_0453AE(m, r) < 0) return -1;  /* 0x044CD4 jsr $453ae(pc) */
    r->a[0] = 0x0061CDCEu;                                              /* 0x044CD8 lea $61cdce.l,a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[2] + 0x22u);    /* 0x044CDE adda.w $22(a2),a0 */
    push_long(m, r, 0x00044CE6u); sKk_0022B2(m, r, 0x00044CE6u);        /* 0x044CE2 jsr $22b2.w */
    /* DATA 0x044CE6-0x044CED: inline string '  ACT:' read by the call above */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | 0x41u;                          /* 0x044CEE move.b #$41,d6 */
    if (rd16(m, r->a[2] + 0x1Eu) == 0u) goto L_044CFC;                  /* 0x044CF2 tst.w $1e(a2); 0x044CF6 beq $44cfc */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | 0x44u;                          /* 0x044CF8 move.b #$44,d6 */
L_044CFC:
    { uint16_t v = (uint16_t)r->d[6];  r->a[0] -= 2u; wr16(m, r->a[0], v); } /* 0x044CFC move.w d6,-(a0) */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | 0x2Du;                          /* 0x044CFE move.b #$2d,d6 */
    { uint16_t v = (uint16_t)r->d[6];  r->a[0] -= 2u; wr16(m, r->a[0], v); } /* 0x044D02 move.w d6,-(a0) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0xEu));               /* 0x044D04 move.w $e(a2),d0 */
    push_long(m, r, 0x00044D0Cu); if (sKk_0453AE(m, r) < 0) return -1;  /* 0x044D08 jsr $453ae(pc) */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | 0x2Du;                          /* 0x044D0C move.b #$2d,d6 */
    { uint16_t v = (uint16_t)r->d[6];  r->a[0] -= 2u; wr16(m, r->a[0], v); } /* 0x044D10 move.w d6,-(a0) */
    push_long(m, r, 0x00044D16u); if (sKk_045320(m, r) < 0) return -1;  /* 0x044D12 jsr $45320(pc) */
    r->a[0] = 0x0061CD4Eu;                                              /* 0x044D16 lea $61cd4e.l,a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[2] + 0x22u);    /* 0x044D1C adda.w $22(a2),a0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0x02u;                          /* 0x044D20 move.b #$2,d0 */
    push_long(m, r, 0x00044D28u); if (sKk_044DBE(m, r) < 0) return -1;  /* 0x044D24 jsr $44dbe(pc) */
    push_long(m, r, 0x00044D2Cu); sKk_0022B2(m, r, 0x00044D2Cu);        /* 0x044D28 jsr $22b2.w */
    /* DATA 0x044D2C-0x044D33: inline string ' XPOS:' read by the call above */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x4u));               /* 0x044D34 move.w $4(a2),d0 */
    push_long(m, r, 0x00044D3Cu); if (Kk_002370(m, r) < 0) return -1;   /* 0x044D38 jsr $2370.w */
    r->a[0] = 0x0061CCCEu;                                              /* 0x044D3C lea $61ccce.l,a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[2] + 0x22u);    /* 0x044D42 adda.w $22(a2),a0 */
    push_long(m, r, 0x00044D4Au); sKk_0022B2(m, r, 0x00044D4Au);        /* 0x044D46 jsr $22b2.w */
    /* DATA 0x044D4A-0x044D51: inline string ' YPOS:' read by the call above */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x8u));               /* 0x044D52 move.w $8(a2),d0 */
    push_long(m, r, 0x00044D5Au); if (Kk_002370(m, r) < 0) return -1;   /* 0x044D56 jsr $2370.w */
    r->a[0] = 0x0061CC4Eu;                                              /* 0x044D5A lea $61cc4e.l,a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[2] + 0x22u);    /* 0x044D60 adda.w $22(a2),a0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0x04u;                          /* 0x044D64 move.b #$4,d0 */
    push_long(m, r, 0x00044D6Cu); if (sKk_044DBE(m, r) < 0) return -1;  /* 0x044D68 jsr $44dbe(pc) */
    push_long(m, r, 0x00044D70u); sKk_0022B2(m, r, 0x00044D70u);        /* 0x044D6C jsr $22b2.w */
    /* DATA 0x044D70-0x044D77: inline string 'COLOR:' read by the call above */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x14u));              /* 0x044D78 move.w $14(a2),d0 */
    push_long(m, r, 0x00044D80u); if (Kk_002370(m, r) < 0) return -1;   /* 0x044D7C jsr $2370.w */
    r->a[0] = 0x0061CBCEu;                                              /* 0x044D80 lea $61cbce.l,a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[2] + 0x22u);    /* 0x044D86 adda.w $22(a2),a0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0x08u;                          /* 0x044D8A move.b #$8,d0 */
    push_long(m, r, 0x00044D92u); if (sKk_044DBE(m, r) < 0) return -1;  /* 0x044D8E jsr $44dbe(pc) */
    push_long(m, r, 0x00044D96u); sKk_0022B2(m, r, 0x00044D96u);        /* 0x044D92 jsr $22b2.w */
    /* DATA 0x044D96-0x044D9F: inline string '  INV:VH' read by the call above */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | 0x2Du;                          /* 0x044DA0 move.b #$2d,d6 */
    if ((rd8(m, r->a[2] + 0x16u) & 0x02u) == 0u) goto L_044DB0;         /* 0x044DA4 btst #1,$16(a2); 0x044DAA beq $44db0 */
    wr16(m, r->a[0] + 0x2u, (uint16_t)r->d[6]);                         /* 0x044DAC move.w d6,$2(a0) */
L_044DB0:
    if ((rd8(m, r->a[2] + 0x16u) & 0x01u) == 0u) goto L_044DBA;         /* 0x044DB0 btst #0,$16(a2); 0x044DB6 beq $44dba */
    wr16(m, r->a[0], (uint16_t)r->d[6]);                                /* 0x044DB8 move.w d6,(a0) */
L_044DBA:
    r->a[7] += 4u; return 0;                                            /* 0x044DBA rts */
}

/* ROM 0x044DBE: attribute D6 of a menu line: lit when the mode $20(a2) is in the mask D0 */
static int sKk_044DBE(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = set_word(r->d[1], rd16(m, r->a[2] + 0x20u));              /* 0x044DBE move.w $20(a2),d1 */
    if ((r->d[0] & (1u << (r->d[1] & 31u))) != 0u) goto L_044DCC;       /* 0x044DC2 btst d1,d0; 0x044DC4 bne $44dcc */
    r->d[6] = set_word(r->d[6], 0x8300u);                               /* 0x044DC6 move.w #$8300,d6 */
    r->a[7] += 4u; return 0;                                            /* 0x044DCA rts */
L_044DCC:
    r->d[6] = set_word(r->d[6], 0x8900u);                               /* 0x044DCC move.w #$8900,d6 */
    r->a[7] += 4u; return 0;                                            /* 0x044DD0 rts */
}

/* ROM 0x044EB6: one row of the menu frame: left, 10 x middle, right cell from A1 */
static int sKk_044EB6(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[0]);                                           /* 0x044EB6 move.l a0,-(a7) */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                        /* 0x044EB8 swap d1 */
    { uint16_t v = rd16(m, r->a[1]); r->a[1] += 2u; r->a[0] -= 2u; wr16(m, r->a[0], v); } /* 0x044EBA move.w (a1)+,-(a0) */
    r->d[1] = set_word(r->d[1], 0x0009u);                               /* 0x044EBC move.w #$9,d1 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1])); r->a[1] += 2u;       /* 0x044EC0 move.w (a1)+,d0 */
L_044EC2:
    { uint16_t v = (uint16_t)r->d[0];  r->a[0] -= 2u; wr16(m, r->a[0], v); } /* 0x044EC2 move.w d0,-(a0) */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));              /* 0x044EC4 dbra d1,$44ec2 */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_044EC2;                    /* dbra taken */
    { uint16_t v = rd16(m, r->a[1]); r->a[1] += 2u; r->a[0] -= 2u; wr16(m, r->a[0], v); } /* 0x044EC8 move.w (a1)+,-(a0) */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                        /* 0x044ECA swap d1 */
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;                          /* 0x044ECC movea.l (a7)+,a0 */
    r->a[0] = r->a[0] - 0x80u;                                          /* 0x044ECE lea -$80(a0),a0 */
    r->a[7] += 4u; return 0;                                            /* 0x044ED2 rts */
}

/* ROM 0x044EA0: top row of the menu frame */
static int sKk_044EA0(const f3mem_t *m, f3regs_t *r)
{
    r->a[1] = 0x00044E1Au;                                              /* 0x044EA0 lea $44e1a(pc),a1 */
    return sKk_044EB6(m, r);                                           /* 0x044EA4 bra $44eb6 */
}

/* ROM 0x044EA6: middle row of the menu frame */
static int sKk_044EA6(const f3mem_t *m, f3regs_t *r)
{
    r->a[1] = 0x00044E20u;                                              /* 0x044EA6 lea $44e20(pc),a1 */
    return sKk_044EB6(m, r);                                           /* 0x044EAA bra $44eb6 */
}

/* ROM 0x044EAC: bottom row of the menu frame */
static int sKk_044EAC(const f3mem_t *m, f3regs_t *r)
{
    r->a[1] = 0x00044E26u;                                              /* 0x044EAC lea $44e26(pc),a1 */
    return sKk_044EB6(m, r);                                           /* 0x044EB0 bra $44eb6 */
}

/* ROM 0x044EB2: empty row in place of the menu frame */
static int sKk_044EB2(const f3mem_t *m, f3regs_t *r)
{
    r->a[1] = 0x00044E2Cu;                                              /* 0x044EB2 lea $44e2c(pc),a1 */
    return sKk_044EB6(m, r);
}

/* ROM 0x044ED4: texts of the menu: HIT, ATK, 2DISP, CROSS with ON marks */
static int sKk_044ED4(const f3mem_t *m, f3regs_t *r)
{
    r->d[6] = set_word(r->d[6], 0x8900u);                               /* 0x044ED4 move.w #$8900,d6 */
    r->a[0] = 0x0061CB48u;                                              /* 0x044ED8 lea $61cb48.l,a0 */
    push_long(m, r, 0x00044EE2u); sKk_0022B2(m, r, 0x00044EE2u);        /* 0x044EDE jsr $22b2.w */
    /* DATA 0x044EE2-0x044EE7: inline string 'MODE' read by the call above */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0x01u;                          /* 0x044EE8 move.b #$1,d0 */
    push_long(m, r, 0x00044EF0u); if (sKk_044FA6(m, r) < 0) return -1;  /* 0x044EEC jsr $44fa6(pc) */
    r->a[0] = 0x0061C9CAu;                                              /* 0x044EF0 lea $61c9ca.l,a0 */
    push_long(m, r, 0x00044EFAu); sKk_0022B2(m, r, 0x00044EFAu);        /* 0x044EF6 jsr $22b2.w */
    /* DATA 0x044EFA-0x044F01: inline string 'HIT:--' read by the call above */
    if ((rd8(m, r->a[5] + 0x45D8u) & 0x01u) == 0u) goto L_044F16;       /* 0x044F02 btst #0,$45d8(a5); 0x044F08 beq $44f16 */
    r->a[0] = r->a[0] + 0x4u;                                           /* 0x044F0A lea $4(a0),a0 */
    push_long(m, r, 0x00044F12u); sKk_0022B2(m, r, 0x00044F12u);        /* 0x044F0E jsr $22b2.w */
    /* DATA 0x044F12-0x044F15: inline string 'ON' read by the call above */
L_044F16:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0x02u;                          /* 0x044F16 move.b #$2,d0 */
    push_long(m, r, 0x00044F1Eu); if (sKk_044FA6(m, r) < 0) return -1;  /* 0x044F1A jsr $44fa6(pc) */
    r->a[0] = 0x0061C94Au;                                              /* 0x044F1E lea $61c94a.l,a0 */
    push_long(m, r, 0x00044F28u); sKk_0022B2(m, r, 0x00044F28u);        /* 0x044F24 jsr $22b2.w */
    /* DATA 0x044F28-0x044F2F: inline string 'ATK:--' read by the call above */
    if ((rd8(m, r->a[5] + 0x45D8u) & 0x02u) == 0u) goto L_044F44;       /* 0x044F30 btst #1,$45d8(a5); 0x044F36 beq $44f44 */
    r->a[0] = r->a[0] + 0x4u;                                           /* 0x044F38 lea $4(a0),a0 */
    push_long(m, r, 0x00044F40u); sKk_0022B2(m, r, 0x00044F40u);        /* 0x044F3C jsr $22b2.w */
    /* DATA 0x044F40-0x044F43: inline string 'ON' read by the call above */
L_044F44:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0x04u;                          /* 0x044F44 move.b #$4,d0 */
    push_long(m, r, 0x00044F4Cu); if (sKk_044FA6(m, r) < 0) return -1;  /* 0x044F48 jsr $44fa6(pc) */
    r->a[0] = 0x0061C8CEu;                                              /* 0x044F4C lea $61c8ce.l,a0 */
    push_long(m, r, 0x00044F56u); sKk_0022B2(m, r, 0x00044F56u);        /* 0x044F52 jsr $22b2.w */
    /* DATA 0x044F56-0x044F5F: inline string '2DISP:--' read by the call above */
    if ((rd8(m, r->a[5] + 0x45D8u) & 0x04u) == 0u) goto L_044F74;       /* 0x044F60 btst #2,$45d8(a5); 0x044F66 beq $44f74 */
    r->a[0] = r->a[0] + 0x4u;                                           /* 0x044F68 lea $4(a0),a0 */
    push_long(m, r, 0x00044F70u); sKk_0022B2(m, r, 0x00044F70u);        /* 0x044F6C jsr $22b2.w */
    /* DATA 0x044F70-0x044F73: inline string 'ON' read by the call above */
L_044F74:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0x08u;                          /* 0x044F74 move.b #$8,d0 */
    push_long(m, r, 0x00044F7Cu); if (sKk_044FA6(m, r) < 0) return -1;  /* 0x044F78 jsr $44fa6(pc) */
    r->a[0] = 0x0061C84Eu;                                              /* 0x044F7C lea $61c84e.l,a0 */
    push_long(m, r, 0x00044F86u); sKk_0022B2(m, r, 0x00044F86u);        /* 0x044F82 jsr $22b2.w */
    /* DATA 0x044F86-0x044F8F: inline string 'CROSS:--' read by the call above */
    if ((rd8(m, r->a[5] + 0x45D8u) & 0x08u) == 0u) goto L_044FA4;       /* 0x044F90 btst #3,$45d8(a5); 0x044F96 beq $44fa4 */
    r->a[0] = r->a[0] + 0x4u;                                           /* 0x044F98 lea $4(a0),a0 */
    push_long(m, r, 0x00044FA0u); sKk_0022B2(m, r, 0x00044FA0u);        /* 0x044F9C jsr $22b2.w */
    /* DATA 0x044FA0-0x044FA3: inline string 'ON' read by the call above */
L_044FA4:
    r->a[7] += 4u; return 0;                                            /* 0x044FA4 rts */
}

/* ROM 0x044FA6: attribute D6 of a menu line: lit when the cursor $45d6(a5) is in the mask D0 */
static int sKk_044FA6(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = set_word(r->d[1], rd16(m, r->a[5] + 0x45D6u));            /* 0x044FA6 move.w $45d6(a5),d1 */
    if ((r->d[0] & (1u << (r->d[1] & 31u))) != 0u) goto L_044FB4;       /* 0x044FAA btst d1,d0; 0x044FAC bne $44fb4 */
    r->d[6] = set_word(r->d[6], 0x8300u);                               /* 0x044FAE move.w #$8300,d6 */
    r->a[7] += 4u; return 0;                                            /* 0x044FB2 rts */
L_044FB4:
    r->d[6] = set_word(r->d[6], 0x8900u);                               /* 0x044FB4 move.w #$8900,d6 */
    r->a[7] += 4u; return 0;                                            /* 0x044FB8 rts */
}

/* ROM 0x044FBA: clear the grid */
static int sKk_044FBA(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = 7u;                                                       /* 0x044FBA moveq #$7,d1 */
L_044FBC:
    r->d[0] = 7u;                                                       /* 0x044FBC moveq #$7,d0 */
L_044FBE:
    r->a[0] -= 4u; wr32(m, r->a[0], 0u);                                /* 0x044FBE clr.l -(a0) */
    wr32(m, r->a[0] - 0x80u, 0u);                                       /* 0x044FC0 clr.l -$80(a0) */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));              /* 0x044FC4 dbra d0,$44fbe */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_044FBE;                    /* dbra taken */
    r->a[0] = r->a[0] - 0xE0u;                                          /* 0x044FC8 lea -$e0(a0),a0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));              /* 0x044FCC dbra d1,$44fbc */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_044FBC;                    /* dbra taken */
    wr16(m, r->a[0] + 0x70u, 0x0501u);                                  /* 0x044FD0 move.w #$501,$70(a0) */
    r->a[7] += 4u; return 0;                                            /* 0x044FD6 rts */
}

/* ROM 0x044FD8: draw the grid */
static int sKk_044FD8(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = 7u;                                                       /* 0x044FD8 moveq #$7,d1 */
L_044FDA:
    r->d[0] = 7u;                                                       /* 0x044FDA moveq #$7,d0 */
L_044FDC:
    r->a[0] -= 2u; wr16(m, r->a[0], 0x8001u);                           /* 0x044FDC move.w #$8001,-(a0) */
    wr16(m, r->a[0] - 0x80u, 0x0001u);                                  /* 0x044FE0 move.w #$1,-$80(a0) */
    r->a[0] -= 2u; wr16(m, r->a[0], 0x8101u);                           /* 0x044FE6 move.w #$8101,-(a0) */
    wr16(m, r->a[0] - 0x80u, 0x0101u);                                  /* 0x044FEA move.w #$101,-$80(a0) */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));              /* 0x044FF0 dbra d0,$44fdc */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_044FDC;                    /* dbra taken */
    r->a[0] = r->a[0] - 0xE0u;                                          /* 0x044FF4 lea -$e0(a0),a0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));              /* 0x044FF8 dbra d1,$44fda */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_044FDA;                    /* dbra taken */
    wr16(m, r->a[0] + 0x70u, 0x0501u);                                  /* 0x044FFC move.w #$501,$70(a0) */
    r->a[7] += 4u; return 0;                                            /* 0x045002 rts */
}

/* ROM 0x045320: print the 4-letter name of action $e(a2) */
static int sKk_045320(const f3mem_t *m, f3regs_t *r)
{
    r->a[1] = 0x00045004u;                                              /* 0x045320 lea $45004(pc),a1 */
    if (rd16(m, r->a[2] + 0x1Eu) == 0u) goto L_04532E;                  /* 0x045324 tst.w $1e(a2); 0x045328 beq $4532e */
    r->a[1] = 0x0004522Au;                                              /* 0x04532A lea $4522a(pc),a1 */
L_04532E:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0xEu));               /* 0x04532E move.w $e(a2),d0 */
    r->d[0] = (uint32_t)(uint16_t)r->d[0] * 0x0005u;                    /* 0x045332 mulu.w #$5,d0 */
    r->a[1] += (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];           /* 0x045336 adda.w d0,a1 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | rd8(m, r->a[1]); r->a[1] += 1u; /* 0x045338 move.b (a1)+,d6 */
    { uint16_t v = (uint16_t)r->d[6];  r->a[0] -= 2u; wr16(m, r->a[0], v); } /* 0x04533A move.w d6,-(a0) */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | rd8(m, r->a[1]); r->a[1] += 1u; /* 0x04533C move.b (a1)+,d6 */
    { uint16_t v = (uint16_t)r->d[6];  r->a[0] -= 2u; wr16(m, r->a[0], v); } /* 0x04533E move.w d6,-(a0) */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | rd8(m, r->a[1]); r->a[1] += 1u; /* 0x045340 move.b (a1)+,d6 */
    { uint16_t v = (uint16_t)r->d[6];  r->a[0] -= 2u; wr16(m, r->a[0], v); } /* 0x045342 move.w d6,-(a0) */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | rd8(m, r->a[1]); r->a[1] += 1u; /* 0x045344 move.b (a1)+,d6 */
    { uint16_t v = (uint16_t)r->d[6];  r->a[0] -= 2u; wr16(m, r->a[0], v); } /* 0x045346 move.w d6,-(a0) */
    r->a[7] += 4u; return 0;                                            /* 0x045348 rts */
}

/* The code itself: 1 = left at a wait (jsr $a86), 0 = left with an rts. */
static int run(const f3mem_t *m, f3regs_t *r)
{
    int cy;
    uint32_t bz;

    switch (r->pc) {
    case 0x0004435Cu: goto L_04435C;
    case 0x0004449Au: goto L_04449A;
    case 0x000445D6u: goto L_0445D6;
    case 0x000446B4u: goto L_0446B4;
    case 0x000446BEu: goto L_0446BE;
    case 0x000446C8u: goto L_0446C8;
    case 0x00044700u: goto L_044700;
    case 0x00044B84u: goto L_044B84;
    case 0x00044DBCu: goto L_044DBC;
    case 0x00044E32u: goto L_044E32;
    case 0x00044E6Au: goto L_044E6A;
    case 0x0004442Eu: goto L_04442E;
    case 0x0004448Au: goto L_04448A;
    case 0x0004460Cu: goto L_04460C;
    case 0x00044652u: goto L_044652;
    case 0x000443BCu: goto L_0443BC;
    case 0x00044424u: goto L_044424;
    case 0x00044618u: goto L_044618;
    case 0x0004465Au: goto L_04465A;
    case 0x00044E44u: goto L_044E44;
    case 0x00044E56u: goto L_044E56;
    case 0x00044E7Cu: goto L_044E7C;
    case 0x00044E96u: goto L_044E96;
    default: return -1;
    }
L_04435C:
    push_long(m, r, 0x00044360u); if (sKk_00041A(m, r) < 0) return -1;  /* 0x04435C jsr $41a.w */
    push_long(m, r, 0x00044364u); if (Kk_002640(m, r) < 0) return -1;   /* 0x044360 jsr $2640.w */
    push_long(m, r, 0x00044368u); if (Kk_00268E(m, r) < 0) return -1;   /* 0x044364 jsr $268e.w */
    push_long(m, r, 0x0004436Cu); if (Kk_0026BA(m, r) < 0) return -1;   /* 0x044368 jsr $26ba.w */
    push_long(m, r, 0x00044370u); if (Kk_0025DA(m, r) < 0) return -1;   /* 0x04436C jsr $25da.w */
    r->a[0] = 0x0003D66Cu;                                              /* 0x044370 lea $3d66c.l,a0 */
    r->d[0] = 0x100002FFu;                                              /* 0x044376 move.l #$100002ff,d0 */
    push_long(m, r, 0x00044380u); if (Kk_0027FA(m, r) < 0) return -1;   /* 0x04437C jsr $27fa.w */
    r->a[0] = 0x00627200u;                                              /* 0x044380 lea $627200.l,a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u);  /* 0x044386 adda.w -$7ef8(a5),a0 */
    r->d[1] = set_word(r->d[1], 0x00DFu);                               /* 0x04438A move.w #$df,d1 */
L_04438E:
    wr16(m, r->a[0], (uint16_t)(rd16(m, r->a[0]) & 0xFFF0u));           /* 0x04438E andi.w #$fff0,(a0) */
    wr16(m, r->a[0], (uint16_t)(rd16(m, r->a[0]) | 0x0008u)); r->a[0] += 2u; /* 0x044392 ori.w #$8,(a0)+ */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));              /* 0x044396 dbra d1,$4438e */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_04438E;                    /* dbra taken */
    push_word(m, r, 0x0005u);                                           /* 0x04439A move.w #$5,-(a7) */
    push_long(m, r, 0x000443A2u); if (Kk_000CD2(m, r) < 0) return -1;   /* 0x04439E jsr $cd2.w */
    r->a[7] += 2u;                                                      /* 0x0443A2 addq.l #2,a7 */
    push_long(m, r, 0x0003D5E0u);                                       /* 0x0443A4 move.l #$3d5e0,-(a7) */
    push_word(m, r, 0x0003u);                                           /* 0x0443AA move.w #$3,-(a7) */
    push_long(m, r, 0x000443B2u); if (Kk_000CD2(m, r) < 0) return -1;   /* 0x0443AE jsr $cd2.w */
    r->a[7] += 6u;                                                      /* 0x0443B2 addq.l #6,a7 */
    push_word(m, r, 0x0002u);                                           /* 0x0443B4 move.w #$2,-(a7) */
    push_long(m, r, 0x000443BCu); r->pc = 0x00000A86u; return 1;        /* 0x0443B8 jsr $a86.w */
L_0443BC:
    r->a[7] += 2u;                                                      /* 0x0443BC addq.l #2,a7 */
    r->a[0] = 0x0061CAB8u;                                              /* 0x0443BE lea $61cab8.l,a0 */
    push_long(m, r, 0x000443C8u); if (sKk_044FD8(m, r) < 0) return -1;  /* 0x0443C4 jsr $44fd8(pc) */
    r->a[2] = r->a[5] + 0x31CCu;                                        /* 0x0443C8 lea $31cc(a5),a2 */
    r->a[3] = r->a[5] + 0x33CCu;                                        /* 0x0443CC lea $33cc(a5),a3 */
    push_long(m, r, 0x000443D4u); if (sKk_044AB4(m, r) < 0) return -1;  /* 0x0443D0 jsr $44ab4(pc) */
    push_long(m, r, 0x000443D8u); if (sKk_044A7A(m, r) < 0) return -1;  /* 0x0443D4 jsr $44a7a(pc) */
    push_long(m, r, 0x000443DCu); if (Kk_044AF4(m, r) < 0) return -1;   /* 0x0443D8 jsr $44af4(pc) */
    { uint32_t v = r->a[2]; r->a[2] = r->a[3]; r->a[3] = v; }           /* 0x0443DC exg a2,a3 */
    { uint32_t v = r->a[2]; r->a[2] = r->a[3]; r->a[3] = v; }           /* 0x0443DE exg a2,a3 */
    r->a[4] = 0x000458ACu;                                              /* 0x0443E0 lea $458ac.l,a4 */
    r->d[2] = set_word(r->d[2], 0xFFD0u);                               /* 0x0443E6 move.w #$ffd0,d2 */
    r->d[3] = set_word(r->d[3], 0u);                                    /* 0x0443EA clr.w d3 */
    r->d[4] = set_word(r->d[4], 0u);                                    /* 0x0443EC clr.w d4 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x8u));               /* 0x0443EE move.w $8(a4),d5 */
    r->d[7] = set_word(r->d[7], rd16(m, r->a[4] + 0xAu));               /* 0x0443F2 move.w $a(a4),d7 */
    push_long(m, r, 0x000443FAu); if (sKk_04453A(m, r) < 0) return -1;  /* 0x0443F6 jsr $4453a(pc) */
    wr16(m, r->a[5] + 0x45C8u, (uint16_t)r->d[2]); wr16(m, r->a[5] + 0x45CAu, (uint16_t)r->d[3]); wr16(m, r->a[5] + 0x45CCu, (uint16_t)r->d[4]); wr16(m, r->a[5] + 0x45CEu, (uint16_t)r->d[5]); wr16(m, r->a[5] + 0x45D0u, (uint16_t)r->d[7]); /* 0x0443FA movem.w d2/d3/d4/d5/d7,$45c8(a5) */
    wr16(m, r->a[2] + 0x12u, 0x0100u);                                  /* 0x044400 move.w #$100,$12(a2) */
    wr16(m, r->a[3] + 0x22u, 0xFFD8u);                                  /* 0x044406 move.w #$ffd8,$22(a3) */
    wr16(m, r->a[3] + 0x4u, 0xFFD0u);                                   /* 0x04440C move.w #$ffd0,$4(a3) */
    wr16(m, r->a[5] + 0x45D6u, 0u);                                     /* 0x044412 clr.w $45d6(a5) */
    wr8(m, r->a[5] + 0x45D8u, 0x0Bu);                                   /* 0x044416 move.b #$b,$45d8(a5) */
L_04441C:
    push_word(m, r, 0x0001u);                                           /* 0x04441C move.w #$1,-(a7) */
    push_long(m, r, 0x00044424u); r->pc = 0x00000A86u; return 1;        /* 0x044420 jsr $a86.w */
L_044424:
    r->a[7] += 2u;                                                      /* 0x044424 addq.l #2,a7 */
    push_long(m, r, 0x0004442Au); if (Kk_04534A(m, r) < 0) return -1;   /* 0x044426 jsr $4534a(pc) */
    push_long(m, r, 0x0004442Eu); goto L_0445D6;   /* 0x04442A jsr $445d6(pc) */
L_04442E:
    push_long(m, r, 0x00044432u); if (sKk_044718(m, r) < 0) return -1;  /* 0x04442E jsr $44718(pc) */
    if ((rd8(m, r->a[5] + 0x45D8u) & 0x04u) == 0u) goto L_04441C;       /* 0x044432 btst #2,$45d8(a5); 0x044438 beq $4441c */
    push_long(m, r, r->a[6]); push_long(m, r, r->a[4]); push_long(m, r, r->a[3]); push_long(m, r, r->d[7]); push_long(m, r, r->d[6]); push_long(m, r, r->d[5]); push_long(m, r, r->d[4]); push_long(m, r, r->d[3]); push_long(m, r, r->d[2]); /* 0x04443A movem.l d2/d3/d4/d5/d6/d7/a3/a4/a6,-(a7) */
    for (int i = 0; i < 5; i++) r->d[i < 4 ? 2 + i : 7] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] + 0x45C8u + 2u * (uint32_t)i); /* 0x04443E movem.w $45c8(a5),d2/d3/d4/d5/d7 */
    r->a[4] = 0x000458ACu;                                              /* 0x044444 lea $458ac.l,a4 */
    push_long(m, r, 0x0004448Au);                                       /* 0x04444A pea $4448a(pc) */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x04444E swap d0 */
    if ((r->d[0] & 0x00000010u) != 0u) goto L_04449A;                   /* 0x044450 btst #4,d0; 0x044454 bne $4449a */
    if ((r->d[0] & 0x00000100u) != 0u) goto L_0444AE;                   /* 0x044458 btst #8,d0; 0x04445C bne $444ae */
    if ((r->d[0] & 0x00000020u) != 0u) goto L_0444C8;                   /* 0x044460 btst #5,d0; 0x044464 bne $444c8 */
    if ((r->d[0] & 0x00000200u) != 0u) goto L_0444DA;                   /* 0x044468 btst #9,d0; 0x04446C bne $444da */
    if ((r->d[0] & 0x00000040u) != 0u) goto L_0444EE;                   /* 0x044470 btst #6,d0; 0x044474 bne $444ee */
    if ((r->d[0] & 0x00000400u) != 0u) goto L_0444F6;                   /* 0x044478 btst #10,d0; 0x04447C bne $444f6 */
    if ((r->d[0] & 0x0Fu) != 0u) goto L_0444FE;                         /* 0x044480 bftst d0{28:4}; 0x044484 bne $444fe */
    r->a[7] += 4u; return 0;                                            /* 0x044488 rts */
L_04448A:
    wr16(m, r->a[5] + 0x45C8u, (uint16_t)r->d[2]); wr16(m, r->a[5] + 0x45CAu, (uint16_t)r->d[3]); wr16(m, r->a[5] + 0x45CCu, (uint16_t)r->d[4]); wr16(m, r->a[5] + 0x45CEu, (uint16_t)r->d[5]); wr16(m, r->a[5] + 0x45D0u, (uint16_t)r->d[7]); /* 0x04448A movem.w d2/d3/d4/d5/d7,$45c8(a5) */
    push_long(m, r, 0x00044494u); if (sKk_044526(m, r) < 0) return -1;  /* 0x044490 jsr $44526(pc) */
    r->d[2] = rd32(m, r->a[7]); r->d[3] = rd32(m, r->a[7] + 0x4u); r->d[4] = rd32(m, r->a[7] + 0x8u); r->d[5] = rd32(m, r->a[7] + 0xCu); r->d[6] = rd32(m, r->a[7] + 0x10u); r->d[7] = rd32(m, r->a[7] + 0x14u); r->a[3] = rd32(m, r->a[7] + 0x18u); r->a[4] = rd32(m, r->a[7] + 0x1Cu); r->a[6] = rd32(m, r->a[7] + 0x20u); r->a[7] += 36u; /* 0x044494 movem.l (a7)+,d2/d3/d4/d5/d6/d7/a3/a4/a6 */
    goto L_04441C;                                                      /* 0x044498 bra $4441c */
L_04449A:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] - 0x2u));               /* 0x04449A move.w -$2(a4),d0 */
    r->d[0] = (uint32_t)(uint16_t)r->d[0] * 0x000Eu;                    /* 0x04449E mulu.w #$e,d0 */
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] + 0x000Eu)); /* 0x0444A2 addi.w #$e,d4 */
    if ((uint16_t)r->d[4] <= (uint16_t)r->d[0]) goto L_0444BC;          /* 0x0444A6 cmp.w d0,d4; 0x0444A8 bls $444bc */
    r->d[4] = set_word(r->d[4], 0u);                                    /* 0x0444AA clr.w d4 */
    goto L_0444BC;                                                      /* 0x0444AC bra $444bc */
L_0444AE:
    cy = (uint16_t)r->d[4] < 0x000Eu;                                   /* flag before the write */
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] - 0x000Eu)); /* 0x0444AE subi.w #$e,d4 */
    if (cy == 0) goto L_0444BC;                                         /* 0x0444B2 bcc $444bc */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] - 0x2u));               /* 0x0444B4 move.w -$2(a4),d4 */
    r->d[4] = (uint32_t)(uint16_t)r->d[4] * 0x000Eu;                    /* 0x0444B8 mulu.w #$e,d4 */
L_0444BC:
    r->d[7] = set_word(r->d[7], rd16(m, r->a[4] + 0xAu + (uint32_t)(int32_t)(int16_t)r->d[4])); /* 0x0444BC move.w $a(a4,d4.w),d7 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x8u + (uint32_t)(int32_t)(int16_t)r->d[4])); /* 0x0444C0 move.w $8(a4,d4.w),d5 */
    return sKk_04453A(m, r);                                           /* 0x0444C4 bra $4453a */
L_0444C8:
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] + 0x0001u)); /* 0x0444C8 addq.w #1,d7 */
    if ((uint16_t)r->d[7] < rd16(m, r->a[4] + 0xCu + (uint32_t)(int32_t)(int16_t)r->d[4])) return sKk_04453A(m, r); /* 0x0444CA cmp.w $c(a4,d4.w),d7; 0x0444CE bcs $4453a */
    r->d[7] = set_word(r->d[7], rd16(m, r->a[4] + 0xAu + (uint32_t)(int32_t)(int16_t)r->d[4])); /* 0x0444D2 move.w $a(a4,d4.w),d7 */
    return sKk_04453A(m, r);                                           /* 0x0444D6 bra $4453a */
L_0444DA:
    cy = (uint16_t)r->d[7] < 0x0001u;                                   /* flag before the write */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] - 0x0001u)); /* 0x0444DA subq.w #1,d7 */
    if (cy != 0) goto L_0444E6;                                         /* 0x0444DC bcs $444e6 */
    if ((uint16_t)r->d[7] >= rd16(m, r->a[4] + 0xAu + (uint32_t)(int32_t)(int16_t)r->d[4])) return sKk_04453A(m, r); /* 0x0444DE cmp.w $a(a4,d4.w),d7; 0x0444E2 bcc $4453a */
L_0444E6:
    r->d[7] = set_word(r->d[7], rd16(m, r->a[4] + 0xCu + (uint32_t)(int32_t)(int16_t)r->d[4])); /* 0x0444E6 move.w $c(a4,d4.w),d7 */
    return sKk_04453A(m, r);                                           /* 0x0444EA bra $4453a */
L_0444EE:
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] ^ 0x0100u)); /* 0x0444EE eori.w #$100,d5 */
    return sKk_04453A(m, r);                                           /* 0x0444F2 bra $4453a */
L_0444F6:
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] ^ 0x0200u)); /* 0x0444F6 eori.w #$200,d5 */
    return sKk_04453A(m, r);                                           /* 0x0444FA bra $4453a */
L_0444FE:
    if ((r->d[0] & 0x00000001u) == 0u) goto L_044508;                   /* 0x0444FE btst #0,d0; 0x044502 beq $44508 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x0001u)); /* 0x044504 addq.w #1,d3 */
    goto L_044510;                                                      /* 0x044506 bra $44510 */
L_044508:
    if ((r->d[0] & 0x00000002u) == 0u) goto L_044510;                   /* 0x044508 btst #1,d0; 0x04450C beq $44510 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] - 0x0001u)); /* 0x04450E subq.w #1,d3 */
L_044510:
    if ((r->d[0] & 0x00000004u) == 0u) goto L_04451A;                   /* 0x044510 btst #2,d0; 0x044514 beq $4451a */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x0001u)); /* 0x044516 addq.w #1,d2 */
    goto L_044522;                                                      /* 0x044518 bra $44522 */
L_04451A:
    if ((r->d[0] & 0x00000008u) == 0u) goto L_044522;                   /* 0x04451A btst #3,d0; 0x04451E beq $44522 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - 0x0001u)); /* 0x044520 subq.w #1,d2 */
L_044522:
    return sKk_04453A(m, r);                                           /* 0x044522 bra $4453a */
L_0445D4:
    r->a[7] += 4u; return 0;                                            /* 0x0445D4 rts */
L_0445D6:
    if ((r->d[0] & 0x00000080u) == 0u) goto L_0445D4;                   /* 0x0445D6 btst #7,d0; 0x0445DA beq $445d4 */
    if ((int16_t)rd16(m, r->a[5] + 0x45D2u) >= 0) goto L_0445D4;        /* 0x0445DC tst.w $45d2(a5); 0x0445E0 bpl $445d4 */
    wr16(m, r->a[2] + 0x20u, (uint16_t)(rd16(m, r->a[2] + 0x20u) - 0x0001u)); /* 0x0445E2 subq.w #1,$20(a2) */
    if ((int16_t)rd16(m, r->a[2] + 0x20u) >= 0) goto L_0445EE;          /* 0x0445E6 bpl $445ee */
    wr16(m, r->a[2] + 0x20u, 0x0004u);                                  /* 0x0445E8 move.w #$4,$20(a2) */
L_0445EE:
    push_word(m, r, 0x0003u);                                           /* 0x0445EE move.w #$3,-(a7) */
    push_long(m, r, 0x000445F6u);   /* 0x0445F2 jsr $b98.w */
    r->pc = 0x000B98u;
    if (Kk_000B98(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                      /* 0x0445F6 addq.l #2,a7 */
    push_word(m, r, 0x0005u);                                           /* 0x0445F8 move.w #$5,-(a7) */
    push_long(m, r, 0x00044600u);   /* 0x0445FC jsr $b98.w */
    r->pc = 0x000B98u;
    if (Kk_000B98(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                      /* 0x044600 addq.l #2,a7 */
    wr8(m, 0x00408160u, 0xFFu);                                         /* 0x044602 st $408160.l */
    push_long(m, r, 0x0004460Cu); goto L_044E32;   /* 0x044608 jsr $44e32(pc) */
L_04460C:
    push_long(m, r, 0x00044610u); if (sKk_044ED4(m, r) < 0) return -1;  /* 0x04460C jsr $44ed4(pc) */
    push_word(m, r, 0x0001u);                                           /* 0x044610 move.w #$1,-(a7) */
    push_long(m, r, 0x00044618u); r->pc = 0x00000A86u; return 1;        /* 0x044614 jsr $a86.w */
L_044618:
    r->a[7] += 2u;                                                      /* 0x044618 addq.l #2,a7 */
    wr8(m, r->a[5] + 0x138Au, (uint8_t)(rd8(m, r->a[5] + 0x138Au) | 0x80u)); /* 0x04461A ori.b #$80,$138a(a5) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[5] + 0x138Bu);      /* 0x044620 move.b $138b(a5),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(~(uint8_t)r->d[0]);   /* 0x044624 not.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & rd8(m, r->a[5] + 0x138Au)); /* 0x044626 and.b $138a(a5),d0 */
    r->d[7] = set_word(r->d[7], rd16(m, r->a[5] + 0x45D6u));            /* 0x04462A move.w $45d6(a5),d7 */
    if ((r->d[0] & 0x00000080u) == 0u) goto L_04464E;                   /* 0x04462E btst #7,d0; 0x044632 beq $4464e */
    if ((r->d[0] & 0x00000001u) != 0u) goto L_04467A;                   /* 0x044634 btst #0,d0; 0x044638 bne $4467a */
    if ((r->d[0] & 0x00000002u) != 0u) goto L_044688;                   /* 0x04463A btst #1,d0; 0x04463E bne $44688 */
    if ((r->d[0] & 0x00000004u) != 0u) goto L_0446AE;                   /* 0x044640 btst #2,d0; 0x044644 bne $446ae */
    if ((r->d[0] & 0x00000008u) != 0u) goto L_0446AE;                   /* 0x044646 btst #3,d0; 0x04464A bne $446ae */
    goto L_04460C;                                                      /* 0x04464C bra $4460c */
L_04464E:
    push_long(m, r, 0x00044652u); goto L_044E6A;   /* 0x04464E jsr $44e6a(pc) */
L_044652:
    push_word(m, r, 0x0001u);                                           /* 0x044652 move.w #$1,-(a7) */
    push_long(m, r, 0x0004465Au); r->pc = 0x00000A86u; return 1;        /* 0x044656 jsr $a86.w */
L_04465A:
    r->a[7] += 2u;                                                      /* 0x04465A addq.l #2,a7 */
    push_word(m, r, 0x0003u);                                           /* 0x04465C move.w #$3,-(a7) */
    push_long(m, r, 0x00044664u); if (Kk_000BEA(m, r) < 0) return -1;   /* 0x044660 jsr $bea.w */
    r->a[7] += 2u;                                                      /* 0x044664 addq.l #2,a7 */
    push_word(m, r, 0x0005u);                                           /* 0x044666 move.w #$5,-(a7) */
    push_long(m, r, 0x0004466Eu); if (Kk_000BEA(m, r) < 0) return -1;   /* 0x04466A jsr $bea.w */
    r->a[7] += 2u;                                                      /* 0x04466E addq.l #2,a7 */
    wr8(m, 0x00408160u, 0u);                                            /* 0x044670 sf $408160.l */
    return Kk_04534A(m, r);                                           /* 0x044676 bra $4534a */
L_04467A:
    wr16(m, r->a[5] + 0x45D6u, (uint16_t)(rd16(m, r->a[5] + 0x45D6u) - 0x0001u)); /* 0x04467A subq.w #1,$45d6(a5) */
    if ((int16_t)rd16(m, r->a[5] + 0x45D6u) >= 0) goto L_04460C;        /* 0x04467E bpl $4460c */
    wr16(m, r->a[5] + 0x45D6u, 0x0003u);                                /* 0x044680 move.w #$3,$45d6(a5) */
    goto L_04460C;                                                      /* 0x044686 bra $4460c */
L_044688:
    wr16(m, r->a[5] + 0x45D6u, (uint16_t)(rd16(m, r->a[5] + 0x45D6u) + 0x0001u)); /* 0x044688 addq.w #1,$45d6(a5) */
    if (rd16(m, r->a[5] + 0x45D6u) <= 0x0003u) goto L_04460C;           /* 0x04468C cmpi.w #$3,$45d6(a5); 0x044692 bls $4460c */
    wr16(m, r->a[5] + 0x45D6u, 0u);                                     /* 0x044696 clr.w $45d6(a5) */
    goto L_04460C;                                                      /* 0x04469A bra $4460c */
L_0446AE:
    switch (rd32(m, 0x0004469Eu + (uint32_t)(int32_t)(int16_t)r->d[7] * 4u)) { case 0x000446B4u: goto L_0446B4; case 0x000446BEu: goto L_0446BE; case 0x000446C8u: goto L_0446C8; case 0x00044700u: goto L_044700; default: return -1; } /* 0x0446AE jmp ([$4469e,pc,d7.w*4]) */
L_0446B4:
    wr8(m, r->a[5] + 0x45D8u, (uint8_t)(rd8(m, r->a[5] + 0x45D8u) ^ 0x01u)); /* 0x0446B4 bchg #0,$45d8(a5) */
    goto L_04460C;                                                      /* 0x0446BA bra $4460c */
L_0446BE:
    wr8(m, r->a[5] + 0x45D8u, (uint8_t)(rd8(m, r->a[5] + 0x45D8u) ^ 0x02u)); /* 0x0446BE bchg #1,$45d8(a5) */
    goto L_04460C;                                                      /* 0x0446C4 bra $4460c */
L_0446C8:
    bz = (rd8(m, r->a[5] + 0x45D8u) & 0x04u);                           /* flag before the write */
    wr8(m, r->a[5] + 0x45D8u, (uint8_t)(rd8(m, r->a[5] + 0x45D8u) ^ 0x04u)); /* 0x0446C8 bchg #2,$45d8(a5) */
    if (bz == 0u) goto L_04460C;                                        /* 0x0446CE beq $4460c */
    r->a[0] = 0x0061CEA8u;                                              /* 0x0446D2 lea $61cea8.l,a0 */
    r->d[0] = 0x00000013u;                                              /* 0x0446D8 moveq #$13,d0 */
    r->d[1] = 6u;                                                       /* 0x0446DA moveq #$6,d1 */
    push_long(m, r, 0x000446E0u); if (sKk_044B6C(m, r) < 0) return -1;  /* 0x0446DC jsr $44b6c(pc) */
    r->a[0] = 0x0061CA98u;                                              /* 0x0446E0 lea $61ca98.l,a0 */
    r->d[0] = 0x0000000Bu;                                              /* 0x0446E6 moveq #$b,d0 */
    r->d[1] = 0x00000010u;                                              /* 0x0446E8 moveq #$10,d1 */
    push_long(m, r, 0x000446EEu); if (sKk_044B6C(m, r) < 0) return -1;  /* 0x0446EA jsr $44b6c(pc) */
    r->a[0] = 0x0061C22Eu;                                              /* 0x0446EE lea $61c22e.l,a0 */
    r->d[0] = 6u;                                                       /* 0x0446F4 moveq #$6,d0 */
    r->d[1] = 1u;                                                       /* 0x0446F6 moveq #$1,d1 */
    push_long(m, r, 0x000446FCu); if (sKk_044B6C(m, r) < 0) return -1;  /* 0x0446F8 jsr $44b6c(pc) */
    goto L_04460C;                                                      /* 0x0446FC bra $4460c */
L_044700:
    push_long(m, r, 0x0004460Cu);                                       /* 0x044700 pea $4460c(pc) */
    r->a[0] = 0x0061CAB8u;                                              /* 0x044704 lea $61cab8.l,a0 */
    bz = (rd8(m, r->a[5] + 0x45D8u) & 0x08u);                           /* flag before the write */
    wr8(m, r->a[5] + 0x45D8u, (uint8_t)(rd8(m, r->a[5] + 0x45D8u) ^ 0x08u)); /* 0x04470A bchg #3,$45d8(a5) */
    if (bz != 0u) return sKk_044FBA(m, r);                             /* 0x044710 bne $44fba */
    return sKk_044FD8(m, r);                                           /* 0x044714 bra $44fd8 */
L_044B84:
    r->a[0] = 0x0061C22Eu;                                              /* 0x044B84 lea $61c22e.l,a0 */
    r->d[6] = set_word(r->d[6], 0x8900u);                               /* 0x044B8A move.w #$8900,d6 */
    push_long(m, r, 0x00044B92u); sKk_0022B2(m, r, 0x00044B92u);        /* 0x044B8E jsr $22b2.w */
    /* DATA 0x044B92-0x044B95: inline string 'dx:' read by the call above */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x4u));               /* 0x044B96 move.w $4(a2),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, r->a[3] + 0x4u))); /* 0x044B9A sub.w $4(a3),d0 */
    if ((int16_t)(uint16_t)r->d[0] >= 0) goto L_044BA2;                 /* 0x044B9E bpl $44ba2 */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));    /* 0x044BA0 neg.w d0 */
L_044BA2:
    push_long(m, r, 0x00044BA6u); if (Kk_002370(m, r) < 0) return -1;   /* 0x044BA2 jsr $2370.w */
    r->a[0] = 0x0061C1AEu;                                              /* 0x044BA6 lea $61c1ae.l,a0 */
    push_long(m, r, 0x00044BB0u); sKk_0022B2(m, r, 0x00044BB0u);        /* 0x044BAC jsr $22b2.w */
    /* DATA 0x044BB0-0x044BB3: inline string 'dy:' read by the call above */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x8u));               /* 0x044BB4 move.w $8(a2),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, r->a[3] + 0x8u))); /* 0x044BB8 sub.w $8(a3),d0 */
    if ((int16_t)(uint16_t)r->d[0] >= 0) goto L_044BC0;                 /* 0x044BBC bpl $44bc0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));    /* 0x044BBE neg.w d0 */
L_044BC0:
    return Kk_002370(m, r);                                             /* 0x044BC0 jmp $2370.w */
L_044DBC:
    goto L_044DD2;                                                      /* 0x044DBC bra $44dd2 */
L_044DD2:
    r->d[6] = set_word(r->d[6], 0x8900u);                               /* 0x044DD2 move.w #$8900,d6 */
    r->a[0] = 0x0061C1D0u;                                              /* 0x044DD6 lea $61c1d0.l,a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[2] + 0x22u);    /* 0x044DDC adda.w $22(a2),a0 */
    push_long(m, r, 0x00044DE4u); sKk_0022B2(m, r, 0x00044DE4u);        /* 0x044DE0 jsr $22b2.w */
    /* DATA 0x044DE4-0x044DEF: inline string 'ANM-COUNT:' read by the call above */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x16Au));             /* 0x044DF0 move.w $16a(a2),d0 */
    push_long(m, r, 0x00044DF8u); if (Kk_002370(m, r) < 0) return -1;   /* 0x044DF4 jsr $2370.w */
    r->a[0] = 0x0061C150u;                                              /* 0x044DF8 lea $61c150.l,a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[2] + 0x22u);    /* 0x044DFE adda.w $22(a2),a0 */
    push_long(m, r, 0x00044E06u); sKk_0022B2(m, r, 0x00044E06u);        /* 0x044E02 jsr $22b2.w */
    /* DATA 0x044E06-0x044E09: inline string 'A4=' read by the call above */
    r->d[0] = r->a[4];                                                  /* 0x044E0A move.l a4,d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x044E0C swap d0 */
    push_long(m, r, 0x00044E12u); if (Kk_002370(m, r) < 0) return -1;   /* 0x044E0E jsr $2370.w */
    r->d[0] = set_word(r->d[0], (uint16_t)r->a[4]);                     /* 0x044E12 move.w a4,d0 */
    push_long(m, r, 0x00044E18u); if (Kk_002370(m, r) < 0) return -1;   /* 0x044E14 jsr $2370.w */
    r->a[7] += 4u; return 0;                                            /* 0x044E18 rts */
L_044E32:
    r->a[0] = 0x0061CB50u;                                              /* 0x044E32 lea $61cb50.l,a0 */
    push_long(m, r, 0x00044E3Cu); if (sKk_044EA0(m, r) < 0) return -1;  /* 0x044E38 jsr $44ea0(pc) */
    push_word(m, r, 0x0001u);                                           /* 0x044E3C move.w #$1,-(a7) */
    push_long(m, r, 0x00044E44u); r->pc = 0x00000A86u; return 1;        /* 0x044E40 jsr $a86.w */
L_044E44:
    r->a[7] += 2u;                                                      /* 0x044E44 addq.l #2,a7 */
    push_long(m, r, 0x00044E4Au); if (sKk_044EAC(m, r) < 0) return -1;  /* 0x044E46 jsr $44eac(pc) */
    r->d[1] = set_word(r->d[1], 0x0007u);                               /* 0x044E4A move.w #$7,d1 */
L_044E4E:
    push_word(m, r, 0x0001u);                                           /* 0x044E4E move.w #$1,-(a7) */
    push_long(m, r, 0x00044E56u); r->pc = 0x00000A86u; return 1;        /* 0x044E52 jsr $a86.w */
L_044E56:
    r->a[7] += 2u;                                                      /* 0x044E56 addq.l #2,a7 */
    r->a[0] = r->a[0] + 0x80u;                                          /* 0x044E58 lea $80(a0),a0 */
    push_long(m, r, 0x00044E60u); if (sKk_044EA6(m, r) < 0) return -1;  /* 0x044E5C jsr $44ea6(pc) */
    push_long(m, r, 0x00044E64u); if (sKk_044EAC(m, r) < 0) return -1;  /* 0x044E60 jsr $44eac(pc) */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));              /* 0x044E64 dbra d1,$44e4e */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_044E4E;                    /* dbra taken */
    r->a[7] += 4u; return 0;                                            /* 0x044E68 rts */
L_044E6A:
    r->a[0] = 0x0061C750u;                                              /* 0x044E6A lea $61c750.l,a0 */
    r->d[1] = set_word(r->d[1], 0x0008u);                               /* 0x044E70 move.w #$8,d1 */
L_044E74:
    push_word(m, r, 0x0001u);                                           /* 0x044E74 move.w #$1,-(a7) */
    push_long(m, r, 0x00044E7Cu); r->pc = 0x00000A86u; return 1;        /* 0x044E78 jsr $a86.w */
L_044E7C:
    r->a[7] += 2u;                                                      /* 0x044E7C addq.l #2,a7 */
    push_long(m, r, 0x00044E82u); if (sKk_044EAC(m, r) < 0) return -1;  /* 0x044E7E jsr $44eac(pc) */
    push_long(m, r, 0x00044E86u); if (sKk_044EB2(m, r) < 0) return -1;  /* 0x044E82 jsr $44eb2(pc) */
    r->a[0] = r->a[0] + 0x180u;                                         /* 0x044E86 lea $180(a0),a0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));              /* 0x044E8A dbra d1,$44e74 */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_044E74;                    /* dbra taken */
    push_word(m, r, 0x0001u);                                           /* 0x044E8E move.w #$1,-(a7) */
    push_long(m, r, 0x00044E96u); r->pc = 0x00000A86u; return 1;        /* 0x044E92 jsr $a86.w */
L_044E96:
    r->a[7] += 2u;                                                      /* 0x044E96 addq.l #2,a7 */
    r->a[0] = r->a[0] - 0x80u;                                          /* 0x044E98 lea -$80(a0),a0 */
    return sKk_044EB2(m, r);                                           /* 0x044E9C bra $44eb2 */
}

int Kk_04435C(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    for (;;) {
        rc = run(m, r);
        if (rc < 0) return -1;
        if (rc == 1) return 0;
        r->pc = rd32(m, r->a[7] - 4u);      /* where the rts went */
        if (r->pc != 0x0004442Eu && r->pc != 0x0004448Au && r->pc != 0x0004460Cu && r->pc != 0x00044652u) return 0;
    }
}
