/* ROM 0x04D2DE: two more particle handlers of the loop 0x04D264: 0x04D2DE falls (gravity 0x6000) and ends below 0; 0x04D2EC swings sideways, turns the sprite and becomes a bouncing one (0x04D2A8) above 0xAC */
#include "kk_auto.h"

/* ROM 0x04D2D4: end of a particle: drop the return address, free the slot A6 and go on with the loop 0x04D264 */
static int kill_04D2D4(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 4u;                                                      /* 0x04D2D4 addq.l #4,a7 */
    wr16(m, r->a[6], 0xFFFFu);                                          /* 0x04D2D6 move.w #$ffff,(a6) ; 0x04D2DA bra $4d29e */
    r->a[6] += 0x40u;                                                   /* 0x04D29E lea $40(a6),a6 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));              /* 0x04D2A2 dbra d7,$4d264 */
    if ((uint16_t)r->d[7] != 0xFFFFu) return Kk_04D264(m, r);
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;                  /* 0x04D2A6 rts */
}

int Kk_04D2DE(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x0004D2D4u) return kill_04D2D4(m, r);
    if (r->pc == 0x0004D2ECu) goto L_04D2EC;
    r->d[1] = r->d[1] - 0x00006000u;                                    /* 0x04D2DE subi.l #$6000,d1 */
    r->d[2] = r->d[2] + r->d[0];                                        /* 0x04D2E4 add.l d0,d2 */
    r->d[3] = r->d[3] + r->d[1];                                        /* 0x04D2E6 add.l d1,d3 */
    if ((int32_t)r->d[3] < 0) return kill_04D2D4(m, r);                 /* 0x04D2E8 bmi $4d2d4 */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;                  /* 0x04D2EA rts */
L_04D2EC:
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x04D2EC swap d0 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] + (uint16_t)r->d[0])); /* 0x04D2EE add.w d0,d5 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x04D2F0 swap d0 */
    r->a[4] = r->d[0];                                                  /* 0x04D2F2 movea.l d0,a4 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[5])); /* 0x04D2F4 add.w d5,d0 */
    push_long(m, r, 0x0004D2FAu); if (Kk_000DD2(m, r) < 0) return -1;   /* 0x04D2F6 jsr $dd2.w */
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int16_t)0x0028u); /* 0x04D2FA muls.w #$28,d0 */
    r->d[5] = (r->d[5] >> 16) | (r->d[5] << 16);                        /* 0x04D2FE swap d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] & 0xFEFFu)); /* 0x04D300 andi.w #$feff,d5 */
    if ((int32_t)r->d[0] < 0) goto L_04D30C;                            /* 0x04D304 tst.l d0; 0x04D306 bmi $4d30c */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] + 0x0100u)); /* 0x04D308 addi.w #$100,d5 */
L_04D30C:
    r->d[5] = (r->d[5] >> 16) | (r->d[5] << 16);                        /* 0x04D30C swap d5 */
    r->d[2] = r->d[2] + r->d[0];                                        /* 0x04D30E add.l d0,d2 */
    r->d[3] = r->d[3] + r->d[1];                                        /* 0x04D310 add.l d1,d3 */
    if ((int32_t)r->d[3] < 0) return kill_04D2D4(m, r);                 /* 0x04D312 bmi $4d2d4 */
    if ((int32_t)r->d[3] >= (int32_t)0x00AC0000u) goto L_04D320;        /* 0x04D314 cmpi.l #$ac0000,d3; 0x04D31A bge $4d320 */
    r->d[0] = r->a[4];                                                  /* 0x04D31C move.l a4,d0 */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;                  /* 0x04D31E rts */
L_04D320:
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 2);                        /* 0x04D320 asr.l #2,d0 */
    wr32(m, r->a[6] + 0x4u, 0x0004D2A8u);                               /* 0x04D322 move.l #$4d2a8,$4(a6) */
    r->d[5] = set_word(r->d[5], 0x0001u);                               /* 0x04D32A move.w #$1,d5 */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;                  /* 0x04D32E rts */
}
