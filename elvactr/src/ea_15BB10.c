/* ROM 0x15BB10: place an object (A4) for its script. It sets the object's
 * column/row from the F3 camera origin, then pulls a long (a script or sprite
 * pointer) out of the 12-entry table at 0x15BAC0 indexed by A4+0x5A - 0x141,
 * and sets the object's delay +0x44 = 0x3C and +0x96 = 0x30:
 *
 *   15BB10  d0 = 0x10 ; a0 = long[+0xD4]
 *   15BB16  if a0 != 0x4077BE (the "player 1 held" marker) d0 = 0x130
 *   15BB24  d0.w += w[A5+0x1BC4] ; +0x46 = d0.w
 *   15BB2C  d0 = 0x28 ; d0.w += w[A5+0x1BC6] ; +0x4A = d0.w
 *   15BB38  d0 = w[+0x5A] - 0x141 ; long tbl[0x15BAC0 + d0.w*4] -> +0x08
 *   15BB48  word 0x3C -> +0x44 ; word 0x30 -> +0x96
 *
 * The table read is PC-relative full-format (d16,PC,Xn): base 0x15BB42-0x82
 * = 0x15BAC0, index D0.w*4. */
#include "ea_auto.h"

int Ea_15BB10(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0, ea;

    r->d[0] = 0x00000010u;                             /* 0x15BB10 moveq #$10,d0 */
    a0 = rd32(m, a4 + 0xD4u);                          /* 0x15BB12 movea.l $d4(a4),a0 */
    r->a[0] = a0;
    if (a0 != 0x004077BEu)                             /* 0x15BB16 cmpa.l ; 0x15BB1C beq */
        r->d[0] = set_word(r->d[0], 0x0130u);          /* 0x15BB20 move.w #$130,d0 */

    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a5 + 0x1BC4u))); /* 0x15BB24 */
    wr16(m, a4 + 0x46u, (uint16_t)r->d[0]);            /* 0x15BB28 */
    r->d[0] = set_word(r->d[0], 0x0028u);              /* 0x15BB2C move.w #$28,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a5 + 0x1BC6u))); /* 0x15BB30 */
    wr16(m, a4 + 0x4Au, (uint16_t)r->d[0]);            /* 0x15BB34 */

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x5Au));  /* 0x15BB38 move.w $5a(a4),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0141u)); /* 0x15BB3C subi.w */
    ea = 0x0015BAC0u + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0] * 4u;
    wr32(m, a4 + 0x08u, rd32(m, ea));                  /* 0x15BB40 move.l tbl(pc,d0.w*4),$8(a4) */
    wr16(m, a4 + 0x44u, 0x003Cu);                      /* 0x15BB48 */
    wr16(m, a4 + 0x96u, 0x0030u);                      /* 0x15BB4E */
    r->a[7] = sp + 4u;                                 /* 0x15BB54 rts */
    return 0;
}
