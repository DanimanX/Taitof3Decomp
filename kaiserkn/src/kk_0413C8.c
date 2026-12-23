/* ROM 0x0413C8: task: queue 4 palettes, choose the text of the round (0x041388..0x0413B4) and draw it every frame until A5+0x4562 reaches 0x20 */
#include "kk_auto.h"

/* ROM 0x040E46: queue a palette upload (0x0027FA). While all 16 DMA slots are used the task waits one frame and tries again: it
 * leaves with r->pc = 0x000A86 and goes on at 0x040E54. Otherwise r->pc = the return address. */
static int queue_040E46(const f3mem_t *m, f3regs_t *r)
{
    int free_slot = 0;
    for (uint32_t i = 0; i < 16u; i++)
        free_slot |= rd32(m, r->a[5] - 0x028Cu + i * 0x12u) == 0u;
    push_long(m, r, 0x00040E4Au);                                       /* 0x040E46 jsr $27fa.w */
    if (Kk_0027FA(m, r) < 0) return -1;
    if (!free_slot) {                                                   /* 0x040E4A beq.b $40e58 */
        push_word(m, r, 1u);                                            /* 0x040E4C move.w #$1, -(a7) */
        push_long(m, r, 0x00040E54u);                                   /* 0x040E50 jsr $a86.w */
        r->pc = 0x000A86u;
        return 0;
    }
    r->pc = rd32(m, r->a[7]);                                           /* 0x040E58 rts */
    r->a[7] += 4u;
    return 0;
}

/* 68020 divu.w: quotient in the low word, remainder in the high word; returns 1 (register kept) on overflow. */
static int divu_w(uint32_t *d, uint16_t by)
{
    uint32_t q = *d / by;
    if (q > 0xFFFFu) return 1;
    *d = ((*d % by) << 16) | q;
    return 0;
}


/* ROM 0x04147A: draw the picture of the opponent A5+0x45AC */
static int sKk_04147A(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x45ACu));            /* 0x04147A move.w $45ac(a5),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x1206u)); /* 0x04147E addi.w #$1206,d0 */
    r->d[2] = set_word(r->d[2], 0x00A0u);                               /* 0x041482 move.w #$a0,d2 */
    r->d[3] = set_word(r->d[3], 0x00C0u);                               /* 0x041486 move.w #$c0,d3 */
    r->d[4] = 0u;                                                       /* 0x04148A moveq #$0,d4 */
    r->d[4] = set_word(r->d[4], 0xFAFFu);                               /* 0x04148C move.w #$faff,d4 */
    r->d[5] = set_word(r->d[5], 0x03F0u);                               /* 0x041490 move.w #$3f0,d5 */
    return Kk_003E3C(m, r);                                             /* 0x041494 jmp $3e3c.l */
}

/* ROM 0x04149A: draw the text A4 (x, letters, 0) and, for the two round texts, the round number A5+0x13A6 */
static int sKk_04149A(const f3mem_t *m, f3regs_t *r)
{
    r->a[3] = r->a[4];                                                  /* 0x04149A lea (a4),a3 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[3])); r->a[3] += 2u;       /* 0x04149C move.w (a3)+,d2 */
    r->d[3] = set_word(r->d[3], 0x00D0u);                               /* 0x04149E move.w #$d0,d3 */
    r->d[4] = 0u;                                                       /* 0x0414A2 moveq #$0,d4 */
    r->d[4] = set_word(r->d[4], 0xFB00u);                               /* 0x0414A4 move.w #$fb00,d4 */
    r->d[5] = set_word(r->d[5], 0x03F2u);                               /* 0x0414A8 move.w #$3f2,d5 */
L_0414AC:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[3]); r->a[3] += 1u; /* 0x0414AC move.b (a3)+,d0 */
    if ((uint8_t)r->d[0] == 0u) goto L_0414C8;                          /* 0x0414AE beq $414c8 */
    if ((uint8_t)r->d[0] == 0x20u) goto L_0414C2;                       /* 0x0414B0 cmpi.b #$20,d0; 0x0414B4 beq $414c2 */
    r->d[0] = set_word(r->d[0], (uint16_t)(int16_t)(int8_t)r->d[0]);    /* 0x0414B6 ext.w d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x1304u)); /* 0x0414B8 addi.w #$1304,d0 */
    push_long(m, r, 0x000414C2u); if (Kk_003E3C(m, r) < 0) return -1;   /* 0x0414BC jsr $3e3c.l */
