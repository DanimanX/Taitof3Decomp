/* ROM 0x03CF60: check input button state and position delta for a command input */
#include "kk_auto.h"

int Kk_03CF60(const f3mem_t *m, f3regs_t *r)
{
    if ((rd8(m, r->a[2]) & 0x10u) == 0u) goto L_03CF70;                 /* 0x03CF60 btst #4,$0(a2); 0x03CF66 beq $3cf70 */
    if ((rd8(m, r->a[2] + 0x1u) & 0x04u) != 0u) goto L_03CFBC;          /* 0x03CF68 btst #2,$1(a2); 0x03CF6E bne $3cfbc */
L_03CF70:
    if ((rd8(m, r->a[2] + 0x2u) & 0x10u) != 0u) goto L_03CFC0;          /* 0x03CF70 btst #4,$2(a2); 0x03CF76 bne $3cfc0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2]));                      /* 0x03CF78 move.w $0(a2),d0 */
    if ((r->d[7] & 0x00000200u) == 0u) goto L_03CF86;                   /* 0x03CF7C btst #9,d7; 0x03CF80 beq $3cf86 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0xFFFBu)); /* 0x03CF82 andi.w #$fffb,d0 */
L_03CF86:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0xA004u)); /* 0x03CF86 andi.w #$a004,d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_03CFC0;                         /* 0x03CF8A bne $3cfc0 */
    if ((rd8(m, r->a[5] + 0x3161u) & 0x20u) == 0u) goto L_03CFA6;       /* 0x03CF8C btst #5,$3161(a5); 0x03CF92 beq $3cfa6 */
    if ((rd8(m, r->a[2] + 0x67u) & 0x10u) == 0u) goto L_03CFBC;         /* 0x03CF94 btst #4,$67(a2); 0x03CF9A beq $3cfbc */
    if ((rd8(m, r->a[2] + 0x69u) & 0x01u) == 0u) goto L_03CFBC;         /* 0x03CF9C btst #0,$69(a2); 0x03CFA2 beq $3cfbc */
    goto L_03CFC0;                                                      /* 0x03CFA4 bra $3cfc0 */
L_03CFA6:
    if ((int8_t)rd8(m, r->a[3] + 0x1u) >= 0) goto L_03CFC4;             /* 0x03CFA6 tst.b $1(a3); 0x03CFAA bpl $3cfc4 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (((rd8(m, r->a[3] + 0xCu) & 0x01u) == 0u) ? 0xFFu : 0u); /* 0x03CFAC btst #0,$c(a3); 0x03CFB2 seq d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] + 0x03u); /* 0x03CFB4 addq.b #3,d0 */
    if ((rd8(m, r->a[2] + 0x67u) & (1u << (r->d[0] & 7u))) != 0u) goto L_03CFC0; /* 0x03CFB6 btst d0,$67(a2); 0x03CFBA bne $3cfc0 */
L_03CFBC:
    r->d[0] = 0xFFFFFFFFu;                                              /* 0x03CFBC moveq #$ff,d0 */
    r->a[7] += 4u; return 0;                                            /* 0x03CFBE rts */
L_03CFC0:
    r->d[0] = 0u;                                                       /* 0x03CFC0 moveq #$0,d0 */
    r->a[7] += 4u; return 0;                                            /* 0x03CFC2 rts */
L_03CFC4:
    if ((int16_t)(uint16_t)r->d[7] < 0) goto L_03CFD0;                  /* 0x03CFC4 tst.w d7; 0x03CFC6 bmi $3cfd0 */
    if ((rd8(m, r->a[3]) & 0x80u) != 0u) goto L_03CFF8;                 /* 0x03CFC8 btst #7,$0(a3); 0x03CFCE bne $3cff8 */
L_03CFD0:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x4u));               /* 0x03CFD0 move.w $4(a3),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, r->a[2] + 0x4u))); /* 0x03CFD4 sub.w $4(a2),d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_03CFEA;                         /* 0x03CFD8 bne $3cfea */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[2] + 0x67u);        /* 0x03CFDA move.b $67(a2),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] | 0xF3u); /* 0x03CFDE ori.b #$f3,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] + 0x01u); /* 0x03CFE2 addq.b #1,d0 */
    if ((uint8_t)r->d[0] == 0u) goto L_03CFC0;                          /* 0x03CFE4 beq $3cfc0 */
    r->d[0] = 0xFFFFFFFFu;                                              /* 0x03CFE6 moveq #$ff,d0 */
    r->a[7] += 4u; return 0;                                            /* 0x03CFE8 rts */
L_03CFEA:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (((int16_t)(uint16_t)r->d[0] < 0) ? 0xFFu : 0u); /* 0x03CFEA smi d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] + 0x03u); /* 0x03CFEC addq.b #3,d0 */
    if ((rd8(m, r->a[2] + 0x67u) & (1u << (r->d[0] & 7u))) != 0u) goto L_03CFC0; /* 0x03CFEE btst d0,$67(a2); 0x03CFF2 bne $3cfc0 */
    r->d[0] = 0xFFFFFFFFu;                                              /* 0x03CFF4 moveq #$ff,d0 */
    r->a[7] += 4u; return 0;                                            /* 0x03CFF6 rts */
L_03CFF8:
    r->d[0] = 8u;                                                       /* 0x03CFF8 moveq #$8,d0 */
    if ((rd8(m, r->a[3] + 0xCu) & 0x01u) != 0u) goto L_03D004;          /* 0x03CFFA btst #0,$c(a3); 0x03D000 bne $3d004 */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));    /* 0x03D002 neg.w d0 */
L_03D004:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[3] + 0x4u))); /* 0x03D004 add.w $4(a3),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, r->a[2] + 0x4u))); /* 0x03D008 sub.w $4(a2),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (((int16_t)(uint16_t)r->d[0] < 0) ? 0xFFu : 0u); /* 0x03D00C smi d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] + 0x03u); /* 0x03D00E addq.b #3,d0 */
    if ((rd8(m, r->a[2] + 0x67u) & (1u << (r->d[0] & 7u))) != 0u) goto L_03CFC0; /* 0x03D010 btst d0,$67(a2); 0x03D014 bne $3cfc0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0002u)); /* 0x03D016 subq.w #2,d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (((rd8(m, r->a[3] + 0xCu) & 0x01u) == 0u) ? 0xFFu : 0u); /* 0x03D018 btst #0,$c(a3); 0x03D01E seq d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] + (uint8_t)r->d[1]); /* 0x03D020 add.b d1,d0 */
    wr8(m, r->a[5] + 0x4487u, (((uint8_t)r->d[0] == 0u) ? 0xFFu : 0u)); /* 0x03D022 seq $4487(a5) */
    r->d[0] = 0xFFFFFFFFu;                                              /* 0x03D026 moveq #$ff,d0 */
    r->a[7] += 4u; return 0;                                            /* 0x03D028 rts */
}
