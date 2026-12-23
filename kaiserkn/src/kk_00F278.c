/* ROM 0x00F274: also translated in this file (lines with its addresses) */
/* ROM 0x00F278, 0x00F276: fighter attack state (entry 15 of the move table 0x00EE64; Ghidra's FUN_0000f276
 * starts 2 bytes early, on the $5b72 address word of the jmp at 0x00F274 ending 0x00F216): run the AI
 * check, cancel to the dispatcher 0x00EE56 if A2+1 bit 5 is set, else play sounds 0xAE and 0x83, select
 * animation 0x2C and tail-jump to 0x005B76. */
#include "kk_auto.h"

int Kk_00F278(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    push_long(m, r, 0x0000F27Cu);                                  /* 0x00F278 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) {
        return -1;
    }

    if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                         /* 0x00F27C..0x00F282 btst.b #$5,$1(a2) ; beq.b $f28e */
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));      /* 0x00F284 bclr.b #$5,$1(a2) */
        { r->pc = 0x00EE56u; return 0; }                                                  /* 0x00F28A bra.w $ee56 (dispatcher, stack untouched) */
    }

    push_long(m, r, r->d[0]);                                      /* 0x00F28E movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00AEu);                          /* 0x00F292 move.w #$ae,d0 */
    push_long(m, r, 0x0000F29Cu);                                  /* 0x00F296 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x00F29C movem.l (a7)+,d0 */
    r->a[7] += 4u;

    push_long(m, r, r->d[0]);                                      /* 0x00F2A0 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x0083u);                          /* 0x00F2A4 move.w #$83,d0 */
    push_long(m, r, 0x0000F2AEu);                                  /* 0x00F2A8 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x00F2AE movem.l (a7)+,d0 */
    r->a[7] += 4u;

    wr16(m, a2 + 0x5Au, 0x002Cu);                                  /* 0x00F2B2 move.w #$2c,$5a(a2) */
    return Kk_005B76(m, r);                                        /* 0x00F2B8 jmp $5b76.w */
}
