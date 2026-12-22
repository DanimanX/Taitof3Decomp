/* ROM 0x048334: angle D0 (256 = full turn) and length D1 of the vector D0,D1 */
#include "kk_auto.h"

/* DATA 0x04827E-0x04829D: 8 addresses, base of the jmp ([$4827e,pc,d1.w]) at 0x04830E */
/* DATA 0x04829E-0x0482DE: arc tangent table (0..64), read by move.b $4829e(pc,d1.w),d0 at 0x048308 */
/* 68020 divu.w/divs.w: quotient in the low word, remainder in the high word; returns 1 (register kept) on overflow. */
static int divu_w(uint32_t *d, uint16_t by)
{
    uint32_t q = *d / by;
    if (q > 0xFFFFu) return 1;
    *d = ((*d % by) << 16) | q;
    return 0;
}

static int divs_w(uint32_t *d, uint16_t by)
{
    int64_t n = (int32_t)*d, q = n / (int16_t)by;
    if (q < -32768 || q > 32767) return 1;
    *d = ((uint32_t)(n % (int16_t)by) << 16) | (uint16_t)q;
    return 0;
}


/* ROM 0x000DCE: sine of the angle D0 (256 = full turn), 0x4000 = 1 */
static int sKk_000DCE(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] + 0xC0u); /* 0x000DCE addi.b #$c0,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x00FFu)); /* 0x000DD2 andi.w #$ff,d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x00000DF6u + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u)); /* 0x000DD6 move.w ($df6,d0.w*2),d0 */
    r->a[7] += 4u; return 0;                                            /* 0x000DDC rts */
}

/* ROM 0x0482E0: angle D0 (256 = full turn) of the vector D0,D1 */
static int sKk_0482E0(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 0u);                                                /* 0x0482E0 clr.w -(a7) */
    if ((int16_t)(uint16_t)r->d[0] >= 0) goto L_0482EC;                 /* 0x0482E2 tst.w d0; 0x0482E4 bpl $482ec */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));    /* 0x0482E6 neg.w d0 */
    wr16(m, r->a[7], (uint16_t)(rd16(m, r->a[7]) + 0x0010u));           /* 0x0482E8 addi.w #$10,(a7) */
L_0482EC:
    if ((int16_t)(uint16_t)r->d[1] >= 0) goto L_0482F4;                 /* 0x0482EC tst.w d1; 0x0482EE bpl $482f4 */
    r->d[1] = set_word(r->d[1], (uint16_t)(0u - (uint16_t)r->d[1]));    /* 0x0482F0 neg.w d1 */
    wr16(m, r->a[7], (uint16_t)(rd16(m, r->a[7]) + 0x0008u));           /* 0x0482F2 addq.w #8,(a7) */
L_0482F4:
    if ((uint16_t)r->d[0] > (uint16_t)r->d[1]) goto L_0482FC;           /* 0x0482F4 cmp.w d1,d0; 0x0482F6 bhi $482fc */
    { uint32_t v = r->d[1]; r->d[1] = r->d[0]; r->d[0] = v; }           /* 0x0482F8 exg d1,d0 */
    wr16(m, r->a[7], (uint16_t)(rd16(m, r->a[7]) + 0x0004u));           /* 0x0482FA addq.w #4,(a7) */
L_0482FC:
    if ((uint16_t)r->d[0] == 0u) goto L_048314;                         /* 0x0482FC tst.w d0; 0x0482FE beq $48314 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)r->d[1];                      /* 0x048300 ext.l d1 */
    r->d[1] = r->d[1] << 6;                                             /* 0x048302 lsl.l #6,d1 */
    divu_w(&r->d[1], (uint16_t)r->d[0]);                          /* 0x048304 divu.w d0,d1 */
    r->d[0] = set_word(r->d[0], 0u);                                    /* 0x048306 clr.w d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, 0x0004829Eu + (uint32_t)(int32_t)(int16_t)r->d[1]); /* 0x048308 move.b $4829e(pc,d1.w),d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[7])); r->a[7] += 2u;       /* 0x04830C move.w (a7)+,d1 */
    switch (rd32(m, 0x0004827Eu + (uint32_t)(int32_t)(int16_t)r->d[1])) { case 0x00048332u: goto L_048332; case 0x00048318u: goto L_048318; case 0x00048330u: goto L_048330; case 0x0004832Au: goto L_04832A; case 0x00048320u: goto L_048320; case 0x0004831Au: goto L_04831A; case 0x00048322u: goto L_048322; case 0x00048328u: goto L_048328; default: return -1; } /* 0x04830E jmp ([$4827e,pc,d1.w]) */
