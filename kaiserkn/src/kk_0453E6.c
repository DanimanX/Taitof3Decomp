/* ROM 0x0453E6: task: screen to look at the patterns of a character with 8 hit / attack boxes on top (nothing in the ROM starts it; checked by setting the PC; 0x04549A = after the call that reads the buttons) */
#include "kk_auto.h"

/* DATA 0x0458AA-0x0458AB: number of the last character, read by cmp.w $458aa(pc),d0 at 0x045596 and move.w at 0x0455A8 */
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

static int sKk_04568A(const f3mem_t *m, f3regs_t *r);
static int sKk_0456A0(const f3mem_t *m, f3regs_t *r);
static int sKk_0456E0(const f3mem_t *m, f3regs_t *r);
static int sKk_045714(const f3mem_t *m, f3regs_t *r);
static int sKk_04570A(const f3mem_t *m, f3regs_t *r);
static int sKk_045710(const f3mem_t *m, f3regs_t *r);
static int sKk_045744(const f3mem_t *m, f3regs_t *r);
static int sKk_0457E0(const f3mem_t *m, f3regs_t *r);
static int sKk_045774(const f3mem_t *m, f3regs_t *r);
static int sKk_045806(const f3mem_t *m, f3regs_t *r);
static int sKk_045874(const f3mem_t *m, f3regs_t *r);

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

/* ROM 0x04568A: clear the 8 boxes (offsets 0, sizes 1) */
static int sKk_04568A(const f3mem_t *m, f3regs_t *r)
{
    r->a[1] = r->a[6];                                                  /* 0x04568A movea.l a6,a1 */
    r->d[0] = set_word(r->d[0], 0x0007u);                               /* 0x04568C move.w #$7,d0 */
L_045690:
    wr32(m, r->a[1], 0u); r->a[1] += 4u;                                /* 0x045690 clr.l (a1)+ */
    wr32(m, r->a[1], 0x00010001u); r->a[1] += 4u;                       /* 0x045692 move.l #$10001,(a1)+ */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));              /* 0x045698 dbra d0,$45690 */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_045690;                    /* dbra taken */
    r->a[7] += 4u; return 0;                                            /* 0x04569C rts */
}

/* ROM 0x0456A0: title of the screen */
static int sKk_0456A0(const f3mem_t *m, f3regs_t *r)
{
    r->d[6] = set_word(r->d[6], 0x8300u);                               /* 0x0456A0 move.w #$8300,d6 */
    r->a[0] = 0x0061CC4Cu;                                              /* 0x0456A4 lea $61cc4c.l,a0 */
    if (rd8(m, r->a[6] + 0x4Au) != 0u) goto L_0456C8;                   /* 0x0456AA tst.b $4a(a6); 0x0456AE bne $456c8 */
    push_long(m, r, 0x000456B4u); sKk_0022B2(m, r, 0x000456B4u);        /* 0x0456B0 jsr $22b2.w */
    /* DATA 0x0456B4-0x0456C5: inline string '--- HIT DATA ---' read by the call above */
    r->a[7] += 4u; return 0;                                            /* 0x0456C6 rts */
L_0456C8:
    push_long(m, r, 0x000456CCu); sKk_0022B2(m, r, 0x000456CCu);        /* 0x0456C8 jsr $22b2.w */
    /* DATA 0x0456CC-0x0456DD: inline string '--- ATK DATA ---' read by the call above */
    r->a[7] += 4u; return 0;                                            /* 0x0456DE rts */
}

/* ROM 0x0456E0: print the 8 boxes, the chosen one (D7) in another colour */
static int sKk_0456E0(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[4]);                                           /* 0x0456E0 move.l a4,-(a7) */
    push_word(m, r, (uint16_t)r->d[5]);                                 /* 0x0456E2 move.w d5,-(a7) */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[7]);                     /* 0x0456E4 move.w d7,d5 */
    r->d[7] = set_word(r->d[7], 0x0007u);                               /* 0x0456E6 move.w #$7,d7 */
L_0456EA:
    r->d[6] = set_word(r->d[6], 0x8300u);                               /* 0x0456EA move.w #$8300,d6 */
    if ((uint16_t)r->d[7] != (uint16_t)r->d[5]) goto L_0456F6;          /* 0x0456EE cmp.w d5,d7; 0x0456F0 bne $456f6 */
    r->d[6] = set_word(r->d[6], 0x8500u);                               /* 0x0456F2 move.w #$8500,d6 */
L_0456F6:
    r->a[4] = r->a[6] + (uint32_t)(int32_t)(int16_t)r->d[7] * 8u;       /* 0x0456F6 lea $0(a6,d7.w*8),a4 */
    push_long(m, r, 0x000456FEu); if (sKk_045714(m, r) < 0) return -1;  /* 0x0456FA jsr $45714(pc) */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));              /* 0x0456FE dbra d7,$456ea */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_0456EA;                    /* dbra taken */
    r->d[7] = set_word(r->d[7], (uint16_t)r->d[5]);                     /* 0x045702 move.w d5,d7 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[7])); r->a[7] += 2u;       /* 0x045704 move.w (a7)+,d5 */
    r->a[4] = rd32(m, r->a[7]); r->a[7] += 4u;                          /* 0x045706 movea.l (a7)+,a4 */
    r->a[7] += 4u; return 0;                                            /* 0x045708 rts */
}

