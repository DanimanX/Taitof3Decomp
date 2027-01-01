/* ROM 0x089DC0: OBJ CHECK debug viewer screen coroutine (draws window, sprite/palette/tilemap, polls D-pad/buttons, yields at trap #5, cleans up on exit). */
#include "pb_auto.h"

/* Push 68020 format-0 exception frame and branch to trap vector handler. */
static void trap_frame_089DC0(const f3mem_t *m, f3regs_t *r, uint16_t vec_off, uint32_t ret_pc, uint32_t handler_pc)
{
    uint16_t sr = (uint16_t)r->sr;

    push_word(m, r, vec_off);
    push_long(m, r, ret_pc);
    push_word(m, r, sr);
    r->sr = (uint16_t)((sr & 0x3FFFu) | 0x2000u);
    r->pc = handler_pc;
}

/* partial 0x089EB6: update scroll offsets and redraw tilemap if selection changed (shared tail 0x089EFA..0x089F2C). */
static int sub_089EFA_tail(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d2 = (rd32(m, a5 - 0x0410u) - 1u) << 2; /* 0x089EFA..0x089F06 */

    r->d[2] = d2;
    push_word(m, r, 0x001Cu);                       /* 0x089F08 move.w #$1c, -(a7) */
    push_word(m, r, 0x0018u);                       /* 0x089F0C move.w #$18, -(a7) */
    push_word(m, r, 0x0014u);                       /* 0x089F10 move.w #$14, -(a7) */
    push_word(m, r, 0x0010u);                       /* 0x089F14 move.w #$10, -(a7) */
    push_long(m, r, 0x00610000u);                   /* 0x089F18 pea.l $610000.l */
    push_long(m, r, rd32(m, r->a[0] + d2));         /* 0x089F1E move.l (a0, d2.l), -(a7) */
    push_long(m, r, 0x00089F28u);                   /* 0x089F22 jsr $53a0.l */
    if (Pb_0053A0(m, r) < 0) return -1;
    r->a[7] += 16u;                                 /* 0x089F28 lea.l $10(a7), a7 */
    r->a[7] += 4u;                                  /* 0x089F2C rts */
    return 0;
}

/* partial 0x089E9A: initialize scroll offsets and draw initial tilemap via 0x089EFA. */
static int sub_089E9A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = (uint16_t)(-(int16_t)rd16(m, a5 - 0x0404u)); /* 0x089E9A..0x089EA2 */
    uint16_t d1w = (uint16_t)(-(int16_t)rd16(m, a5 - 0x0402u)); /* 0x089E9E..0x089EA4 */

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    wr16(m, a5 - 0x0670u, d0w);                     /* 0x089EA6 move.w d0, -$670(a5) */
    wr16(m, a5 - 0x0668u, d1w);                     /* 0x089EAA move.w d1, -$668(a5) */
    r->a[0] = rd32(m, a5 - 0x041Cu);                /* 0x089EAE movea.l -$41c(a5), a0 */
    return sub_089EFA_tail(m, r);                   /* 0x089EB2 bra.w $89efa */
}

/* partial 0x089EB6: update scroll offsets and redraw tilemap if selection changed. */
static int sub_089EB6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = (uint16_t)(-(int16_t)rd16(m, a5 - 0x0404u)); /* 0x089EB6..0x089EBE */
    uint16_t d1w = (uint16_t)(-(int16_t)rd16(m, a5 - 0x0402u)); /* 0x089EBA..0x089EC0 */
    uint32_t d0, d1;

    if (d1w != 0u) r->sr |= 0x0010u; else r->sr &= ~0x0010u; /* neg.w d1 sets X=(d1!=0) */
    wr16(m, a5 - 0x0670u, d0w);                     /* 0x089EC2 move.w d0, -$670(a5) */
    wr16(m, a5 - 0x0668u, d1w);                     /* 0x089EC6 move.w d1, -$668(a5) */
    d0 = rd32(m, a5 - 0x0410u);                     /* 0x089ECA move.l -$410(a5), d0 */
    d1 = rd32(m, a5 - 0x040Cu);                     /* 0x089ECE move.l -$40c(a5), d1 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->sr &= ~0x000Fu;                              /* 0x089ED2 cmp.l d0, d1 */
    if (d0 == d1) {                                 /* 0x089ED4 beq.w $89f2c */
        r->sr |= 0x0004u;
        r->a[7] += 4u;                              /* 0x089F2C rts */
        return 0;
    }
    /* 0x089ED8..0x089EF6 (no capture reaches it yet, not counted) */
    r->a[0] = rd32(m, a5 - 0x041Cu);
    d1 = (d1 - 1u) << 2;
    r->d[1] = d1;
    push_long(m, r, 0x00610000u);
    push_long(m, r, rd32(m, r->a[0] + d1));
    push_long(m, r, 0x00089EF6u);
    if (Pb_005546(m, r) < 0) return -1;
    r->a[7] += 8u;
    return sub_089EFA_tail(m, r);
}

