/* ROM 0x089BB4: service/test menu task body (clear screen, set palette, initialize menu state and run menu loop, restore palette/regs). */
#include "pb_auto.h"

static void trap5_frame(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint16_t sr = (uint16_t)r->sr;

    push_word(m, r, 0x0094u);
    push_long(m, r, ret_pc);
    push_word(m, r, sr);
    r->sr = (uint16_t)((sr & 0x3FFFu) | 0x2000u);
    r->pc = 0x00001108u;
}

/* partial 0x00593C (not counted): clear all playfield and text planes (Pb_00580C..Pb_0058DA). */
static int sub_00593C(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x00005940u);
    if ((rc = Pb_00580C(m, r)) < 0) return rc;
    push_long(m, r, 0x00005944u);
    if ((rc = Pb_00585C(m, r)) < 0) return rc;
    push_long(m, r, 0x00005948u);
    if ((rc = Pb_005886(m, r)) < 0) return rc;
    push_long(m, r, 0x0000594Cu);
    if ((rc = Pb_0058B0(m, r)) < 0) return rc;
    push_long(m, r, 0x00005950u);
    if ((rc = Pb_0058DA(m, r)) < 0) return rc;
    r->a[7] += 4u;
    return 0;
}

/* partial 0x005E8E (not counted): initialize character RAM blocks 0x61E0C0 and 0x61E180. */
static void sub_005E8E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x00005ED6u;
    uint32_t a1 = 0x0061E0C0u;
    uint16_t d0 = 0x002Fu;
    uint32_t d1;
    int i;

    do {
        wr32(m, a1, rd32(m, a0));
        a0 += 4u;
        a1 += 4u;
        d0 = (uint16_t)(d0 - 1u);
    } while (d0 != 0xFFFFu);

    a0 = 0x00005ED6u;
    a1 = 0x0061E180u;
    d0 = 0x000Eu;
    d1 = 0x11111111u;
    do {
        for (i = 0; i < 8; i++) {
            wr32(m, a1, d1);
            a1 += 4u;
        }
        d1 += 0x11111111u;
        d0 = (uint16_t)(d0 - 1u);
    } while (d0 != 0xFFFFu);

    r->a[0] = a0;
    r->a[1] = a1;
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = d1;
    r->a[7] += 4u;
}

/* partial 0x089C84 (not counted): initialize menu state, VRAM/charset, and clear work timer. */
static int sub_089C84(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    int rc;

    /* init primary cursor state (089C9E) */
    push_long(m, r, 0x00089C88u);
    a0 = a5 - 0x0440u;
    wr16(m, a0, 1u); a0 += 2u;
    wr16(m, a0, 1u); a0 += 2u;
    wr32(m, a5 - 0x0438u, 0x00407BC0u);
    wr16(m, a5 - 0x0434u, 0u);
    r->a[0] = a0;
    r->a[7] += 4u;

    /* init secondary cursor state (089CB8) */
    push_long(m, r, 0x00089C8Cu);
    a0 = a5 - 0x0432u;
    wr16(m, a0, 1u); a0 += 2u;
    wr16(m, a0, 0x0011u); a0 += 2u;
    wr32(m, a5 - 0x0422u, 0x00407BCEu);
    wr16(m, a5 - 0x041Eu, 0u);
    r->a[0] = a0;
    r->a[7] += 4u;

    push_long(m, r, 0x00089C92u);
    if ((rc = Pb_00A1C6(m, r)) < 0) return rc;

    push_long(m, r, 0x00089C98u);
    sub_005E8E(m, r);

    wr32(m, a5 - 0x0410u, 0u);
    r->a[7] += 4u;
    return 0;
}