/* ROM 0x045714: print box D7 (A4: x, width, y, height) */
static int sKk_045714(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x0061CB28u;                                              /* 0x045714 lea $61cb28.l,a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[7]);                     /* 0x04571A move.w d7,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 7));    /* 0x04571C lsl.w #7,d0 */
    r->a[0] -= (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];           /* 0x04571E suba.w d0,a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4])); r->a[4] += 2u;       /* 0x045720 move.w (a4)+,d0 */
    push_long(m, r, 0x00045726u); if (Kk_002370(m, r) < 0) return -1;   /* 0x045722 jsr $2370.w */
    r->a[0] -= 2u; wr16(m, r->a[0], 0u);                                /* 0x045726 clr.w -(a0) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4])); r->a[4] += 2u;       /* 0x045728 move.w (a4)+,d0 */
    push_long(m, r, 0x0004572Eu); if (Kk_002370(m, r) < 0) return -1;   /* 0x04572A jsr $2370.w */
    r->a[0] -= 2u; wr16(m, r->a[0], 0u);                                /* 0x04572E clr.w -(a0) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4])); r->a[4] += 2u;       /* 0x045730 move.w (a4)+,d0 */
    push_long(m, r, 0x00045736u); if (Kk_002370(m, r) < 0) return -1;   /* 0x045732 jsr $2370.w */
    r->a[0] -= 2u; wr16(m, r->a[0], 0u);                                /* 0x045736 clr.w -(a0) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4])); r->a[4] += 2u;       /* 0x045738 move.w (a4)+,d0 */
    push_long(m, r, 0x0004573Eu); if (Kk_002370(m, r) < 0) return -1;   /* 0x04573A jsr $2370.w */
    r->a[4] = r->a[4] - 0x8u;                                           /* 0x04573E lea -$8(a4),a4 */
    r->a[7] += 4u; return 0;                                            /* 0x045742 rts */
}

/* ROM 0x04570A: print box D7 in the normal colour */
static int sKk_04570A(const f3mem_t *m, f3regs_t *r)
{
    r->d[6] = set_word(r->d[6], 0x8300u);                               /* 0x04570A move.w #$8300,d6 */
    return sKk_045714(m, r);                                           /* 0x04570E bra $45714 */
}

/* ROM 0x045710: print box D7 in the colour of the chosen one */
static int sKk_045710(const f3mem_t *m, f3regs_t *r)
{
    r->d[6] = set_word(r->d[6], 0x8500u);                               /* 0x045710 move.w #$8500,d6 */
    return sKk_045714(m, r);
}

/* ROM 0x045744: take colour and range of patterns of character $40(a6) */
static int sKk_045744(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] + 0x40u));              /* 0x045744 move.w $40(a6),d0 */
    r->d[0] = (uint32_t)(uint16_t)r->d[0] * 0x000Eu;                    /* 0x045748 mulu.w #$e,d0 */
    r->a[1] = 0x000458ACu + (uint32_t)(int32_t)(int16_t)r->d[0];        /* 0x04574C lea ($458ac,d0.w),a1 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 0x8u));               /* 0x045752 move.w $8(a1),d0 */
    wr8(m, r->a[6] + 0x48u, (uint8_t)r->d[0]);                          /* 0x045756 move.b d0,$48(a6) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 0xAu));               /* 0x04575A move.w $a(a1),d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[1] + 0xCu));               /* 0x04575E move.w $c(a1),d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - (uint16_t)r->d[0])); /* 0x045762 sub.w d0,d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 0x0001u)); /* 0x045764 subq.w #1,d1 */
    wr16(m, r->a[6] + 0x42u, (uint16_t)r->d[0]);                        /* 0x045766 move.w d0,$42(a6) */
    wr16(m, r->a[6] + 0x44u, (uint16_t)r->d[1]);                        /* 0x04576A move.w d1,$44(a6) */
    wr16(m, r->a[6] + 0x46u, 0u);                                       /* 0x04576E clr.w $46(a6) */
    r->a[7] += 4u; return 0;                                            /* 0x045772 rts */
}

/* ROM 0x0457E0: print the colour */
static int sKk_0457E0(const f3mem_t *m, f3regs_t *r)
{
    r->d[6] = set_word(r->d[6], 0x8300u);                               /* 0x0457E0 move.w #$8300,d6 */
    r->a[0] = 0x0061CCAAu;                                              /* 0x0457E4 lea $61ccaa.l,a0 */
    push_long(m, r, 0x000457EEu); sKk_0022B2(m, r, 0x000457EEu);        /* 0x0457EA jsr $22b2.w */
    /* DATA 0x0457EE-0x0457F5: inline string 'COLOR ' read by the call above */
    r->a[0] = 0x0061CC9Au;                                              /* 0x0457F6 lea $61cc9a.l,a0 */
    r->d[0] = set_word(r->d[0], 0u);                                    /* 0x0457FC clr.w d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[6] + 0x48u);        /* 0x0457FE move.b $48(a6),d0 */
    return Kk_002370(m, r);                                             /* 0x045802 jmp $2370.w */
}

