/* ROM 0x000E46: clear playfield/text planes via 0x00593C, print "EEPROM ERROR" (0x313DB) at 0x61C79C via Pb_005688, clear watchdog 0x4A0000, and halt at 0x000E6C. */
#include "pb_auto.h"

/* ROM 0x00593C: clear all playfield and text planes (Pb_00580C, Pb_00585C, Pb_005886, Pb_0058B0, Pb_0058DA). */
static int sub_00593C(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x00005940u);                   /* 0x00593C jsr $580c.w */
    if ((rc = Pb_00580C(m, r)) < 0) return rc;
    push_long(m, r, 0x00005944u);                   /* 0x005940 jsr $585c.w */
    if ((rc = Pb_00585C(m, r)) < 0) return rc;
    push_long(m, r, 0x00005948u);                   /* 0x005944 jsr $5886.w */
    if ((rc = Pb_005886(m, r)) < 0) return rc;
    push_long(m, r, 0x0000594Cu);                   /* 0x005948 jsr $58b0.w */
    if ((rc = Pb_0058B0(m, r)) < 0) return rc;
    push_long(m, r, 0x00005950u);                   /* 0x00594C jsr $58da.w */
    if ((rc = Pb_0058DA(m, r)) < 0) return rc;

    r->a[7] += 4u;                                  /* 0x005950 rts */
    return 0;
}

int Pb_000E46(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x00000E4Cu);                   /* 0x000E46 jsr $593c.l */
    if ((rc = sub_00593C(m, r)) < 0) return rc;

    push_word(m, r, 0x0008u);                       /* 0x000E4C move.w #$8, -(a7) */
    push_long(m, r, 0x0061C79Cu);                   /* 0x000E50 pea.l $61c79c.l */
    push_long(m, r, 0x000313DBu);                   /* 0x000E56 pea.l $313db.l */
    push_long(m, r, 0x00000E62u);                   /* 0x000E5C jsr $5688.l */
    if ((rc = Pb_005688(m, r)) < 0) return rc;
    r->a[7] += 10u;                                 /* 0x000E62 lea.l $a(a7), a7 */

    wr8(m, 0x004A0000u, 0u);                        /* 0x000E66 clr.b $4a0000.l */
    /* 0x000E6C bra.b $e66: capture stops at 0x000E6C halt loop, SP stays at entry_SP. */
    return 0;
}
