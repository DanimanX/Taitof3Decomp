/* ROM 0x05FCEC: text color D0 (bits 8-9 = number of shifts) into the 224 line words at 0x627600 + the offset A5-0x7EF8;
 * 0x05FD22: the same with the color 0xEEEE. */
#include "kk_auto.h"

int Kk_05FCEC(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x05FD22u: goto L_05FD22;
    default: goto L_05FCEC;
    }
L_05FCEC:
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                    /* 0x05FCEC move.w d0, d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0xFFF3u)); /* 0x05FCEE andi.w #$fff3, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x0300u)); /* 0x05FCF2 andi.w #$300, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] << 8 | (uint16_t)r->d[1] >> 8)); /* 0x05FCF6 rol.w #$8, d1 */
    r->d[2] = set_word(r->d[2], 0xEEE0u);                              /* 0x05FCF8 move.w #$eee0, d2 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[2])); /* 0x05FCFC add.w d2, d0 */
L_05FCFE:
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 0x0001u)); /* 0x05FCFE subq.w #$1, d1 */
    if ((int16_t)(uint16_t)r->d[1] < 0) goto L_05FD0C;                 /* 0x05FD00 bmi.w $5fd0c */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 4 | (uint16_t)r->d[0] >> 12)); /* 0x05FD04 rol.w #$4, d0 */
    goto L_05FCFE;                                                     /* 0x05FD06 jmp $5fcfe.l */
L_05FD0C:
    r->a[0] = 0x627600u;                                               /* 0x05FD0C lea.l $627600.l, a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u); /* 0x05FD12 adda.w -$7ef8(a5), a0 */
    r->d[1] = set_word(r->d[1], 0x00DFu);                              /* 0x05FD16 move.w #$df, d1 */
L_05FD1A:
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x05FD1A move.w d0, (a0)+ */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));             /* 0x05FD1C dbra d1, $5fd1a */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_05FD1A;
    r->pc = rd32(m, r->a[7]);                                          /* 0x05FD20 rts */
    r->a[7] += 4u;
    return 0;
L_05FD22:
    r->d[0] = set_word(r->d[0], 0xEEEEu);                              /* 0x05FD22 move.w #$eeee, d0 */
    goto L_05FD0C;                                                     /* 0x05FD26 bra.b $5fd0c */
}
