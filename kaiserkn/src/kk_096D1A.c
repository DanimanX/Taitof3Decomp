/* ROM 0x096D1A: dispatch sound-command script by ID (SP+4) to DPRAM 0xC00000 ring buffer. */
#include "kk_auto.h"

/* 0x096C5C (no capture reaches it yet, not counted): copy length-prefixed command packet from A5+0x76A2 into DPRAM ring buffer (A1 + D1.w & 0x3FF). */
static int sKk_096C5C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a2 = r->a[5] + 0x76A2u;                  /* 0x096C5C lea.l $76a2(a5), a2 */
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d0w = (uint16_t)rd8(m, a2);              /* 0x096C60..0x096C62 moveq #$0, d0 ; move.b (a2)+, d0 */
    a2 += 1u;

    wr8(m, a1 + (int32_t)(int16_t)d1w, (uint8_t)d0w); /* 0x096C64 move.b d0, (a1, d1.w) */
    d0w = (uint16_t)(d0w - 1u);                       /* 0x096C68 subq.w #$1, d0 */
    for (;;) {                                        /* 0x096C6A bra.b $96c70 */
        d1w = (uint16_t)((d1w + 1u) & 0x03FFu);       /* 0x096C70..0x096C72 addq.w #$1, d1 ; andi.w #$3ff, d1 */
        d0w = (uint16_t)(d0w - 1u);                   /* 0x096C76 dbra d0, $96c6c */
        if (d0w == 0xFFFFu) {
            break;
        }
        wr8(m, a1 + (int32_t)(int16_t)d1w, rd8(m, a2)); /* 0x096C6C move.b (a2)+, (a1, d1.w) */
        a2 += 1u;
    }

    r->a[2] = a2;
    r->d[0] = 0x0000FFFFu;
    r->d[1] = set_word(r->d[1], d1w);
    r->a[7] += 4u;                                    /* 0x096C7A rts */
    return 0;
}

/* 0x096D76 (no capture reaches it yet, not counted): sound script command type 0 (set channel & send 0x0381 + 0x0486 packets). */
static int sKk_096D76(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a5 = r->a[5];
    uint8_t b0 = rd8(m, a0);
    uint32_t d0 = b0;                                 /* 0x096D76..0x096D78 moveq #0, d0 ; move.b (a0), d0 */
    uint32_t pkt = a5 + 0x76A2u;

    if ((b0 & 0x80u) == 0u) {                         /* 0x096D7A bmi.b $96da6 */
        wr8(m, a5 + 0x7622u + d0, b0);                /* 0x096D7C..0x096D80 */

        wr16(m, pkt + 0u, 0x0381u);                   /* 0x096D84..0x096D8C */
        wr8(m, pkt + 2u, b0);
        r->d[0] = d0;
        r->a[2] = pkt + 3u;
        push_long(m, r, 0x00096D92u);                 /* 0x096D8E bsr.w $96c5c */
        sKk_096C5C(m, r);

        wr16(m, pkt + 0u, 0x0486u);                   /* 0x096D92..0x096D9C */
        wr8(m, pkt + 2u, rd8(m, a0));
        wr8(m, pkt + 3u, rd8(m, a0 + 1u));
        r->a[2] = pkt + 4u;
        push_long(m, r, 0x00096DA4u);                 /* 0x096DA0 bsr.w $96c5c */
        sKk_096C5C(m, r);

        r->a[7] += 4u;                                /* 0x096DA4 rts */
        return 0;
    }

    d0 &= 0x7Fu;                                      /* 0x096DA6 andi.b #$7f, d0 */
    wr8(m, a5 + 0x7622u + d0, b0);                    /* 0x096DAA..0x096DAE */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)d0;  /* 0x096DB2 move.b d0, d2 */

    wr16(m, pkt + 0u, 0x0381u);                       /* 0x096DB4..0x096DBC */
    wr8(m, pkt + 2u, b0);
    r->d[0] = d0;
    r->a[2] = pkt + 3u;
    push_long(m, r, 0x00096DC2u);                     /* 0x096DBE bsr.w $96c5c */
    sKk_096C5C(m, r);

    wr16(m, pkt + 0u, 0x0486u);                       /* 0x096DC2..0x096DCC */
    wr8(m, pkt + 2u, rd8(m, a0));
    wr8(m, pkt + 3u, rd8(m, a0 + 1u));
    r->a[2] = pkt + 4u;
    push_long(m, r, 0x00096DD4u);                     /* 0x096DD0 bsr.w $96c5c */
    sKk_096C5C(m, r);

    wr16(m, pkt + 0u, 0x0486u);                       /* 0x096DD4..0x096DDE */
    wr8(m, pkt + 2u, (uint8_t)r->d[2]);
    wr8(m, pkt + 3u, rd8(m, a0 + 1u));
    r->a[2] = pkt + 4u;
    push_long(m, r, 0x00096DE6u);                     /* 0x096DE2 bsr.w $96c5c */
    sKk_096C5C(m, r);

    r->a[7] += 4u;                                    /* 0x096DE6 rts */
    return 0;
}

