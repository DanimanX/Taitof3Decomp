/* ROM 0x170E32: copy the word at (A0) into A0+0x32 and bump D0.b, then use the
 * word at A0+6 as a 1-based record index into the 12-byte score table at
 * A5+0x4E3A: if that record's tag long (record+8) is the magic 0x53455800
 * ("SEX\0") or 0x4B4B4B00 ("KKK\0"), rewrite it to 0x41414100 ("AAA\0").
 * Index 0 (or negative) returns without touching the table.
 *
 *   170E32  move.w (A0),$32(A0)  ; 170E36 addq.b #8,D0 ; 170E38 subq.b #7,D0
 *   170E3A  A1 = A5+0x4E3A ; D0 = word (A0+6) - 1 ; blt -> rts
 *   170E48  D0 = D0.w * 12 ; cmp.l #$53455800,8(A1,D0.w) ; beq -> rewrite
 *   170E58  cmp.l #$4B4B4B00,8(A1,D0.w) ; beq -> rewrite ; bra -> rts
 *   170E68  move.l #$41414100,8(A1,D0.w) ; 170E70 rts
 *
 * A0, D1..D7 and A2..A6 are untouched; A1 ends at A5+0x4E3A and D0 holds
 * (index*12) or 0xFFFF on the negative path. */
#include "ea_auto.h"

int Ea_170E32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t d0 = r->d[0];
    uint32_t a1, ea;

    wr16(m, a0 + 0x0032u, rd16(m, a0));            /* 0x170E32 move.w (a0),$32(a0) */
    d0 = (d0 & 0xFFFFFF00u) | (uint32_t)(uint8_t)(d0 + 8u);   /* 0x170E36 addq.b #$8,d0 */
    d0 = (d0 & 0xFFFFFF00u) | (uint32_t)(uint8_t)(d0 - 7u);   /* 0x170E38 subq.b #$7,d0 */

    a1 = a5 + 0x4E3Au;                             /* 0x170E3A lea.l $4e3a(a5),a1 */
    d0 = (d0 & 0xFFFF0000u) | (uint32_t)rd16(m, a0 + 0x0006u); /* 0x170E3E move.w $6(a0),d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint32_t)(uint16_t)(d0 - 1u);   /* 0x170E42 subq.w #$1,d0 */
    r->a[1] = a1;

    if ((int16_t)(uint16_t)d0 < 0) {               /* 0x170E44 blt.w $170e70 */
        r->d[0] = d0;
        r->a[7] += 4u;                             /* 0x170E70 rts */
        return 0;
    }

    d0 = (uint32_t)(uint16_t)d0 * 12u;             /* 0x170E48 mulu.w #$c,d0 */
    r->d[0] = d0;
    /* 0x8(a1,d0.w): brief extension, D0.w index sign-extended, scale 1 */
    ea = a1 + 0x0008u + (uint32_t)(int32_t)(int16_t)(uint16_t)d0;

    if (rd32(m, ea) == 0x53455800u ||              /* 0x170E4C cmpi/beq $170e68 */
        rd32(m, ea) == 0x4B4B4B00u)                /* 0x170E58 cmpi/beq $170e68 */
        wr32(m, ea, 0x41414100u);                  /* 0x170E68 move.l #$41414100 */

    r->a[7] += 4u;                                 /* 0x170E70 rts */
    return 0;
}
