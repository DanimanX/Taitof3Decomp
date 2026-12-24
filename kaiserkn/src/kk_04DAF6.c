/* ROM 0x04DAF6: shared routine (was private in 14 files) */
#include "kk_auto.h"

/* ROM 0x04DAF6: frame timer of a scenery animation (A2+4 cursor, +6 pause, +8 frame time); returns 0 for a new frame (Z = 1), else 1 */
int Kk_04DAF6(const f3mem_t *m, f3regs_t *r)
{

    r->a[1] = r->a[2] + 0x4u;                                          /* 0x04DAF6 lea.l $4(a2), a1 */
    if (rd16(m, r->a[1] + 0x2u) != 0u) goto L_04DB24;                  /* 0x04DAFA..0x04DAFE tst.w $2(a1) ; bne.b $4db24 */
    wr8(m, r->a[1] + 0x4u, (uint8_t)(rd8(m, r->a[1] + 0x4u) - 0x01u)); /* 0x04DB00..0x04DB04 subq.b #$1, $4(a1) ; bne.b $4db22 */
    if (rd8(m, r->a[1] + 0x4u) != 0u) { r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 1; }
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1]));                     /* 0x04DB06 move.w (a1), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[6] + 0x00000002u + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x04DB08..0x04DB0C move.w $2(a6, d0.w), d1 ; bpl.b $4db16 */
    if ((int16_t)r->d[1] >= 0) goto L_04DB16;
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1])); /* 0x04DB0E add.w d1, d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[1])); /* 0x04DB10 add.w d1, d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[6] + 0x00000002u + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x04DB12 move.w $2(a6, d0.w), d1 */
L_04DB16:
    r->d[1] = set_word(r->d[1], (uint16_t)(int16_t)(int8_t)r->d[1]);   /* 0x04DB16 ext.w d1 */
    wr8(m, r->a[1] + 0x4u, (uint8_t)r->d[1]);                          /* 0x04DB18 move.b d1, $4(a1) */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0002u)); /* 0x04DB1C addq.w #$2, d0 */
    wr16(m, r->a[1], (uint16_t)r->d[0]);                               /* 0x04DB1E move.w d0, (a1) */
    r->d[0] = 0u;                                                      /* 0x04DB20 moveq #$0, d0 */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x04DB22 rts  */
    return 0;
L_04DB24:
    wr16(m, r->a[1] + 0x2u, (uint16_t)(rd16(m, r->a[1] + 0x2u) - 0x0001u)); /* 0x04DB24 subq.w #$1, $2(a1) */
    r->d[0] = 0xFFFFFFFFu;                                             /* 0x04DB28 moveq #$ff, d0 */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x04DB2A rts  */
    return 1;
}