L_0414C2:
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - 0x0010u)); /* 0x0414C2 subi.w #$10,d2 */
    goto L_0414AC;                                                      /* 0x0414C6 bra $414ac */
L_0414C8:
    if (r->a[4] == 0x00041388u) goto L_0414DA;                          /* 0x0414C8 cmpa.l #$41388,a4; 0x0414CE beq $414da */
    if (r->a[4] == 0x00041390u) goto L_0414EC;                          /* 0x0414D0 cmpa.l #$41390,a4; 0x0414D6 beq $414ec */
    r->a[7] += 4u; return 0;                                            /* 0x0414D8 rts */
L_0414DA:
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - 0x0010u)); /* 0x0414DA subi.w #$10,d2 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x13A6u));            /* 0x0414DE move.w $13a6(a5),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x133Bu)); /* 0x0414E2 addi.w #$133b,d0 */
    return Kk_003E3C(m, r);                                             /* 0x0414E6 jmp $3e3c.l */
L_0414EC:
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - 0x0010u)); /* 0x0414EC subi.w #$10,d2 */
    r->d[6] = 0u;                                                       /* 0x0414F0 moveq #$0,d6 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[5] + 0x13A6u));            /* 0x0414F2 move.w $13a6(a5),d6 */
    divu_w(&r->d[6], 0x000Au);                                    /* 0x0414F6 divu.w #$a,d6 */
    r->d[0] = r->d[6];                                                  /* 0x0414FA move.l d6,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x133Bu)); /* 0x0414FC addi.w #$133b,d0 */
    push_long(m, r, 0x00041506u); if (Kk_003E3C(m, r) < 0) return -1;   /* 0x041500 jsr $3e3c.l */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - 0x0010u)); /* 0x041506 subi.w #$10,d2 */
    r->d[0] = r->d[6];                                                  /* 0x04150A move.l d6,d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x04150C swap d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x133Bu)); /* 0x04150E addi.w #$133b,d0 */
    return Kk_003E3C(m, r);                                             /* 0x041512 jmp $3e3c.l */
}

int Kk_0413C8(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x00040E54u:                                                   /* the frame of the wait for a DMA slot is over */
        r->a[7] += 2u;                                                  /* 0x040E54 addq.l #$2, a7 ; 0x040E56 bra.b $40e46 */
        if (queue_040E46(m, r) < 0) return -1;
        switch (r->pc) {
        case 0x000413D6u:
        case 0x000413EEu:
        case 0x00041406u:
        case 0x00041420u:
            return Kk_0413C8(m, r);
        default:                                                        /* yielded, or $40e46 called from another place */
            return 0;
        }
    case 0x000413C8u: goto L_0413C8;
    case 0x000413DEu: goto L_0413DE;
    case 0x000413F6u: goto L_0413F6;
    case 0x0004140Eu: goto L_04140E;
    case 0x00041462u: goto L_041462;
    case 0x000413D6u: goto L_0413D6;
    case 0x000413EEu: goto L_0413EE;
    case 0x00041406u: goto L_041406;
    case 0x00041420u: goto L_041420;
    default: return -1;
    }
L_0413C8:
    r->d[0] = 0x1F00001Fu;                                              /* 0x0413C8 move.l #$1f00001f,d0 */
    r->a[0] = 0x0003EF2Cu;                                              /* 0x0413CE lea $3ef2c(pc),a0 */
    push_long(m, r, 0x000413D6u); if (queue_040E46(m, r) < 0) return -1; /* 0x0413D2 jsr $40e46(pc) */
    if (r->pc == 0x000A86u) return 0;
L_0413D6:
    push_word(m, r, 0x0001u);                                           /* 0x0413D6 move.w #$1,-(a7) */
    push_long(m, r, 0x000413DEu); r->pc = 0x00000A86u; return 0;        /* 0x0413DA jsr $a86.w */
L_0413DE:
    r->a[7] += 2u;                                                      /* 0x0413DE addq.l #2,a7 */
    r->d[0] = 0x12E0001Fu;                                              /* 0x0413E0 move.l #$12e0001f,d0 */
    r->a[0] = 0x0003F12Cu;                                              /* 0x0413E6 lea $3f12c(pc),a0 */
    push_long(m, r, 0x000413EEu); if (queue_040E46(m, r) < 0) return -1; /* 0x0413EA jsr $40e46(pc) */
    if (r->pc == 0x000A86u) return 0;
