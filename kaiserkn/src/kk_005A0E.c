/* ROM 0x005A0E: shared routine (was private in 4 files) */
#include "kk_auto.h"

/* ROM 0x005A0E: set anim 0x09 on fighter A2, advance via Kk_0066D0/Kk_0066DE with counter A2+0xA0, toggling facing bit 8 of A2+0x0C if A2+0xA0 is 0, and exit via jmp ($78(A2)). */
int Kk_005A0E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0w;

    wr16(m, a2 + 0x5Au, 0x0009u);                                  /* 0x005A0E move.w #$9, $5a(a2) */
    push_long(m, r, 0x00005A18u);                                  /* 0x005A14 jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    /* 0x005A18 bra.b $5a24 */
    if (rd16(m, a2 + 0xA0u) == 0u) {                               /* 0x005A24..0x005A28 tst.w $a0(a2) ; bne.b $5a3c */
        d0w = (uint16_t)(rd16(m, a2 + 0x0Cu) ^ 0x0100u);           /* 0x005A2A..0x005A2E move.w $c(a2), d0 ; eori.w #$100, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, a2 + 0x0Cu, d0w);                                  /* 0x005A32 move.w d0, $c(a2) */
        wr16(m, a2 + 0x10u, 0x000Au);                              /* 0x005A36 move.w #$a, $10(a2) */
    }

    wr16(m, a2 + 0x62u, rd16(m, a2 + 0xA0u));                      /* 0x005A3C move.w $a0(a2), $62(a2) */
    push_long(m, r, 0x00005A46u);                                  /* 0x005A42 jsr $66de(pc) */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                          /* yielded: the task resumes at 0x005A46 */

    wr16(m, a2 + 0xA0u, rd16(m, a2 + 0x62u));                      /* 0x005A46 move.w $62(a2), $a0(a2) */
    if (rd16(m, a2 + 0x5Eu) != 0u) {                               /* 0x005A4C..0x005A50 tst.w $5e(a2) ; beq.b $5a6a */
        wr8(m, a2, (uint8_t)(rd8(m, a2) & ~0x08u));                /* 0x005A52 bclr.b #$3, $0(a2) */
        wr16(m, a2 + 0x5Eu, 0u);                                   /* 0x005A58 clr.w $5e(a2) */
        if ((rd8(m, a2) & 0x40u) != 0u) {                          /* 0x005A5C..0x005A62 btst.b #$6, $0(a2) ; beq.b $5a6a */
            wr16(m, a2 + 0x9Au, 0x0032u);                          /* 0x005A64 move.w #$32, $9a(a2) */
        }
    }

    r->a[0] = rd32(m, a2 + 0x78u);                                 /* 0x005A6A movea.l $78(a2), a0 */
    { r->pc = r->a[0]; return 0; }                                                      /* 0x005A6E jmp (a0) (stack untouched) */
}