/* ROM 0x045774: print name, pattern number, offset and colour */
static int sKk_045774(const f3mem_t *m, f3regs_t *r)
{
    r->d[6] = set_word(r->d[6], 0x8300u);                               /* 0x045774 move.w #$8300,d6 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] + 0x40u));              /* 0x045778 move.w $40(a6),d0 */
    r->d[0] = (uint32_t)(uint16_t)r->d[0] * 0x000Eu;                    /* 0x04577C mulu.w #$e,d0 */
    r->a[1] = 0x000458ACu + (uint32_t)(int32_t)(int16_t)r->d[0];        /* 0x045780 lea ($458ac,d0.w),a1 */
    r->a[0] = 0x0061CDAAu;                                              /* 0x045786 lea $61cdaa.l,a0 */
    r->d[0] = 7u;                                                       /* 0x04578C moveq #$7,d0 */
L_04578E:
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | rd8(m, r->a[1]); r->a[1] += 1u; /* 0x04578E move.b (a1)+,d6 */
    { uint16_t v = (uint16_t)r->d[6];  r->a[0] -= 2u; wr16(m, r->a[0], v); } /* 0x045790 move.w d6,-(a0) */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));              /* 0x045792 dbra d0,$4578e */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_04578E;                    /* dbra taken */
    r->a[0] -= 2u; wr16(m, r->a[0], 0u);                                /* 0x045796 clr.w -(a0) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] + 0x46u));              /* 0x045798 move.w $46(a6),d0 */
    push_long(m, r, 0x000457A0u); if (Kk_0022DE(m, r) < 0) return -1;   /* 0x04579C jsr $22de.w */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | 0x28u;                          /* 0x0457A0 move.b #$28,d6 */
    { uint16_t v = (uint16_t)r->d[6];  r->a[0] -= 2u; wr16(m, r->a[0], v); } /* 0x0457A4 move.w d6,-(a0) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] + 0x46u));              /* 0x0457A6 move.w $46(a6),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[6] + 0x42u))); /* 0x0457AA add.w $42(a6),d0 */
    push_long(m, r, 0x000457B2u); if (Kk_0022DE(m, r) < 0) return -1;   /* 0x0457AE jsr $22de.w */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | 0x29u;                          /* 0x0457B2 move.b #$29,d6 */
    { uint16_t v = (uint16_t)r->d[6];  r->a[0] -= 2u; wr16(m, r->a[0], v); } /* 0x0457B6 move.w d6,-(a0) */
    r->a[0] = 0x0061CD2Au;                                              /* 0x0457B8 lea $61cd2a.l,a0 */
    push_long(m, r, 0x000457C2u); sKk_0022B2(m, r, 0x000457C2u);        /* 0x0457BE jsr $22b2.w */
    /* DATA 0x0457C2-0x0457C9: inline string 'OFFSET ' read by the call above */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] + 0x4Cu));              /* 0x0457CA move.w $4c(a6),d0 */
    push_long(m, r, 0x000457D2u); if (Kk_002370(m, r) < 0) return -1;   /* 0x0457CE jsr $2370.w */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | 0x2Fu;                          /* 0x0457D2 move.b #$2f,d6 */
    { uint16_t v = (uint16_t)r->d[6];  r->a[0] -= 2u; wr16(m, r->a[0], v); } /* 0x0457D6 move.w d6,-(a0) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] + 0x4Eu));              /* 0x0457D8 move.w $4e(a6),d0 */
    push_long(m, r, 0x000457E0u); if (Kk_002370(m, r) < 0) return -1;   /* 0x0457DC jsr $2370.w */
    return sKk_0457E0(m, r);
}

/* ROM 0x045806: draw the pattern and the 8 boxes */
static int sKk_045806(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[5] + 0x462Au, (uint16_t)(rd16(m, r->a[5] + 0x462Au) + 0x4000u)); /* 0x045806 addi.w #$4000,$462a(a5) */
    push_long(m, r, r->d[7]); push_long(m, r, r->d[6]); push_long(m, r, r->d[5]); push_long(m, r, r->d[4]); push_long(m, r, r->d[3]); push_long(m, r, r->d[2]); /* 0x04580C movem.l d2/d3/d4/d5/d6/d7,-(a7) */
    push_word(m, r, (uint16_t)r->d[7]);                                 /* 0x045810 move.w d7,-(a7) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] + 0x46u));              /* 0x045812 move.w $46(a6),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[6] + 0x42u))); /* 0x045816 add.w $42(a6),d0 */
    r->d[2] = set_word(r->d[2], 0x00F0u);                               /* 0x04581A move.w #$f0,d2 */
    r->d[3] = set_word(r->d[3], 0x0040u);                               /* 0x04581E move.w #$40,d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + rd16(m, r->a[6] + 0x4Cu))); /* 0x045822 add.w $4c(a6),d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + rd16(m, r->a[6] + 0x4Eu))); /* 0x045826 add.w $4e(a6),d3 */
    r->d[4] = 0u;                                                       /* 0x04582A moveq #$0,d4 */
    r->d[5] = set_word(r->d[5], 0x0300u);                               /* 0x04582C move.w #$300,d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, r->a[6] + 0x48u);        /* 0x045830 move.b $48(a6),d5 */
    push_long(m, r, 0x00045838u); if (Kk_003E3C(m, r) < 0) return -1;   /* 0x045834 jsr $3e3c.w */
    r->d[6] = 7u;                                                       /* 0x045838 moveq #$7,d6 */
    r->d[7] = 7u;                                                       /* 0x04583A moveq #$7,d7 */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] - rd16(m, r->a[7]))); r->a[7] += 2u; /* 0x04583C sub.w (a7)+,d7 */
L_04583E:
    r->d[4] = 0x00000064u;                                              /* 0x04583E moveq #$64,d4 */
    if ((uint16_t)r->d[7] != (uint16_t)r->d[6]) goto L_04584C;          /* 0x045840 cmp.w d6,d7; 0x045842 bne $4584c */
    if ((int16_t)rd16(m, r->a[5] + 0x462Au) >= 0) goto L_04584C;        /* 0x045844 tst.w $462a(a5); 0x045848 bpl $4584c */
    r->d[4] = 0x0000003Cu;                                              /* 0x04584A moveq #$3c,d4 */
