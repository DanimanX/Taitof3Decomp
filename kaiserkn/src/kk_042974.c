/* ROM 0x042974: update and draw a sliding/flashing HUD element sprite */
#include "kk_auto.h"

int Kk_042974(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x0429CCu) goto L_0429CC;
    r->d[5] = 0xFFF80000u;                                              /* 0x042974 move.l #$fff80000,d5 */
    r->d[4] = rd32(m, r->a[6] - 0x38u);                                 /* 0x04297A move.l -$38(a6),d4 */
    r->d[5] = r->d[5] - r->d[4];                                        /* 0x04297E sub.l d4,d5 */
    r->d[5] = (uint32_t)((int32_t)r->d[5] >> 2);                        /* 0x042980 asr.l #2,d5 */
    r->d[4] = r->d[4] + r->d[5];                                        /* 0x042982 add.l d5,d4 */
    if ((int32_t)r->d[4] >= 0) goto L_042990;                           /* 0x042984 bpl $42990 */
    r->d[4] = 0u;                                                       /* 0x042986 moveq #$0,d4 */
    wr32(m, r->a[6] - 0x38u, r->d[4]);                                  /* 0x042988 move.l d4,-$38(a6) */
    r->d[2] = 0u;                                                       /* 0x04298C moveq #$0,d2 */
    goto L_04299E;                                                      /* 0x04298E bra $4299e */
L_042990:
    r->d[4] = r->d[4] & 0x00F00000u;                                    /* 0x042990 andi.l #$f00000,d4 */
    r->d[4] = r->d[4] + 0x00010000u;                                    /* 0x042996 addi.l #$10000,d4 */
    r->d[2] = 0xFFFFFFFFu;                                              /* 0x04299C moveq #$ff,d2 */
L_04299E:
    wr32(m, r->a[6] - 0x38u, r->d[4]);                                  /* 0x04299E move.l d4,-$38(a6) */
    r->d[5] = r->d[4];                                                  /* 0x0429A2 move.l d4,d5 */
    r->d[4] = r->d[4] << 8;                                             /* 0x0429A4 lsl.l #8,d4 */
    r->d[4] = r->d[4] + r->d[5];                                        /* 0x0429A6 add.l d5,d4 */
    r->d[4] = set_word(r->d[4], 0x0080u);                               /* 0x0429A8 move.w #$80,d4 */
    if (rd8(m, r->a[6] - 0x34u) == 0u) goto L_0429B8;                   /* 0x0429AC tst.b -$34(a6); 0x0429B0 beq $429b8 */
    r->d[0] = set_word(r->d[0], 0x1216u);                               /* 0x0429B2 move.w #$1216,d0 */
    goto L_0429C0;                                                      /* 0x0429B6 bra $429c0 */
L_0429B8:
    r->d[0] = set_word(r->d[0], 0x1214u);                               /* 0x0429B8 move.w #$1214,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[6] - 0x40u))); /* 0x0429BC add.w -$40(a6),d0 */
L_0429C0:
    r->d[5] = set_word(r->d[5], 0x0328u);                               /* 0x0429C0 move.w #$328,d5 */
    if ((int16_t)rd16(m, r->a[6] - 0x2Au) >= 300) goto L_0429F4;        /* 0x0429C4 cmpi.w #$12c,-$2a(a6); 0x0429CA bge $429f4 */
L_0429CC:
    r->d[1] = set_word(r->d[1], rd16(m, r->a[6] - 0x28u));              /* 0x0429CC move.w -$28(a6),d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x0007u)); /* 0x0429D0 andi.w #$7,d1 */
    if ((int16_t)rd16(m, r->a[6] - 0x2Au) >= 180) goto L_0429EC;        /* 0x0429D4 cmpi.w #$b4,-$2a(a6); 0x0429DA bge $429ec */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x0003u)); /* 0x0429DC andi.w #$3,d1 */
    if ((int16_t)rd16(m, r->a[6] - 0x2Au) >= 60) goto L_0429EC;         /* 0x0429E0 cmpi.w #$3c,-$2a(a6); 0x0429E6 bge $429ec */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x0001u)); /* 0x0429E8 andi.w #$1,d1 */
L_0429EC:
    if ((uint16_t)r->d[1] != 0u) goto L_0429F4;                         /* 0x0429EC tst.w d1; 0x0429EE bne $429f4 */
    r->d[5] = set_word(r->d[5], 0x0330u);                               /* 0x0429F0 move.w #$330,d5 */
L_0429F4:
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[2]);                     /* 0x0429F4 move.w d2,d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x0081u)); /* 0x0429F6 addi.w #$81,d3 */
    if (rd16(m, r->a[6] - 0x40u) != 0u) goto L_042A08;                  /* 0x0429FA tst.w -$40(a6); 0x0429FE bne $42a08 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x00CFu)); /* 0x042A00 addi.w #$cf,d2 */
    if (Kk_003E3C(m, r) < 0) return -1;       /* 0x042A04 jmp $3e3c.w */
    r->pc = rd32(m, r->a[7] - 4u);                                      /* back at the address that its rts took */
    return 0;
L_042A08:
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x0073u)); /* 0x042A08 addi.w #$73,d2 */
    if (Kk_003E3C(m, r) < 0) return -1;       /* 0x042A0C jmp $3e3c.w */
    r->pc = rd32(m, r->a[7] - 4u);                                      /* back at the address that its rts took */
    return 0;
}