/* 0x096DE8: sound script command type 1; no script of the ROM table 10D460 has it, the capture uses scripts in RAM (set channel & send 0x0381, 0x0486, 0x0488 packets). */
static int sKk_096DE8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a5 = r->a[5];
    uint8_t b0 = rd8(m, a0);
    uint32_t d0 = b0 & 0x7Fu;                         /* 0x096DE8..0x096DEC */
    uint32_t pkt = a5 + 0x76A2u;

    wr8(m, a5 + 0x7622u + d0, b0);                    /* 0x096DF0..0x096DF4 */

    wr16(m, pkt + 0u, 0x0381u);                       /* 0x096DF8..0x096E00 */
    wr8(m, pkt + 2u, b0);
    r->d[0] = d0;
    r->a[2] = pkt + 3u;
    push_long(m, r, 0x00096E06u);                     /* 0x096E02 bsr.w $96c5c */
    sKk_096C5C(m, r);

    wr16(m, pkt + 0u, 0x0486u);                       /* 0x096E06..0x096E10 */
    wr8(m, pkt + 2u, rd8(m, a0));
    wr8(m, pkt + 3u, rd8(m, a0 + 1u));
    r->a[2] = pkt + 4u;
    push_long(m, r, 0x00096E18u);                     /* 0x096E14 bsr.w $96c5c */
    sKk_096C5C(m, r);

    wr16(m, pkt + 0u, 0x0488u);                       /* 0x096E18..0x096E22 */
    wr8(m, pkt + 2u, rd8(m, a0));
    wr8(m, pkt + 3u, rd8(m, a0 + 2u));
    r->a[2] = pkt + 4u;
    push_long(m, r, 0x00096E2Au);                     /* 0x096E26 bsr.w $96c5c */
    sKk_096C5C(m, r);

    r->a[7] += 4u;                                    /* 0x096E2A rts */
    return 0;
}

/* 0x096EBC (no capture reaches it yet, not counted): copy raw length-prefixed command bytes from A0 into DPRAM ring buffer (A1 + D1.w & 0x3FF). */
static int sKk_096EBC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t cnt = (uint16_t)rd8(m, a0);              /* 0x096EBC..0x096EBE moveq #0, d0 ; move.b (a0)+, d0 */

    a0 += 1u;
    for (;;) {                                        /* 0x096EC0 bra.b $96ecc */
        cnt = (uint16_t)(cnt - 1u);                   /* 0x096ECC dbra d0, $96ec2 */
        if (cnt == 0xFFFFu) {
            break;
        }
        wr8(m, a1 + (int32_t)(int16_t)d1w, rd8(m, a0)); /* 0x096EC2 move.b (a0)+, (a1, d1.w) */
        a0 += 1u;
        d1w = (uint16_t)((d1w + 1u) & 0x03FFu);       /* 0x096EC6..0x096EC8 */
    }

    r->a[0] = a0;
    r->d[0] = 0x0000FFFFu;
    r->d[1] = set_word(r->d[1], d1w);
    r->a[7] += 4u;                                    /* 0x096ED0 rts */
    return 0;
}

int Kk_096D1A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t id, max_id, d1w, cmd_type;
    uint32_t a1, a0;

    if (rd8(m, a5 + 0x13C6u) != 0u) {                 /* 0x096D1A..0x096D1E tst.b $13c6(a5) ; beq.b $96d22 */
        /* 0x096D20 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }

    r->a[7] = sp - 24u;                               /* 0x096D22 movem.l d0-d2/a0-a2, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);
    wr32(m, r->a[7] + 20u, r->a[2]);

    if (rd8(m, a5 + 0x7620u) != 0u) {                 /* 0x096D26..0x096D2A tst.b $7620(a5) ; bne.b $96d66 */
        goto done;
    }

    id = rd16(m, sp + 4u);                            /* 0x096D2C move.w $1c(a7), d0 */
    if ((int16_t)id < 0) {                            /* 0x096D30 bmi.b $96d66 */
        goto done;
    }
    max_id = rd16(m, 0x0010DCB8u);                    /* 0x096D32 move.w $10dcb8.l, d2 */
    if ((int16_t)id > (int16_t)max_id) {              /* 0x096D38..0x096D3A cmp.w d2, d0 ; bgt.b $96d66 */
        goto done;
    }

    a1 = 0x00C00000u;                                 /* 0x096D3C lea.l $c00000.l, a1 */
    d1w = (uint16_t)(rd16(m, a1 + 0x0480u) >> 1);     /* 0x096D42..0x096D46 move.w $480(a1), d1 ; lsr.w #$1, d1 */
    a0 = rd32(m, a5 + 0x761Cu);                       /* 0x096D48 movea.l $761c(a5), a0 */
    a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)id * 4u); /* 0x096D4C movea.l (a0, d0.w * 4), a0 */
    cmd_type = (uint16_t)rd8(m, a0);                  /* 0x096D50..0x096D52 moveq #0, d0 ; move.b (a0)+, d0 */
    a0 += 1u;

    r->a[0] = a0;
    r->a[1] = a1;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x00096D6Cu + (uint32_t)cmd_type * 2u) & 0xFFFFu; /* 0x096D54 */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], max_id);

    push_long(m, r, 0x00096D60u);                     /* 0x096D5C jsr $96d6c(pc, d0.w) */
    switch (cmd_type) {
    case 0u:
        sKk_096D76(m, r);
        break;
    case 1u:
        sKk_096DE8(m, r);
        break;
    case 2u:
        Kk_096E2C(m, r);
        break;
    case 3u:
        sKk_096EBC(m, r);
        break;
    case 4u:
        /* 0x096ED2 rts: command type 4, only with a script in RAM too */
        r->a[7] += 4u;
        break;
    default:
        return -1;
    }

    d1w = (uint16_t)((uint16_t)r->d[1] << 1);         /* 0x096D60 add.w d1, d1 */
    wr16(m, a1 + 0x0480u, d1w);                       /* 0x096D62 move.w d1, $480(a1) */

done:
    r->d[0] = rd32(m, r->a[7] + 0u);                  /* 0x096D66 movem.l (a7)+, d0-d2/a0-a2 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[7] = sp + 4u;                                /* 0x096D6A rts */
    return 0;
}
