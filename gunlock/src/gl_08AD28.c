/* ROM 0x08AD28: compute angle from A4 to target A4+0x76 via Gl_00AFA4, store in A4+0x6C, and return turn direction vs A4+0x60 via sGl_00A6AE. */
#include "gl_auto.h"

/* ROM 0x00A6AE: compare byte angles D0.b and D1.b, returning D0=0 (equal), D0.w=-1 (positive diff), or D0=1 (negative diff). */
static int sGl_00A6AE(const f3mem_t *m, f3regs_t *r)
{
    uint8_t diff = (uint8_t)((uint8_t)r->d[0] - (uint8_t)r->d[1]); /* 0x00A6AE sub.b d1, d0 */
    (void)m;

    if (diff == 0u) {                           /* 0x00A6B0 bne.b $a6b6 */
        r->d[0] = 0u;                           /* 0x00A6B2 moveq #0, d0 */
    } else if ((diff & 0x80u) != 0u) {          /* 0x00A6B6 bmi.b $a6be */
        r->d[0] = 1u;                           /* 0x00A6BE moveq #1, d0 */
    } else {
        r->d[0] = set_word(r->d[0], 0xFFFFu);   /* 0x00A6B8 move.w #$ffff, d0 */
    }

    r->a[7] += 4u;                              /* 0x00A6BC/0x00A6C0 rts */
    return 0;
}

int Gl_08AD28(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a1 = rd32(m, a4 + 0x76u);          /* 0x08AD28 movea.l $76(a4), a1 */
    uint8_t ang;

    r->a[1] = a1;
    r->d[0] = rd32(m, a4 + 0x08u);              /* 0x08AD2C move.l $8(a4), d0 */
    r->d[1] = rd32(m, a4 + 0x0Cu);              /* 0x08AD30 move.l $c(a4), d1 */
    r->d[2] = rd32(m, a1 + 0x08u);              /* 0x08AD34 move.l $8(a1), d2 */
    r->d[3] = rd32(m, a1 + 0x0Cu);              /* 0x08AD38 move.l $c(a1), d3 */

    push_long(m, r, 0x0008AD42u);               /* 0x08AD3C jsr $afa4.l */
    Gl_00AFA4(m, r);

    ang = (uint8_t)r->d[0];
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | ang;    /* 0x08AD42 move.b d0, d1 */
    wr8(m, a4 + 0x6Cu, ang);                    /* 0x08AD44 move.b d0, $6c(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x60u); /* 0x08AD48 move.b $60(a4), d0 */

    push_long(m, r, 0x0008AD52u);               /* 0x08AD4C jsr $a6ae.l */
    sGl_00A6AE(m, r);

    r->a[7] += 4u;                              /* 0x08AD52 rts */
    return 0;
}
