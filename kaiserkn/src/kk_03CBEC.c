/* ROM 0x03CBEC: select hit or guard sound effect ID from attack flags D4/D7 and fighter state A3/A6, and trigger it via 0x096D0A. */
#include "kk_auto.h"

/* ROM 0x096D0A: gate sound-command dispatch on A5+0x1398 bit 7 or A5+0x3156 bit 6, tailing into Kk_096D1A. */
static int sound_096D0A(const f3mem_t *m, f3regs_t *r)
{
    if ((int8_t)rd8(m, r->a[5] + 0x1398u) < 0 || (rd8(m, r->a[5] + 0x3156u) & 0x40u) != 0u)
        return Kk_096D1A(m, r);
    r->a[7] += 4u;
    return 0;
}


int Kk_03CBEC(const f3mem_t *m, f3regs_t *r)
{
    if ((r->d[7] & 0x00000800u) != 0u) goto L_03CC2C;                   /* 0x03CBEC btst #11,d7; 0x03CBF0 bne $3cc2c */
    if ((rd8(m, r->a[3] + 0x1u) & 0x80u) != 0u) goto L_03CC48;          /* 0x03CBF2 btst #7,$1(a3); 0x03CBF8 bne $3cc48 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[7]);                     /* 0x03CBFA move.w d7,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0003u)); /* 0x03CBFC andi.w #$3,d0 */
    if ((r->d[4] & 0x00020000u) == 0u) goto L_03CC08;                   /* 0x03CC00 btst #17,d4; 0x03CC04 beq $3cc08 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0004u)); /* 0x03CC06 addq.w #4,d0 */
L_03CC08:
    if ((rd8(m, r->a[6]) & 0x02u) != 0u) goto L_03CC12;                 /* 0x03CC08 btst #1,$0(a6); 0x03CC0E bne $3cc12 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0008u)); /* 0x03CC10 addq.w #8,d0 */
L_03CC12:
    r->d[1] = set_word(r->d[1], rd16(m, r->a[6] + 0x56u));              /* 0x03CC12 move.w $56(a6),d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, 0x0003CB6Cu + (uint32_t)(int32_t)(int16_t)r->d[1] * 2u))); /* 0x03CC16 add.w ($3cb6c,d1.w*2),d0 */
    push_word(m, r, rd16(m, 0x0003CB9Cu + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u)); /* 0x03CC1C move.w ($3cb9c,d0.w*2),-(a7) */
    push_long(m, r, 0x0003CC28u); if (sound_096D0A(m, r) < 0) return -1; /* 0x03CC22 jsr $96d0a.l */
    r->a[7] += 2u;                                                      /* 0x03CC28 addq.l #2,a7 */
    r->a[7] += 4u; return 0;                                            /* 0x03CC2A rts */
L_03CC2C:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x6Au));              /* 0x03CC2C move.w $6a(a3),d0 */
    if ((int16_t)(uint16_t)r->d[0] < 0) goto L_03CC46;                  /* 0x03CC30 bmi $3cc46 */
    if ((r->d[4] & 0x00020000u) == 0u) goto L_03CC3C;                   /* 0x03CC32 btst #17,d4; 0x03CC36 beq $3cc3c */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x00F0u)); /* 0x03CC38 addi.w #$f0,d0 */
L_03CC3C:
    push_word(m, r, (uint16_t)r->d[0]);                                 /* 0x03CC3C move.w d0,-(a7) */
    push_long(m, r, 0x0003CC44u); if (sound_096D0A(m, r) < 0) return -1; /* 0x03CC3E jsr $96d0a.l */
    r->a[7] += 2u;                                                      /* 0x03CC44 addq.l #2,a7 */
L_03CC46:
    r->a[7] += 4u; return 0;                                            /* 0x03CC46 rts */
L_03CC48:
    r->d[0] = set_word(r->d[0], 0x00D3u);                               /* 0x03CC48 move.w #$d3,d0 */
    if ((r->d[4] & 0x00020000u) == 0u) goto L_03CC3C;                   /* 0x03CC4C btst #17,d4; 0x03CC50 beq $3cc3c */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x00F0u)); /* 0x03CC52 addi.w #$f0,d0 */
    push_word(m, r, (uint16_t)r->d[0]);                                 /* 0x03CC56 move.w d0,-(a7) */
    push_long(m, r, 0x0003CC5Eu); if (sound_096D0A(m, r) < 0) return -1; /* 0x03CC58 jsr $96d0a.l */
    r->a[7] += 2u;                                                      /* 0x03CC5E addq.l #2,a7 */
    r->a[7] += 4u; return 0;                                            /* 0x03CC60 rts */
}
