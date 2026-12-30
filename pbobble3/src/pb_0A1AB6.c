/* ROM 0x0A1AB6: dispatch main state handler from 0x41F772 via jump table at 0x0A1AD0 (or 0x0A0CAE when 0xFF). */
#include "pb_auto.h"

/* ROM 0x0A2D5E: clear bit 0 of state flag A5-0x046A and return. */
static int sub_0A2D5E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr8(m, a5 - 0x046Au, (uint8_t)(rd8(m, a5 - 0x046Au) & 0xFEu)); /* 0x0A2D5E bclr.b #$0, -$46a(a5) */
    r->a[7] += 4u;                                  /* 0x0A2D64 rts */
    return 0;
}

/* ROM 0x0A6B68: no-op state handler (bare rts). */
static int sub_0A6B68(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                                  /* 0x0A6B68 rts */
    return 0;
}

int Pb_0A1AB6(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = rd16(m, 0x0041F772u);            /* 0x0A1AB6 move.w $41f772.l, d0 */
    uint32_t a1;

    r->d[0] = set_word(r->d[0], d0w);
    if (d0w == 0x00FFu) {                           /* 0x0A1ABC..0x0A1AC0 cmpi.w #$ff, d0 ; beq.w $a0cae */
        wr16(m, 0x0041F772u, (uint16_t)(d0w + 1u)); /* 0x0A0CAE addi.w #$1, $41f772.l */
        r->a[7] += 4u;                              /* 0x0A0CB6 rts */
        return 0;
    }

    a1 = rd32(m, 0x000A1AD0u + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x0A1AC4 movea.l $a1ad0(pc, d0.w * 4), a1 */
    r->a[1] = a1;                                   /* 0x0A1ACC jmp (a1) */

    switch (a1) {
    case 0x000A0CAEu:
        wr16(m, 0x0041F772u, (uint16_t)(rd16(m, 0x0041F772u) + 1u)); /* 0x0A0CAE addi.w #$1, $41f772.l */
        r->a[7] += 4u;                              /* 0x0A0CB6 rts */
        return 0;
    case 0x000A2D5Eu:
        return sub_0A2D5E(m, r);                    /* tail jump to 0x0A2D5E */
    case 0x000A6B68u:
        return sub_0A6B68(m, r);                    /* tail jump to 0x0A6B68 */
    default:
        /* Remaining jump-table targets (0..39) call untranslated sub-routines (no capture reaches them yet, not counted). */
        return -1;
    }
}
