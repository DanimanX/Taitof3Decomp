/* ROM 0x0A1FBE: main gameplay frame update for P1/P2 (inputs, timer, clears/updates players, bubbles, popups, scores). */
#include "pb_auto.h"

/* ROM 0x0A9E06: update player queue counter at +0x9A/+0x9C(A0) and draw queued icon sprites via Pb_002A70. */
static int sub_0A9E06(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t sum = (uint32_t)rd16(m, a0 + 0x80u) + (uint32_t)rd16(m, a0 + 0x82u); /* 0x0A9E06..0x0A9E0A */
    uint16_t d0w = (sum > 0xFFFFu) ? 0xFFFFu : (uint16_t)sum; /* 0x0A9E0E..0x0A9E10 bcc.b $a9e14 ; move.w #$ffff, d0 */
    uint16_t d1w;
    int rc;

    if (d0w < rd16(m, a0 + 0x9Cu)) {                /* 0x0A9E14..0x0A9E18 cmp.w $9c(a0), d0 ; bcc.b $a9e24 */
        wr16(m, a0 + 0x9Cu, d0w);                   /* 0x0A9E1A move.w d0, $9c(a0) */
        wr16(m, a0 + 0x9Au, 0u);                    /* 0x0A9E1E clr.w $9a(a0) */
    } else {
        wr16(m, a0 + 0x9Au, (uint16_t)(d0w - rd16(m, a0 + 0x9Cu))); /* 0x0A9E24..0x0A9E28 sub.w $9c(a0), d0 ; move.w d0, $9a(a0) */
    }

    if (rd16(m, a0 + 0x9Au) != 0u) {                /* 0x0A9E2C..0x0A9E30 tst.w $9a(a0) ; beq.b $a9e3e */
        wr16(m, a0 + 0x9Au, (uint16_t)(rd16(m, a0 + 0x9Au) - 1u)); /* 0x0A9E32 subi.w #$1, $9a(a0) */
        wr16(m, a0 + 0x9Cu, (uint16_t)(rd16(m, a0 + 0x9Cu) + 1u)); /* 0x0A9E38 addi.w #$1, $9c(a0) */
    }

    wr16(m, 0x0041F7CAu, 0u);                       /* 0x0A9E3E clr.w $41f7ca.l */
    if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {      /* 0x0A9E44..0x0A9E4C btst.b #$7, $41f83e.l ; bne.w $a9ee8 */
        d1w = 0x0094u;                              /* 0x0A9E50 move.w #$94, d1 */
        d0w = rd16(m, a0 + 0x9Cu);                  /* 0x0A9E54 move.w $9c(a0), d0 */
        if (d0w != 0u) {                            /* 0x0A9E58 beq.w $a9f7e */
            while (rd16(m, 0x0041F7CAu) < 0x0010u && d0w >= 7u) { /* 0x0A9E5C..0x0A9E6C */
                d0w = (uint16_t)(d0w - 7u);         /* 0x0A9E6E subi.w #$7, d0 */
                d1w = (uint16_t)(d1w - 8u);         /* 0x0A9E72 subi.w #$8, d1 */
                r->d[0] = set_word(r->d[0], d0w);
                r->d[1] = set_word(r->d[1], d1w);
                push_word(m, r, rd16(m, 0u));       /* 0x0A9E76 move.w $0.w, -(a7) */
                push_word(m, r, 0x0152u);           /* 0x0A9E7A move.w #$152, -(a7) */
                push_word(m, r, 0x00A3u);           /* 0x0A9E7E move.w #$a3, -(a7) */
                push_word(m, r, d1w);               /* 0x0A9E82 move.w d1, -(a7) */
                push_word(m, r, rd16(m, 0u));       /* 0x0A9E84 move.w $0.w, -(a7) */
                push_long(m, r, 0x0000D798u);       /* 0x0A9E88 move.l #$d798, -(a7) */
                push_long(m, r, 0x000A9E94u);       /* 0x0A9E8E jsr $2a70.l */
                if ((rc = Pb_002A70(m, r)) < 0) return rc;
                r->a[7] += 14u;                     /* 0x0A9E94 lea.l $e(a7), a7 */
                wr16(m, 0x0041F7CAu, (uint16_t)(rd16(m, 0x0041F7CAu) + 1u)); /* 0x0A9E98 addi.w #$1, $41f7ca.l */
            }
            while (rd16(m, 0x0041F7CAu) < 0x0010u && d0w != 0u) { /* 0x0A9EA2..0x0A9EB0 */
                d0w = (uint16_t)(d0w - 1u);         /* 0x0A9EB4 subi.w #$1, d0 */
                d1w = (uint16_t)(d1w - 8u);         /* 0x0A9EB8 subi.w #$8, d1 */
                r->d[0] = set_word(r->d[0], d0w);
                r->d[1] = set_word(r->d[1], d1w);
                push_word(m, r, rd16(m, 0u));       /* 0x0A9EBC move.w $0.w, -(a7) */
                push_word(m, r, 0x0154u);           /* 0x0A9EC0 move.w #$154, -(a7) */
                push_word(m, r, 0x00A3u);           /* 0x0A9EC4 move.w #$a3, -(a7) */
                push_word(m, r, d1w);               /* 0x0A9EC8 move.w d1, -(a7) */
                push_word(m, r, rd16(m, 0u));       /* 0x0A9ECA move.w $0.w, -(a7) */
                push_long(m, r, 0x0000D792u);       /* 0x0A9ECE move.l #$d792, -(a7) */
                push_long(m, r, 0x000A9EDAu);       /* 0x0A9ED4 jsr $2a70.l */
                if ((rc = Pb_002A70(m, r)) < 0) return rc;
                r->a[7] += 14u;                     /* 0x0A9EDA lea.l $e(a7), a7 */
                wr16(m, 0x0041F7CAu, (uint16_t)(rd16(m, 0x0041F7CAu) + 1u)); /* 0x0A9EDE addi.w #$1, $41f7ca.l */
            }
        }
    } else {
        d1w = 0x00A4u;                              /* 0x0A9EE8 move.w #$a4, d1 */
        d0w = rd16(m, a0 + 0x9Cu);                  /* 0x0A9EEC move.w $9c(a0), d0 */
        if (d0w != 0u) {                            /* 0x0A9EF0 beq.w $a9f7e */
            while (rd16(m, 0x0041F7CAu) < 0x0010u && d0w >= 7u) { /* 0x0A9EF4..0x0A9F04 */
                d0w = (uint16_t)(d0w - 7u);         /* 0x0A9F06 subi.w #$7, d0 */
                r->d[0] = set_word(r->d[0], d0w);
                r->d[1] = set_word(r->d[1], d1w);
                push_word(m, r, rd16(m, 0u));       /* 0x0A9F0A move.w $0.w, -(a7) */
                push_word(m, r, 0x0152u);           /* 0x0A9F0E move.w #$152, -(a7) */
                push_word(m, r, 0x00A3u);           /* 0x0A9F12 move.w #$a3, -(a7) */
                push_word(m, r, d1w);               /* 0x0A9F16 move.w d1, -(a7) */
                push_word(m, r, rd16(m, 0u));       /* 0x0A9F18 move.w $0.w, -(a7) */
                push_long(m, r, 0x0000D798u);       /* 0x0A9F1C move.l #$d798, -(a7) */
                push_long(m, r, 0x000A9F28u);       /* 0x0A9F22 jsr $2a70.l */
                if ((rc = Pb_002A70(m, r)) < 0) return rc;
                r->a[7] += 14u;                     /* 0x0A9F28 lea.l $e(a7), a7 */
                d1w = (uint16_t)(d1w + 8u);         /* 0x0A9F2C addi.w #$8, d1 */
                wr16(m, 0x0041F7CAu, (uint16_t)(rd16(m, 0x0041F7CAu) + 1u)); /* 0x0A9F30 addi.w #$1, $41f7ca.l */
            }
            while (rd16(m, 0x0041F7CAu) < 0x0010u && d0w != 0u) { /* 0x0A9F3A..0x0A9F48 */
                d0w = (uint16_t)(d0w - 1u);         /* 0x0A9F4A subi.w #$1, d0 */
                r->d[0] = set_word(r->d[0], d0w);
                r->d[1] = set_word(r->d[1], d1w);
                push_word(m, r, rd16(m, 0u));       /* 0x0A9F4E move.w $0.w, -(a7) */
                push_word(m, r, 0x0154u);           /* 0x0A9F52 move.w #$154, -(a7) */
                push_word(m, r, 0x00A3u);           /* 0x0A9F56 move.w #$a3, -(a7) */
                push_word(m, r, d1w);               /* 0x0A9F5A move.w d1, -(a7) */
                push_word(m, r, rd16(m, 0u));       /* 0x0A9F5C move.w $0.w, -(a7) */
                push_long(m, r, 0x0000D792u);       /* 0x0A9F60 move.l #$d792, -(a7) */
                push_long(m, r, 0x000A9F6Cu);       /* 0x0A9F66 jsr $2a70.l */
                if ((rc = Pb_002A70(m, r)) < 0) return rc;
                r->a[7] += 14u;                     /* 0x0A9F6C lea.l $e(a7), a7 */
                d1w = (uint16_t)(d1w + 8u);         /* 0x0A9F70 addi.w #$8, d1 */
                wr16(m, 0x0041F7CAu, (uint16_t)(rd16(m, 0x0041F7CAu) + 1u)); /* 0x0A9F74 addi.w #$1, $41f7ca.l */
            }
        }
    }
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[7] += 4u;                                  /* 0x0A9F7E rts */
    return 0;
}

