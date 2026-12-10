/* ROM 0x083346: clamp the value returned by Gl_00AFA4 into 0xB4..0xE8 and store it
 * (with a zeroed companion byte) at A4+0xA8 / A4+0xA9. */
#include "gl_auto.h"

/* ROM 0x03A8EA: movem.l $8(a4),D0-D1 ; rts
 * Loads the two longs at A4+0x08 / A4+0x0C into D0/D1 and returns. */
static void sGl_03A8EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x03A8EA movem.l $8(a4),D0 */
    r->d[1] = rd32(m, a4 + 0x0Cu);                 /* 0x03A8EE movem.l $C(a4),D1 */
    r->a[7] += 4u;                                 /* rts pops the pushed PC */
}

int Gl_083346(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a1 = r->a[1];
    int16_t s;

    /* 0x083346 jsr $3A8EA (D0/D1 <- $8(a4),$c(a4); result reloaded below anyway) */
    push_long(m, r, 0x08334Cu);
    sGl_03A8EA(m, r);

    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x08334C move.l $8(a4),d0 */
    r->d[1] = rd32(m, a4 + 0x0Cu);                 /* 0x083350 move.l $c(a4),d1 */
    r->d[0] += 0xFFFFB800u;                        /* 0x083354 addi.l #$FFFFB800,d0 */
    r->d[1] += 0xFFFFE200u;                        /* 0x08335A addi.l #$FFFFE200,d1 */
    r->d[2] = rd32(m, a1 + 0x08u);                 /* 0x083360 move.l $8(a1),d2 */
    r->d[3] = rd32(m, a1 + 0x0Cu);                 /* 0x083364 move.l $c(a1),d3 */

    /* 0x083368 jsr $AFA4 (pops the return address itself) */
    push_long(m, r, 0x08336Eu);
    Gl_00AFA4(m, r);

    wr8(m, a4 + 0xA8u, r->d[0] & 0xFFu);           /* 0x08336E move.b d0,$a8(a4) */
    wr8(m, a4 + 0xA9u, 0u);                        /* 0x083372 sf.b $a9(a4) */

    /* 0x083376 andi.w #$ff,d0 : word op -> only the LOW word is touched,
     * the high 16 bits of D0 keep the callee's value (e.g. 0xFFFF01B6 -> 0xFFFF00B6). */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0x000000FFu);

    /* 0x08337A cmpi.w #$b4,d0 ; 0x08337E bpl.b $83388 (signed word compare) */
    s = (int16_t)(uint16_t)r->d[0];
    if (s >= 0) {                                  /* 0x08337E bpl taken (low word is 0..0xFF) */
        /* 0x083388 cmpi.w #$e8,d0 ; 0x08338C bmi.b $83394 */
        if (s < (int16_t)0x00E8) {
            r->a[7] += 4u;                         /* 0x083394 rts */
            return 0;
        }
        wr8(m, a4 + 0xA8u, 0xE8u);                 /* 0x08338E move.b #$e8,$a8(a4) */
        r->a[7] += 4u;                             /* 0x083394 rts */
        return 0;
    }

    wr8(m, a4 + 0xA8u, 0xB4u);                     /* 0x083380 move.b #$b4,$a8(a4) */
    r->a[7] += 4u;                                 /* 0x083386 rts */
    return 0;
}
