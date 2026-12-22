/* ROM 0x00EF1A: initialize an object block at A2 — set type/flags, call sub-init
 * routines, and if field $5E is non-zero clear bit 7 of the first byte and
 * return; otherwise set bits in $67 and call a finalization routine. */
#include "kk_auto.h"

int Kk_00EF1A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a2 = r->a[2];

    if (r->pc == 0x00690Au)
        goto resume_animation;
    if (r->pc == 0x00EF58u)
        goto loop_back;

    /* 0x00EF1A  ori.l #$426A00A2,-(A0) */
    a0 -= 4;
    wr32(m, a0, rd32(m, a0) | 0x426A00A2u);
    r->a[0] = a0;

    /* 0x00EF20  clr.w $A4(A2) */
    wr16(m, a2 + 0x00A4u, 0u);

    /* 0x00EF24  move.w #$47,$5A(A2) */
    wr16(m, a2 + 0x005Au, 0x0047u);

    /* 0x00EF2A  jsr $66D0.W */
    push_long(m, r, 0x00EF2Eu);
    Kk_0066D0(m, r);

    /* 0x00EF2E  clr.w $62(A2) */
    wr16(m, a2 + 0x0062u, 0u);

    /* 0x00EF32  move.w #$A,$10(A2) */
    wr16(m, a2 + 0x0010u, 0x000Au);

    /* 0x00EF38  jsr $76F0.W */
    push_long(m, r, 0x00EF3Cu);
    Kk_0076F0(m, r);

check_done:
    /* 0x00EF3C  tst.w $5E(A2) */
    {
        uint16_t v5e = rd16(m, a2 + 0x005Eu);

        if (v5e != 0) {
            /* 0x00EF42  bclr.b #7,(A2) — clear bit 7 of byte at A2 */
            uint32_t b = rd8(m, a2);
            wr8(m, a2, (uint8_t)(b & 0x7Fu));

            /* 0x00EF48  clr.w $5E(A2) */
            wr16(m, a2 + 0x005Eu, 0u);

            /* 0x00EF4C  rts */
            r->pc = rd32(m, r->a[7]);
            r->a[7] += 4u;
            return 0;
        }
    }

    /* 0x00EF4E  ori.b #$F,$67(A2) */
    {
        uint32_t b = rd8(m, a2 + 0x0067u);
        wr8(m, a2 + 0x0067u, (uint8_t)(b | 0x0Fu));
    }

    /* 0x00EF54  jsr $66DE.W */
    push_long(m, r, 0x0000EF58u);
    r->pc = 0x0066DEu;
resume_animation:
    if (Kk_0066DE(m, r) < 0)
        return -1;
    if (r->pc != 0x00EF58u)
        return 0;
loop_back:
    goto check_done;                                /* 0x00EF58 bra.s $ef3c */
}