L_048314:
    r->a[7] += 2u;                                                      /* 0x048314 addq.l #2,a7 */
    r->a[7] += 4u; return 0;                                            /* 0x048316 rts */
L_048318:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(0u - (uint8_t)r->d[0]); /* 0x048318 neg.b d0 */
L_04831A:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] + 0x40u); /* 0x04831A addi.b #$40,d0 */
    r->a[7] += 4u; return 0;                                            /* 0x04831E rts */
L_048320:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(0u - (uint8_t)r->d[0]); /* 0x048320 neg.b d0 */
L_048322:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] + 0x80u); /* 0x048322 addi.b #$80,d0 */
    r->a[7] += 4u; return 0;                                            /* 0x048326 rts */
L_048328:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(0u - (uint8_t)r->d[0]); /* 0x048328 neg.b d0 */
L_04832A:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] + 0xC0u); /* 0x04832A addi.b #$c0,d0 */
    r->a[7] += 4u; return 0;                                            /* 0x04832E rts */
L_048330:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(0u - (uint8_t)r->d[0]); /* 0x048330 neg.b d0 */
L_048332:
    r->a[7] += 4u; return 0;                                            /* 0x048332 rts */
}

int Kk_048334(const f3mem_t *m, f3regs_t *r)
{
    int ovf;

    push_word(m, r, (uint16_t)r->d[1]); push_word(m, r, (uint16_t)r->d[0]); /* 0x048334 movem.w d0/d1,-(a7) */
    push_long(m, r, 0x0004833Cu); if (sKk_0482E0(m, r) < 0) return -1;  /* 0x048338 jsr $482e0(pc) */
    if ((rd8(m, r->a[7] - 0x5u) & 0x04u) != 0u) goto L_048352;          /* 0x04833C btst #2,-$5(a7); 0x048342 bne $48352 */
    push_word(m, r, (uint16_t)r->d[0]);                                 /* 0x048344 move.w d0,-(a7) */
    push_long(m, r, 0x0004834Cu); if (Kk_000DD2(m, r) < 0) return -1;   /* 0x048346 jsr $dd2.l */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[7] + 0x2u));               /* 0x04834C move.w $2(a7),d1 */
    goto L_04835E;                                                      /* 0x048350 bra $4835e */
L_048352:
    push_word(m, r, (uint16_t)r->d[0]);                                 /* 0x048352 move.w d0,-(a7) */
    push_long(m, r, 0x0004835Au); if (sKk_000DCE(m, r) < 0) return -1;  /* 0x048354 jsr $dce.l */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[7] + 0x4u));               /* 0x04835A move.w $4(a7),d1 */
L_04835E:
    if ((uint16_t)r->d[0] == 0u) goto L_048376;                         /* 0x04835E tst.w d0; 0x048360 beq $48376 */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                        /* 0x048362 swap d1 */
    r->d[1] = set_word(r->d[1], 0u);                                    /* 0x048364 clr.w d1 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 1);                        /* 0x048366 asr.l #1,d1 */
    ovf = divs_w(&r->d[1], (uint16_t)r->d[0]);                          /* 0x048368 divs.w d0,d1 */
    if (ovf == 0) goto L_048370;                                        /* 0x04836A bvc $48370 */
    r->d[1] = set_word(r->d[1], 0x7FFFu);                               /* 0x04836C move.w #$7fff,d1 */
L_048370:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7])); r->a[7] += 2u;       /* 0x048370 move.w (a7)+,d0 */
    r->a[7] += 4u;                                                      /* 0x048372 addq.l #4,a7 */
    r->a[7] += 4u; return 0;                                            /* 0x048374 rts */
L_048376:
    r->d[1] = 0u;                                                       /* 0x048376 moveq #$0,d1 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7])); r->a[7] += 2u;       /* 0x048378 move.w (a7)+,d0 */
    r->a[7] += 4u;                                                      /* 0x04837A addq.l #4,a7 */
    r->a[7] += 4u; return 0;                                            /* 0x04837C rts */
}