L_04584C:
    r->d[0] = set_word(r->d[0], 0x00F0u);                               /* 0x04584C move.w #$f0,d0 */
    r->d[1] = set_word(r->d[1], 0x0040u);                               /* 0x045850 move.w #$40,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[6]))); r->a[6] += 2u; /* 0x045854 add.w (a6)+,d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x045856 swap d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6])); r->a[6] += 2u;       /* 0x045858 move.w (a6)+,d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + rd16(m, r->a[6]))); r->a[6] += 2u; /* 0x04585A add.w (a6)+,d1 */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                        /* 0x04585C swap d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[6])); r->a[6] += 2u;       /* 0x04585E move.w (a6)+,d1 */
    push_long(m, r, 0x00045866u); if (sKk_03D630(m, r) < 0) return -1;  /* 0x045860 jsr $3d630.l */
    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] - 1u));              /* 0x045866 dbra d6,$4583e */
    if ((uint16_t)r->d[6] != 0xFFFFu) goto L_04583E;                    /* dbra taken */
    r->a[6] = r->a[6] - 0x40u;                                          /* 0x04586A lea -$40(a6),a6 */
    r->d[2] = rd32(m, r->a[7]); r->d[3] = rd32(m, r->a[7] + 0x4u); r->d[4] = rd32(m, r->a[7] + 0x8u); r->d[5] = rd32(m, r->a[7] + 0xCu); r->d[6] = rd32(m, r->a[7] + 0x10u); r->d[7] = rd32(m, r->a[7] + 0x14u); r->a[7] += 24u; /* 0x04586E movem.l (a7)+,d2/d3/d4/d5/d6/d7 */
    r->a[7] += 4u; return 0;                                            /* 0x045872 rts */
}

/* ROM 0x045874: fill the 16x16 cell grid behind the pattern */
static int sKk_045874(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x0061CBCCu;                                              /* 0x045874 lea $61cbcc.l,a0 */
    r->d[1] = 7u;                                                       /* 0x04587A moveq #$7,d1 */
L_04587C:
    r->d[0] = 7u;                                                       /* 0x04587C moveq #$7,d0 */
L_04587E:
    r->a[0] -= 2u; wr16(m, r->a[0], 0x8001u);                           /* 0x04587E move.w #$8001,-(a0) */
    wr16(m, r->a[0] - 0x80u, 0x0001u);                                  /* 0x045882 move.w #$1,-$80(a0) */
    r->a[0] -= 2u; wr16(m, r->a[0], 0x8101u);                           /* 0x045888 move.w #$8101,-(a0) */
    wr16(m, r->a[0] - 0x80u, 0x0101u);                                  /* 0x04588C move.w #$101,-$80(a0) */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));              /* 0x045892 dbra d0,$4587e */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_04587E;                    /* dbra taken */
    r->a[0] = r->a[0] - 0xE0u;                                          /* 0x045896 lea -$e0(a0),a0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));              /* 0x04589A dbra d1,$4587c */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_04587C;                    /* dbra taken */
    r->a[0] = 0x0061C43Cu;                                              /* 0x04589E lea $61c43c.l,a0 */
    r->a[0] -= 2u; wr16(m, r->a[0], 0x0401u);                           /* 0x0458A4 move.w #$401,-(a0) */
    r->a[7] += 4u; return 0;                                            /* 0x0458A8 rts */
}

/* The code itself: 1 = left at a wait (jsr $a86), 0 = left with an rts. */
static int run(const f3mem_t *m, f3regs_t *r)
{
    int cy;

    switch (r->pc) {
    case 0x000453E6u: goto L_0453E6;
    case 0x0004549Au: goto L_04549A;
    case 0x0004569Eu: goto L_04569E;
    case 0x000453F2u: goto L_0453F2;
    case 0x0004544Cu: goto L_04544C;
    case 0x00045494u: goto L_045494;
    case 0x0004567Cu: goto L_04567C;
    default: return -1;
    }
L_0453E6:
    push_long(m, r, 0x000453EAu); if (Kk_000D0C(m, r) < 0) return -1;   /* 0x0453E6 jsr $d0c.w */
    push_word(m, r, 0x0001u);                                           /* 0x0453EA move.w #$1,-(a7) */
    push_long(m, r, 0x000453F2u); r->pc = 0x00000A86u; return 1;        /* 0x0453EE jsr $a86.w */
L_0453F2:
    r->a[7] += 2u;                                                      /* 0x0453F2 addq.l #2,a7 */
    push_long(m, r, 0x000453F8u); if (Kk_002640(m, r) < 0) return -1;   /* 0x0453F4 jsr $2640.w */
    push_long(m, r, 0x000453FCu); if (Kk_0026BA(m, r) < 0) return -1;   /* 0x0453F8 jsr $26ba.w */
    push_long(m, r, 0x00045400u); if (sKk_00041A(m, r) < 0) return -1;  /* 0x0453FC jsr $41a.w */
    r->a[0] = 0x0003D66Cu;                                              /* 0x045400 lea $3d66c.l,a0 */
    r->d[0] = 0x100002FFu;                                              /* 0x045406 move.l #$100002ff,d0 */
    push_long(m, r, 0x00045410u); if (Kk_0027FA(m, r) < 0) return -1;   /* 0x04540C jsr $27fa.w */
    r->a[0] = 0x00627200u;                                              /* 0x045410 lea $627200.l,a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u);  /* 0x045416 adda.w -$7ef8(a5),a0 */
    r->d[1] = set_word(r->d[1], 0x00DFu);                               /* 0x04541A move.w #$df,d1 */
L_04541E:
    wr16(m, r->a[0], (uint16_t)(rd16(m, r->a[0]) & 0xFFF0u));           /* 0x04541E andi.w #$fff0,(a0) */
    wr16(m, r->a[0], (uint16_t)(rd16(m, r->a[0]) | 0x0008u)); r->a[0] += 2u; /* 0x045422 ori.w #$8,(a0)+ */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));              /* 0x045426 dbra d1,$4541e */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_04541E;                    /* dbra taken */
    push_word(m, r, 0x0005u);                                           /* 0x04542A move.w #$5,-(a7) */
    push_long(m, r, 0x00045432u); if (Kk_000CD2(m, r) < 0) return -1;   /* 0x04542E jsr $cd2.w */
    r->a[7] += 2u;                                                      /* 0x045432 addq.l #2,a7 */
    push_long(m, r, 0x0003D5E0u);                                       /* 0x045434 move.l #$3d5e0,-(a7) */
    push_word(m, r, 0x0003u);                                           /* 0x04543A move.w #$3,-(a7) */
    push_long(m, r, 0x00045442u); if (Kk_000CDC(m, r) < 0) return -1;   /* 0x04543E jsr $cdc.w */
    r->a[7] += 6u;                                                      /* 0x045442 addq.l #6,a7 */
    push_word(m, r, 0x0002u);                                           /* 0x045444 move.w #$2,-(a7) */
    push_long(m, r, 0x0004544Cu); r->pc = 0x00000A86u; return 1;        /* 0x045448 jsr $a86.w */