/* partial 0x089F36: enqueue 4-bank palette transfers for entry D0.l via Pb_002E0E. */
static int sub_089F36(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = (r->d[0] - 1u) << 2;              /* 0x089F3A..0x089F40 */
    uint32_t a0 = rd32(m, a5 - 0x0414u);            /* 0x089F3C movea.l -$414(a5), a0 */
    uint32_t a1 = rd32(m, a0 + d0);                 /* 0x089F42 movea.l (a0, d0.l), a1 */
    uint16_t d1w = rd16(m, a5 - 0x0400u);           /* 0x089F46 move.w -$400(a5), d1 */
    uint16_t d7w = rd16(m, a1);                     /* 0x089F4A move.w (a1)+, d7 */
    uint32_t d2;

    push_long(m, r, r->d[2]);                       /* 0x089F36 movem.l d2, -(a7) */
    a1 += 2u;
    r->d[0] = d0;
    r->a[0] = a0;
    do {
        d2 = rd32(m, a1);                           /* 0x089F4C move.l (a1)+, d2 */
        a1 += 4u;
        for (int k = 0; k < 4; k++) {               /* 0x089F4E..0x089FB0 */
            r->d[1] = set_word(r->d[1], d1w);
            r->d[2] = d2;
            push_word(m, r, 0x0010u);
            push_word(m, r, d1w);
            push_long(m, r, d2);
            push_long(m, r, 0x00089F5Cu + (uint32_t)k * 0x1Au);
            if (Pb_002E0E(m, r) < 0) return -1;
            r->a[7] += 8u;
            d1w = (uint16_t)(d1w + 1u);
            {
                uint32_t res = d2 + 0x40u;          /* 0x089FB0 addi.l #$40, d2 */
                r->sr &= ~0x001Fu;
                if (res < d2) r->sr |= 0x0011u;     /* C and X */
                if (res == 0u) r->sr |= 0x0004u;    /* Z */
                if ((res & 0x80000000u) != 0u) r->sr |= 0x0008u; /* N */
                if (((d2 ^ res) & (0x40u ^ res) & 0x80000000u) != 0u) r->sr |= 0x0002u; /* V */
                d2 = res;
            }
        }
        d7w = (uint16_t)(d7w - 1u);                 /* 0x089FB6 dbra d7, $89f4c */
    } while (d7w != 0xFFFFu);

    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = d2;
    r->d[7] = set_word(r->d[7], d7w);
    r->a[1] = a1;
    r->d[2] = rd32(m, r->a[7]);                     /* 0x089FBA movem.l (a7)+, d2 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x089FBE rts */
    return 0;
}

/* partial 0x089F2E: skip palette load if D0 == -(0x40C)(A5), else call 0x089F36. */
static int sub_089F2E(const f3mem_t *m, f3regs_t *r)
{
    if (r->d[0] == rd32(m, r->a[5] - 0x040Cu)) {    /* 0x089F2E..0x089F32 cmp.l -$40c(a5), d0 ; beq.w $89fbe */
        r->a[7] += 4u;                              /* 0x089FBE rts */
        return 0;
    }
    return sub_089F36(m, r);
}

