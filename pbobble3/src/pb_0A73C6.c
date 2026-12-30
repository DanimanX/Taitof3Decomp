/* ROM 0x0A73C6: queue palette 0x083B34 (slot 0x24, len 0x40) via Pb_002E0E, tile block 0x026F3E across 6x5 grid in layer 2 via 0x08A73E, and clear layers/counters via 0x0A7534. */
#include "pb_auto.h"

/* ROM 0x08A80C: tile (D3+1)x(D4+1) copies of block A0 into 0x612000 at (col=D1, row=D2) stepping by D6.lo/D6.hi using Pb_0053A0. */
static int sub_08A80C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = set_word(r->d[0], (uint16_t)r->d[1]); /* 0x08A80C move.w d1, d0 */
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t d3 = r->d[3];
    uint32_t d4 = r->d[4];
    uint16_t d5w = (uint16_t)r->d[5];
    uint32_t d6 = r->d[6];

    d0 = (d0 << 16) | (d0 >> 16);                   /* 0x08A80E swap d0 */
    d0 = set_word(d0, (uint16_t)d3);                /* 0x08A810 move.w d3, d0 */
    d0 = (d0 << 16) | (d0 >> 16);                   /* 0x08A812 swap d0 */

    for (;;) {
        d1 = set_word(d1, (uint16_t)d0);            /* 0x08A814 move.w d0, d1 */
        d0 = (d0 << 16) | (d0 >> 16);               /* 0x08A816 swap d0 */
        d3 = set_word(d3, (uint16_t)d0);            /* 0x08A818 move.w d0, d3 */
        d0 = (d0 << 16) | (d0 >> 16);               /* 0x08A81A swap d0 */

        for (;;) {
            uint16_t col_off, row_off;
            uint32_t addr;

            r->a[7] -= 8u;                          /* 0x08A81C movem.l d1-d2, -(a7) */
            wr32(m, r->a[7] + 0u, d1);
            wr32(m, r->a[7] + 4u, d2);

            push_word(m, r, 0u);                    /* 0x08A820 clr.w -(a7) */
            push_word(m, r, 0u);                    /* 0x08A822 clr.w -(a7) */
            push_word(m, r, 0u);                    /* 0x08A824 clr.w -(a7) */
            push_word(m, r, d5w);                   /* 0x08A826 move.w d5, -(a7) */

            col_off = (uint16_t)((int16_t)d1 << 2); /* 0x08A828 asl.w #$2, d1 */
            row_off = (uint16_t)((int16_t)d2 << 7); /* 0x08A82A asl.w #$7, d2 */
            addr = (uint32_t)(int32_t)(int16_t)(col_off + row_off) + 0x00612000u; /* 0x08A82C..0x08A830 */

            r->d[0] = d0;
            r->d[1] = addr;
            r->d[2] = set_word(d2, row_off);
            r->d[3] = d3;
            r->d[4] = d4;
            r->d[6] = d6;

            push_long(m, r, addr);                  /* 0x08A836 move.l d1, -(a7) */
            push_long(m, r, r->a[0]);               /* 0x08A838 move.l a0, -(a7) */
            push_long(m, r, 0x0008A840u);           /* 0x08A83A jsr $53a0.l */
            if (Pb_0053A0(m, r) < 0) {
                return -1;
            }
            r->a[7] += 16u;                         /* 0x08A840 lea.l $10(a7), a7 */

            d1 = rd32(m, r->a[7] + 0u);             /* 0x08A844 movem.l (a7)+, d1-d2 */
            d2 = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;

            d1 = set_word(d1, (uint16_t)(d1 + d6)); /* 0x08A848 add.w d6, d1 */
            if ((uint16_t)d3 == 0u) {               /* 0x08A84A dbra d3, $8a81c */
                d3 = set_word(d3, 0xFFFFu);
                break;
            }
            d3 = set_word(d3, (uint16_t)(d3 - 1u));
        }

        d6 = (d6 << 16) | (d6 >> 16);               /* 0x08A84E swap d6 */
        d2 = set_word(d2, (uint16_t)(d2 + d6));     /* 0x08A850 add.w d6, d2 */
        d6 = (d6 << 16) | (d6 >> 16);               /* 0x08A852 swap d6 */
        if ((uint16_t)d4 == 0u) {                   /* 0x08A854 dbra d4, $8a814 */
            d4 = set_word(d4, 0xFFFFu);
            break;
        }
        d4 = set_word(d4, (uint16_t)(d4 - 1u));
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[6] = d6;
    r->a[7] += 4u;                                  /* 0x08A858 rts */
    return 0;
}