L_04544C:
    r->a[7] += 2u;                                                      /* 0x04544C addq.l #2,a7 */
    r->d[7] = 0u;                                                       /* 0x04544E moveq #$0,d7 */
    r->a[6] = r->a[5] + 0x45DAu;                                        /* 0x045450 lea $45da(a5),a6 */
    r->a[4] = r->a[6] + (uint32_t)(int32_t)(int16_t)r->d[7] * 8u;       /* 0x045454 lea $0(a6,d7.w*8),a4 */
    wr16(m, r->a[6] + 0x40u, 0u);                                       /* 0x045458 clr.w $40(a6) */
    wr16(m, r->a[6] + 0x46u, 0u);                                       /* 0x04545C clr.w $46(a6) */
    wr16(m, r->a[6] + 0x4Cu, 0u);                                       /* 0x045460 clr.w $4c(a6) */
    wr16(m, r->a[6] + 0x4Eu, 0u);                                       /* 0x045464 clr.w $4e(a6) */
    push_long(m, r, 0x0004546Cu); if (sKk_04568A(m, r) < 0) return -1;  /* 0x045468 jsr $4568a(pc) */
    push_long(m, r, 0x00045470u); if (Kk_0025DA(m, r) < 0) return -1;   /* 0x04546C jsr $25da.w */
    push_long(m, r, 0x00045474u); if (sKk_045744(m, r) < 0) return -1;  /* 0x045470 jsr $45744(pc) */
    push_long(m, r, 0x00045478u); if (sKk_045774(m, r) < 0) return -1;  /* 0x045474 jsr $45774(pc) */
    push_long(m, r, 0x0004547Cu); if (sKk_0457E0(m, r) < 0) return -1;  /* 0x045478 jsr $457e0(pc) */
    push_long(m, r, 0x00045480u); if (sKk_045874(m, r) < 0) return -1;  /* 0x04547C jsr $45874(pc) */
    push_long(m, r, 0x00045484u); if (sKk_0456A0(m, r) < 0) return -1;  /* 0x045480 jsr $456a0(pc) */
    push_long(m, r, 0x00045488u); if (sKk_0456E0(m, r) < 0) return -1;  /* 0x045484 jsr $456e0(pc) */
L_045488:
    r->a[6] = r->a[5] + 0x45DAu;                                        /* 0x045488 lea $45da(a5),a6 */
    push_word(m, r, 0x0001u);                                           /* 0x04548C move.w #$1,-(a7) */
    push_long(m, r, 0x00045494u); r->pc = 0x00000A86u; return 1;        /* 0x045490 jsr $a86.w */
L_045494:
    r->a[7] += 2u;                                                      /* 0x045494 addq.l #2,a7 */
    push_long(m, r, 0x0004549Au); if (Kk_04534A(m, r) < 0) return -1;   /* 0x045496 jsr $4534a(pc) */
L_04549A:
    if ((r->d[0] & 0x00000080u) != 0u) goto L_0455D2;                   /* 0x04549A btst #7,d0; 0x04549E bne $455d2 */
    if ((r->d[0] & 0x00800000u) != 0u) goto L_045602;                   /* 0x0454A2 btst #23,d0; 0x0454A6 bne $45602 */
    if ((r->d[0] & 0x00100000u) != 0u) goto L_04558E;                   /* 0x0454AA btst #20,d0; 0x0454AE bne $4558e */
    if ((r->d[0] & 0x01000000u) != 0u) goto L_0455A2;                   /* 0x0454B2 btst #24,d0; 0x0454B6 bne $455a2 */
    if ((r->d[0] & 0x00200000u) != 0u) goto L_045566;                   /* 0x0454BA btst #21,d0; 0x0454BE bne $45566 */
    if ((r->d[0] & 0x02000000u) != 0u) goto L_04557A;                   /* 0x0454C2 btst #25,d0; 0x0454C6 bne $4557a */
    if ((r->d[0] & 0x00400000u) != 0u) goto L_0455BA;                   /* 0x0454CA btst #22,d0; 0x0454CE bne $455ba */
    if ((r->d[0] & 0x04000000u) != 0u) goto L_0455C6;                   /* 0x0454D2 btst #26,d0; 0x0454D6 bne $455c6 */
    if ((r->d[0] & 0x00000020u) != 0u) goto L_045552;                   /* 0x0454DA btst #5,d0; 0x0454DE bne $45552 */
    if ((r->d[0] & 0x00000010u) != 0u) goto L_045518;                   /* 0x0454E0 btst #4,d0; 0x0454E4 bne $45518 */
    goto L_0454F2;                                                      /* 0x0454E6 bra $454f2 */
