/* ROM 0x0E7B64: straight-line fragment (byte-for-byte the same stream as the
 * 0xE4FC0 table records 0x0E7604 / 0x0E78B4 apart from the first immediate).
 * It ORs bytes into D4/D3, bit-tests A5, copies a stack byte through -(A4),
 * fetches a byte through (A3)+ into D0, patches bytes at A6 and (A1)+, ORs a
 * word at A0, then leaves through jmp (a2) without touching the stack.
 *
 *   0E7B64  ori.b  #$2,d4      ; D4.b |= 0x02
 *   0E7B68  ori.b  #$0,d2      ; no change (flags only)
 *   0E7B6C  ori.b  #$1f,d3     ; D3.b |= 0x1f
 *   0E7B70  btst.l d7,(a5)+    ; test bit (D7 & 7) of the byte at A5, A5 += 1
 *   0E7B72  move.b $92f(a7),-(a4)
 *   0E7B76  move.b (a3)+,d0    ; D0.b = byte at A3, A3 += 1
 *   0E7B78  ori.b  #$0,d0      ; no change (flags only)
 *   0E7B7C  eori.b #$1e,(a6)
 *   0E7B80  addi.b #$2f,(a1)+  ; store first, then A1 += 1
 *   0E7B84  ori.w  #$0,(a0)    ; read-modify-write, no change
 *   0E7B88  ori.b  #$0,d0      ; no change (flags only)
 *   0E7B8C  ori.b  #$c,d0      ; D0.b |= 0x0c
 *   0E7B90  jmp    (a2)        ; PC = A2, SP and every other register untouched
 *
 * Register effects: D0 low byte, D4 low byte |= 2, D3 low byte |= 0x1f,
 * A5 += 1, A4 -= 1, A3 += 1, A1 += 1. Stores touch the bytes under A4, A6,
 * (A1)+ and the word at A0. No call, no return address popped. */
#include "ea_auto.h"

int Ea_0E7B64(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a1 = r->a[1], a3 = r->a[3], a4 = r->a[4];
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint32_t d0 = r->d[0], d3 = r->d[3], d4 = r->d[4];
    uint32_t d7 = r->d[7];

    r->d[4] = (d4 & 0xFFFFFF00u) | ((d4 | 0x02u) & 0xFFu);   /* 0x0E7B64 ori.b #$2,d4 */

    /* 0x0E7B68 ori.b #$0,d2 and 0x0E7B78 / 0x0E7B88 ori.b #$0,d0 only set flags. */

    r->d[3] = (d3 & 0xFFFFFF00u) | ((d3 | 0x1Fu) & 0xFFu);   /* 0x0E7B6C ori.b #$1f,d3 */

    /* 0x0E7B70 btst.l d7,(a5)+: a memory bit test touches one byte, bit D7 mod 8 */
    (void)(rd8(m, a5) & (uint8_t)(1u << (d7 & 7u)));
    a5 += 1u;
    r->a[5] = a5;

    {   /* 0x0E7B72 move.b $92f(a7),-(a4): predecrement A4, then store */
        uint8_t b = rd8(m, r->a[7] + 0x092Fu);

        a4 -= 1u;
        wr8(m, a4, b);
        r->a[4] = a4;
    }

    d0 = (d0 & 0xFFFFFF00u) | (uint32_t)rd8(m, a3);          /* 0x0E7B76 move.b (a3)+,d0 */
    a3 += 1u;
    r->a[3] = a3;
    r->d[0] = d0;

    wr8(m, a6, (uint8_t)(rd8(m, a6) ^ 0x1Eu));               /* 0x0E7B7C eori.b #$1e,(a6) */

    wr8(m, a1, (uint8_t)(rd8(m, a1) + 0x2Fu));               /* 0x0E7B80 addi.b #$2f,(a1)+ */
    a1 += 1u;
    r->a[1] = a1;

    wr16(m, a0, rd16(m, a0));                                /* 0x0E7B84 ori.w #$0,(a0) */

    r->d[0] = (d0 & 0xFFFFFF00u) | ((d0 | 0x0Cu) & 0xFFu);   /* 0x0E7B8C ori.b #$c,d0 */

    return 0;                                                /* 0x0E7B90 jmp (a2) */
}