/* partial 0x089FC0: skip info redraw if D0 == -(0x40C)(A5), else tail-call Pb_089FC8. */
static int sub_089FC0(const f3mem_t *m, f3regs_t *r)
{
    if (r->d[0] == rd32(m, r->a[5] - 0x040Cu)) {    /* 0x089FC0..0x089FC4 cmp.l -$40c(a5), d0 ; beq.w $8a108 */
        r->a[7] += 4u;                              /* 0x08A108 rts */
        return 0;
    }
    return Pb_089FC8(m, r);
}

/* partial 0x08A10A: poll D-pad scroll and selection buttons, clamp 0x410(A5) to [1, 0x408(A5)]. */
static int sub_08A10A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t pad = rd8(m, a5 - 0x06A8u);
    uint8_t btn;
    uint32_t d0, d1;

    if ((pad & 0x04u) != 0u) {                      /* 0x08A10A..0x08A110 btst.b #$2, -$6a8(a5) ; beq.w $8a118 */
        wr16(m, a5 - 0x0404u, (uint16_t)(rd16(m, a5 - 0x0404u) - 1u)); /* 0x08A114 (no capture reaches it yet, not counted) */
    }
    if ((pad & 0x08u) != 0u) {                      /* 0x08A118..0x08A11E btst.b #$3, -$6a8(a5) ; beq.w $8a126 */
        wr16(m, a5 - 0x0404u, (uint16_t)(rd16(m, a5 - 0x0404u) + 1u)); /* 0x08A122 (no capture reaches it yet, not counted) */
    }
    if ((pad & 0x01u) != 0u) {                      /* 0x08A126..0x08A12C btst.b #$0, -$6a8(a5) ; beq.w $8a134 */
        wr16(m, a5 - 0x0402u, (uint16_t)(rd16(m, a5 - 0x0402u) - 1u)); /* 0x08A130 (no capture reaches it yet, not counted) */
    }
    if ((pad & 0x02u) != 0u) {                      /* 0x08A134..0x08A13A btst.b #$1, -$6a8(a5) ; beq.w $8a142 */
        wr16(m, a5 - 0x0402u, (uint16_t)(rd16(m, a5 - 0x0402u) + 1u)); /* 0x08A13E (no capture reaches it yet, not counted) */
    }

    btn = rd8(m, a5 - 0x06ACu);                     /* 0x08A142 move.b -$6ac(a5), d0 */
    if ((btn & 0x10u) == 0u) {                      /* 0x08A146..0x08A14A btst.b #$4, d0 ; bne.w $8a152 */
        btn = rd8(m, a5 - 0x06ABu);                 /* 0x08A14E move.b -$6ab(a5), d0 */
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | btn;

    if ((btn & 0x01u) != 0u) { wr32(m, a5 - 0x0410u, rd32(m, a5 - 0x0410u) - 1u); } /* 0x08A152..0x08A15A (no capture reaches it yet, not counted) */
    if ((btn & 0x02u) != 0u) { wr32(m, a5 - 0x0410u, rd32(m, a5 - 0x0410u) + 1u); } /* 0x08A15E..0x08A166 (no capture reaches it yet, not counted) */
    if ((btn & 0x04u) != 0u) { wr32(m, a5 - 0x0410u, rd32(m, a5 - 0x0410u) - 0x32u); } /* 0x08A16A..0x08A172 (no capture reaches it yet, not counted) */
    if ((btn & 0x08u) != 0u) { wr32(m, a5 - 0x0410u, rd32(m, a5 - 0x0410u) + 0x32u); } /* 0x08A17A..0x08A182 (no capture reaches it yet, not counted) */

    d0 = rd32(m, a5 - 0x0408u);                     /* 0x08A18A move.l -$408(a5), d0 */
    d1 = rd32(m, a5 - 0x0410u);                     /* 0x08A18E move.l -$410(a5), d1 */
    if ((int32_t)d1 < 1) {                          /* 0x08A192..0x08A198 (no capture reaches it yet, not counted) */
        d1 = d0;
    }
    if ((int32_t)d1 > (int32_t)d0) {                /* 0x08A19E..0x08A1A0 (no capture reaches it yet, not counted) */
        d1 = 1u;
    }
    r->d[0] = d0;
    r->d[1] = d1;
    wr32(m, a5 - 0x0410u, d1);                      /* 0x08A1A6 move.l d1, -$410(a5) */
    r->a[7] += 4u;                                  /* 0x08A1AA rts */
    return 0;
}