L_0454E8:
    push_long(m, r, 0x000454ECu); if (sKk_045710(m, r) < 0) return -1;  /* 0x0454E8 jsr $45710(pc) */
L_0454EC:
    push_long(m, r, 0x000454F0u); if (sKk_045806(m, r) < 0) return -1;  /* 0x0454EC jsr $45806(pc) */
    goto L_045488;                                                      /* 0x0454F0 bra $45488 */
L_0454F2:
    if ((r->d[0] & 0x00000008u) == 0u) goto L_0454FA;                   /* 0x0454F2 btst #3,d0; 0x0454F6 beq $454fa */
    wr16(m, r->a[4], (uint16_t)(rd16(m, r->a[4]) - 0x0001u));           /* 0x0454F8 subq.w #1,(a4) */
L_0454FA:
    if ((r->d[0] & 0x00000004u) == 0u) goto L_045502;                   /* 0x0454FA btst #2,d0; 0x0454FE beq $45502 */
    wr16(m, r->a[4], (uint16_t)(rd16(m, r->a[4]) + 0x0001u));           /* 0x045500 addq.w #1,(a4) */
L_045502:
    if ((r->d[0] & 0x00000002u) == 0u) goto L_04550C;                   /* 0x045502 btst #1,d0; 0x045506 beq $4550c */
    wr16(m, r->a[4] + 0x4u, (uint16_t)(rd16(m, r->a[4] + 0x4u) - 0x0001u)); /* 0x045508 subq.w #1,$4(a4) */
L_04550C:
    if ((r->d[0] & 0x00000001u) == 0u) goto L_0454E8;                   /* 0x04550C btst #0,d0; 0x045510 beq $454e8 */
    wr16(m, r->a[4] + 0x4u, (uint16_t)(rd16(m, r->a[4] + 0x4u) + 0x0001u)); /* 0x045512 addq.w #1,$4(a4) */
    goto L_0454E8;                                                      /* 0x045516 bra $454e8 */
L_045518:
    if ((r->d[0] & 0x00000008u) == 0u) goto L_04552A;                   /* 0x045518 btst #3,d0; 0x04551C beq $4552a */
    if ((int16_t)rd16(m, r->a[4] + 0x2u) <= 1) goto L_04552A;           /* 0x04551E cmpi.w #$1,$2(a4); 0x045524 ble $4552a */
    wr16(m, r->a[4] + 0x2u, (uint16_t)(rd16(m, r->a[4] + 0x2u) - 0x0001u)); /* 0x045526 subq.w #1,$2(a4) */
L_04552A:
    if ((r->d[0] & 0x00000004u) == 0u) goto L_045534;                   /* 0x04552A btst #2,d0; 0x04552E beq $45534 */
    wr16(m, r->a[4] + 0x2u, (uint16_t)(rd16(m, r->a[4] + 0x2u) + 0x0001u)); /* 0x045530 addq.w #1,$2(a4) */
L_045534:
    if ((r->d[0] & 0x00000002u) == 0u) goto L_045546;                   /* 0x045534 btst #1,d0; 0x045538 beq $45546 */
    if ((int16_t)rd16(m, r->a[4] + 0x6u) <= 1) goto L_045546;           /* 0x04553A cmpi.w #$1,$6(a4); 0x045540 ble $45546 */
    wr16(m, r->a[4] + 0x6u, (uint16_t)(rd16(m, r->a[4] + 0x6u) - 0x0001u)); /* 0x045542 subq.w #1,$6(a4) */
L_045546:
    if ((r->d[0] & 0x00000001u) == 0u) goto L_0454E8;                   /* 0x045546 btst #0,d0; 0x04554A beq $454e8 */
    wr16(m, r->a[4] + 0x6u, (uint16_t)(rd16(m, r->a[4] + 0x6u) + 0x0001u)); /* 0x04554C addq.w #1,$6(a4) */
    goto L_0454E8;                                                      /* 0x045550 bra $454e8 */
L_045552:
    push_long(m, r, 0x00045556u); if (sKk_04570A(m, r) < 0) return -1;  /* 0x045552 jsr $4570a(pc) */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] + 0x0001u)); /* 0x045556 addq.w #1,d7 */
    if ((uint16_t)r->d[7] < 0x0008u) goto L_045560;                     /* 0x045558 cmpi.w #$8,d7; 0x04555C bcs $45560 */
    r->d[7] = set_word(r->d[7], 0u);                                    /* 0x04555E clr.w d7 */
L_045560:
    r->a[4] = r->a[6] + (uint32_t)(int32_t)(int16_t)r->d[7] * 8u;       /* 0x045560 lea $0(a6,d7.w*8),a4 */
    goto L_0454E8;                                                      /* 0x045564 bra $454e8 */
