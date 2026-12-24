/* ROM 0x096D1A: dispatch sound-command script by ID (SP+4) to DPRAM 0xC00000 ring buffer. */
#include "kk_auto.h"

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
    Kk_096C5C(m, r);

    wr16(m, pkt + 0u, 0x0486u);                       /* 0x096E06..0x096E10 */
    wr8(m, pkt + 2u, rd8(m, a0));
    wr8(m, pkt + 3u, rd8(m, a0 + 1u));
    r->a[2] = pkt + 4u;
    push_long(m, r, 0x00096E18u);                     /* 0x096E14 bsr.w $96c5c */
    Kk_096C5C(m, r);

    wr16(m, pkt + 0u, 0x0488u);                       /* 0x096E18..0x096E22 */
    wr8(m, pkt + 2u, rd8(m, a0));
    wr8(m, pkt + 3u, rd8(m, a0 + 2u));
    r->a[2] = pkt + 4u;
    push_long(m, r, 0x00096E2Au);                     /* 0x096E26 bsr.w $96c5c */
    Kk_096C5C(m, r);

    r->a[7] += 4u;                                    /* 0x096E2A rts */
    return 0;
}

int Kk_096D1A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t id, max_id, d1w, cmd_type;
    uint32_t a1, a0;

    if (rd8(m, a5 + 0x13C6u) != 0u) {                 /* 0x096D1A..0x096D1E tst.b $13c6(a5) ; beq.b $96d22 */
        /* 0x096D20 */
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
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x00096D6Cu + (uint32_t)cmd_type * 2u) & 0xFFFFu; /* 0x096D54..0x096D5A move.w $96d6c(pc,d0.w*2),d0 ; nop ; nop */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], max_id);

    push_long(m, r, 0x00096D60u);                     /* 0x096D5C jsr $96d6c(pc, d0.w) */
    switch (cmd_type) {
    case 0u:
        Kk_096D76(m, r);
        break;
    case 1u:
        sKk_096DE8(m, r);
        break;
    case 2u:
        Kk_096E2C(m, r);
        break;
    case 3u:
        Kk_096EBC(m, r);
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
