/* ROM 0x03CDEA: compute randomized attack damage from move data (A0) and defender state/defense (A2), subtract from defender HP A2+0x60, and return D0.w = 0 (alive) or 0xFFFF (KO). */
#include "kk_auto.h"

/* 68020 divu.w: quotient in the low word, remainder in the high word; returns 1 (register kept) on overflow. */
static int divu_w(uint32_t *d, uint16_t by)
{
    uint32_t q = *d / by;
    if (q > 0xFFFFu) return 1;
    *d = ((*d % by) << 16) | q;
    return 0;
}


int Kk_03CDEA(const f3mem_t *m, f3regs_t *r)
{
    int cy;

    goto L_03CDEA;
L_03CDDE:
    wr16(m, r->a[2] + 0x90u, rd16(m, r->a[2] + 0x8Eu));                 /* 0x03CDDE move.w $8e(a2),$90(a2) */
    r->d[0] = 0u;                                                       /* 0x03CDE4 moveq #$0,d0 */
    r->a[7] += 2u;                                                      /* 0x03CDE6 addq.l #2,a7 */
    r->a[7] += 4u; return 0;                                            /* 0x03CDE8 rts */
L_03CDEA:
    push_word(m, r, 0u);                                                /* 0x03CDEA clr.w -(a7) */
    if ((rd8(m, r->a[0] + 0x12u) & 0x80u) != 0u) goto L_03CDDE;         /* 0x03CDEC btst #7,$12(a0); 0x03CDF2 bne $3cdde */
    r->d[1] = set_word(r->d[1], 0u);                                    /* 0x03CDF4 clr.w d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, r->a[0] + 0x15u);        /* 0x03CDF6 move.b $15(a0),d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1])); /* 0x03CDFA add.w d1,d1 */
    push_long(m, r, 0x0003CE00u); if (Kk_001FFA(m, r) < 0) return -1;   /* 0x03CDFC jsr $1ffa.w */
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int16_t)(uint16_t)r->d[1]); /* 0x03CE00 muls.w d1,d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x03CE02 swap d0 */
    r->d[1] = set_word(r->d[1], 0u);                                    /* 0x03CE04 clr.w d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, r->a[0] + 0x14u);        /* 0x03CE06 move.b $14(a0),d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[1])); /* 0x03CE0A add.w d1,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 4));    /* 0x03CE0C lsl.w #4,d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_03CDDE;                         /* 0x03CE0E beq $3cdde */
    if ((int16_t)rd16(m, r->a[0] + 0x10u) >= 0) goto L_03CE2E;          /* 0x03CE10 tst.w $10(a0); 0x03CE14 bpl $3ce2e */
    if (rd16(m, r->a[1] + 0xECu) < 0x00C8u) goto L_03CE2E;              /* 0x03CE16 cmpi.w #$c8,$ec(a1); 0x03CE1C bcs $3ce2e */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                     /* 0x03CE1E move.w d0,d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] >> 1));    /* 0x03CE20 lsr.w #1,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[1])); /* 0x03CE22 add.w d1,d0 */
    wr16(m, r->a[1] + 0xECu, 0u);                                       /* 0x03CE24 clr.w $ec(a1) */
    push_long(m, r, 0x0003CE2Eu); if (Kk_04F388(m, r) < 0) return -1;   /* 0x03CE28 jsr $4f388.l */
L_03CE2E:
    if ((rd8(m, r->a[2]) & 0x20u) == 0u) goto L_03CE40;                 /* 0x03CE2E btst #5,$0(a2); 0x03CE34 beq $3ce40 */
    r->d[1] = 0u;                                                       /* 0x03CE36 moveq #$0,d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                     /* 0x03CE38 move.w d0,d1 */
    divu_w(&r->d[1], 0x0005u);                                    /* 0x03CE3A divu.w #$5,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[1])); /* 0x03CE3E add.w d1,d0 */