L_045566:
    wr16(m, r->a[6] + 0x46u, (uint16_t)(rd16(m, r->a[6] + 0x46u) + 0x0001u)); /* 0x045566 addq.w #1,$46(a6) */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[6] + 0x46u));              /* 0x04556A move.w $46(a6),d5 */
    if ((uint16_t)r->d[5] <= rd16(m, r->a[6] + 0x44u)) goto L_045586;   /* 0x04556E cmp.w $44(a6),d5; 0x045572 bls $45586 */
    wr16(m, r->a[6] + 0x46u, 0u);                                       /* 0x045574 clr.w $46(a6) */
    goto L_045586;                                                      /* 0x045578 bra $45586 */
L_04557A:
    cy = rd16(m, r->a[6] + 0x46u) < 0x0001u;                            /* flag before the write */
    wr16(m, r->a[6] + 0x46u, (uint16_t)(rd16(m, r->a[6] + 0x46u) - 0x0001u)); /* 0x04557A subq.w #1,$46(a6) */
    if (cy == 0) goto L_045586;                                         /* 0x04557E bcc $45586 */
    wr16(m, r->a[6] + 0x46u, rd16(m, r->a[6] + 0x44u));                 /* 0x045580 move.w $44(a6),$46(a6) */
L_045586:
    push_long(m, r, 0x0004558Au); if (sKk_045774(m, r) < 0) return -1;  /* 0x045586 jsr $45774(pc) */
    goto L_0454EC;                                                      /* 0x04558A bra $454ec */
L_04558E:
    wr16(m, r->a[6] + 0x40u, (uint16_t)(rd16(m, r->a[6] + 0x40u) + 0x0001u)); /* 0x04558E addq.w #1,$40(a6) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] + 0x40u));              /* 0x045592 move.w $40(a6),d0 */
    if ((uint16_t)r->d[0] <= rd16(m, 0x000458AAu)) goto L_0455AE;       /* 0x045596 cmp.w $458aa(pc),d0; 0x04559A bls $455ae */
    wr16(m, r->a[6] + 0x40u, 0u);                                       /* 0x04559C clr.w $40(a6) */
    goto L_0455AE;                                                      /* 0x0455A0 bra $455ae */
L_0455A2:
    wr16(m, r->a[6] + 0x40u, (uint16_t)(rd16(m, r->a[6] + 0x40u) - 0x0001u)); /* 0x0455A2 subq.w #1,$40(a6) */
    if ((int16_t)rd16(m, r->a[6] + 0x40u) >= 0) goto L_0455AE;          /* 0x0455A6 bpl $455ae */
    wr16(m, r->a[6] + 0x40u, rd16(m, 0x000458AAu));                     /* 0x0455A8 move.w $458aa(pc),$40(a6) */
L_0455AE:
    push_long(m, r, 0x000455B2u); if (sKk_045744(m, r) < 0) return -1;  /* 0x0455AE jsr $45744(pc) */
    push_long(m, r, 0x000455B6u); if (sKk_045774(m, r) < 0) return -1;  /* 0x0455B2 jsr $45774(pc) */
    goto L_0454EC;                                                      /* 0x0455B6 bra $454ec */
L_0455BA:
    wr8(m, r->a[6] + 0x48u, (uint8_t)(rd8(m, r->a[6] + 0x48u) + 0x02u)); /* 0x0455BA addq.b #2,$48(a6) */
    push_long(m, r, 0x000455C2u); if (sKk_0457E0(m, r) < 0) return -1;  /* 0x0455BE jsr $457e0(pc) */
    goto L_0454EC;                                                      /* 0x0455C2 bra $454ec */
L_0455C6:
    wr8(m, r->a[6] + 0x48u, (uint8_t)(rd8(m, r->a[6] + 0x48u) - 0x02u)); /* 0x0455C6 subq.b #2,$48(a6) */
    push_long(m, r, 0x000455CEu); if (sKk_0457E0(m, r) < 0) return -1;  /* 0x0455CA jsr $457e0(pc) */
    goto L_0454EC;                                                      /* 0x0455CE bra $454ec */
L_0455D2:
    if ((r->d[0] & 0x00000001u) == 0u) goto L_0455DC;                   /* 0x0455D2 btst #0,d0; 0x0455D6 beq $455dc */
    wr16(m, r->a[6] + 0x4Eu, (uint16_t)(rd16(m, r->a[6] + 0x4Eu) + 0x0008u)); /* 0x0455D8 addq.w #8,$4e(a6) */
L_0455DC:
    if ((r->d[0] & 0x00000002u) == 0u) goto L_0455E6;                   /* 0x0455DC btst #1,d0; 0x0455E0 beq $455e6 */
    wr16(m, r->a[6] + 0x4Eu, (uint16_t)(rd16(m, r->a[6] + 0x4Eu) - 0x0008u)); /* 0x0455E2 subq.w #8,$4e(a6) */
L_0455E6:
    if ((r->d[0] & 0x00000004u) == 0u) goto L_0455F0;                   /* 0x0455E6 btst #2,d0; 0x0455EA beq $455f0 */
    wr16(m, r->a[6] + 0x4Cu, (uint16_t)(rd16(m, r->a[6] + 0x4Cu) + 0x0008u)); /* 0x0455EC addq.w #8,$4c(a6) */
