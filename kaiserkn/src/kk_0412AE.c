/* ROM 0x0412AE: task body, scrolls two sprites apart/together (curtain), one step per frame */
#include "kk_auto.h"

int Kk_0412AE(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x000412AEu: goto L_0412AE;
    case 0x00041314u: goto L_041314;
    case 0x00041384u: goto L_041384;
    default: return -1;
    }

L_0412AE:
    r->d[7] = 0x00E80000u;                                              /* 0x0412AE move.l #$e80000,d7 */
    r->d[5] = 0x00000013u;                                              /* 0x0412B4 moveq #$13,d5 */
L_0412B6:
    push_long(m, r, r->d[5]);                                           /* 0x0412B6 move.l d5,-(a7) */
    r->d[0] = set_word(r->d[0], 0x1213u);                               /* 0x0412B8 move.w #$1213,d0 */
    r->d[2] = set_word(r->d[2], 0x009Fu);                               /* 0x0412BC move.w #$9f,d2 */
    r->d[3] = set_word(r->d[3], 0x007Fu);                               /* 0x0412C0 move.w #$7f,d3 */
    r->d[5] = set_word(r->d[5], 0x032Eu);                               /* 0x0412C4 move.w #$32e,d5 */
    if (r->d[7] == 0u) goto L_0412D8;                                   /* 0x0412C8 tst.l d7; 0x0412CA beq $412d8 */
    r->d[6] = r->d[6] + 0x00040000u;                                    /* 0x0412CC addi.l #$40000,d6 */
    r->d[7] = r->d[7] - r->d[6];                                        /* 0x0412D2 sub.l d6,d7 */
    if (r->d[7] == 0u) goto L_0412D8;                                   /* 0x0412D4 beq $412d8 */
    if ((int32_t)r->d[7] >= 0) goto L_0412DE;                           /* 0x0412D6 bpl $412de */
L_0412D8:
    r->d[7] = 0u;                                                       /* 0x0412D8 moveq #$0,d7 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x0001u)); /* 0x0412DA addq.w #1,d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x0001u)); /* 0x0412DC addq.w #1,d3 */
L_0412DE:
    r->d[7] = (r->d[7] >> 16) | (r->d[7] << 16);                        /* 0x0412DE swap d7 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)r->d[7];               /* 0x0412E0 move.b d7,d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] << 8));    /* 0x0412E2 lsl.w #8,d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)r->d[7];               /* 0x0412E4 move.b d7,d4 */
    r->d[7] = (r->d[7] >> 16) | (r->d[7] << 16);                        /* 0x0412E6 swap d7 */
    r->d[4] = (r->d[4] >> 16) | (r->d[4] << 16);                        /* 0x0412E8 swap d4 */
    r->d[4] = set_word(r->d[4], 0xFB01u);                               /* 0x0412EA move.w #$fb01,d4 */
    push_long(m, r, 0x000412F4u); if (Kk_003E3C(m, r) < 0) return -1;   /* 0x0412EE jsr $3e3c.l */
    r->d[0] = set_word(r->d[0], 0x1211u);                               /* 0x0412F4 move.w #$1211,d0 */
    r->d[2] = set_word(r->d[2], 0x00A0u);                               /* 0x0412F8 move.w #$a0,d2 */
    r->d[3] = set_word(r->d[3], 0x00C0u);                               /* 0x0412FC move.w #$c0,d3 */
    r->d[5] = set_word(r->d[5], 0x03F0u);                               /* 0x041300 move.w #$3f0,d5 */
    push_long(m, r, 0x0004130Au); if (Kk_003E3C(m, r) < 0) return -1;   /* 0x041304 jsr $3e3c.l */
    r->d[5] = rd32(m, r->a[7]); r->a[7] += 4u;                          /* 0x04130A move.l (a7)+,d5 */
    push_word(m, r, 0x0001u);                                           /* 0x04130C move.w #$1,-(a7) */
    push_long(m, r, 0x00041314u); r->pc = 0x00000A86u; return 0;        /* 0x041310 jsr $a86.w */
