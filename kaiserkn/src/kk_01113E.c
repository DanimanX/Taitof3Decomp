/* ROM 0x01113E: start fighter move 0x49 (table 0x0103E2 entry 46, D6=0), play SFX 0x36, clear
 * velocities, face opponent, and step 0x0066DE until it yields at 0x006906. */
#include "kk_auto.h"

int Kk_01113E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    r->d[6] = 0u;                                       /* 0x01113E moveq #$0, d6 */
    wr16(m, a2 + 0x5Au, 0x0049u);                       /* 0x011140 move.w #$49, $5a(a2) */

    push_long(m, r, 0x00011172u);                       /* 0x011146 bra.b $1116e ; 0x01116E jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;

    push_long(m, r, r->d[0]);                           /* 0x011172 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x0036u);               /* 0x011176 move.w #$36, d0 */
    push_long(m, r, 0x00011180u);                       /* 0x01117A jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                         /* 0x011180 movem.l (a7)+, d0 */
    r->a[7] += 4u;

    wr32(m, a2 + 0x34u, 0u);                            /* 0x011184 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                            /* 0x011188 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                            /* 0x01118C clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                            /* 0x011190 clr.l $40(a2) */
    wr16(m, a2 + 0x5Cu, 0x0001u);                       /* 0x011194 move.w #$1, $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                            /* 0x01119A clr.w $62(a2) */
    wr16(m, a2 + 0x9Au, 0u);                            /* 0x01119E clr.w $9a(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                       /* 0x0111A2 move.w #$b, $10(a2) */

    push_long(m, r, 0x000111ACu);                       /* 0x0111A8 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;

    for (;;) {
        uint32_t sp;

        if (rd16(m, a2 + 0x5Eu) != 0u) {                /* 0x0111AC..0x0111B0 tst.w $5e(a2) ; bne.w $1123a */
            wr8(m, a2 + 2u, (uint8_t)(rd8(m, a2 + 2u) & ~0x08u)); /* 0x01123A bclr.b #$3,$2(a2) */
            wr16(m, a2 + 0x5Cu, 0u);                    /* 0x011240 clr.w $5c(a2) */
            wr16(m, a2 + 0x5Eu, 0u);                    /* 0x011244 clr.w $5e(a2) */
            r->pc = 0x000103D4u;                        /* 0x011248 bra.w $103d4 */
            return 0;
        }

        if ((rd8(m, a2 + 2u) & 0x08u) == 0u &&          /* 0x0111B4..0x0111BA btst.b #$3, $2(a2) ; bne.b $11210 */
            rd8(m, r->a[4] + 6u) != 0u) {               /* 0x0111BC..0x0111C0 tst.b $6(a4) ; beq.b $11210 */
            /* 0x0111C2..0x01120A (not run in this copy, not counted here: validated in another file) */
            uint32_t a0 = rd32(m, a2 + 0x2Cu);
            r->a[0] = a0;
            wr32(m, a0 + 0x2Cu, a2);
            wr8(m, a0 + 1u, 0x80u);
            if (rd16(m, a2 + 0x14u) != 6u) {
                wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) | 0x40u));
            }
            wr16(m, a0 + 4u, rd16(m, a2 + 4u));
            wr16(m, a0 + 0x0Cu, rd16(m, a2 + 0x0Cu));
            wr16(m, a0 + 0x12u, rd16(m, a2 + 0x12u));
            wr16(m, a0 + 0x56u, (uint16_t)r->d[6]);
            wr16(m, a0 + 0x14u, 0x001Au);
            wr16(m, a0 + 0x1Au, 0u);
            push_long(m, r, a0);
            push_word(m, r, 0x001Au);
            push_long(m, r, 0x00011208u);
            if (Kk_000C3E(m, r) < 0) return -1;
            r->a[7] += 6u;
            wr8(m, a2 + 2u, (uint8_t)(rd8(m, a2 + 2u) | 0x08u));
        }

        if (rd16(m, a2 + 0x62u) == 0x0011u) {           /* 0x011210..0x011216 cmpi.w #$11, $62(a2) ; bne.b $1122a */
            /* 0x011218..0x011226 (not run in this copy, not counted here: validated in another file) */
            push_long(m, r, r->d[0]);
            r->d[0] = set_word(r->d[0], 0x0092u);
            push_long(m, r, 0x00011226u);
            if (Kk_007C16(m, r) < 0) return -1;
            r->d[0] = rd32(m, r->a[7]);
            r->a[7] += 4u;
        }

        push_long(m, r, r->d[6]);                       /* 0x01122A movem.l d6, -(a7) */
        sp = r->a[7];
        push_long(m, r, 0x00011232u);                   /* 0x01122E jsr $66de.w */
        if (Kk_0066DE(m, r) < 0) {
            if (r->a[7] != sp - 4u) return -1;
            push_word(m, r, 1u);                        /* 0x006902 move.w #1, -(a7) */
            push_long(m, r, 0x0000690Au);               /* 0x006906 jsr $a86.w */
            r->pc = 0x000A86u;
            return 0;
        }
        r->d[6] = rd32(m, r->a[7]);                     /* 0x011232 movem.l (a7)+, d6 */
        r->a[7] += 4u;                                  /* 0x011236 bra.w $111ac */
    }
}
