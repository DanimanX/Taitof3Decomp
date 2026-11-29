/* ROM 0x170E3A: for the record index (A0+6) - 1 (negative: nothing), rewrite the
 * 12-byte record at A5+0x4E3A whose tag word at +8 is the magic 0x53455800 or
 * 0x4B4B4B00 to 0x41414100. */
#include "ea_auto.h"

int Ea_170E3A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t a1;
    uint32_t d0 = r->d[0];
    uint32_t ea;

    a1 = a5 + 0x4E3Au;                                 /* 0x170E3A lea.l $4e3a(a5),a1 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a0 + 0x0006u);   /* 0x170E3E move.w $6(a0),d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 1u); /* 0x170E42 subq.w #$1,d0 */
    r->a[1] = a1;

    if ((int16_t)(uint16_t)d0 < 0) {                   /* 0x170E44 blt.w $170e70 */
        r->d[0] = d0;
        r->a[7] += 4u;
        return 0;
    }

    d0 = (uint32_t)(uint16_t)d0 * 12u;                 /* 0x170E48 mulu.w #$c,d0 */
    r->d[0] = d0;
    ea = a1 + 0x0008u + (uint32_t)(int32_t)(int16_t)(uint16_t)d0; /* 0x8(a1,d0.w) */

    if (rd32(m, ea) == 0x53455800u ||                  /* 0x170E4C beq $170e68 */
        rd32(m, ea) == 0x4B4B4B00u)                    /* 0x170E58 beq $170e68 */
        wr32(m, ea, 0x41414100u);                      /* 0x170E68 */

    r->a[7] += 4u;                                     /* 0x170E70 rts */
    return 0;
}
