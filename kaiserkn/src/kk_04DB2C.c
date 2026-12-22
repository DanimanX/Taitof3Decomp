/* ROM 0x04DB2C: frame timer of a scenery animation with a random pause and number of loops: A2+4 cursor, +6 pause, +8 frame time, +9 loops; D0 = 0 new frame, -1 in the pause */
#include "kk_auto.h"

int Kk_04DB2C(const f3mem_t *m, f3regs_t *r)
{

    r->a[1] = r->a[2] + 0x4u;                                          /* 0x04DB2C lea.l $4(a2), a1 */
    if (rd16(m, r->a[1] + 0x2u) != 0u) goto L_04DB64;                  /* 0x04DB30..0x04DB34 tst.w $2(a1) ; bne.b $4db64 */
    wr8(m, r->a[1] + 0x4u, (uint8_t)(rd8(m, r->a[1] + 0x4u) - 0x01u)); /* 0x04DB36..0x04DB3A subq.b #$1, $4(a1) ; bne.b $4db62 */
    if (rd8(m, r->a[1] + 0x4u) != 0u) goto L_04DB62;
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1]));                     /* 0x04DB3C move.w (a1), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[6] + 0x00000002u + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x04DB3E..0x04DB42 move.w $2(a6, d0.w), d1 ; bpl.b $4db56 */
    if ((int16_t)r->d[1] >= 0) goto L_04DB56;
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1])); /* 0x04DB44 add.w d1, d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[1])); /* 0x04DB46 add.w d1, d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[6] + 0x00000002u + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x04DB48 move.w $2(a6, d0.w), d1 */
    wr8(m, r->a[1] + 0x5u, (uint8_t)(rd8(m, r->a[1] + 0x5u) - 0x01u)); /* 0x04DB4C..0x04DB50 subq.b #$1, $5(a1) ; bpl.b $4db56 */
    if ((int8_t)rd8(m, r->a[1] + 0x5u) >= 0) goto L_04DB56;
    push_long(m, r, 0x0004DB56u);                                      /* 0x04DB52 jsr $4db6c(pc) */
    if (Kk_04DB6C(m, r) < 0) return -1;
L_04DB56:
    r->d[1] = set_word(r->d[1], (uint16_t)(int16_t)(int8_t)r->d[1]);   /* 0x04DB56 ext.w d1 */
    wr8(m, r->a[1] + 0x4u, (uint8_t)r->d[1]);                          /* 0x04DB58 move.b d1, $4(a1) */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0002u)); /* 0x04DB5C addq.w #$2, d0 */
    wr16(m, r->a[1], (uint16_t)r->d[0]);                               /* 0x04DB5E move.w d0, (a1) */
    r->d[0] = 0u;                                                      /* 0x04DB60 moveq #$0, d0 */
L_04DB62:
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x04DB62 rts  */
    return 0;
L_04DB64:
    wr16(m, r->a[1] + 0x2u, (uint16_t)(rd16(m, r->a[1] + 0x2u) - 0x0001u)); /* 0x04DB64 subq.w #$1, $2(a1) */
    r->d[0] = 0xFFFFFFFFu;                                             /* 0x04DB68 moveq #$ff, d0 */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x04DB6A rts  */
    return 0;
}