L_0413EE:
    push_word(m, r, 0x0001u);                                           /* 0x0413EE move.w #$1,-(a7) */
    push_long(m, r, 0x000413F6u); r->pc = 0x00000A86u; return 0;        /* 0x0413F2 jsr $a86.w */
L_0413F6:
    r->a[7] += 2u;                                                      /* 0x0413F6 addq.l #2,a7 */
    r->d[0] = 0x1F40001Fu;                                              /* 0x0413F8 move.l #$1f40001f,d0 */
    r->a[0] = 0x0003F12Cu;                                              /* 0x0413FE lea $3f12c(pc),a0 */
    push_long(m, r, 0x00041406u); if (queue_040E46(m, r) < 0) return -1; /* 0x041402 jsr $40e46(pc) */
    if (r->pc == 0x000A86u) return 0;
L_041406:
    push_word(m, r, 0x0001u);                                           /* 0x041406 move.w #$1,-(a7) */
    push_long(m, r, 0x0004140Eu); r->pc = 0x00000A86u; return 0;        /* 0x04140A jsr $a86.w */
L_04140E:
    r->a[7] += 2u;                                                      /* 0x04140E addq.l #2,a7 */
    r->d[0] = 0x1F20001Fu;                                              /* 0x041410 move.l #$1f20001f,d0 */
    r->a[0] = 0x000A37C0u;                                              /* 0x041416 lea $a37c0.l,a0 */
    push_long(m, r, 0x00041420u); if (queue_040E46(m, r) < 0) return -1; /* 0x04141C jsr $40e46(pc) */
    if (r->pc == 0x000A86u) return 0;
L_041420:
    r->a[4] = 0x00041398u;                                              /* 0x041420 lea $41398(pc),a4 */
    if ((int8_t)rd8(m, r->a[5] + 0x4558u) < 0) goto L_041430;           /* 0x041424 tst.b $4558(a5); 0x041428 bmi $41430 */
    if ((int8_t)rd8(m, r->a[5] + 0x4559u) >= 0) goto L_04145A;          /* 0x04142A tst.b $4559(a5); 0x04142E bpl $4145a */
L_041430:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x13A6u));            /* 0x041430 move.w $13a6(a5),d0 */
    if ((uint16_t)r->d[0] == 0x000Bu) goto L_041450;                    /* 0x041434 cmpi.w #$b,d0; 0x041438 beq $41450 */
    if ((uint16_t)r->d[0] == 0x000Cu) goto L_041456;                    /* 0x04143A cmpi.w #$c,d0; 0x04143E beq $41456 */
    r->a[4] = 0x00041388u;                                              /* 0x041440 lea $41388(pc),a4 */
    if ((uint16_t)r->d[0] < 0x000Au) goto L_04145A;                     /* 0x041444 cmpi.w #$a,d0; 0x041448 bcs $4145a */
    r->a[4] = 0x00041390u;                                              /* 0x04144A lea $41390(pc),a4 */
    goto L_04145A;                                                      /* 0x04144E bra $4145a */
L_041450:
    r->a[4] = 0x000413A6u;                                              /* 0x041450 lea $413a6(pc),a4 */
    goto L_04145A;                                                      /* 0x041454 bra $4145a */
L_041456:
    r->a[4] = 0x000413B4u;                                              /* 0x041456 lea $413b4(pc),a4 */
L_04145A:
    push_word(m, r, 0x0001u);                                           /* 0x04145A move.w #$1,-(a7) */
    push_long(m, r, 0x00041462u); r->pc = 0x00000A86u; return 0;        /* 0x04145E jsr $a86.w */
L_041462:
    r->a[7] += 2u;                                                      /* 0x041462 addq.l #2,a7 */
    if (rd8(m, r->a[5] + 0x4562u) >= 0x20u) goto L_041476;              /* 0x041464 cmpi.b #$20,$4562(a5); 0x04146A bcc $41476 */
    push_long(m, r, 0x00041470u); if (sKk_04149A(m, r) < 0) return -1;  /* 0x04146C jsr $4149a(pc) */
    push_long(m, r, 0x00041474u); if (sKk_04147A(m, r) < 0) return -1;  /* 0x041470 jsr $4147a(pc) */
    goto L_04145A;                                                      /* 0x041474 bra $4145a */
L_041476:
    push_long(m, r, 0x0004147Au); r->pc = 0x00000CFEu; return 0;        /* 0x041476 jsr $cfe.w */
}