/* ROM 0x0B4CBE: compute board cell pointer A1 = A4 + (D2.w * width + D1.w) * 16. */
static int sub_0B4CBE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_d5 = r->d[5];
    int16_t d1w = (int16_t)(int8_t)(r->d[1] & 0xFFu); /* 0x0B4CC2 ext.w d1 */
    int16_t d2w = (int16_t)(int8_t)(r->d[2] & 0xFFu); /* 0x0B4CC4 ext.w d2 */
    uint16_t d5w = (uint16_t)rd8(m, 0x0041F828u);   /* 0x0B4CC6..0x0B4CC8 */

    push_long(m, r, save_d5);                       /* 0x0B4CBE movem.l d5, -(a7) */
    d2w = (int16_t)((uint16_t)d2w * d5w);           /* 0x0B4CCE mulu.w d5, d2 */
    d2w = (int16_t)(d2w + d1w);                     /* 0x0B4CD0 add.w d1, d2 */
    d2w = (int16_t)((uint16_t)d2w << 4);            /* 0x0B4CD2 lsl.w #$4, d2 */
    r->a[1] = r->a[4] + (uint32_t)(int32_t)d2w;     /* 0x0B4CD4..0x0B4CD6 movea.l a4, a1 ; adda.w d2, a1 */
    r->d[1] = set_word(r->d[1], (uint16_t)d1w);
    r->d[2] = set_word(r->d[2], (uint16_t)d2w);
    r->d[5] = rd32(m, r->a[7]);                     /* 0x0B4CD8 movem.l (a7)+, d5 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x0B4CDC rts */
    return 0;
}

/* ROM 0x0B1494: look up neighbor cell type D1.b around cell A1 in direction D0.b (0..5), or 0xFF if out of bounds. */
static int sub_0B1494(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t save_sp = r->a[7] - 12u;
    uint32_t a2;
    int16_t d0w;
    uint8_t d1b, d2b;

    r->a[7] = save_sp;                              /* 0x0B1494 movem.l d0/d2/a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[2]);
    wr32(m, save_sp + 8u, a1);

    if ((rd8(m, 0x0041F838u) & 0x02u) == 0u) {      /* 0x0B1498..0x0B14AA */
        a2 = ((rd8(m, a1 + 5u) & 0x01u) != 0u) ? 0x000B1500u : 0x000B150Cu;
    } else {                                        /* 0x0B14AC..0x0B14B2 */
        a2 = ((rd8(m, a1 + 5u) & 0x01u) == 0u) ? 0x000B1500u : 0x000B150Cu;
    }

    d0w = (int16_t)(int8_t)(r->d[0] & 0xFFu);       /* 0x0B14C2 ext.w d0 */
    d1b = rd8(m, a2 + (uint32_t)((int32_t)d0w * 2)); /* 0x0B14C4 move.b (a2, d0.w*2), d1 */
    d2b = rd8(m, a2 + 1u + (uint32_t)((int32_t)d0w * 2)); /* 0x0B14C8 move.b $1(a2, d0.w*2), d2 */
    d1b = (uint8_t)(d1b + rd8(m, a1 + 4u));         /* 0x0B14CC add.b $4(a1), d1 */
    d2b = (uint8_t)(d2b + rd8(m, a1 + 5u));         /* 0x0B14D0 add.b $5(a1), d2 */

    r->d[0] = set_word(r->d[0], (uint16_t)d0w);
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;
    r->a[2] = a2;

    if (d2b >= 0x0Fu || (int8_t)d2b < 0 ||          /* 0x0B14D4..0x0B14E8 */
        (int8_t)d1b < 0 || d1b >= rd8(m, 0x0041F828u)) {
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;  /* 0x0B14F6 move.b #$ff, d1 */
    } else {
        push_long(m, r, 0x000B14EEu);               /* 0x0B14EA bsr.w $b4cbe */
        sub_0B4CBE(m, r);
        r->a[2] = r->a[1];                          /* 0x0B14EE movea.l a1, a2 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, r->a[2] + 2u); /* 0x0B14F0 move.b $2(a2), d1 */
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x0B14FA movem.l (a7)+, d0/d2/a1 */
    r->d[2] = rd32(m, save_sp + 4u);
    r->a[1] = rd32(m, save_sp + 8u);
    r->a[7] = save_sp + 12u;
    r->a[7] += 4u;                                  /* 0x0B14FE rts */
    return 0;
}

