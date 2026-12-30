/* ROM 0x005DC2: dispatch test-menu input result (flags N/Z, callback D0) to exit scroll (0x005E12), yield (0x005D84), or call (D0) and clear screen via Pb_005E24. */
#include "pb_auto.h"

/* partial 0x005E12: initialize scroll countdown D0=0xD and add 0x10 to A5-0x62C before yielding at 0x005E1C trap #$5. */
static int sub_005E12(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->d[0] = set_word(r->d[0], 0x000Du);           /* 0x005E12 move.w #$d, d0 */
    wr16(m, a5 - 0x062Cu, (uint16_t)(rd16(m, a5 - 0x062Cu) + 0x0010u)); /* 0x005E16 addi.w #$10, -$62c(a5) */
    /* 0x005E1C trap #$5: capture stops at 0x005E1C (remaining loop 0x005E1E..0x005E22 not reached). */
    return 0;
}

int Pb_005DC2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t sr = r->sr;

    if ((sr & 0x0008u) != 0u) {                     /* 0x005DC2 bmi.w $5dda */
        push_long(m, r, 0x00005DDEu);               /* 0x005DDA bsr.w $5e12 */
        return sub_005E12(m, r);
    }

    if ((sr & 0x0004u) != 0u) {                     /* 0x005DC6 beq.b $5d84 */
        /* Capture stops at 0x005D84 (trap #$5), SP stays at entry_SP. */
        return 0;
    }

    {
        uint32_t ptr = rd32(m, a5 - 0x0562u);       /* 0x005DC8 addq.l #$4, -$562(a5) */
        uint32_t target = r->d[0];
        int rc;

        wr32(m, a5 - 0x0562u, ptr + 4u);
        r->a[0] = target;                           /* 0x005DCC movea.l d0, a0 */

        push_long(m, r, 0x00005DD0u);               /* 0x005DCE jsr (a0) */
        if (target == 0x00000E6Eu) {                /* 0x000E6E rts */
            r->a[7] += 4u;
        } else {
            return -1;
        }

        ptr = rd32(m, a5 - 0x0562u);                /* 0x005DD0 subq.l #$4, -$562(a5) */
        wr32(m, a5 - 0x0562u, ptr - 4u);

        push_long(m, r, 0x00005DD8u);               /* 0x005DD4 bsr.w $5e24 */
        if ((rc = Pb_005E24(m, r)) < 0) return rc;

        /* 0x005DD8 bra.b $5d84: capture stops at 0x005D84 (trap #$5), SP stays at entry_SP. */
        return 0;
    }
}
