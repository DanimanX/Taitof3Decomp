/* ROM 0x0E7604: straight-line 68k fragment (injected entry, ends in jmp (a2),
 * not rts): ORs $62/$1F into the low bytes of D4/D3, steps A5 from 0x407FFF to
 * 0x408000, copies the Work RAM byte at (SP+0x92F) down to A4-1, loads D0.b
 * from (A3)+, XORs 0x1E into (A6), adds 0x2F to (A1)+, rewrites (A0) with a
 * no-op OR, ORs $0C into D0.b and leaves through jmp (A2).
 *
 *   0E7604  ori.b #$62,d4
 *   0E7608  ori.b #$0,d2
 *   0E760C  ori.b #$1f,d3
 *   0E7610  btst.l d7,(a5)+        ; reads a byte, A5 += 1
 *   0E7612  move.b $92f(a7),-(a4)
 *   0E7616  move.b (a3)+,d0
 *   0E7618  ori.b #$0,d0
 *   0E761C  eori.b #$1e,(a6)
 *   0E7620  addi.b #$2f,(a1)+
 *   0E7624  ori.w #$0,(a0)
 *   0E7628  ori.b #$0,d0
 *   0E762C  ori.b #$c,d0
 *   0E7630  jmp (a2)               ; no rts: SP is NOT popped
 *
 * The trailing jmp hands control to A2 (the caller's resume target) and
 * modifies no register; the captured post-SP equals the entry SP. */
#include "ea_auto.h"

int Ea_0E7604(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2];
    uint32_t a3 = r->a[3], a4 = r->a[4], a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d2 = r->d[2], d3 = r->d[3], d4 = r->d[4];

    r->d[4] = (d4 & 0xFFFFFF00u) | ((d4 | 0x62u) & 0xFFu);  /* 0x0E7604 ori.b #$62,d4 */
    d2 = (d2 & 0xFFFFFF00u) | ((d2 | 0x00u) & 0xFFu);       /* 0x0E7608 ori.b #$0,d2 */
    r->d[2] = d2;
    r->d[3] = (d3 & 0xFFFFFF00u) | ((d3 | 0x1Fu) & 0xFFu);  /* 0x0E760C ori.b #$1f,d3 */

    (void)rd8(m, a5);                                       /* 0x0E7610 btst.l d7,(a5)+ */
    a5 += 1u;
    r->a[5] = a5;

    a4 -= 1u;                                               /* 0x0E7612 move.b $92f(a7),-(a4) */
    wr8(m, a4, rd8(m, sp + 0x092Fu));
    r->a[4] = a4;

    d0 = (d0 & 0xFFFFFF00u) | (uint32_t)rd8(m, a3);         /* 0x0E7616 move.b (a3)+,d0 */
    a3 += 1u;
    r->a[3] = a3;

    d0 = (d0 & 0xFFFFFF00u) | ((d0 | 0x00u) & 0xFFu);       /* 0x0E7618 ori.b #$0,d0 */
    r->d[0] = d0;

    wr8(m, a6, (uint8_t)(rd8(m, a6) ^ 0x1Eu));              /* 0x0E761C eori.b #$1e,(a6) */

    wr8(m, a1, (uint8_t)(rd8(m, a1) + 0x2Fu));              /* 0x0E7620 addi.b #$2f,(a1)+ */
    a1 += 1u;
    r->a[1] = a1;

    wr16(m, a0, (uint16_t)(rd16(m, a0) | 0x0000u));         /* 0x0E7624 ori.w #$0,(a0) */

    d0 = (d0 & 0xFFFFFF00u) | ((d0 | 0x00u) & 0xFFu);       /* 0x0E7628 ori.b #$0,d0 */
    d0 = (d0 & 0xFFFFFF00u) | ((d0 | 0x0Cu) & 0xFFu);       /* 0x0E762C ori.b #$c,d0 */
    r->d[0] = d0;

    /* 0x0E7630 jmp (a2): control leaves for A2; no register changes */
    (void)a2;
    return 0;
}