L_041314:
    r->a[7] += 2u;                                                      /* 0x041314 addq.l #2,a7 */
    if (rd8(m, r->a[5] + 0x4562u) == 0u) goto L_0412B6;                 /* 0x041316 tst.b $4562(a5); 0x04131A beq $412b6 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - 1u));              /* 0x04131C dbra d5,$412b6 */
    if ((uint16_t)r->d[5] != 0xFFFFu) goto L_0412B6;                    /* dbra taken */
    r->d[6] = 0u;                                                       /* 0x041320 moveq #$0,d6 */
L_041322:
    if ((int32_t)r->d[7] < 0) goto L_041360;                            /* 0x041322 tst.l d7; 0x041324 bmi $41360 */
    r->d[6] = r->d[6] + 0x00020000u;                                    /* 0x041326 addi.l #$20000,d6 */
    r->d[7] = r->d[7] + r->d[6];                                        /* 0x04132C add.l d6,d7 */
    if (r->d[7] < 0x00FF0000u) goto L_04133A;                           /* 0x04132E cmpi.l #$ff0000,d7; 0x041334 bcs $4133a */
    r->d[7] = 0xFFFFFFFFu;                                              /* 0x041336 moveq #$ff,d7 */
    goto L_041360;                                                      /* 0x041338 bra $41360 */
L_04133A:
    r->d[0] = set_word(r->d[0], 0x1213u);                               /* 0x04133A move.w #$1213,d0 */
    r->d[2] = set_word(r->d[2], 0x009Fu);                               /* 0x04133E move.w #$9f,d2 */
    r->d[3] = set_word(r->d[3], 0x007Fu);                               /* 0x041342 move.w #$7f,d3 */
    r->d[5] = set_word(r->d[5], 0x032Eu);                               /* 0x041346 move.w #$32e,d5 */
    r->d[7] = (r->d[7] >> 16) | (r->d[7] << 16);                        /* 0x04134A swap d7 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)r->d[7];               /* 0x04134C move.b d7,d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] << 8));    /* 0x04134E lsl.w #8,d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)r->d[7];               /* 0x041350 move.b d7,d4 */
    r->d[7] = (r->d[7] >> 16) | (r->d[7] << 16);                        /* 0x041352 swap d7 */
    r->d[4] = (r->d[4] >> 16) | (r->d[4] << 16);                        /* 0x041354 swap d4 */
    r->d[4] = set_word(r->d[4], 0xFB01u);                               /* 0x041356 move.w #$fb01,d4 */
    push_long(m, r, 0x00041360u); if (Kk_003E3C(m, r) < 0) return -1;   /* 0x04135A jsr $3e3c.l */
L_041360:
    r->d[0] = set_word(r->d[0], 0x1211u);                               /* 0x041360 move.w #$1211,d0 */
    r->d[2] = set_word(r->d[2], 0x00A0u);                               /* 0x041364 move.w #$a0,d2 */
    r->d[3] = set_word(r->d[3], 0x00C0u);                               /* 0x041368 move.w #$c0,d3 */
    r->d[4] = 0u;                                                       /* 0x04136C moveq #$0,d4 */
    r->d[4] = set_word(r->d[4], 0xFB01u);                               /* 0x04136E move.w #$fb01,d4 */
    r->d[5] = set_word(r->d[5], 0x03F0u);                               /* 0x041372 move.w #$3f0,d5 */
    push_long(m, r, 0x0004137Cu); if (Kk_003E3C(m, r) < 0) return -1;   /* 0x041376 jsr $3e3c.l */
    push_word(m, r, 0x0001u);                                           /* 0x04137C move.w #$1,-(a7) */
    push_long(m, r, 0x00041384u); r->pc = 0x00000A86u; return 0;        /* 0x041380 jsr $a86.w */
L_041384:
    r->a[7] += 2u;                                                      /* 0x041384 addq.l #2,a7 */
    goto L_041322;                                                      /* 0x041386 bra $41322 */
}
