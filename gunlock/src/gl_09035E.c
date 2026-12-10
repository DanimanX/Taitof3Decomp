#include "gl_auto.h"

/* ROM 0x09035E: Allocate effects for the enabled left and right boss attachments. */
int Gl_09035E(const f3mem_t *m, f3regs_t *r)
{
    /* 0x09035E move.w d0, -(a7) */
    push_word(m, r, r->d[0]);
    /* 0x090360 btst.b #$0, $23f(a4) */
    /* 0x090366 beq.b $903aa */
    if ((uint8_t)((rd8(m, r->a[4] + 0x23Fu) & (1u << 0u))) == 0)
        goto loc_0903AA;
    /* 0x090368 move.l $8(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 8u);
    /* 0x09036C move.l $c(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xCu);
    /* 0x090370 clr.l d2 */
    r->d[2] = 0u;
    /* 0x090372 add.l $78(a4), d0 */
    r->d[0] = r->d[0] + rd32(m, r->a[4] + 0x78u);
    /* 0x090376 add.l $7c(a4), d1 */
    r->d[1] = r->d[1] + rd32(m, r->a[4] + 0x7Cu);
    /* 0x09037A addi.l #$d00, d0 */
    r->d[0] = r->d[0] + 0xD00u;
    /* 0x090380 addi.l #$ffffe900, d1 */
    r->d[1] = r->d[1] + 0xFFFFE900u;
    /* 0x090386 move.w #$6a, d3 */
    r->d[3] = set_word(r->d[3], 0x6Au);
    /* 0x09038A move.l #$800000, d4 */
    r->d[4] = 0x800000u;
    /* 0x090390 tst.w (a7) */
    /* 0x090392 beq.b $9039a */
    if ((uint16_t)(rd16(m, r->a[7])) == 0)
        goto loc_09039A;
    /* 0x090394 move.l #$200100, d4 */
    r->d[4] = 0x200100u;
loc_09039A:
    /* 0x09039A jsr $3a4a4.l */
    push_long(m, r, 0x903A0u);
    if (Gl_03A4A4(m, r) < 0)
        return -1;
    /* 0x0903A0 beq.b $903aa */
    if ((uint32_t)(r->a[1]) == 0)
        goto loc_0903AA;
    /* 0x0903A2 move.l a1, $13c(a4) */
    wr32(m, r->a[4] + 0x13Cu, r->a[1]);
    /* 0x0903A6 move.l a4, $60(a1) */
    wr32(m, r->a[1] + 0x60u, r->a[4]);
loc_0903AA:
    /* 0x0903AA btst.b #$1, $23f(a4) */
    /* 0x0903B0 beq.b $903f4 */
    if ((uint8_t)((rd8(m, r->a[4] + 0x23Fu) & (1u << 1u))) == 0)
        goto loc_0903F4;
    /* 0x0903B2 move.l $8(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 8u);
    /* 0x0903B6 move.l $c(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xCu);
    /* 0x0903BA clr.l d2 */
    r->d[2] = 0u;
    /* 0x0903BC sub.l $78(a4), d0 */
    r->d[0] = r->d[0] - rd32(m, r->a[4] + 0x78u);
    /* 0x0903C0 add.l $7c(a4), d1 */
    r->d[1] = r->d[1] + rd32(m, r->a[4] + 0x7Cu);
    /* 0x0903C4 subi.l #$d00, d0 */
    r->d[0] = r->d[0] - 0xD00u;
    /* 0x0903CA addi.l #$ffffe900, d1 */
    r->d[1] = r->d[1] + 0xFFFFE900u;
    /* 0x0903D0 move.w #$6a, d3 */
    r->d[3] = set_word(r->d[3], 0x6Au);
    /* 0x0903D4 move.l #$600000, d4 */
    r->d[4] = 0x600000u;
    /* 0x0903DA tst.w (a7) */
    /* 0x0903DC beq.b $903e4 */
    if ((uint16_t)(rd16(m, r->a[7])) == 0)
        goto loc_0903E4;
    /* 0x0903DE move.l #$100, d4 */
    r->d[4] = 0x100u;
loc_0903E4:
    /* 0x0903E4 jsr $3a4a4.l */
    push_long(m, r, 0x903EAu);
    if (Gl_03A4A4(m, r) < 0)
        return -1;
    /* 0x0903EA beq.b $903f4 */
    if ((uint32_t)(r->a[1]) == 0)
        goto loc_0903F4;
    /* 0x0903EC move.l a1, $140(a4) */
    wr32(m, r->a[4] + 0x140u, r->a[1]);
    /* 0x0903F0 move.l a4, $60(a1) */
    wr32(m, r->a[1] + 0x60u, r->a[4]);
loc_0903F4:
    /* 0x0903F4 move.w (a7)+, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));
    r->a[7] += 2u;
    /* 0x0903F6 rts */
    r->a[7] += 4u;
    return 0;
}
