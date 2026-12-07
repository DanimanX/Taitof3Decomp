/* ROM 0x0AECF8: arm an object's action fields at A4 ($64/$4E/$54/$60), run the
 * 0x004466 probe that snaps its box to the map, copy the probe key $BE into
 * $4A, then install the script handler from the ROM long table at 0xAED52
 * (index = sign-extended word at A5-0x60CA, scale 4) into $1C. */
#include "ea_auto.h"

/* ROM 0x004466: probe (D0.w = $46(a4), D1.w = $4a(a4)-8) through 0x0BD9F2,
 * latch the returned key at $BE and its record words at $C0-$C6, nudge the
 * long at $4A by +0x18000 / -0x10000 to match the probe, then widen the box
 * with the 0x456E and 0x4590 scans. Saves/restores D0 around the scans. */
static void ea_sub_004466(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int16_t d0w, ref;

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x0046u);    /* 0x004466 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x004Au);    /* 0x00446A */
    /* 0x00446E addi.w #$0,d0: condition codes only, value unchanged */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(r->d[1] - 8u); /* 0x004472 addi.w #-8 */

    push_long(m, r, 0x00447Cu);                                   /* 0x004476 jsr $0BD9F2 */
    Ea_0BD9F2(m, r);

    wr16(m, a4 + 0x00BEu, (uint16_t)r->d[0]);                     /* 0x00447C */
    wr16(m, a4 + 0x00C0u, rd16(m, r->a[0] + 0u));                 /* 0x004480 */
    wr16(m, a4 + 0x00C2u, rd16(m, r->a[0] + 2u));                 /* 0x004484 */
    wr16(m, a4 + 0x00C4u, rd16(m, r->a[0] + 4u));                 /* 0x00448A */
    wr16(m, a4 + 0x00C6u, rd16(m, r->a[0] + 6u));                 /* 0x004490 */

    d0w = (int16_t)r->d[0];
    ref = (int16_t)rd16(m, a4 + 0x004Au);
    if (d0w == ref) {                                             /* 0x004496 beq 0x44B0 */
        /* equal: leave $4A alone */
    } else if (d0w < ref) {                                       /* 0x00449C blt 0x44A8 */
        wr32(m, a4 + 0x004Au, rd32(m, a4 + 0x004Au) - 0x00010000u); /* 0x0044A8 */
    } else {
        wr32(m, a4 + 0x004Au, rd32(m, a4 + 0x004Au) + 0x00018000u); /* 0x00449E */
    }

    push_long(m, r, r->d[0]);                                     /* 0x0044B0 movem.l d0,-(a7) */
    push_long(m, r, 0x0044B8u);                                   /* 0x0044B4 bsr.w $456E */
    Ea_00456E(m, r);
    if ((int16_t)r->d[0] > (int16_t)rd16(m, a4 + 0x00C0u))        /* 0x0044B8 cmp/ble */
        wr16(m, a4 + 0x00C0u, (uint16_t)r->d[0]);                 /* 0x0044BE */

    push_long(m, r, 0x0044C6u);                                   /* 0x0044C2 bsr.w $4590 */
    Ea_004590(m, r);
    if ((int16_t)r->d[0] < (int16_t)rd16(m, a4 + 0x00C2u))        /* 0x0044C6 cmp/bge */
        wr16(m, a4 + 0x00C2u, (uint16_t)r->d[0]);                 /* 0x0044CC */

    r->d[0] = rd32(m, r->a[7]);                                   /* 0x0044D0 movem.l (a7)+,d0 */
    r->a[7] += 4u;
}

/* ROM 0x0AEEB2: if $4(a4) points at an object whose byte $10 has bit 5 clear,
 * clear that word; then arm $56(a4) = 1. */
static void ea_sub_0AEEB2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = rd32(m, a4 + 0x0004u);                              /* 0x0AEEB2 */
    if (r->d[0] == 0u)                                            /* 0x0AEEB6 beq 0x0AEECC */
        return;
    r->a[0] = r->d[0];                                            /* 0x0AEEB8 movea.l d0,a0 */
    if ((rd8(m, r->a[0] + 0x0010u) & 0x20u) == 0u)                /* 0x0AEEBA btst.b #5,$10(a0) */
        wr16(m, r->a[0] + 0x0010u, 0u);                           /* 0x0AEEC2 clr.w $10(a0) */
    wr16(m, a4 + 0x0056u, 1u);                                    /* 0x0AEEC6 */
}

static int ea_0aecf8_body(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0;
    int32_t idx;

    wr16(m, a4 + 0x0064u, 1u);                                    /* 0x0AECF8 */
    wr16(m, a4 + 0x004Eu, 4u);                                    /* 0x0AECFE */
    wr16(m, a4 + 0x0054u, 2u);                                    /* 0x0AED04 */
    wr16(m, a4 + 0x0060u, 1u);                                    /* 0x0AED0A */

    push_long(m, r, 0x0AED14u);                                   /* 0x0AED10 jsr $4466.w */
    ea_sub_004466(m, r);

    wr16(m, a4 + 0x004Au, rd16(m, a4 + 0x00BEu));                 /* 0x0AED14 move.w $be(a4),$4a(a4) */

    if ((rd16(m, a4 + 0x005Eu) & 0x0010u) != 0u) {                /* 0x0AED1A bftst $5e(a4){11:1} */
        push_long(m, r, 0x0AED26u);                               /* 0x0AED22 bsr.w $0AEEB2 */
        ea_sub_0AEEB2(m, r);
        wr16(m, a4 + 0x004Eu, 2u);                                /* 0x0AED26 */
        d0 = 0x000AF662u;                                         /* 0x0AED2C */
    } else {
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 - 0x60CAu); /* 0x0AED34 move.w -$60ca(a5),d0 */
        idx = (int32_t)(int16_t)(uint16_t)r->d[0];
        d0 = rd32(m, 0x0AED52u + (uint32_t)idx * 4u);             /* 0x0AED38 move.l (0x18,PC,D0.w*4),d0 */
    }

    r->d[0] = d0;                                                 /* 0x0AED40 move.l d0,$1c(a4) */
    wr32(m, a4 + 0x001Cu, d0);
    r->a[0] = a4 + 0x0034u;                                       /* 0x0AED44 lea $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                               /* 0x0AED48 move.l a0,$20(a4) */
    wr16(m, a4 + 0x0044u, 0u);                                    /* 0x0AED4C clr.w $44(a4) */
    r->a[7] += 4u;                                                /* 0x0AED50 rts */
    return 0;
}

/* 0x0AECF8 leaves through an rts on a balanced stack: A7 at exit is the entry A7
 * plus the return address the rts pops, whatever its inner calls did to it. */
int Ea_0AECF8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    int rc = ea_0aecf8_body(m, r);

    if (rc == 0)
        r->a[7] = sp + 4u;
    return rc;
}