/* partial 0x089E7A: snapshot selection, poll inputs, and update info/palette/tilemap. */
static int sub_089E7A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr32(m, a5 - 0x040Cu, rd32(m, a5 - 0x0410u));   /* 0x089E7A move.l -$410(a5), -$40c(a5) */
    push_long(m, r, 0x00089E84u);                   /* 0x089E80 bsr.w $8a10a */
    if (sub_08A10A(m, r) < 0) return -1;
    r->d[0] = rd32(m, a5 - 0x0410u);                /* 0x089E84 move.l -$410(a5), d0 */
    push_long(m, r, 0x00089E8Cu);                   /* 0x089E88 bsr.w $89fc0 */
    if (sub_089FC0(m, r) < 0) return -1;
    r->d[0] = rd32(m, a5 - 0x0410u);                /* 0x089E8C move.l -$410(a5), d0 */
    push_long(m, r, 0x00089E94u);                   /* 0x089E90 bsr.w $89f2e */
    if (sub_089F2E(m, r) < 0) return -1;
    push_long(m, r, 0x00089E98u);                   /* 0x089E94 bsr.w $89eb6 */
    if (sub_089EB6(m, r) < 0) return -1;
    r->a[7] += 4u;                                  /* 0x089E98 rts */
    return 0;
}

/* partial 0x08A1AC: open test sub-menu if bit 6 of -(0x6AB)(A5) is set. */
static int sub_08A1AC(const f3mem_t *m, f3regs_t *r)
{
    if ((rd8(m, r->a[5] - 0x06ABu) & 0x40u) != 0u) { /* 0x08A1AC..0x08A1B2 btst.b #$6, -$6ab(a5) ; beq.w $8a244 */
        /* 0x08A1B6..0x08A242 (no capture reaches it yet, not counted) */
        return -1;
    }
    r->a[7] += 4u;                                  /* 0x08A244 rts */
    return 0;
}

int Pb_089DC0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00089E2Au: goto L_089E2A;
    default: break;
    }

    r->a[0] = 0x0008A2EEu;                          /* 0x089DC0 lea.l $8a2ee(pc), a0 */
    push_long(m, r, r->a[0]);                       /* 0x089DC4 move.l a0, -(a7) */
    push_word(m, r, 0x0003u);                       /* 0x089DC6 move.w #$3, -(a7) */
    push_word(m, r, 0x000Bu);                       /* 0x089DCA move.w #$b, -(a7) */
    push_word(m, r, 0x0012u);                       /* 0x089DCE move.w #$12, -(a7) */
    push_long(m, r, 0x00089DD8u);                   /* 0x089DD2 jsr $5f96.l */
    if (Pb_005F96(m, r) < 0) return -1;
    r->a[7] += 10u;                                 /* 0x089DD8 lea.l $a(a7), a7 */

    wr16(m, a5 - 0x0404u, 0x00A0u);                 /* 0x089DDC move.w #$a0, -$404(a5) */
    wr16(m, a5 - 0x0402u, 0x0000u);                 /* 0x089DE2 move.w #$0, -$402(a5) */
    wr32(m, a5 - 0x041Cu, 0x001D54ACu);             /* 0x089DE8 move.l #$1d54ac, -$41c(a5) */
    wr32(m, a5 - 0x0418u, 0x001DD8ACu);             /* 0x089DF0 move.l #$1dd8ac, -$418(a5) */
    wr32(m, a5 - 0x0414u, 0x001E5452u);             /* 0x089DF8 move.l #$1e5452, -$414(a5) */
    wr16(m, a5 - 0x0400u, 0x0010u);                 /* 0x089E00 move.w #$10, -$400(a5) */
    wr32(m, a5 - 0x0408u, 0x0000013Cu);             /* 0x089E06 move.l #$13c, -$408(a5) */
    r->d[0] = 1u;                                   /* 0x089E0E moveq #$1, d0 */
    wr32(m, a5 - 0x0410u, r->d[0]);                 /* 0x089E10 move.l d0, -$410(a5) */
    wr32(m, a5 - 0x040Cu, r->d[0]);                 /* 0x089E14 move.l d0, -$40c(a5) */

    push_long(m, r, 0x00089E1Cu);                   /* 0x089E18 bsr.w $89fc8 */
    if (Pb_089FC8(m, r) < 0) return -1;
    push_long(m, r, 0x00089E20u);                   /* 0x089E1C bsr.w $89e9a */
    if (sub_089E9A(m, r) < 0) return -1;
    r->d[0] = rd32(m, a5 - 0x0410u);                /* 0x089E20 move.l -$410(a5), d0 */
    push_long(m, r, 0x00089E28u);                   /* 0x089E24 bsr.w $89f36 */
    if (sub_089F36(m, r) < 0) return -1;