/* ROM 0x0B3CC6: compute aim-ray target grid cell (0x41F680/0x41F694) and wall/cell flags (0x41F78C) for angle +0x10(A0). */
static int sub_0B3CC6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t save_sp = r->a[7] - 32u;
    uint16_t mode = rd16(m, 0x0041F76Eu);
    uint8_t flip = rd8(m, 0x0041F838u) & 0x02u;
    uint32_t a2;
    int16_t ang;
    uint16_t d1w = 0u;

    r->a[7] = save_sp;                              /* 0x0B3CC6 movem.l d0-d2/a0-a4, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[0]);
    wr32(m, save_sp + 16u, r->a[1]);
    wr32(m, save_sp + 20u, r->a[2]);
    wr32(m, save_sp + 24u, r->a[3]);
    wr32(m, save_sp + 28u, r->a[4]);

    if (mode == 0u) {                               /* 0x0B3CCA..0x0B3D28 */
        a2 = flip ? 0x001170C0u : 0x001172BCu;
    } else if (mode == 1u) {
        a2 = flip ? 0x00180404u : 0x00180600u;
    } else {
        a2 = flip ? 0x001540E4u : 0x001542E0u;
    }

    ang = (int16_t)(int8_t)rd8(m, a0 + 0x10u);      /* 0x0B3D2A..0x0B3D2E */
    a2 = rd32(m, a2 + (uint32_t)((int32_t)ang * 4)); /* 0x0B3D30..0x0B3D34 */

    for (;;) {
        int16_t d2w = (int16_t)rd16(m, a2);         /* 0x0B3D38 */
        if (d2w < 0) {                              /* 0x0B3D3A bmi.w $b3d6a */
            if (mode == 1u || mode == 0u) {         /* 0x0B3D6A..0x0B3D7C */
                wr16(m, 0x0041F78Cu, 0x2000u);      /* 0x0B3D7E move.w #$2000, $41f78c.l */
                goto done;                          /* 0x0B3D86 bra.w $b3e2c */
            }
            wr32(m, 0x0041F680u, 0xFFFFFFFFu);      /* 0x0B3D8A move.l #$ffffffff, $41f680.l (no capture reaches it yet, not counted) */
            wr16(m, 0x0041F78Cu, rd16(m, a2 + 6u)); /* 0x0B3D94 (no capture reaches it yet, not counted) */
            break;
        }
        if ((rd8(m, r->a[4] + (uint32_t)(int32_t)d2w) & 0x80u) != 0u) { /* 0x0B3D3E..0x0B3D46 */
            wr32(m, 0x0041F680u, r->a[4] + (uint32_t)(int32_t)d2w); /* 0x0B3D54..0x0B3D5A */
            wr16(m, 0x0041F78Cu, rd16(m, a2 + 6u)); /* 0x0B3D60 */
            break;
        }
        d1w = (uint16_t)(d1w + 1u);                 /* 0x0B3D48 */
        a2 += 8u;                                   /* 0x0B3D4C */
    }

    if (mode == 0u) {                               /* 0x0B3D9C..0x0B3DFA */
        a2 = flip ? 0x00132308u : 0x00132504u;
    } else if (mode == 1u) {
        a2 = flip ? 0x001A4DDCu : 0x001A4FD8u;
    } else {
        a2 = flip ? 0x00167B9Cu : 0x00167D98u;
    }
    a2 = rd32(m, a2 + (uint32_t)((int32_t)ang * 4)); /* 0x0B3DFC..0x0B3E06 */
    a2 += (uint32_t)(int32_t)(int16_t)(d1w * 10u);  /* 0x0B3E08..0x0B3E0E */
    wr8(m, 0x0041F855u, rd8(m, a2 + 8u));           /* 0x0B3E10 */
    wr8(m, 0x0041F856u, rd8(m, a2 + 9u));           /* 0x0B3E18 */
    wr32(m, 0x0041F694u, r->a[4] + (uint32_t)(int32_t)(int16_t)rd16(m, a2)); /* 0x0B3E20..0x0B3E26 */

done:
    r->d[0] = rd32(m, save_sp + 0u);                /* 0x0B3E2C movem.l (a7)+, d0-d2/a0-a4 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[1] = rd32(m, save_sp + 16u);
    r->a[2] = rd32(m, save_sp + 20u);
    r->a[3] = rd32(m, save_sp + 24u);
    r->a[4] = rd32(m, save_sp + 28u);
    r->a[7] = save_sp + 32u;
    r->a[7] += 4u;                                  /* 0x0B3E30 rts */
    return 0;
}