L_0455F0:
    if ((r->d[0] & 0x00000008u) == 0u) goto L_0455FA;                   /* 0x0455F0 btst #3,d0; 0x0455F4 beq $455fa */
    wr16(m, r->a[6] + 0x4Cu, (uint16_t)(rd16(m, r->a[6] + 0x4Cu) - 0x0008u)); /* 0x0455F6 subq.w #8,$4c(a6) */
L_0455FA:
    push_long(m, r, 0x000455FEu); if (sKk_045774(m, r) < 0) return -1;  /* 0x0455FA jsr $45774(pc) */
    goto L_0454EC;                                                      /* 0x0455FE bra $454ec */
L_045602:
    r->d[3] = 0u;                                                       /* 0x045602 moveq #$0,d3 */
    r->d[2] = 0xFFFFFFFEu;                                              /* 0x045604 moveq #$fe,d2 */
    if ((r->d[0] & 0x00000008u) != 0u) goto L_04562A;                   /* 0x045606 btst #3,d0; 0x04560A bne $4562a */
    r->d[2] = 2u;                                                       /* 0x04560C moveq #$2,d2 */
    if ((r->d[0] & 0x00000004u) != 0u) goto L_04562A;                   /* 0x04560E btst #2,d0; 0x045612 bne $4562a */
    r->d[3] = 0xFFFFFFFEu;                                              /* 0x045614 moveq #$fe,d3 */
    r->d[2] = 0u;                                                       /* 0x045616 moveq #$0,d2 */
    if ((r->d[0] & 0x00000002u) != 0u) goto L_04562A;                   /* 0x045618 btst #1,d0; 0x04561C bne $4562a */
    r->d[3] = 2u;                                                       /* 0x04561E moveq #$2,d3 */
    if ((r->d[0] & 0x00000001u) != 0u) goto L_04562A;                   /* 0x045620 btst #0,d0; 0x045624 bne $4562a */
    goto L_0454EC;                                                      /* 0x045626 bra $454ec */
L_04562A:
    r->d[4] = 0x0000000Fu;                                              /* 0x04562A moveq #$f,d4 */
L_04562C:
    r->d[0] = set_word(r->d[0], rd16(m, 0x00600014u));                  /* 0x04562C move.w $600014.l,d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                     /* 0x045632 move.w d0,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[2])); /* 0x045634 add.w d2,d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0xF000u)); /* 0x045636 andi.w #$f000,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0FFFu)); /* 0x04563A andi.w #$fff,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | (uint16_t)r->d[1])); /* 0x04563E or.w d1,d0 */
    wr16(m, 0x00600014u, (uint16_t)r->d[0]);                            /* 0x045640 move.w d0,$600014.l */
    r->d[0] = set_word(r->d[0], rd16(m, 0x00600016u));                  /* 0x045646 move.w $600016.l,d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                     /* 0x04564C move.w d0,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[3])); /* 0x04564E add.w d3,d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0xF000u)); /* 0x045650 andi.w #$f000,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0FFFu)); /* 0x045654 andi.w #$fff,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | (uint16_t)r->d[1])); /* 0x045658 or.w d1,d0 */
    wr16(m, 0x00600016u, (uint16_t)r->d[0]);                            /* 0x04565A move.w d0,$600016.l */
    wr16(m, r->a[5] - 0x7EA8u, (uint16_t)(rd16(m, r->a[5] - 0x7EA8u) + (uint16_t)r->d[2])); /* 0x045660 add.w d2,-$7ea8(a5) */
    wr16(m, r->a[5] - 0x7EACu, (uint16_t)(rd16(m, r->a[5] - 0x7EACu) + (uint16_t)r->d[3])); /* 0x045664 add.w d3,-$7eac(a5) */
    push_long(m, r, r->d[4]); push_long(m, r, r->d[3]); push_long(m, r, r->d[2]); push_long(m, r, r->d[1]); push_long(m, r, r->d[0]); /* 0x045668 movem.l d0/d1/d2/d3/d4,-(a7) */
    push_long(m, r, 0x00045670u); if (sKk_045806(m, r) < 0) return -1;  /* 0x04566C jsr $45806(pc) */
    r->d[0] = rd32(m, r->a[7]); r->d[1] = rd32(m, r->a[7] + 0x4u); r->d[2] = rd32(m, r->a[7] + 0x8u); r->d[3] = rd32(m, r->a[7] + 0xCu); r->d[4] = rd32(m, r->a[7] + 0x10u); r->a[7] += 20u; /* 0x045670 movem.l (a7)+,d0/d1/d2/d3/d4 */
    push_word(m, r, 0x0001u);                                           /* 0x045674 move.w #$1,-(a7) */
    push_long(m, r, 0x0004567Cu); r->pc = 0x00000A86u; return 1;        /* 0x045678 jsr $a86.w */
L_04567C:
    r->a[7] += 2u;                                                      /* 0x04567C addq.l #2,a7 */
    r->a[6] = r->a[5] + 0x45DAu;                                        /* 0x04567E lea $45da(a5),a6 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] - 1u));              /* 0x045682 dbra d4,$4562c */
    if ((uint16_t)r->d[4] != 0xFFFFu) goto L_04562C;                    /* dbra taken */
    goto L_0454EC;                                                      /* 0x045686 bra $454ec */
L_04569E:
    r->a[7] += 4u; return 0;                                            /* 0x04569E rts */
}

int Kk_0453E6(const f3mem_t *m, f3regs_t *r)
{
    const int rc = run(m, r);

    if (rc < 0) return -1;
    if (rc == 0) r->pc = rd32(m, r->a[7] - 4u);      /* where the rts went */
    return 0;
}
