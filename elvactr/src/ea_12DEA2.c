/* ROM 0x12DEA2: build the 0xC8-byte blit/display block at 0x443F80 -- two
 * fixed longs taken from ROM 0x12DF9E/0x12DFA2, then 0x30 longs copied from
 * the ROM table entry selected by the word at A5+0x34C0
 * (0x12DEBA + 0xEC + (signed D0.W)*4). */
#include "ea_auto.h"

int Ea_12DEA2(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a0, a1, d0;
    uint32_t i;

    a0 = 0x443F80u;                                 /* 0x12DEA2 lea.l $443F80,a0 */
    wr32(m, a0, rd32(m, 0x12DF9Eu));                /* 0x12DEA8 move.l $12DF9E,(a0)+ */
    a0 += 4u;
    wr32(m, a0, rd32(m, 0x12DFA2u));                /* 0x12DEAE move.l $12DFA2,(a0)+ */
    a0 += 4u;

    /* 0x12DEB4 move.w $34C0(a5),d0 (low word only) */
    d0 = set_word(r->d[0], rd16(m, a5 + 0x34C0u));
    r->d[0] = d0;

    /* 0x12DEB8 lea.l $EC(PC,D0.W*4),a1 -- PC = extension word at 0x12DEBA */
    a1 = 0x12DEBAu + 0xECu
       + (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 4u;
    r->a[0] = a0;
    r->a[1] = a1;

    /* 0x12DEC0 moveq #0x2F,d0 ; 0x12DEC2..0x12DEC4 dbra (0x30 longs) */
    d0 = 0x2Fu;
    for (i = 0; i <= 0x2Fu; ++i) {
        wr32(m, a0, rd32(m, a1));                   /* 0x12DEC2 move.l (a1)+,(a0)+ */
        a0 += 4u;
        a1 += 4u;
    }
    r->d[0] = (d0 - 0x30u) & 0xFFFFu;               /* dbra's final -1 in the low word */

    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                  /* 0x12DEC8 rts */
    return 0;
}
