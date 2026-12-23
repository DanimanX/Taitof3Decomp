/* ROM 0x041520: task: title sprite 0x1217 grows with the zoom table 0x041518, then stays with a cycling palette until A5+0x4562 reaches 3 */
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

/* ROM 0x0415BC: draw sprite 0x1217 with the zoom byte pair of the frame A6 */
static int sKk_0415BC(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], 0x1217u);                               /* 0x0415BC move.w #$1217,d0 */
    r->d[2] = set_word(r->d[2], 0x00A0u);                               /* 0x0415C0 move.w #$a0,d2 */
    r->d[3] = set_word(r->d[3], 0x0080u);                               /* 0x0415C4 move.w #$80,d3 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[6] - 0x10u));              /* 0x0415C8 move.w -$10(a6),d4 */
    if ((uint16_t)r->d[4] == 0u) goto L_0415D0;                         /* 0x0415CC beq $415d0 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] - 0x0001u)); /* 0x0415CE subq.w #1,d3 */
L_0415D0:
    r->d[4] = (r->d[4] >> 16) | (r->d[4] << 16);                        /* 0x0415D0 swap d4 */
    r->d[4] = set_word(r->d[4], 0x0088u);                               /* 0x0415D2 move.w #$88,d4 */
    r->d[5] = set_word(r->d[5], 0x0380u);                               /* 0x0415D6 move.w #$380,d5 */
    return Kk_003E3C(m, r);                                             /* 0x0415DA jmp $3e3c.l */
}

int Kk_041520(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x00040E54u:                                                   /* the frame of the wait for a DMA slot is over */
        r->a[7] += 2u;                                                  /* 0x040E54 addq.l #$2, a7 ; 0x040E56 bra.b $40e46 */
        if (queue_040E46(m, r) < 0) return -1;
        switch (r->pc) {
        case 0x00041532u:
            return Kk_041520(m, r);
        default:                                                        /* yielded, or $40e46 called from another place */
            return 0;
        }
    case 0x00041520u: goto L_041520;
    case 0x0004153Au: goto L_04153A;
    case 0x0004156Au: goto L_04156A;
    case 0x00041586u: goto L_041586;
    case 0x000415AEu: goto L_0415AE;
    case 0x00041532u: goto L_041532;
    default: return -1;
    }
L_041520:
    push_long(m, r, r->a[6]); r->a[6] = r->a[7]; r->a[7] -= 0x10u;      /* 0x041520 link.w a6,#-16 */
    r->d[0] = 0x1800001Fu;                                              /* 0x041524 move.l #$1800001f,d0 */
    r->a[0] = 0x0003F16Cu;                                              /* 0x04152A lea $3f16c(pc),a0 */
    push_long(m, r, 0x00041532u); if (queue_040E46(m, r) < 0) return -1; /* 0x04152E jsr $40e46(pc) */
    if (r->pc == 0x000A86u) return 0;
L_041532:
    push_word(m, r, 0x0001u);                                           /* 0x041532 move.w #$1,-(a7) */
    push_long(m, r, 0x0004153Au); r->pc = 0x00000A86u; return 0;        /* 0x041536 jsr $a86.w */
L_04153A:
    r->a[7] += 2u;                                                      /* 0x04153A addq.l #2,a7 */
    r->d[0] = 0x1800001Fu;                                              /* 0x04153C move.l #$1800001f,d0 */
    r->d[1] = 0x10100010u;                                              /* 0x041542 move.l #$10100010,d1 */
    r->a[0] = 0x0003F0ECu;                                              /* 0x041548 lea $3f0ec(pc),a0 */
    push_long(m, r, 0x00041550u); if (Kk_0028AA(m, r) < 0) return -1;   /* 0x04154C jsr $28aa.w */
    r->d[7] = 0u;                                                       /* 0x041550 moveq #$0,d7 */
L_041552:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, 0x00041518u + (uint32_t)(int32_t)(int16_t)r->d[7]); /* 0x041552 move.b $41518(pc,d7.w),d0 */
    wr8(m, r->a[6] - 0x10u, (uint8_t)r->d[0]);                          /* 0x041556 move.b d0,-$10(a6) */
    wr8(m, r->a[6] - 0xFu, (uint8_t)r->d[0]);                           /* 0x04155A move.b d0,-$f(a6) */
    push_long(m, r, 0x00041562u); if (sKk_0415BC(m, r) < 0) return -1;  /* 0x04155E jsr $415bc(pc) */
    push_word(m, r, 0x0001u);                                           /* 0x041562 move.w #$1,-(a7) */
    push_long(m, r, 0x0004156Au); r->pc = 0x00000A86u; return 0;        /* 0x041566 jsr $a86.w */
L_04156A:
    r->a[7] += 2u;                                                      /* 0x04156A addq.l #2,a7 */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] + 0x0001u)); /* 0x04156C addq.w #1,d7 */
    if ((uint16_t)r->d[7] < 0x0008u) goto L_041552;                     /* 0x04156E cmpi.w #$8,d7; 0x041572 bcs $41552 */
    wr16(m, r->a[6] - 0x10u, 0u);                                       /* 0x041574 clr.w -$10(a6) */
    r->d[7] = 7u;                                                       /* 0x041578 moveq #$7,d7 */
L_04157A:
    push_long(m, r, 0x0004157Eu); if (sKk_0415BC(m, r) < 0) return -1;  /* 0x04157A jsr $415bc(pc) */
    push_word(m, r, 0x0001u);                                           /* 0x04157E move.w #$1,-(a7) */
    push_long(m, r, 0x00041586u); r->pc = 0x00000A86u; return 0;        /* 0x041582 jsr $a86.w */
L_041586:
    r->a[7] += 2u;                                                      /* 0x041586 addq.l #2,a7 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));              /* 0x041588 dbra d7,$4157a */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_04157A;                    /* dbra taken */
    r->d[7] = 3u;                                                       /* 0x04158C moveq #$3,d7 */
L_04158E:
    push_long(m, r, 0x00041592u); if (sKk_0415BC(m, r) < 0) return -1;  /* 0x04158E jsr $415bc(pc) */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] + 0x0001u)); /* 0x041592 addq.w #1,d7 */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] & 0x0003u)); /* 0x041594 andi.w #$3,d7 */
    if ((uint16_t)r->d[7] != 0u) goto L_0415A6;                         /* 0x041598 bne $415a6 */
    r->d[0] = 5u;                                                       /* 0x04159A moveq #$5,d0 */
    r->a[1] = 0x00446010u;                                              /* 0x04159C lea $446010.l,a1 */
    push_long(m, r, 0x000415A6u); if (Kk_002D50(m, r) < 0) return -1;   /* 0x0415A2 jsr $2d50.w */
L_0415A6:
    push_word(m, r, 0x0001u);                                           /* 0x0415A6 move.w #$1,-(a7) */
    push_long(m, r, 0x000415AEu); r->pc = 0x00000A86u; return 0;        /* 0x0415AA jsr $a86.w */
L_0415AE:
    r->a[7] += 2u;                                                      /* 0x0415AE addq.l #2,a7 */
    if (rd8(m, r->a[5] + 0x4562u) < 0x03u) goto L_04158E;               /* 0x0415B0 cmpi.b #$3,$4562(a5); 0x0415B6 bcs $4158e */
    push_long(m, r, 0x000415BCu); r->pc = 0x00000CFEu; return 0;        /* 0x0415B8 jsr $cfe.w */
}
