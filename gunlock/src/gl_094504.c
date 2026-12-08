/* ROM 0x094504: build a spawn/alloc request (type = byte at $41(A4) << 7 | $4984,
 * count = $E, group = $19) and tail into the object helper at 0x002CCA. */
#include "gl_auto.h"

int Gl_094504(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t d0, d2;

    r->a[0] = 0x00094562u;                         /* 0x094504 lea.l $94562(pc),a0 */

    /* 0x09450A moveq #$0,d0 ; 0x09450C move.b $41(a4),d0 (zero-extended byte) */
    d0 = (uint32_t)rd8(m, a4 + 0x0041u);

    /* 0x094510 lsl.w #$7,d0 : word shift, high word untouched (still zero) */
    d0 = (d0 & 0xFFFF0000u) | (uint32_t)(uint16_t)((uint16_t)d0 << 7);

    /* 0x094512 addi.w #$4984,d0 : word add, high word untouched */
    d0 = (d0 & 0xFFFF0000u) | (uint32_t)(uint16_t)((uint16_t)d0 + 0x4984u);
    r->d[0] = d0;

    /* 0x094516 move.w #$e,d1 : word op, high word of D1 kept */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x000Eu;

    /* 0x09451A move.w #$19,d2 : word op, high word of D2 kept (0x179F) */
    d2 = r->d[2];
    r->d[2] = (d2 & 0xFFFF0000u) | 0x0019u;

    /* 0x09451E jsr $2cca.l : push return address 0x094524, callee pops it */
    push_long(m, r, 0x00094524u);
    Gl_002CCA(m, r);

    r->a[7] = sp + 4u;                             /* 0x094524 rts pops the caller's PC */
    return 0;
}