/* partial 0x089C2C (not counted): draw main menu border and yield at 0x089C48 trap #$5. */
static int sub_089C2C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = rd32(m, a5 - 0x0438u);
    int rc;

    r->a[0] = a0;
    push_long(m, r, a0);
    push_word(m, r, 6u);
    push_word(m, r, 5u);
    push_word(m, r, 0x0012u);
    push_long(m, r, 0x00089C44u);
    if ((rc = Pb_005F96(m, r)) < 0) return rc;
    r->a[7] += 10u;
    /* Pb_005F96 ends with move.w d4, (a0, d1.w) at 0x006040 with bit 15 set, leaving CCR = N (0x08). */
    r->sr = (uint16_t)((r->sr & ~0x001Fu) | 0x0008u);

    trap5_frame(m, r, 0x00089C4Au);
    return 0;
}

static int queue_palette_089BB4(const f3mem_t *m, f3regs_t *r, uint32_t pal_ptr, uint32_t ret_pc)
{
    int rc;

    push_word(m, r, 1u);
    push_word(m, r, 0u);
    push_long(m, r, pal_ptr);
    push_long(m, r, ret_pc);
    if ((rc = Pb_002E0E(m, r)) < 0) return rc;
    r->a[7] += 8u;
    return 0;
}

int Pb_089BB4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    switch (r->pc) {
    case 0x00089BB4u: goto L_089BB4;
    case 0x00089BC2u: goto L_089BC2;
    case 0x00089BEEu: goto L_089BEE;
    case 0x00089C08u: goto L_089C08;
    case 0x00089C16u: goto L_089C16;
    default: return -1;
    }

L_089BB4:
    push_long(m, r, 0x00089BBAu);                   /* 0x089BB4 jsr $294c.l */
    if ((rc = Pb_00294C(m, r)) < 0) return rc;
    push_long(m, r, 0x00089BC0u);                   /* 0x089BBA jsr $593c.l */
    if ((rc = sub_00593C(m, r)) < 0) return rc;
    r->pc = 0x00089BC0u;                            /* 0x089BC0 trap #$5 */
    return 0;

L_089BC2:
    wr16(m, a5 - 0x03FEu, rd16(m, a5 - 0x0670u));   /* 0x089BC2 move.w -$670(a5), -$3fe(a5) */
    wr16(m, a5 - 0x03FCu, rd16(m, a5 - 0x0668u));   /* 0x089BC8 move.w -$668(a5), -$3fc(a5) */
    if ((rc = queue_palette_089BB4(m, r, 0x00089C24u, 0x00089BE2u)) < 0) { /* 0x089BCE..0x089BE2 */
        return rc;
    }
    push_long(m, r, 0x00089BEAu);                   /* 0x089BE6 bsr.w $89c84 */
    if ((rc = sub_089C84(m, r)) < 0) return rc;
    push_long(m, r, 0x00089BEEu);                   /* 0x089BEA bsr.w $89c2c */
    return sub_089C2C(m, r);

L_089BEE:
    if ((rc = queue_palette_089BB4(m, r, 0x00089C28u, 0x00089C02u)) < 0) { /* 0x089BEE..0x089C02 */
        return rc;
    }
    r->pc = 0x00089C06u;                            /* 0x089C06 trap #$5 */
    return 0;

L_089C08:
    push_long(m, r, 0x00089C0Eu);                   /* 0x089C08 jsr $294c.l */
    if ((rc = Pb_00294C(m, r)) < 0) return rc;
    push_long(m, r, 0x00089C14u);                   /* 0x089C0E jsr $593c.l */
    if ((rc = sub_00593C(m, r)) < 0) return rc;
    r->pc = 0x00089C14u;                            /* 0x089C14 trap #$5 */
    return 0;

L_089C16:
    wr16(m, a5 - 0x0670u, rd16(m, a5 - 0x03FEu));   /* 0x089C16 move.w -$3fe(a5), -$670(a5) */
    wr16(m, a5 - 0x0668u, rd16(m, a5 - 0x03FCu));   /* 0x089C1C move.w -$3fc(a5), -$668(a5) */
    r->pc = 0x00089C22u;                            /* 0x089C22 rts */
    return 0;
}
