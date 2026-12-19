/* ROM 0x051984: write a sequence of bytes/words to a computed buffer at 0x61CECE,
 * calling a helper subroutine for each element, with a counter-based loop path. */
#include "kk_auto.h"

int Kk_051984(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0, d1, a1;
    uint32_t base_sp;

    /* 0x051984: movem.l d0-d1/a0-a1, -(a7) */
    base_sp = sp - 16u;
    r->a[7] = base_sp;
    wr32(m, base_sp + 0u,  r->d[0]);
    wr32(m, base_sp + 4u,  r->d[1]);
    wr32(m, base_sp + 8u,  r->a[0]);
    wr32(m, base_sp + 12u, r->a[1]);

    /* 0x051988: move.b #$ff, $6313(a5) */
    wr8(m, a5 + 0x6313u, 0xFFu);

    /* 0x05198E: move.w $630c(a5), d0 */
    d0 = (uint32_t)(int32_t)(int16_t)rd16(m, a5 + 0x630Cu);

    /* 0x051992: move.w $630e(a5), d1 */
    d1 = (uint32_t)(int32_t)(int16_t)rd16(m, a5 + 0x630Eu);

    /* 0x051996: lsl.w #$1, d0 */
    d0 = (d0 << 1) & 0xFFFFu;

    /* 0x051998: muls.w #$80, d1 */
    d1 = (uint32_t)(int32_t)(int16_t)((int16_t)d1 * (int16_t)0x0080);

    /* 0x05199C: movea.l #$61cece, a1 */
    a1 = 0x0061CECEu;

    /* 0x0519A2: suba.w d0, a1 */
    a1 = (a1 - d0) & 0xFFFFFFFFu;

    /* 0x0519A4: suba.w d1, a1 */
    a1 = (a1 - d1) & 0xFFFFFFFFu;

    /* 0x0519A6: tst.w $6314(a5) */
    {
        int16_t val = (int16_t)rd16(m, a5 + 0x6314u);

        if (val >= 0) {
            /* 0x0519E8: move.w $6314(a5), d0 */
            d0 = (uint32_t)(int32_t)(int16_t)rd16(m, a5 + 0x6314u);

            /* 0x0519EC: tst.w d0 — loop */
            while ((int16_t)d0 != 0) {
                /* 0x0519F2: move.w #$0, (a1) */
                wr16(m, a1, 0u);

                /* 0x0519F6: jsr $51a14.l */
                push_long(m, r, 0x0519FCu);
                r->a[7] = base_sp;
                Kk_051A14(m, r);
                base_sp = r->a[7];

                /* 0x0519FC: subq.w #$1, d0 */
                d0 = (d0 - 1u) & 0xFFFFFFFFu;

                /* 0x0519FE: adda.w #$fffe, a1 */
                a1 = (a1 + 0xFFFEu) & 0xFFFFFFFFu;

                /* 0x051A02: jmp $519ec.l — loop back to tst.w d0 */
            }

            /* 0x051A08: move.w #$ffff, $6314(a5) */
            wr16(m, a5 + 0x6314u, 0xFFFFu);

            /* 0x051A0E: jmp $519dc.l */
            goto epilogue;
        }
    }

    /* Negative path: 0x0519AE */
    /* 0x0519AE: moveq #$0, d0 */
    d0 = 0u;

    /* 0x0519B0: move.b $6312(a5), d0 */
    d0 = (uint32_t)rd8(m, a5 + 0x6312u);

    /* 0x0519B4: andi.b #$7e, d0 */
    d0 = (d0 & 0x7Eu);

    /* 0x0519B8: bset.b #$7, d0 */
    d0 |= (1u << 7);

    /* 0x0519BC: bset.b #$0, d0 */
    d0 |= (1u << 0);

    /* 0x0519C0: move.b d0, (a1) */
    wr8(m, a1, (uint8_t)d0);

    /* 0x0519C2: move.b (a0)+, $1(a1) */
    {
        uint8_t b = rd8(m, r->a[0]);
        r->a[0] = (r->a[0] + 1u) & 0xFFFFFFFFu;
        wr8(m, a1 + 1u, b);
    }

    /* 0x0519C6: tst.b (a0) */
    {
        uint8_t b = rd8(m, r->a[0]);
        /* 0x0519C8: beq.w $519dc */
        if (b == 0u) {
            goto epilogue;
        }
    }

    /* 0x0519CC: adda.w #$fffe, a1 */
    a1 = (a1 + 0xFFFEu) & 0xFFFFFFFFu;

    /* 0x0519D0: jsr $51a14.l */
    push_long(m, r, 0x0519D6u);
    r->a[7] = base_sp;
    Kk_051A14(m, r);
    base_sp = r->a[7];

    /* 0x0519D6: jmp $519c0.l — loop back */
    goto loop_byte;

epilogue:
    /* 0x0519DC: move.b #$ff, $6313(a5) */
    wr8(m, a5 + 0x6313u, 0xFFu);

    /* 0x0519E2: movem.l (a7)+, d0-d1/a0-a1 */
    r->d[0] = rd32(m, base_sp + 0u);
    r->d[1] = rd32(m, base_sp + 4u);
    r->a[0] = rd32(m, base_sp + 8u);
    r->a[1] = rd32(m, base_sp + 12u);
    r->a[7] = sp + 4u;
    return 0;

loop_byte:
    /* 0x0519C0: move.b d0, (a1) */
    wr8(m, a1, (uint8_t)d0);

    /* 0x0519C2: move.b (a0)+, $1(a1) */
    {
        uint8_t b = rd8(m, r->a[0]);
        r->a[0] = (r->a[0] + 1u) & 0xFFFFFFFFu;
        wr8(m, a1 + 1u, b);
    }

    /* 0x0519C6: tst.b (a0) */
    {
        uint8_t b = rd8(m, r->a[0]);
        /* 0x0519C8: beq.w $519dc */
        if (b == 0u) {
            goto epilogue;
        }
    }

    /* 0x0519CC: adda.w #$fffe, a1 */
    a1 = (a1 + 0xFFFEu) & 0xFFFFFFFFu;

    /* 0x0519D0: jsr $51a14.l */
    push_long(m, r, 0x0519D6u);
    r->a[7] = base_sp;
    Kk_051A14(m, r);
    base_sp = r->a[7];

    /* 0x0519D6: jmp $519c0.l */
    goto loop_byte;
}