/* ROM 0x0B497A: aim preview guide dots when flag 0x41F838 bit 7 is set. */
static int sub_0B497A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t save_sp;
    uint32_t d0, d1, a2;
    int16_t idx;
    uint16_t d1_loop;
    int rc;

    if ((rd8(m, 0x0041F838u) & 0x80u) == 0u) {      /* 0x0B497A..0x0B4982 */
        r->a[7] += 4u;                              /* 0x0B4BCA rts */
        return 0;
    }
    if (rd8(m, 0x0040AFE4u) == 0u &&                /* 0x0B4986..0x0B49A0 */
        rd16(m, 0x0041F772u) != 1u &&
        rd16(m, 0x0041F772u) != 2u) {
        r->a[7] += 4u;                              /* 0x0B4BCA rts */
        return 0;
    }
    if ((rd8(m, a0) & 0x80u) == 0u ||               /* 0x0B49A4..0x0B49B0 */
        (rd8(m, a0) & 0x08u) == 0u) {
        r->a[7] += 4u;                              /* 0x0B4BCA rts */
        return 0;
    }

    {
        uint8_t ang = rd8(m, a0 + 0x10u);           /* 0x0B49B4 move.b $10(a0), d0 */
        if (ang != rd8(m, a0 + 0x15u)) {            /* 0x0B49B8..0x0B49BC cmp.b $15(a0), d0 ; beq.w $b49dc */
            wr8(m, a0 + 0x15u, ang);                /* 0x0B49C0 move.b d0, $15(a0) */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | ang;
            push_long(m, r, 0x000B49C8u);           /* 0x0B49C4 bsr.w $b3cc6 */
            sub_0B3CC6(m, r);
            wr16(m, a0 + 0xB8u, rd16(m, 0x0041F78Cu)); /* 0x0B49C8..0x0B49CE */
            wr32(m, a0 + 0xBCu, rd32(m, 0x0041F694u)); /* 0x0B49D2..0x0B49D8 */
        }
        wr16(m, a0 + 0xBAu, rd16(m, a0 + 0xB8u));   /* 0x0B49DC..0x0B49E0 */
    }

    save_sp = r->a[7] - 40u;
    r->a[7] = save_sp;                              /* 0x0B49E4 movem.l d0-d4/a0-a4, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->a[0]);
    wr32(m, save_sp + 24u, r->a[1]);
    wr32(m, save_sp + 28u, r->a[2]);
    wr32(m, save_sp + 32u, r->a[3]);
    wr32(m, save_sp + 36u, r->a[4]);

    {
        int8_t b10 = (int8_t)rd8(m, a0 + 0x10u);    /* 0x0B49E8..0x0B49EC */
        if (b10 >= 0) {
            idx = (int16_t)(int8_t)(0x40 - b10) * 4; /* 0x0B49EE..0x0B49F8 */
            d1 = rd32(m, 0x0000A65Cu + (uint32_t)(int32_t)(int16_t)(idx - 0x100)); /* 0x0B49FC..0x0B4A06 */
            d0 = rd32(m, 0x0000A65Cu + (uint32_t)(int32_t)idx); /* 0x0B4A0A */
            d1 |= 0x80000000u;                      /* 0x0B4A0E bset #$1f, d1 */
        } else {
            idx = (int16_t)(int8_t)(b10 + 0x40) * 4; /* 0x0B4A14..0x0B4A1E */
            d1 = rd32(m, 0x0000A65Cu + (uint32_t)(int32_t)(int16_t)(idx - 0x100)); /* 0x0B4A22..0x0B4A2C */
            d0 = rd32(m, 0x0000A65Cu + (uint32_t)(int32_t)idx); /* 0x0B4A30 */
            d0 |= 0x80000000u;                      /* 0x0B4A34 bset #$1f, d0 */
            d1 |= 0x80000000u;                      /* 0x0B4A38 bset #$1f, d1 */
        }
    }

    a2 = 0x0041CC10u;                               /* 0x0B4A3C lea.l $41cc10.l, a2 */
    wr32(m, a2 + 0x20u, d0);                        /* 0x0B4A42 */
    wr32(m, a2 + 0x28u, 0u);                        /* 0x0B4A46 */
    wr32(m, a2 + 0x24u, d1);                        /* 0x0B4A4A */
    wr32(m, a2 + 0x2Cu, 0u);                        /* 0x0B4A4E */
    wr8(m, a2 + 0u, 0x80u);                         /* 0x0B4A52 */
    wr8(m, a2 + 1u, 0u);                            /* 0x0B4A56 */
    wr16(m, a2 + 0x0Cu, rd16(m, a0 + 0x0Cu));       /* 0x0B4A5A */
    wr16(m, a2 + 0x0Eu, rd16(m, a0 + 0x0Eu));       /* 0x0B4A60 */
    wr8(m, a0 + 0x88u, 0u);                         /* 0x0B4A66 */
    wr8(m, a0 + 0x89u, 0u);                         /* 0x0B4A6A */
    r->d[0] = d0;
    r->a[1] = 0x0000A65Cu;
    r->a[2] = a2;

    d1_loop = 0x000Fu;                              /* 0x0B4A6E move.w #$f, d1 */
    r->d[1] = set_word(r->d[1], d1_loop);

    for (;;) {
        uint16_t d0w;
        uint16_t d3w;

        push_long(m, r, r->d[1]);                   /* 0x0B4A72 movem.l d1, -(a7) */
        if (rd8(m, a0 + 0x89u) == 0u) {             /* 0x0B4A76..0x0B4A7A */
            wr8(m, a0 + 0x89u, 1u);                 /* 0x0B4A7C */
            d0w = (uint16_t)((rd16(m, 0x0041F84Cu) >> 2) & 0x000Eu); /* 0x0B4A82..0x0B4A8A */
        } else {
            d0w = 0x000Fu;                          /* 0x0B4A90 */
        }
        r->d[0] = set_word(r->d[0], d0w);

        for (;;) {
            uint16_t rem;
            r->a[7] -= 12u;                         /* 0x0B4A94 movem.l d0/a0/a2, -(a7) */
            wr32(m, r->a[7] + 0u, r->d[0]);
            wr32(m, r->a[7] + 4u, r->a[0]);
            wr32(m, r->a[7] + 8u, r->a[2]);

            r->a[0] = a2;                           /* 0x0B4A98 movea.l a2, a0 */
            push_long(m, r, 0x000B4A9Eu);           /* 0x0B4A9A bsr.w $b4ebe */
            if ((rc = Pb_0B4EBE(m, r)) < 0) return rc;
            push_long(m, r, 0x000B4AA2u);           /* 0x0B4A9E bsr.w $b39f8 */
            if ((rc = Pb_0B39F8(m, r)) < 0) return rc;

            r->d[0] = rd32(m, r->a[7] + 0u);        /* 0x0B4AA2 movem.l (a7)+, d0/a0/a2 */
            r->a[0] = rd32(m, r->a[7] + 4u);
            r->a[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;

            rem = (uint16_t)(rd16(m, a0 + 0xBAu) - 1u); /* 0x0B4AA6 subi.w #$1, $ba(a0) */
            wr16(m, a0 + 0xBAu, rem);
            if (rem == 0u) {                        /* 0x0B4AAC beq.w $b4c52 */
                r->d[1] = rd32(m, r->a[7]);         /* 0x0B4C52 movem.l (a7)+, d1 */
                r->a[7] += 4u;
                goto pop_outer;                     /* 0x0B4C56 bra.w $b4bc6 */
            }
            d0w = (uint16_t)((uint16_t)r->d[0] - 1u); /* 0x0B4AB0 dbra d0, $b4a94 */
            r->d[0] = set_word(r->d[0], d0w);
            if (d0w == 0xFFFFu) {
                break;
            }
        }

        if (rd8(m, a0 + 0x88u) < 2u) {              /* 0x0B4AB4..0x0B4ABA */
            wr8(m, a0 + 0x88u, (uint8_t)(rd8(m, a0 + 0x88u) + 1u)); /* 0x0B4ABC */
        } else {
            uint32_t save_d1a2 = r->a[7] - 8u;
            uint8_t b2 = rd8(m, a0 + 2u);
            int use_rand_color = 0;

            r->a[7] = save_d1a2;                    /* 0x0B4AC6 movem.l d1/a2, -(a7) */
            wr32(m, save_d1a2 + 0u, r->d[1]);
            wr32(m, save_d1a2 + 4u, r->a[2]);

            if (rd16(m, 0x0041F78Cu) != 0x2000u) {  /* 0x0B4ACA..0x0B4AD2 */
                if (b2 == 0x21u || b2 == 0x22u) {   /* 0x0B4AD4..0x0B4AE2 */
                    uint8_t dir = 0u;               /* 0x0B4AEA clr.b d0 */
                    r->a[1] = rd32(m, 0x0041F694u); /* 0x0B4AE4 */
                    for (;;) {
                        r->d[0] = (r->d[0] & 0xFFFFFF00u) | dir;
                        push_long(m, r, 0x000B4AF2u); /* 0x0B4AEC jsr $b1494.l */
                        sub_0B1494(m, r);
                        if ((uint8_t)r->d[1] < 9u) { /* 0x0B4AF2..0x0B4AF6 */
                            use_rand_color = 1;
                            break;
                        }
                        dir = (uint8_t)(dir + 1u);  /* 0x0B4AFA */
                        if (dir >= 6u) {            /* 0x0B4AFE..0x0B4B02 */
                            break;
                        }
                    }
                    if (!use_rand_color) {
                        if (b2 == 0x21u) {          /* 0x0B4B04..0x0B4B10 */
                            use_rand_color = 1;
                        } else if (b2 == 0x22u) {   /* 0x0B4B14..0x0B4B20 */
                            use_rand_color = 1;
                        }
                    }
                } else {
                    uint8_t dir = 0u;               /* 0x0B4B2A clr.b d0 */
                    r->a[1] = rd32(m, 0x0041F694u); /* 0x0B4B24 */
                    for (;;) {
                        r->d[0] = (r->d[0] & 0xFFFFFF00u) | dir;
                        push_long(m, r, 0x000B4B32u); /* 0x0B4B2C jsr $b1494.l */
                        sub_0B1494(m, r);
                        if ((uint8_t)r->d[1] == b2) { /* 0x0B4B32..0x0B4B36 */
                            use_rand_color = 1;
                            break;
                        }
                        dir = (uint8_t)(dir + 1u);  /* 0x0B4B3A */
                        if (dir >= 6u) {            /* 0x0B4B3E..0x0B4B42 */
                            break;
                        }
                    }
                }
            }

            if (use_rand_color) {                   /* 0x0B4B72 */
                d3w = (uint16_t)((rd16(m, 0x0041F84Cu) & 0x0007u) + 0x0108u);
            } else {                                /* 0x0B4B44 */
                if (b2 == 0x21u || b2 == 0x22u) {
                    d3w = (uint16_t)((rd16(m, 0x0041F84Cu) & 0x0007u) + 0x0108u); /* 0x0B4B4E..0x0B4B60 -> bra $b4b72 */
                } else {
                    uint8_t d1b = (uint8_t)(b2 - 1u); /* 0x0B4B64 subi.b #$1, d1 */
                    d3w = (uint16_t)((int16_t)(int8_t)d1b + 0x0108); /* 0x0B4B68..0x0B4B6C */
                }
            }

            r->d[1] = rd32(m, save_d1a2 + 0u);      /* 0x0B4B80 movem.l (a7)+, d1/a2 */
            r->a[2] = rd32(m, save_d1a2 + 4u);
            r->a[7] = save_d1a2 + 8u;

            {
                uint16_t sx = (uint16_t)(rd16(m, a2 + 0x0Cu) + rd16(m, 0x0041F784u) + 6u); /* 0x0B4B84..0x0B4B8E */
                uint16_t sy = (uint16_t)(rd16(m, a2 + 0x0Eu) + rd16(m, 0x0041F786u) + 6u); /* 0x0B4B92..0x0B4B9C */

                r->d[1] = set_word(r->d[1], sx);
                r->d[2] = set_word(r->d[2], sy);
                r->d[3] = set_word(r->d[3], d3w);

                push_word(m, r, 0x0000u);           /* 0x0B4BA0 move.w #$0, -(a7) */
                push_word(m, r, d3w);               /* 0x0B4BA4 move.w d3, -(a7) */
                push_word(m, r, sy);                /* 0x0B4BA6 move.w d2, -(a7) */
                push_word(m, r, sx);                /* 0x0B4BA8 move.w d1, -(a7) */
                push_word(m, r, 0x0000u);           /* 0x0B4BAA move.w #$0, -(a7) */
                push_long(m, r, 0x0001C93Eu);       /* 0x0B4BAE move.l #$1c93e, -(a7) */
                push_long(m, r, 0x000B4BBAu);       /* 0x0B4BB4 jsr $2a70.l */
                if ((rc = Pb_002A70(m, r)) < 0) return rc;
                r->a[7] += 14u;                     /* 0x0B4BBA lea.l $e(a7), a7 */
            }
        }

        r->d[1] = rd32(m, r->a[7]);                 /* 0x0B4BBE movem.l (a7)+, d1 */
        r->a[7] += 4u;
        d1_loop = (uint16_t)((uint16_t)r->d[1] - 1u); /* 0x0B4BC2 dbra d1, $b4a72 */
        r->d[1] = set_word(r->d[1], d1_loop);
        if (d1_loop == 0xFFFFu) {
            break;
        }
    }

pop_outer:
    r->d[0] = rd32(m, save_sp + 0u);                /* 0x0B4BC6 movem.l (a7)+, d0-d4/a0-a4 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->a[0] = rd32(m, save_sp + 20u);
    r->a[1] = rd32(m, save_sp + 24u);
    r->a[2] = rd32(m, save_sp + 28u);
    r->a[3] = rd32(m, save_sp + 32u);
    r->a[4] = rd32(m, save_sp + 36u);
    r->a[7] = save_sp + 40u;
    r->a[7] += 4u;                                  /* 0x0B4BCA rts */
    return 0;
}

