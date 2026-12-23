/* ROM 0x0172B6: also translated in this file (lines with its addresses) */
/* ROM 0x0172B8, 0x0172B6: fighter command check: check AI via Kk_006A32, cancel to 0x016B3E if bit 5 of A2+1 is set, else play sounds 0xAE and 0x5B via Kk_007C16, update state via Kk_0076F0, then by distance (Kk_007722) set animation 0x27 (> 0x47) and tail-jump to 0x005B76, or set animation 0x1D and branch to 0x017490. Ghidra's entry 0x0172B6 is the address word of the preceding jmp $5b72.w at 0x0172B4. */
#include "kk_auto.h"

int Kk_0172B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    push_long(m, r, 0x000172BCu);                                      /* 0x0172B8..0x0172BB jsr $6a32.w (the span of 0x0172B6 starts inside the previous instruction) */
    if (Kk_006A32(m, r) < 0) {
        return -1;
    }

    if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                         /* 0x0172BC..0x0172C2 btst.b #$5,$1(a2) ; beq.b $172ce */
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));      /* 0x0172C4 bclr.b #$5,$1(a2) */
        r->pc = 0x00016B3Eu;                                       /* 0x0172CA bra.w $16b3e */
        return 0;
    }

    push_long(m, r, r->d[0]);                                      /* 0x0172CE movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00AEu);                          /* 0x0172D2 move.w #$ae,d0 */
    push_long(m, r, 0x000172DCu);                                  /* 0x0172D6 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x0172DC movem.l (a7)+,d0 */
    r->a[7] += 4u;

    push_long(m, r, r->d[0]);                                      /* 0x0172E0 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x005Bu);                          /* 0x0172E4 move.w #$5b,d0 */
    push_long(m, r, 0x000172EEu);                                  /* 0x0172E8 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x0172EE movem.l (a7)+,d0 */
    r->a[7] += 4u;

    push_long(m, r, 0x000172F6u);                                  /* 0x0172F2 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x000172FAu);                                  /* 0x0172F6 jsr $7722.w */
    if (Kk_007722(m, r) < 0) {
        return -1;
    }

    if ((int16_t)(uint16_t)r->d[0] > 0x0047) {                     /* 0x0172FA..0x0172FE cmpi.w #$47,d0 ; ble.b $1730a */
        wr16(m, a2 + 0x5Au, 0x0027u);                              /* 0x017300 move.w #$27,$5a(a2) */
        if (Kk_005B76(m, r) < 0) {                                 /* 0x017306 jmp $5b76.w */
            return -1;
        }
        if (r->pc == 0x000A86u) return 0;                      /* yielded inside the callee */
        r->pc = 0x00005BE8u;                                       /* left by jmp ($78(a2)) at 0x005BE8 */
        return 0;
    }

    wr16(m, a2 + 0x5Au, 0x001Du);                                  /* 0x01730A move.w #$1d,$5a(a2) */
    r->pc = 0x00017490u;                                           /* 0x017310 bra.w $17490 */
    return 0;
}
