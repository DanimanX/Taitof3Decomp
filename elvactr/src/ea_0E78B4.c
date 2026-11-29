/* ROM 0x0E78B4: straight-line 13-instruction fragment reached as a jump-table
 * entry (same byte pattern as 0x0E7604 with 0x82 instead of 0x62): OR immediates
 * into D4/D3, one btst on memory, a byte copy out of the stack frame, and a few
 * memory read-modify-writes, ending in an indirect jump `jmp (a2)` that leaves
 * for A2 (captured A2 = 0x0013EE00).  No rts: A7 is never moved, so the exit SP
 * equals the entry SP.
 *
 *   0E78B4  ori.b #$82,d4          ; D4.b |= $82
 *   0E78B8  ori.b #$0,d2           ; D2.b |= $0 (no change)
 *   0E78BC  ori.b #$1f,d3          ; D3.b |= $1f
 *   0E78C0  btst.l d7,(a5)+        ; test bit (D7&7) of byte at A5; A5 += 1, no store
 *   0E78C2  move.b $92f(a7),-(a4)  ; byte SP+0x92F -> -(A4)
 *   0E78C6  move.b (a3)+,d0        ; D0.b = byte at A3; A3 += 1
 *   0E78C8  ori.b #$0,d0           ; D0.b |= $0 (no change)
 *   0E78CC  eori.b #$1e,(a6)       ; byte at A6 ^= $1e
 *   0E78D0  addi.b #$2f,(a1)+      ; byte at A1 += $2f, then A1 += 1
 *   0E78D4  ori.w #$0,(a0)         ; word at A0 |= $0 (no change)
 *   0E78D8  ori.b #$0,d0           ; D0.b |= $0 (no change)
 *   0E78DC  ori.b #$c,d0           ; D0.b |= $c
 *   0E78E0  jmp (a2)               ; control leaves to A2
 *
 * Injected captures run it with A0/A1/A3/A4/A6 over Work RAM and A5 = 0x407FFF,
 * so the post-increment lands A5 back on the game's 0x408000. Byte/word ops
 * touch only the low byte of a data register. */
#include "ea_auto.h"

int Ea_0E78B4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a1 = r->a[1], a3 = r->a[3], a4 = r->a[4];
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint32_t d0 = r->d[0], d2 = r->d[2], d3 = r->d[3], d4 = r->d[4];
    uint32_t d7 = r->d[7];

    r->d[4] = (d4 & 0xFFFFFF00u) | ((d4 | 0x82u) & 0xFFu);   /* 0E78B4 ori.b #$82,d4 */
    r->d[2] = (d2 & 0xFFFFFF00u) | (d2 & 0xFFu);                /* 0E78B8 ori.b #$0,d2 */
    r->d[3] = (d3 & 0xFFFFFF00u) | ((d3 | 0x1Fu) & 0xFFu);      /* 0E78BC ori.b #$1f,d3 */

    /* 0E78C0 btst.l d7,(a5)+ : byte read, bit number D7 & 7, A5 += 1 */
    (void)(rd8(m, a5) & (1u << (d7 & 7u)));
    r->a[5] = a5 + 1u;

    /* 0E78C2 move.b $92f(a7),-(a4) */
    {
        uint8_t b = rd8(m, r->a[7] + 0x092Fu);

        a4 -= 1u;
        wr8(m, a4, b);
        r->a[4] = a4;
    }

    /* 0E78C6 move.b (a3)+,d0 */
    d0 = (d0 & 0xFFFFFF00u) | (uint32_t)rd8(m, a3);
    a3 += 1u;
    r->a[3] = a3;
    r->d[0] = d0;

    d0 = (d0 & 0xFFFFFF00u) | (d0 & 0xFFu);                     /* 0E78C8 ori.b #$0,d0 */
    r->d[0] = d0;

    wr8(m, a6, (uint8_t)(rd8(m, a6) ^ 0x1Eu));                  /* 0E78CC eori.b #$1e,(a6) */

    wr8(m, a1, (uint8_t)(rd8(m, a1) + 0x2Fu));                  /* 0E78D0 addi.b #$2f,(a1)+ */
    r->a[1] = a1 + 1u;

    wr16(m, a0, (uint16_t)(rd16(m, a0) | 0x0000u));             /* 0E78D4 ori.w #$0,(a0) */

    d0 = (d0 & 0xFFFFFF00u) | (d0 & 0xFFu);                     /* 0E78D8 ori.b #$0,d0 */
    r->d[0] = (d0 & 0xFFFFFF00u) | ((d0 | 0x0Cu) & 0xFFu);      /* 0E78DC ori.b #$c,d0 */

    /* 0E78E0 jmp (a2): control leaves for A2; no rts pop, SP untouched */
    return 0;
}