L_03CE40:
    if ((rd8(m, r->a[0] + 0x12u) & 0x20u) != 0u) goto L_03CE5C;         /* 0x03CE40 btst #5,$12(a0); 0x03CE46 bne $3ce5c */
    if ((rd8(m, r->a[2] + 0x1u) & 0x04u) == 0u) goto L_03CE5C;          /* 0x03CE48 btst #2,$1(a2); 0x03CE4E beq $3ce5c */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[2] + 0x90u));              /* 0x03CE50 move.w $90(a2),d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] >> 2));    /* 0x03CE54 lsr.w #2,d1 */
    wr16(m, r->a[2] + 0x90u, (uint16_t)(rd16(m, r->a[2] + 0x90u) - (uint16_t)r->d[1])); /* 0x03CE56 sub.w d1,$90(a2) */
    goto L_03CE62;                                                      /* 0x03CE5A bra $3ce62 */
L_03CE5C:
    wr16(m, r->a[2] + 0x90u, rd16(m, r->a[2] + 0x8Eu));                 /* 0x03CE5C move.w $8e(a2),$90(a2) */
L_03CE62:
    r->d[1] = set_word(r->d[1], rd16(m, r->a[2] + 0x92u));              /* 0x03CE62 move.w $92(a2),d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(~(uint16_t)r->d[1]));        /* 0x03CE66 not.w d1 */
    r->d[1] = (uint32_t)(uint16_t)r->d[1] * rd16(m, r->a[2] + 0x60u);   /* 0x03CE68 mulu.w $60(a2),d1 */
    divu_w(&r->d[1], 0x0064u);                                    /* 0x03CE6C divu.w #$64,d1 */
    cy = (uint64_t)(uint16_t)r->d[1] + rd16(m, r->a[2] + 0x92u) > 0xFFFFu; /* flag before the write */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + rd16(m, r->a[2] + 0x92u))); /* 0x03CE70 add.w $92(a2),d1 */
    if (cy != 0) goto L_03CE80;                                         /* 0x03CE74 bcs $3ce80 */
    r->d[1] = (uint32_t)(uint16_t)r->d[1] * rd16(m, r->a[2] + 0x90u);   /* 0x03CE76 mulu.w $90(a2),d1 */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                        /* 0x03CE7A swap d1 */
    r->d[0] = (uint32_t)(uint16_t)r->d[0] * (uint16_t)r->d[1];          /* 0x03CE7C mulu.w d1,d0 */
    goto L_03CE84;                                                      /* 0x03CE7E bra $3ce84 */
L_03CE80:
    r->d[0] = (uint32_t)(uint16_t)r->d[0] * rd16(m, r->a[2] + 0x90u);   /* 0x03CE80 mulu.w $90(a2),d0 */
L_03CE84:
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x03CE84 swap d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_03CE8C;                         /* 0x03CE86 tst.w d0; 0x03CE88 bne $3ce8c */
    r->d[0] = 1u;                                                       /* 0x03CE8A moveq #$1,d0 */
L_03CE8C:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[7]))); r->a[7] += 2u; /* 0x03CE8C add.w (a7)+,d0 */
    wr16(m, r->a[2] + 0x60u, (uint16_t)(rd16(m, r->a[2] + 0x60u) - (uint16_t)r->d[0])); /* 0x03CE8E sub.w d0,$60(a2) */
    if ((int16_t)rd16(m, r->a[2] + 0x60u) < 0) goto L_03CE98;           /* 0x03CE92 bmi $3ce98 */
    r->d[0] = 0u;                                                       /* 0x03CE94 moveq #$0,d0 */
    r->a[7] += 4u; return 0;                                            /* 0x03CE96 rts */
L_03CE98:
    wr8(m, r->a[2] + 0x2u, (uint8_t)(rd8(m, r->a[2] + 0x2u) & ~0x10u)); /* 0x03CE98 bclr #4,$2(a2) */
    wr16(m, r->a[2] + 0x60u, 0xFFFFu);                                  /* 0x03CE9E move.w #$ffff,$60(a2) */
    r->d[0] = 0u;                                                       /* 0x03CEA4 moveq #$0,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0001u)); /* 0x03CEA6 subq.w #1,d0 */
    r->a[7] += 4u; return 0;                                            /* 0x03CEA8 rts */
}
