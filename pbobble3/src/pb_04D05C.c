/* ROM 0x04D05C: format status string via Pb_005AB0 for non-zero D5 (indexed by D4/D6) or zero D5 (fixed 4-part sequence). */
#include "pb_auto.h"

static void set_x(f3regs_t *r, int x)
{
    if (x) {
        r->sr |= 0x0010u;
    } else {
        r->sr &= ~0x0010u;
    }
}

static int call_5ab0(const f3mem_t *m, f3regs_t *r, uint32_t ptr, uint32_t ret_pc)
{
    int rc;

    push_word(m, r, 0x0000u);                       /* clr.w -(a7) */
    push_long(m, r, r->a[0]);                       /* move.l a0, -(a7) */
    push_long(m, r, ptr);                           /* move.l ptr, -(a7) */
    push_long(m, r, ret_pc);                        /* jsr $5ab0.l */
    rc = Pb_005AB0(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 10u;                                 /* lea.l $a(a7), a7 */
    {
        uint32_t sum = (uint32_t)(uint16_t)r->d[3] + (uint32_t)(uint16_t)r->d[0];
        r->d[3] = set_word(r->d[3], (uint16_t)sum); /* add.w d0, d3 */
        set_x(r, sum > 0xFFFFu);
    }
    return 0;
}

int Pb_04D05C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t entry_pc = r->pc;
    uint16_t d4w = (uint16_t)r->d[5];
    int rc;

    /* Mid-routine entries for D5 == 0 segment captures (split across Pb_005AB0 calls because D0.w == 0xFFFF after the first call runs 65536-iteration loops on later calls). */
    switch (entry_pc) {
    case 0x04D0B4u:
        goto L_04D0B4;
    case 0x04D0CAu:
        goto L_04D0CA;
    default:
        break;
    }

    r->d[4] = set_word(r->d[4], d4w);               /* 0x04D05C move.w d5, d4 */
    if (d4w == 0u) {                                /* 0x04D05E beq.w $4d09a */
        wr8(m, r->a[5] - 0x04E8u, 0xFFu);           /* 0x04D09A st.b -$4e8(a5) */
        rc = call_5ab0(m, r, 0x0012EA9Du, 0x0004D0AEu); /* 0x04D09E..0x04D0B2 */
        if (rc < 0) {
            return rc;
        }
        if (entry_pc == 0x04D05Cu) {
            r->pc = 0x04D0B4u;
            return 0;
        }
L_04D0B4:
        rc = call_5ab0(m, r, 0x0012EAA3u, 0x0004D0C4u); /* 0x04D0B4..0x04D0C8 */
        if (rc < 0) {
            return rc;
        }
        if (entry_pc == 0x04D0B4u) {
            r->pc = 0x04D0CAu;
            return 0;
        }
L_04D0CA:
        rc = call_5ab0(m, r, 0x0012EAAAu, 0x0004D0DAu); /* 0x04D0CA..0x04D0DE */
        if (rc < 0) {
            return rc;
        }
        if (entry_pc == 0x04D0CAu) {
            r->pc = 0x04D0E0u;
            return 0;
        }
    } else {
        uint16_t d6w = (uint16_t)r->d[6];
        uint32_t tbl;
        uint32_t ptr;

        if ((int16_t)d4w < 0) {                     /* 0x04D062 bpl.w $4d068 */
            d4w = d6w;                              /* 0x04D066 move.w d6, d4 */
            r->d[4] = set_word(r->d[4], d4w);
        }
        tbl = 0x0012236Au;                          /* 0x04D068 lea.l $12236a.l, a2 */
        if (d4w == d6w) {                           /* 0x04D06E..0x04D070 cmp.w d4, d6 ; bne.w $4d07a */
            tbl = 0x0012238Eu;                      /* 0x04D074 lea.l $12238e.l, a2 */
        }
        r->a[2] = tbl;

        set_x(r, d4w < 1u);
        d4w = (uint16_t)(d4w - 1u);                 /* 0x04D07A subq.w #$1, d4 */
        r->d[4] = set_word(r->d[4], d4w);

        ptr = rd32(m, tbl + (uint32_t)((int32_t)(int16_t)d4w * 4)); /* 0x04D080 (a2, d4.w * 4) */
        rc = call_5ab0(m, r, ptr, 0x0004D08Au);     /* 0x04D07C..0x04D08E */
        if (rc < 0) {
            return rc;
        }

        wr8(m, r->a[0], 0x20u);                     /* 0x04D090 move.b #$20, (a0)+ */
        r->a[0] += 1u;
        {
            uint32_t sum = (uint32_t)(uint16_t)r->d[3] + 1u;
            r->d[3] = set_word(r->d[3], (uint16_t)sum); /* 0x04D094 addq.w #$1, d3 */
            set_x(r, sum > 0xFFFFu);
        }
        goto L_04D0E0;                              /* 0x04D096 bra.w $4d0e0 */
    }

L_04D0E0:
    /* 0x04D0E0..0x04D0F4 */
    rc = call_5ab0(m, r, 0x0012EAB2u, 0x0004D0F0u);
    if (rc < 0) {
        return rc;
    }

    r->a[7] += 4u;                                  /* 0x04D0F6 rts */
    return 0;
}