/* Local fix for Pb_0ACFDA: 0x0AD22A and 0x0AD2BE call 0x0ADFE2 (flip=0), whereas pb_0ACFDA.c passes 1. */
static int sub_0ACFDA_ae092(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = rd32(m, 0x000C80DCu + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[2] * 4));
    uint16_t d2w = rd16(m, a1);

    if (d2w == 0xFFFFu) {
        r->d[2] = (uint32_t)(uint16_t)((uint16_t)rd8(m, a0 + 2u) - 1u + 0x0108u);
    } else {
        r->d[2] = set_word(r->d[2], d2w);
    }
    a1 += 4u;
    r->a[1] = rd32(m, a1 + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[3] * 4));
    r->a[7] += 4u;
    return 0;
}

static int sub_0ACFDA_ae0be(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = rd32(m, 0x000C80DCu + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[2] * 4));
    uint16_t d2w = rd16(m, a1);

    if (d2w == 0xFFFFu) {
        r->d[2] = (uint32_t)(uint16_t)((uint16_t)rd8(m, a0 + 2u) - 1u + 0x0108u);
    } else {
        r->d[2] = set_word(r->d[2], d2w);
    }
    a1 += 4u;
    r->a[1] = rd32(m, a1);
    r->a[7] += 4u;
    return 0;
}

