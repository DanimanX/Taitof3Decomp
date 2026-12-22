/* ROM 0x04DBB6: draw metasprite D0 at x = D2 when it is in the 320 pixels of the screen (x offset and width from the metasprite table 0x0A3FC4), else only rts */
#include "kk_auto.h"

int Kk_04DBB6(const f3mem_t *m, f3regs_t *r)
{

    push_word(m, r, (uint16_t)r->d[0]);                                /* 0x04DBB6 move.w d0, -(a7) */
    r->a[0] = 0x000A3FC4u;                                             /* 0x04DBB8 lea.l $a3fc4.l, a0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x00000004u + (uint32_t)(int32_t)(int16_t)r->d[0] * 8u)); /* 0x04DBBE move.w $4(a0, d0.w), d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, rd32(m, r->a[0] + 0x0u + (uint32_t)(int32_t)(int16_t)r->d[0] * 8u) + 0x0u); /* 0x04DBC2 move.b ([a0, d0.w * 8]), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(int16_t)(int8_t)r->d[0]);   /* 0x04DBC6 ext.w d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0001u)); /* 0x04DBC8..0x04DBCA addq.w #$1, d0 ; beq.b $4dc02 */
    if ((uint16_t)r->d[0] == 0u) goto L_04DC02;
    if ((r->d[5] & 0x100u) == 0u) goto L_04DBEC;                       /* 0x04DBCC..0x04DBD0 btst.b #$8, d5 ; beq.b $4dbec */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 4));   /* 0x04DBD2 lsl.w #$4, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[1])); /* 0x04DBD4 add.w d1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));   /* 0x04DBD6 neg.w d0 */
    if ((int16_t)r->d[2] <= (int16_t)r->d[0]) goto L_04DC02;           /* 0x04DBD8..0x04DBDA cmp.w d0, d2 ; ble.b $4dc02 */
    r->d[1] = set_word(r->d[1], (uint16_t)(0u - (uint16_t)r->d[1]));   /* 0x04DBDC neg.w d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0140u)); /* 0x04DBDE addi.w #$140, d1 */
    if ((int16_t)r->d[2] >= (int16_t)r->d[1]) goto L_04DC02;           /* 0x04DBE2..0x04DBE4 cmp.w d1, d2 ; bge.b $4dc02 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));                     /* 0x04DBE6 move.w (a7)+, d0 */
    r->a[7] += 2u;
    { const uint32_t ret = rd32(m, r->a[7]); if (Kk_003E3C(m, r) < 0) return -1; r->pc = ret; return 0; } /* 0x04DBE8 jmp $3e3c.w */
L_04DBEC:
    if ((int16_t)r->d[2] <= (int16_t)r->d[1]) goto L_04DC02;           /* 0x04DBEC..0x04DBEE cmp.w d1, d2 ; ble.b $4dc02 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 4));   /* 0x04DBF0 lsl.w #$4, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[1])); /* 0x04DBF2 add.w d1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0140u)); /* 0x04DBF4 addi.w #$140, d0 */
    if ((int16_t)r->d[2] >= (int16_t)r->d[0]) goto L_04DC02;           /* 0x04DBF8..0x04DBFA cmp.w d0, d2 ; bge.b $4dc02 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));                     /* 0x04DBFC move.w (a7)+, d0 */
    r->a[7] += 2u;
    { const uint32_t ret = rd32(m, r->a[7]); if (Kk_003E3C(m, r) < 0) return -1; r->pc = ret; return 0; } /* 0x04DBFE jmp $3e3c.w */
L_04DC02:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));                     /* 0x04DC02 move.w (a7)+, d0 */
    r->a[7] += 2u;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x04DC04 rts  */
    return 0;
}