/* ROM 0x08A73E: read tilemap block dimensions at A0 into D6 (hi=rows, lo=cols) and dispatch via table 0x08A760[D0]. */
static int sub_08A73E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;                    /* 0x08A73E link.w a6, #$fffe */
    uint32_t a0 = r->a[0];
    uint32_t d6;
    uint16_t d0w = (uint16_t)r->d[0];

    wr32(m, a6_frame, r->a[6]);
    r->a[6] = a6_frame;
    r->a[7] = a6_frame - 2u;

    d6 = (uint32_t)rd8(m, a0 + 1u);                 /* 0x08A742..0x08A744 moveq #$0, d6 ; move.b $1(a0), d6 */
    d6 = set_word(d6, (uint16_t)(d6 + 1u));         /* 0x08A748 addq.w #$1, d6 */
    d6 = (d6 << 16) | (d6 >> 16);                   /* 0x08A74A swap d6 */
    d6 = (d6 & 0xFFFFFF00u) | rd8(m, a0);           /* 0x08A74C move.b (a0), d6 */
    d6 = set_word(d6, (uint16_t)(d6 + 1u));         /* 0x08A74E addq.w #$1, d6 */
    d6 = (d6 << 16) | (d6 >> 16);                   /* 0x08A750 swap d6 */
    r->d[6] = d6;

    if (d0w != 2u) {                                /* 0x08A752 jsr ([$8a760, pc, d0.w * 4]) */
        /* 0x08A760[0,1,3] (no capture reaches it yet, not counted) */
        return -1;
    }
    push_long(m, r, 0x0008A758u);
    if (sub_08A80C(m, r) < 0) {
        return -1;
    }

    r->a[6] = rd32(m, a6_frame);                    /* 0x08A75A unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x08A75C rts */
    return 0;
}

/* ROM 0x0A7534: clear all tile/sprite layers and reset score/state words 0x407990..0x4079C8. */
static int sub_0A7534(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr;

    push_long(m, r, 0x000A753Au);                   /* 0x0A7534 jsr $580c.l */
    if (Pb_00580C(m, r) < 0) return -1;
    push_long(m, r, 0x000A7540u);                   /* 0x0A753A jsr $585c.l */
    if (Pb_00585C(m, r) < 0) return -1;
    push_long(m, r, 0x000A7546u);                   /* 0x0A7540 jsr $5886.l */
    if (Pb_005886(m, r) < 0) return -1;
    push_long(m, r, 0x000A754Cu);                   /* 0x0A7546 jsr $58da.l */
    if (Pb_0058DA(m, r) < 0) return -1;

    for (addr = 0x00407990u; addr <= 0x004079C8u; addr += 8u) { /* 0x0A754C..0x0A7576 */
        wr16(m, addr, 0u);
    }

    r->a[7] += 4u;                                  /* 0x0A757C rts */
    return 0;
}

int Pb_0A73C6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp;

    push_word(m, r, 0x0040u);                       /* 0x0A73C6 move.w #$40, -(a7) */
    push_word(m, r, 0x0024u);                       /* 0x0A73CA move.w #$24, -(a7) */
    push_long(m, r, 0x00083B34u);                   /* 0x0A73CE move.l #$83b34, -(a7) */
    push_long(m, r, 0x000A73DAu);                   /* 0x0A73D4 jsr $2e0e.l */
    if (Pb_002E0E(m, r) < 0) {
        return -1;
    }
    r->a[7] += 8u;                                  /* 0x0A73DA lea.l $8(a7), a7 */

    save_sp = r->a[7] - 32u;                        /* 0x0A73DE movem.l d0-d6/a0, -(a7) */
    for (int i = 0; i < 7; i++) {
        wr32(m, save_sp + (uint32_t)(i * 4), r->d[i]);
    }
    wr32(m, save_sp + 28u, r->a[0]);
    r->a[7] = save_sp;

    r->a[0] = 0x00026F3Eu;                          /* 0x0A73E2 movea.l #$26f3e, a0 */
    r->d[0] = set_word(r->d[0], 0x0002u);           /* 0x0A73E8 move.w #$2, d0 */
    r->d[1] = set_word(r->d[1], 0x0000u);           /* 0x0A73EC clr.w d1 */
    r->d[2] = set_word(r->d[2], 0x0000u);           /* 0x0A73EE clr.w d2 */
    r->d[3] = set_word(r->d[3], 0x0005u);           /* 0x0A73F0 move.w #$5, d3 */
    r->d[4] = set_word(r->d[4], 0x0004u);           /* 0x0A73F4 move.w #$4, d4 */
    r->d[5] = set_word(r->d[5], 0x0024u);           /* 0x0A73F8 move.w #$24, d5 */

    push_long(m, r, 0x000A7402u);                   /* 0x0A73FC jsr $8a73e.l */
    if (sub_08A73E(m, r) < 0) {
        return -1;
    }

    for (int i = 0; i < 7; i++) {                   /* 0x0A7402 movem.l (a7)+, d0-d6/a0 */
        r->d[i] = rd32(m, save_sp + (uint32_t)(i * 4));
    }
    r->a[0] = rd32(m, save_sp + 28u);
    r->a[7] = save_sp + 32u;

    return sub_0A7534(m, r);                        /* 0x0A7406 bra.w $a7534 */
}