static int sub_0ACFDA_ae008(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0, d1;

    r->a[7] -= 16u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);

    d0 = (uint16_t)(r->d[0] + rd16(m, 0x0041F784u));
    d1 = (uint16_t)(r->d[1] + rd16(m, 0x0041F786u));
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);

    push_word(m, r, (uint16_t)r->d[3]);
    push_word(m, r, (uint16_t)r->d[2]);
    push_word(m, r, d1);
    push_word(m, r, d0);
    push_word(m, r, 0u);
    push_long(m, r, r->a[1]);
    push_long(m, r, 0x000AE02Cu);
    if (Pb_002A70(m, r) < 0)
        return -1;
    r->a[7] += 14u;

    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] += 4u;
    return 0;
}

static int sub_0ACFDA_adfe2_flip(const f3mem_t *m, f3regs_t *r, uint8_t flip, uint32_t ret_addr)
{
    push_long(m, r, r->d[3]);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | flip;
    push_long(m, r, ret_addr);
    if (sub_0ACFDA_ae008(m, r) < 0)
        return -1;
    r->d[3] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;
    return 0;
}

static int sub_0ACFDA_draw_char(const f3mem_t *m, f3regs_t *r, uint32_t tbl,
                                uint16_t x_normal, uint16_t x_flip, uint16_t y,
                                uint32_t ret1, uint32_t ret2)
{
    uint32_t a2 = tbl;
    uint16_t mode = rd16(m, 0x0041F76Cu);
    uint16_t d0w, d2w;

    d0w = (mode == 2u || mode == 3u) ? rd16(m, 0x0041F77Cu) : rd16(m, 0x0041F782u);
    d0w = (uint16_t)(d0w << 1);
    a2 += (uint32_t)(int32_t)(int16_t)d0w;
    r->a[2] = a2;

    if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {
        d0w = x_normal;
        if (rd16(m, 0x0041F76Eu) == 1u)
            d0w = (uint16_t)(d0w + 0x0048u);
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], y);
        r->d[2] = set_word(r->d[2], rd16(m, a2));
        push_long(m, r, ret1);
        sub_0ACFDA_ae0be(m, r);
        push_long(m, r, ret2);
        if (sub_0ACFDA_adfe2_flip(m, r, 0u, 0x000ADFEAu) < 0)
            return -1;
    } else {
        d0w = x_flip;
        if (rd16(m, 0x0041F76Eu) == 1u)
            d0w = (uint16_t)(d0w + 0x0048u);
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], y);
        d2w = (uint16_t)(rd16(m, a2) + 1u);
        r->d[2] = set_word(r->d[2], d2w);
        push_long(m, r, (uint32_t)(ret1 + 0x2Au));
        sub_0ACFDA_ae0be(m, r);
        push_long(m, r, (uint32_t)(ret2 + 0x2Au));
        if (sub_0ACFDA_adfe2_flip(m, r, 0u, 0x000ADFEAu) < 0)
            return -1;
    }

    r->a[7] += 4u;
    return 0;
}

static int sub_0ACFDA_fixed(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d2w = 0x001Bu;
    uint32_t a2 = 0x000AD0BAu;
    uint16_t mode = rd16(m, 0x0041F76Cu);
    uint16_t d0w, d3w;
    uint8_t d3b;

    r->a[7] -= 20u;
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    wr32(m, r->a[7] + 16u, r->a[4]);

    /* 0x0ACFF4 */
    push_long(m, r, 0x000ACFE2u);
    r->d[0] = set_word(r->d[0], 0x0008u);
    r->d[1] = set_word(r->d[1], 0x009Du);
    if (rd16(m, 0x0041F76Eu) == 1u)
        d2w = 0x002Bu;
    r->d[2] = set_word(r->d[2], d2w);
    push_long(m, r, 0x000AD014u);
    sub_0ACFDA_ae0be(m, r);
    push_long(m, r, 0x000AD01Au);
    if (sub_0ACFDA_adfe2_flip(m, r, 0u, 0x000ADFEAu) < 0)
        return -1;
    r->a[7] += 4u;

    /* 0x0AD01C */
    push_long(m, r, 0x000ACFE6u);
    d0w = (mode == 2u || mode == 3u) ? rd16(m, 0x0041F77Cu) : rd16(m, 0x0041F782u);
    d0w = (uint16_t)(d0w << 3);
    a2 += (uint32_t)(int32_t)(int16_t)d0w;
    r->a[2] = a2;
    d3b = (uint8_t)(rd8(m, a0 + 0x10u) + 0x40u);
    while (d3b >= 9u) {
        d3b = (uint8_t)(d3b - 9u);
    }
    d3w = (uint16_t)(int16_t)(int8_t)d3b;
    r->d[3] = set_word(r->d[3], d3w);
    if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {
        r->d[2] = set_word(r->d[2], rd16(m, a2 + 6u));
        push_long(m, r, 0x000AD072u);
        sub_0ACFDA_ae092(m, r);
        d0w = rd16(m, a2);
        if (rd16(m, 0x0041F76Eu) == 1u)
            d0w = (uint16_t)(d0w + 0x0048u);
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], rd16(m, a2 + 4u));
        push_long(m, r, 0x000AD08Cu);
        if (sub_0ACFDA_adfe2_flip(m, r, 0u, 0x000ADFEAu) < 0)
            return -1;
    } else {
        r->d[2] = set_word(r->d[2], (uint16_t)(rd16(m, a2 + 6u) + 1u));
        push_long(m, r, 0x000AD09Cu);
        sub_0ACFDA_ae092(m, r);
        d0w = rd16(m, a2 + 2u);
        if (rd16(m, 0x0041F76Eu) == 1u)
            d0w = (uint16_t)(d0w + 0x0048u);
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], rd16(m, a2 + 4u));
        push_long(m, r, 0x000AD0B8u);
        if (sub_0ACFDA_adfe2_flip(m, r, 1u, 0x000ADFFEu) < 0)
            return -1;
    }
    r->a[7] += 4u;

    /* 0x0AD1AC */
    push_long(m, r, 0x000ACFEAu);
    if (sub_0ACFDA_draw_char(m, r, 0x000AD232u, 0x005Cu, 0x0014u, 0x00AEu,
                             0x000AD200u, 0x000AD206u) < 0)
        return -1;

    /* 0x0AD240 */
    push_long(m, r, 0x000ACFEEu);
    if (sub_0ACFDA_draw_char(m, r, 0x000AD2C6u, 0x0058u, 0x0018u, 0x00C6u,
                             0x000AD294u, 0x000AD29Au) < 0)
        return -1;

    r->a[0] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0A8FC4: run player active-state sequence (queue, board, aim, fire, drop, pop, preview). */
