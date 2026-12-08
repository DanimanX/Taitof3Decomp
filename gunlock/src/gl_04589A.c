/* ROM 0x04589A: draw the two 0x2E0/0x2F0(a4) shadow scripts (one mirrored,
 * X-0x1800 and X+0x1800) through 0x047E32. */
#include "gl_auto.h"

int Gl_04589A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = rd32(m, a4 + 0x08u);                                    /* 0x04589A movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[0] -= 0x00001800u;                                           /* 0x0458A0 subi.l #$1800,d0 */
    r->d[1] += 0x00001400u;                                           /* 0x0458A6 addi.l #$1400,d1 */
    r->d[2] += 0x00000900u;                                           /* 0x0458AC addi.l #$900,d2 */
    r->d[3] = 0u;                                                     /* 0x0458B2 moveq #$0,d3 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | 0x0040u;                       /* 0x0458B4 move.w #$40,d5 */
    r->a[3] = a4 + 0x02E0u;                                           /* 0x0458B8 lea.l $2e0(a4),a3 */
    push_long(m, r, 0x0458C2u);                                       /* 0x0458BC jsr $47e32.l */
    if (Gl_047E32(m, r) < 0)
        return -1;

    r->d[0] = rd32(m, a4 + 0x08u);                                    /* 0x0458C2 movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[0] += 0x00001800u;                                           /* 0x0458C8 addi.l #$1800,d0 */
    r->d[1] += 0x00001400u;                                           /* 0x0458CE addi.l #$1400,d1 */
    r->d[2] += 0x00000900u;                                           /* 0x0458D4 addi.l #$900,d2 */
    r->d[3] = 0u;                                                     /* 0x0458DA moveq #$0,d3 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | 0x0040u;                       /* 0x0458DC move.w #$40,d5 */
    r->a[3] = a4 + 0x02F0u;                                           /* 0x0458E0 lea.l $2f0(a4),a3 */
    return Gl_047E32(m, r);                                           /* 0x0458E4 jmp $47e32.l (tail, pops our PC) */
}