L_089E28:
    trap_frame_089DC0(m, r, 0x0094u, 0x00089E2Au, 0x00001108u); /* 0x089E28 trap #$5 */
    return 0;

L_089E2A:
    push_long(m, r, 0x00089E2Eu);                   /* 0x089E2A bsr.w $89e7a */
    if (sub_089E7A(m, r) < 0) return -1;
    push_long(m, r, 0x00089E32u);                   /* 0x089E2E bsr.w $8a1ac */
    if (sub_08A1AC(m, r) < 0) return -1;

    if ((rd8(m, a5 - 0x06ABu) & 0x20u) == 0u) {     /* 0x089E32..0x089E38 btst.b #$5, -$6ab(a5) ; beq.b $89e28 */
        r->sr |= 0x0004u;
        goto L_089E28;
    }
    r->sr &= ~0x0004u;

    r->a[0] = 0x0008A2EEu;                          /* 0x089E3A lea.l $8a2ee(pc), a0 */
    push_long(m, r, r->a[0]);                       /* 0x089E3E move.l a0, -(a7) */
    push_word(m, r, 0x000Bu);                       /* 0x089E40 move.w #$b, -(a7) */
    push_word(m, r, 0x0012u);                       /* 0x089E44 move.w #$12, -(a7) */
    push_long(m, r, 0x00089E4Eu);                   /* 0x089E48 jsr $604a.l */
    if (Pb_00604A(m, r) < 0) return -1;
    r->a[7] += 8u;                                  /* 0x089E4E lea.l $8(a7), a7 */

    r->d[1] = rd32(m, a5 - 0x040Cu);                /* 0x089E52 move.l -$40c(a5), d1 */
    r->a[0] = rd32(m, a5 - 0x041Cu);                /* 0x089E56 movea.l -$41c(a5), a0 */
    r->d[1] -= 1u;                                  /* 0x089E5A subq.l #$1, d1 */
    r->d[1] &= 0xFFFFFFFFu;                         /* 0x089E5C andi.l #$ffffffff, d1 */
    r->d[1] <<= 2;                                  /* 0x089E62 lsl.l #$2, d1 */
    push_long(m, r, 0x00610000u);                   /* 0x089E64 pea.l $610000.l */
    push_long(m, r, rd32(m, r->a[0] + r->d[1]));    /* 0x089E6A move.l (a0, d1.l), -(a7) */
    push_long(m, r, 0x00089E74u);                   /* 0x089E6E jsr $5546.l */
    if (Pb_005546(m, r) < 0) return -1;
    r->a[7] += 8u;                                  /* 0x089E74 lea.l $8(a7), a7 */

    r->pc = rd32(m, r->a[7]);                       /* 0x089E78 rts */
    r->a[7] += 4u;
    return 0;
}