static int sub_0A8FC4(const f3mem_t *m, f3regs_t *r)
{
    int rc;
    uint16_t mode = rd16(m, 0x0041F772u);

    if (mode == 1u || mode == 2u) {                 /* 0x0A8FC4..0x0A8FD6 */
        push_long(m, r, 0x000A9020u);               /* 0x0A901A jsr $a9e06.l (no capture reaches it yet, not counted) */
        if ((rc = sub_0A9E06(m, r)) < 0) return rc;
        push_long(m, r, 0x000A9026u);               /* 0x0A9020 jsr $acfda.l (no capture reaches it yet, not counted) */
        if ((rc = sub_0ACFDA_fixed(m, r)) < 0) return rc;
        push_long(m, r, 0x000A902Cu);               /* 0x0A9026 jsr $abbf2.l (no capture reaches it yet, not counted) */
        if ((rc = Pb_0ABBF2(m, r)) < 0) return rc;
        push_long(m, r, 0x000A9030u);               /* 0x0A902C bsr.w $ad0ec (no capture reaches it yet, not counted) */
        if ((rc = Pb_0AD0EC(m, r)) < 0) return rc;
        push_long(m, r, 0x000A9036u);               /* 0x0A9030 jsr $abce6.l (no capture reaches it yet, not counted) */
        if ((rc = Pb_0ABCE6(m, r)) < 0) return rc;
        push_long(m, r, 0x000A903Cu);               /* 0x0A9036 jsr $b497a.l (no capture reaches it yet, not counted) */
        if ((rc = sub_0B497A(m, r)) < 0) return rc;
        push_long(m, r, 0x000A9042u);               /* 0x0A903C jsr $abdae.l (no capture reaches it yet, not counted) */
        if ((rc = Pb_0ABDAE(m, r)) < 0) return rc;
        push_long(m, r, 0x000A9048u);               /* 0x0A9042 jsr $acd18.l (no capture reaches it yet, not counted) */
        if ((rc = Pb_0ACD18(m, r)) < 0) return rc;
        push_long(m, r, 0x000A904Eu);               /* 0x0A9048 jsr $acfb6.l (no capture reaches it yet, not counted) */
        if ((rc = Pb_0ACFB6(m, r)) < 0) return rc;
        push_long(m, r, 0x000A9054u);               /* 0x0A904E jsr $afa34.l (no capture reaches it yet, not counted) */
        if ((rc = Pb_0AFA34(m, r)) < 0) return rc;
        push_long(m, r, 0x000A905Au);               /* 0x0A9054 jsr $a9f80.l (no capture reaches it yet, not counted) */
        if ((rc = Pb_0A9F80(m, r)) < 0) return rc;
        r->a[7] += 4u;                              /* 0x0A905A rts (no capture reaches it yet, not counted) */
        return 0;
    }

    push_long(m, r, 0x000A8FDEu);                   /* 0x0A8FD8 jsr $a9e06.l */
    if ((rc = sub_0A9E06(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8FE4u);                   /* 0x0A8FDE jsr $acfda.l */
    if ((rc = sub_0ACFDA_fixed(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8FE8u);                   /* 0x0A8FE4 bsr.w $ad0ec */
    if ((rc = Pb_0AD0EC(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8FEEu);                   /* 0x0A8FE8 jsr $abce6.l */
    if ((rc = Pb_0ABCE6(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8FF4u);                   /* 0x0A8FEE jsr $b497a.l */
    if ((rc = sub_0B497A(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8FFAu);                   /* 0x0A8FF4 jsr $abdae.l */
    if ((rc = Pb_0ABDAE(m, r)) < 0) return rc;
    push_long(m, r, 0x000A9000u);                   /* 0x0A8FFA jsr $acd18.l */
    if ((rc = Pb_0ACD18(m, r)) < 0) return rc;
    push_long(m, r, 0x000A9006u);                   /* 0x0A9000 jsr $acfb6.l */
    if ((rc = Pb_0ACFB6(m, r)) < 0) return rc;
    push_long(m, r, 0x000A900Cu);                   /* 0x0A9006 jsr $abbf2.l */
    if ((rc = Pb_0ABBF2(m, r)) < 0) return rc;
    push_long(m, r, 0x000A9012u);                   /* 0x0A900C jsr $afa34.l */
    if ((rc = Pb_0AFA34(m, r)) < 0) return rc;
    push_long(m, r, 0x000A9018u);                   /* 0x0A9012 jsr $a9f80.l */
    if ((rc = Pb_0A9F80(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x0A9018 rts */
    return 0;
}

int Pb_0A1FBE(const f3mem_t *m, f3regs_t *r)
{
    int rc;
    int seg = 0;

    /* Reachable via MODE=seg mid-routine injection for 0x0A2024 (41F76C==3 check). */
    switch (r->pc) {
    case 0x000A2024u: seg = 1; goto L_0A2024;
    default: break;
    }

    if ((rd8(m, 0x0041F837u) & 0x01u) == 0u) {      /* 0x0A1FBE..0x0A1FC6 btst.b #$0, $41f837.l ; bne.b $a1ff2 */
        uint8_t b;
        wr8(m, 0x0041F83Du, (uint8_t)(rd8(m, 0x0041F83Du) | 0x10u)); /* 0x0A1FC8 bset.b #$4, $41f83d.l */
        r->a[0] = 0x00413510u;                      /* 0x0A1FD0 lea.l $413510.l, a0 */
        wr8(m, 0x0041F851u, (uint8_t)(rd8(m, 0x0041F851u) + 1u)); /* 0x0A1FD6 addi.b #$1, $41f851.l */
        b = rd8(m, 0x0041F853u);                    /* 0x0A1FDE addi.b #$1, $41f853.l */
        if (b == 0xFFu) {                           /* 0x0A1FE6 bcc.b $a2024 */
            wr8(m, 0x0041F853u, 0xFFu);             /* 0x0A1FE8 move.b #$ff, $41f853.l */
            goto L_0A2024;                          /* 0x0A1FF0 bra.b $a2024 */
        }
        wr8(m, 0x0041F853u, (uint8_t)(b + 1u));
        goto L_0A2024;
    } else if ((rd8(m, 0x0041F836u) & 0x01u) == 0u) { /* 0x0A1FF2..0x0A1FFA btst.b #$0, $41f836.l ; bne.b $a2024 */
        uint8_t b;
        wr8(m, 0x0041F83Cu, (uint8_t)(rd8(m, 0x0041F83Cu) | 0x10u)); /* 0x0A1FFC bset.b #$4, $41f83c.l */
        r->a[0] = 0x00413410u;                      /* 0x0A2004 lea.l $413410.l, a0 */
        wr8(m, 0x0041F850u, (uint8_t)(rd8(m, 0x0041F850u) + 1u)); /* 0x0A200A addi.b #$1, $41f850.l */
        b = rd8(m, 0x0041F852u);                    /* 0x0A2012 addi.b #$1, $41f852.l */
        if (b == 0xFFu) {                           /* 0x0A201A bcc.b $a2024 */
            wr8(m, 0x0041F852u, 0xFFu);             /* 0x0A201C move.b #$ff, $41f852.l */
        } else {
            wr8(m, 0x0041F852u, (uint8_t)(b + 1u));
        }
    }

L_0A2024:
    if (rd16(m, 0x0041F76Cu) == 3u) {               /* 0x0A2024..0x0A202C cmpi.w #$3, $41f76c.l ; bne.b $a2062 */
        uint8_t p = rd8(m, 0x0041F85Eu);
        if (p == 1u) {                              /* 0x0A202E..0x0A2036 cmpi.b #$1, $41f85e.l ; bne.b $a2044 */
            if ((rd8(m, 0x0041F83Cu) & 0x10u) != 0u) { /* 0x0A2038..0x0A2040 btst.b #$4, $41f83c.l ; bne.b $a205a */
                wr16(m, 0x0041F7F2u, 0x00B3u);      /* 0x0A205A move.w #$b3, $41f7f2.l */
            } else {
                goto L_0A2062;                      /* 0x0A2042 bra.b $a2062 */
            }
        } else if (p == 2u) {                       /* 0x0A2044..0x0A204C cmpi.b #$2, $41f85e.l ; bne.b $a2062 */
            if ((rd8(m, 0x0041F83Du) & 0x10u) != 0u) { /* 0x0A204E..0x0A2056 btst.b #$4, $41f83d.l ; bne.b $a205a */
                wr16(m, 0x0041F7F2u, 0x00B3u);      /* 0x0A205A move.w #$b3, $41f7f2.l */
            } else {
                goto L_0A2062;                      /* 0x0A2058 bra.b $a2062 */
            }
        }
    }

L_0A2062:
    if (seg) {
        r->pc = 0x000A2062u;
        return 0;
    }
    push_long(m, r, 0x000A2068u);                   /* 0x0A2062 jsr $a636c.l */
    if ((rc = Pb_0A636C(m, r)) < 0) return rc;
    push_long(m, r, 0x000A206Eu);                   /* 0x0A2068 jsr $a5c7c.l */
    if ((rc = Pb_0A5C7C(m, r)) < 0) return rc;
    push_long(m, r, 0x000A2074u);                   /* 0x0A206E jsr $a5df4.l */
    if ((rc = Pb_0A5DF4(m, r)) < 0) return rc;

    wr16(m, 0x0041F7DAu, 0u);                       /* 0x0A2074 clr.w $41f7da.l */
    wr16(m, 0x0041F774u, (uint16_t)(rd16(m, 0x0041F774u) + 1u)); /* 0x0A207A addi.w #$1, $41f774.l */

    push_long(m, r, 0x000A2088u);                   /* 0x0A2082 jsr $a905c.l */
    if ((rc = Pb_0A905C(m, r)) < 0) return rc;
    push_long(m, r, 0x000A208Eu);                   /* 0x0A2088 jsr $a81e8.l */
    if ((rc = Pb_0A81E8(m, r)) < 0) return rc;
    push_long(m, r, 0x000A2094u);                   /* 0x0A208E jsr $afea6.l */
    if ((rc = Pb_0AFEA6(m, r)) < 0) return rc;
    push_long(m, r, 0x000A209Au);                   /* 0x0A2094 jsr $b5072.l */
    if ((rc = Pb_0B5072(m, r)) < 0) return rc;
    push_long(m, r, 0x000A20A0u);                   /* 0x0A209A jsr $b2362.l */
    if ((rc = Pb_0B2362(m, r)) < 0) return rc;
    push_long(m, r, 0x000A20A6u);                   /* 0x0A20A0 jsr $a8fc4.l */
    if ((rc = sub_0A8FC4(m, r)) < 0) return rc;
    push_long(m, r, 0x000A20ACu);                   /* 0x0A20A6 jsr $b462e.l */
    if ((rc = Pb_0B462E(m, r)) < 0) return rc;
    push_long(m, r, 0x000A20B2u);                   /* 0x0A20AC jsr $a8436.l */
    if ((rc = Pb_0A8436(m, r)) < 0) return rc;
    push_long(m, r, 0x000A20B8u);                   /* 0x0A20B2 jsr $a829e.l */
    if ((rc = Pb_0A829E(m, r)) < 0) return rc;
    push_long(m, r, 0x000A20BEu);                   /* 0x0A20B8 jsr $afea6.l */
    if ((rc = Pb_0AFEA6(m, r)) < 0) return rc;
    push_long(m, r, 0x000A20C4u);                   /* 0x0A20BE jsr $b5096.l */
    if ((rc = Pb_0B5096(m, r)) < 0) return rc;
    push_long(m, r, 0x000A20CAu);                   /* 0x0A20C4 jsr $b2362.l */
    if ((rc = Pb_0B2362(m, r)) < 0) return rc;
    push_long(m, r, 0x000A20D0u);                   /* 0x0A20CA jsr $a8fc4.l */
    if ((rc = sub_0A8FC4(m, r)) < 0) return rc;
    push_long(m, r, 0x000A20D6u);                   /* 0x0A20D0 jsr $b462e.l */
    if ((rc = Pb_0B462E(m, r)) < 0) return rc;
    push_long(m, r, 0x000A20DCu);                   /* 0x0A20D6 jsr $a8474.l */
    if ((rc = Pb_0A8474(m, r)) < 0) return rc;
    push_long(m, r, 0x000A20E2u);                   /* 0x0A20DC jsr $aa012.l */
    if ((rc = Pb_0AA012(m, r)) < 0) return rc;
    push_long(m, r, 0x000A20E8u);                   /* 0x0A20E2 jsr $aadec.l */
    if ((rc = Pb_0AADEC(m, r)) < 0) return rc;
    push_long(m, r, 0x000A20ECu);                   /* 0x0A20E8 bsr.w $a2d66 */
    if ((rc = Pb_0A2D66(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x0A20EC rts */
    return 0;
}
