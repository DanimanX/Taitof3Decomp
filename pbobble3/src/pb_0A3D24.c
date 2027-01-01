/* ROM 0x0A3D24: execute ending/intermission script command (opcodes 0x00..0x0D/0xFF) on channel D0.w using script A1 and state struct A2. */
#include "pb_auto.h"

static int call_002FF4(const f3mem_t *m, f3regs_t *r, uint32_t ret_addr)
{
    push_long(m, r, ret_addr);                      /* jsr $2ff4.l */
    push_long(m, r, r->a[6]);                       /* 0x002FF4 link.w a6, #$0 */
    r->a[6] = r->a[7];
    return Pb_002FF8(m, r);                         /* 0x002FF8..0x00301E */
}

static int call_002E0E(const f3mem_t *m, f3regs_t *r, uint16_t pal, uint32_t ptr, uint32_t ret_addr)
{
    push_word(m, r, 0x0010u);
    push_word(m, r, pal);
    push_long(m, r, ptr);
    push_long(m, r, ret_addr);
    if (Pb_002E0E(m, r) < 0) {
        return -1;
    }
    r->a[7] += 8u;
    return 0;
}

static int call_0053A0(const f3mem_t *m, f3regs_t *r, uint16_t flags, uint32_t vram_addr, uint32_t a3, uint32_t ret_addr)
{
    push_word(m, r, 0u);
    push_word(m, r, 0u);
    push_word(m, r, 0u);
    push_word(m, r, flags);
    push_long(m, r, vram_addr);
    push_long(m, r, a3);
    push_long(m, r, ret_addr);
    if (Pb_0053A0(m, r) < 0) {
        return -1;
    }
    r->a[7] += 16u;
    return 0;
}

static int call_fade_in(const f3mem_t *m, f3regs_t *r, uint16_t ch, uint32_t *d0, uint32_t *d1,
                        uint32_t *a0, uint32_t *a1, uint32_t *a3, uint32_t ret_addr)
{
    uint32_t save_d0;

    push_long(m, r, *d0);
    save_d0 = r->a[7];
    push_word(m, r, 0x0010u);
    push_word(m, r, (uint16_t)*d1);
    push_word(m, r, (uint16_t)(0x0020u + ch));
    push_long(m, r, *a3);
    r->d[1] = *d1;
    r->a[1] = *a1;
    r->a[3] = *a3;
    if (call_002FF4(m, r, ret_addr) < 0) {
        return -1;
    }
    r->a[7] += 10u;
    *d0 = rd32(m, save_d0);
    r->a[7] += 4u;
    *d1 = r->d[1];
    *a0 = r->a[0];
    *a1 = r->a[1];
    *a3 = r->a[3];
    return 0;
}

static int call_fade_out(const f3mem_t *m, f3regs_t *r, uint16_t ch, uint32_t *d0, uint32_t d1,
                         uint32_t a1, uint32_t a3, uint32_t *a0, uint32_t ret_addr)
{
    uint32_t save_d0;

    push_long(m, r, *d0);
    save_d0 = r->a[7];
    push_word(m, r, 0x0010u);
    push_word(m, r, (uint16_t)d1);
    push_word(m, r, (uint16_t)(0x0020u + ch));
    push_long(m, r, a3);
    r->d[1] = d1;
    r->a[1] = a1;
    r->a[3] = a3;
    push_long(m, r, ret_addr);
    if (Pb_003020(m, r) < 0) {
        return -1;
    }
    r->a[7] += 10u;
    *d0 = rd32(m, save_d0);
    r->a[7] += 4u;
    *a0 = r->a[0];
    return 0;
}

/* ROM 0x0A4554: draw NUL-terminated string A1 at (D1.w, D2.w) using font style 4 via Pb_0A9326 and Pb_002A70. */
static int pb_0A4554(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = set_word(r->d[0], 0u);            /* 0x0A4554 clr.w d0 */
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t d3 = r->d[3];
    uint32_t a1 = r->a[1];

    for (;;) {
        uint32_t save_a1, save_d012;
        uint8_t ch;

        push_long(m, r, a1);                        /* 0x0A4556 movem.l a1, -(a7) */
        save_a1 = r->a[7];
        r->a[7] -= 12u;                             /* 0x0A455A movem.l d0-d2, -(a7) */
        save_d012 = r->a[7];
        wr32(m, save_d012 + 0u, d0);
        wr32(m, save_d012 + 4u, d1);
        wr32(m, save_d012 + 8u, d2);

        ch = rd8(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0); /* 0x0A455E move.b (a1, d0.w), d0 */
        d0 = (d0 & 0xFFFFFF00u) | ch;
        if (ch == 0u) {                             /* 0x0A4562 beq.b $a45c2 */
            d0 = rd32(m, save_d012 + 0u);           /* 0x0A45C2 movem.l (a7)+, d0-d2 */
            d1 = rd32(m, save_d012 + 4u);
            d2 = rd32(m, save_d012 + 8u);
            r->a[7] += 12u;
            a1 = rd32(m, save_a1);                  /* 0x0A45C6 movem.l (a7)+, a1 */
            r->a[7] += 4u;
            r->d[0] = d0;
            r->d[1] = d1;
            r->d[2] = d2;
            r->d[3] = d3;
            r->a[1] = a1;
            r->a[7] += 4u;                          /* 0x0A45CA rts */
            return 0;
        }

        d3 = (d3 & 0xFFFFFF00u) | ch;               /* 0x0A4564 move.b d0, d3 */
        if (ch == 0x20u) {                          /* 0x0A4566..0x0A456A cmpi.b #$20, d0 ; bne.b $a4572 */
            d0 = rd32(m, save_d012 + 0u);           /* 0x0A456C movem.l (a7)+, d0-d2 */
            d1 = rd32(m, save_d012 + 4u);
            d2 = rd32(m, save_d012 + 8u);
            r->a[7] += 12u;
        } else {
            uint32_t save_d3, save_d2;

            push_long(m, r, d3);                    /* 0x0A4572 movem.l d3, -(a7) */
            save_d3 = r->a[7];
            d1 = (d1 & 0xFFFFFF00u) | 4u;           /* 0x0A4576 move.b #$4, d1 */
            r->d[0] = d0;
            r->d[1] = d1;
            r->d[2] = d2;
            r->d[3] = d3;
            r->a[1] = a1;
            push_long(m, r, 0x000A457Eu);           /* 0x0A457A bsr.w $a9326 */
            if (Pb_0A9326(m, r) < 0) {
                return -1;
            }
            a1 = r->a[1];
            d3 = rd32(m, save_d3);                  /* 0x0A457E movem.l (a7)+, d3 */
            r->a[7] += 4u;
            d0 = rd32(m, save_d012 + 0u);           /* 0x0A4582 movem.l (a7)+, d0-d2 */
            d1 = rd32(m, save_d012 + 4u);
            d2 = rd32(m, save_d012 + 8u);
            r->a[7] += 12u;

            push_long(m, r, d2);                    /* 0x0A4586 movem.l d2, -(a7) */
            save_d2 = r->a[7];
            if ((uint8_t)d3 == 0x22u) {             /* 0x0A458A..0x0A458E cmpi.b #$22, d3 ; bne.b $a4594 */
                d2 = set_word(d2, (uint16_t)(d2 - 0x0Au)); /* 0x0A4590 subi.w #$a, d2 */
            }
            push_word(m, r, 0u);                    /* 0x0A4594 move.w #$0, -(a7) */
            push_word(m, r, 0x01A2u);               /* 0x0A4598 move.w #$1a2, -(a7) */
            push_word(m, r, (uint16_t)d2);          /* 0x0A459C move.w d2, -(a7) */
            push_word(m, r, (uint16_t)d1);          /* 0x0A459E move.w d1, -(a7) */
            push_word(m, r, 0u);                    /* 0x0A45A0 move.w #$0, -(a7) */
            push_long(m, r, a1);                    /* 0x0A45A4 move.l a1, -(a7) */
            r->d[0] = d0;
            r->d[1] = d1;
            r->d[2] = d2;
            r->d[3] = d3;
            r->a[1] = a1;
            push_long(m, r, 0x000A45ACu);           /* 0x0A45A6 jsr $2a70.l */
            if (Pb_002A70(m, r) < 0) {
                return -1;
            }
            r->a[7] += 14u;                         /* 0x0A45AC lea.l $e(a7), a7 */
            d0 = r->d[0];
            d1 = r->d[1];
            d3 = r->d[3];
            a1 = r->a[1];
            d2 = rd32(m, save_d2);                  /* 0x0A45B0 movem.l (a7)+, d2 */
            r->a[7] += 4u;
        }

        d1 = set_word(d1, (uint16_t)(d1 + 8u));     /* 0x0A45B4 addi.w #$8, d1 */
        d0 = set_word(d0, (uint16_t)(d0 + 1u));     /* 0x0A45B8 addi.w #$1, d0 */
        a1 = rd32(m, save_a1);                      /* 0x0A45BC movem.l (a7)+, a1 */
        r->a[7] += 4u;
    }
}

/* ROM 0x0A4396: draw ending text lines for stage 0x41F80C (1..7) via pb_0A4554. */
static int pb_0A4396(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp = r->a[7] - 12u;
    uint16_t d1w;
    uint32_t d1, a1, a2;

    r->a[7] = save_sp;                              /* 0x0A4396 movem.l d1/a1-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[1]);
    wr32(m, save_sp + 4u, r->a[1]);
    wr32(m, save_sp + 8u, r->a[2]);

    d1w = rd16(m, 0x0041F80Cu);                     /* 0x0A439A move.w $41f80c.l, d1 */
    d1 = set_word(r->d[1], d1w);
    if (d1w != 0u && d1w < 8u) {                    /* 0x0A43A0..0x0A43A6 beq/bcs */
        uint16_t cnt;

        d1w = (uint16_t)(d1w - 1u);                 /* 0x0A43AE subi.w #$1, d1 */
        a2 = rd32(m, 0x000A43D8u + (uint32_t)(int32_t)(int16_t)d1w * 4u); /* 0x0A43B2..0x0A43B8 */
        d1w = rd16(m, a2);                          /* 0x0A43BC move.w (a2)+, d1 */
        a2 += 2u;
        d1 = set_word(d1, d1w);

        do {
            uint32_t loop_sp;
            uint16_t x, y;

            a1 = rd32(m, a2);                       /* 0x0A43BE movea.l (a2)+, a1 */
            a2 += 4u;
            r->a[7] -= 8u;                          /* 0x0A43C0 movem.l d1/a2, -(a7) */
            loop_sp = r->a[7];
            wr32(m, loop_sp + 0u, d1);
            wr32(m, loop_sp + 4u, a2);

            x = rd16(m, a1);                        /* 0x0A43C4 move.w (a1)+, d1 */
            a1 += 2u;
            y = rd16(m, a1);                        /* 0x0A43C6 move.w (a1)+, d2 */
            a1 += 2u;
            r->d[1] = set_word(d1, x);
            r->d[2] = set_word(r->d[2], y);
            r->a[1] = a1;
            r->a[2] = a2;
            push_long(m, r, 0x000A43CEu);           /* 0x0A43C8 jsr $a4554.l */
            if (pb_0A4554(m, r) < 0) {
                return -1;
            }

            d1 = rd32(m, loop_sp + 0u);             /* 0x0A43CE movem.l (a7)+, d1/a2 */
            a2 = rd32(m, loop_sp + 4u);
            r->a[7] += 8u;

            cnt = (uint16_t)(d1 - 1u);              /* 0x0A43D2 dbra d1, $a43be */
            d1 = set_word(d1, cnt);
        } while (cnt != 0xFFFFu);
    }

    r->d[1] = rd32(m, save_sp + 0u);                /* 0x0A43A8 movem.l (a7)+, d1/a1-a2 */
    r->a[1] = rd32(m, save_sp + 4u);
    r->a[2] = rd32(m, save_sp + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                                  /* 0x0A43AC rts */
    return 0;
}

int Pb_0A3D24(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 40u;
    uint32_t d0 = r->d[0];
    uint32_t d1 = 0u;
    uint32_t d2 = r->d[2];
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t a2 = r->a[2];
    uint32_t a3;
    uint8_t op;
    int set_done = 0;

    r->a[7] = save_sp;                              /* 0x0A3D24 movem.l d0-d4/a0-a4, -(a7) */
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

    op = rd8(m, a1++);                              /* 0x0A3D28..0x0A3D2A moveq #0, d1 ; move.b (a1)+, d1 */
    d1 = op;
    if (op == 0xFFu) {                              /* 0x0A3D2C..0x0A3D30 cmpi.b #$ff, d1 ; beq.w $a430a */
        a3 = 0x000A3D40u;
        goto case_done_both;
    }

    /* DATA 0x0A3D40-0x0A3D77: 14-entry opcode jump table read by 0x0A3D3A */
    a3 = rd32(m, 0x000A3D40u + (uint32_t)(int32_t)(int16_t)(uint16_t)d1 * 4u); /* 0x0A3D34..0x0A3D3A */
    switch (a3) {                                   /* 0x0A3D3E jmp (a3) */
    case 0x000A431Eu:                               /* op 0x00 */
        set_done = 1;
        break;

    case 0x000A428Au: {                             /* op 0x01: fade palette via Pb_002E0E */
        uint16_t ch = (uint16_t)d0;
        d1 = (d1 & 0xFFFFFF00u) | rd8(m, a1++);     /* 0x0A428A move.b (a1)+, d1 */
        a3 = rd32(m, a1);                           /* 0x0A428C movea.l (a1)+, a3 */
        a1 += 4u;
        r->d[1] = d1;
        r->a[1] = a1;
        r->a[3] = a3;
        if (ch == 0u) {                             /* 0x0A428E..0x0A4292 cmpi.w #$0, d0 ; bne.b $a42ac */
            if (call_002E0E(m, r, 0x0020u, a3, 0x000A42A4u) < 0) { /* 0x0A4294..0x0A42A4 */
                return -1;
            }
            set_done = 1;                           /* 0x0A42A8 bra.w $a431e */
        } else if (ch == 1u) {                      /* 0x0A42AC..0x0A42B0 cmpi.w #$1, d0 ; bne.b $a42ca */
            if (call_002E0E(m, r, 0x0021u, a3, 0x000A42C2u) < 0) { /* 0x0A42B2..0x0A42C2 */
                return -1;
            }
            set_done = 1;                           /* 0x0A42C6 bra.w $a431e */
        } else if (ch == 2u) {                      /* 0x0A42CA..0x0A42CE cmpi.w #$2, d0 ; bne.b $a42e8 */
            if (call_002E0E(m, r, 0x0022u, a3, 0x000A42E0u) < 0) { /* 0x0A42D0..0x0A42E0 */
                return -1;
            }
            set_done = 1;                           /* 0x0A42E4 bra.w $a431e */
        } else if (ch == 3u) {                      /* 0x0A42E8..0x0A42EC cmpi.w #$3, d0 ; bne.b $a4306 */
            if (call_002E0E(m, r, 0x0023u, a3, 0x000A42FEu) < 0) { /* 0x0A42EE..0x0A42FE */
                return -1;
            }
            set_done = 1;                           /* 0x0A4302 bra.w $a431e */
        } else {
            set_done = 0;                           /* 0x0A4306 bra.w $a432c */
        }
        break;
    }

    case 0x000A4270u: {                             /* op 0x02: wait until 0x41F7DA > arg.w */
        uint16_t limit;
        d1 = (d1 & 0xFFFFFF00u) | rd8(m, a1++);     /* 0x0A4270 move.b (a1)+, d1 */
        limit = rd16(m, a1);                        /* 0x0A4272 move.w (a1), d2 */
        d2 = set_word(d2, limit);
        wr16(m, 0x0041F7DAu, (uint16_t)(rd16(m, 0x0041F7DAu) + 1u)); /* 0x0A4274 addi.w #$1, $41f7da.l */
        if (limit < rd16(m, 0x0041F7DAu)) {         /* 0x0A427C..0x0A4282 cmp.w $41f7da.l, d2 ; bcs.w $a431e */
            set_done = 1;
        } else {
            set_done = 0;                           /* 0x0A4286 bra.w $a432c */
        }
        break;
    }

    case 0x000A4186u: {                             /* op 0x03: set scroll and load tilemap via Pb_0053A0 */
        uint16_t limit, ch;
        d1 = (d1 & 0xFFFFFF00u) | rd8(m, a1++);     /* 0x0A4186 move.b (a1)+, d1 */
        limit = rd16(m, a1);                        /* 0x0A4188 move.w (a1)+, d2 */
        a1 += 2u;
        d2 = set_word(d2, limit);
        a3 = rd32(m, a1);                           /* 0x0A418A movea.l (a1)+, a3 */
        a1 += 4u;
        ch = (uint16_t)d0;
        if (rd16(m, 0x0041F7DAu) == 0u) {           /* 0x0A418C..0x0A4192 tst.w $41f7da.l ; bne.w $a4274 */
            uint16_t flags = 0u;
            uint32_t vram_addr = 0u;
            uint32_t ret = 0u;
            int do_call = 0;

            if (ch == 0u) {                         /* 0x0A4196..0x0A419A cmpi.w #$0, d0 ; bne.b $a41cc */
                wr16(m, 0x00407990u, rd16(m, a1));  /* 0x0A419C move.w (a1)+, $407990.l */
                a1 += 2u;
                wr16(m, 0x00407998u, rd16(m, a1));  /* 0x0A41A2 move.w (a1)+, $407998.l */
                a1 += 2u;
                flags = (uint16_t)(rd16(m, a1) | 0x0020u); /* 0x0A41A8..0x0A41AA */
                a1 += 2u;
                vram_addr = 0x00610000u;
                ret = 0x000A41C4u;
                do_call = 1;
            } else if (ch == 1u) {                  /* 0x0A41CC..0x0A41D0 cmpi.w #$1, d0 ; bne.b $a4202 */
                wr16(m, 0x004079A0u, rd16(m, a1));  /* 0x0A41D2 move.w (a1)+, $4079a0.l */
                a1 += 2u;
                wr16(m, 0x004079A8u, rd16(m, a1));  /* 0x0A41D8 move.w (a1)+, $4079a8.l */
                a1 += 2u;
                flags = (uint16_t)(rd16(m, a1) | 0x0021u); /* 0x0A41DE..0x0A41E0 */
                a1 += 2u;
                vram_addr = 0x00611000u;
                ret = 0x000A41FAu;
                do_call = 1;
            } else if (ch == 2u) {                  /* 0x0A4202..0x0A4206 cmpi.w #$2, d0 ; bne.b $a4238 */
                wr16(m, 0x004079B0u, rd16(m, a1));  /* 0x0A4208 move.w (a1)+, $4079b0.l */
                a1 += 2u;
                wr16(m, 0x004079B8u, rd16(m, a1));  /* 0x0A420E move.w (a1)+, $4079b8.l */
                a1 += 2u;
                flags = (uint16_t)(rd16(m, a1) | 0x0022u); /* 0x0A4214..0x0A4216 */
                a1 += 2u;
                vram_addr = 0x00612000u;
                ret = 0x000A4230u;
                do_call = 1;
            } else if (ch == 3u) {                  /* 0x0A4238..0x0A423C cmpi.w #$3, d0 ; bne.w $a4274 */
                wr16(m, 0x004079C0u, rd16(m, a1));  /* 0x0A4240 move.w (a1)+, $4079c0.l */
                a1 += 2u;
                wr16(m, 0x004079C8u, rd16(m, a1));  /* 0x0A4246 move.w (a1)+, $4079c8.l */
                a1 += 2u;
                flags = (uint16_t)(rd16(m, a1) | 0x0023u); /* 0x0A424C..0x0A424E */
                a1 += 2u;
                vram_addr = 0x00613000u;
                ret = 0x000A4268u;
                do_call = 1;
            }
            if (do_call) {
                d1 = set_word(d1, flags);
                r->d[1] = d1;
                r->d[2] = d2;
                r->a[1] = a1;
                r->a[3] = a3;
                if (ch == 0u) {
                    if (call_0053A0(m, r, flags, vram_addr, a3, ret) < 0) { /* 0x0A41AE..0x0A41C8 */
                        return -1;
                    }
                } else if (ch == 1u) {
                    if (call_0053A0(m, r, flags, vram_addr, a3, ret) < 0) { /* 0x0A41E4..0x0A41FE */
                        return -1;
                    }
                } else if (ch == 2u) {
                    if (call_0053A0(m, r, flags, vram_addr, a3, ret) < 0) { /* 0x0A421A..0x0A4234 */
                        return -1;
                    }
                } else {
                    if (call_0053A0(m, r, flags, vram_addr, a3, ret) < 0) { /* 0x0A4252..0x0A426C */
                        return -1;
                    }
                }
                d0 = r->d[0];
                d1 = r->d[1];
                d2 = r->d[2];
                a0 = r->a[0];
                a1 = r->a[1];
                a2 = r->a[2];
                a3 = r->a[3];
            }
        }
        wr16(m, 0x0041F7DAu, (uint16_t)(rd16(m, 0x0041F7DAu) + 1u)); /* 0x0A4274 */
        if (limit < rd16(m, 0x0041F7DAu)) {         /* 0x0A427C..0x0A4282 */
            set_done = 1;
        } else {
            set_done = 0;                           /* 0x0A4286 bra.w $a432c */
        }
        break;
    }

    case 0x000A3EEEu:                               /* op 0x06: fade-in + velocity params */
        d1 = (d1 & 0xFFFFFF00u) | rd8(m, a1++);     /* 0x0A3EEE..0x0A3EF0 */
        a3 = rd32(m, a1);                           /* 0x0A3EF2 */
        a1 += 4u;
        wr8(m, a2 + 7u, rd8(m, a1++));              /* 0x0A3EF4 */
        wr8(m, a2 + 6u, rd8(m, a1++));              /* 0x0A3EF8 */
        wr8(m, a2 + 8u, rd8(m, a1++));              /* 0x0A3EFC */
        wr8(m, a2 + 10u, rd8(m, a1++));             /* 0x0A3F00 */
        goto fade_in_common;                        /* 0x0A3F04 bra.b $a3f14 */

    case 0x000A3F06u: {                             /* op 0x04: fade-in palette via 002FF4 */
        uint16_t ch;
        d1 = (d1 & 0xFFFFFF00u) | rd8(m, a1++);     /* 0x0A3F06..0x0A3F08 */
        a3 = rd32(m, a1);                           /* 0x0A3F0A */
        a1 += 4u;
        wr8(m, a2 + 7u, rd8(m, a1++));              /* 0x0A3F0C */
        wr8(m, a2 + 6u, 0u);                        /* 0x0A3F10 */
fade_in_common:
        ch = (uint16_t)d0;
        if (ch == 0u) {                             /* 0x0A3F14..0x0A3F18 cmpi.w #$0, d0 ; bne.b $a3f3c */
            if (call_fade_in(m, r, 0u, &d0, &d1, &a0, &a1, &a3, 0x000A3F30u) < 0) { /* 0x0A3F1A..0x0A3F34 */
                return -1;
            }
            set_done = 1;                           /* 0x0A3F38 bra.w $a431e */
        } else if (ch == 1u) {                      /* 0x0A3F3C..0x0A3F40 cmpi.w #$1, d0 ; bne.w $a3f66 */
            if (call_fade_in(m, r, 1u, &d0, &d1, &a0, &a1, &a3, 0x000A3F5Au) < 0) { /* 0x0A3F44..0x0A3F5E */
                return -1;
            }
            set_done = 1;                           /* 0x0A3F62 bra.w $a431e */
        } else if (ch == 2u) {                      /* 0x0A3F66..0x0A3F6A cmpi.w #$2, d0 ; bne.w $a3f90 */
            if (call_fade_in(m, r, 2u, &d0, &d1, &a0, &a1, &a3, 0x000A3F84u) < 0) { /* 0x0A3F6E..0x0A3F88 */
                return -1;
            }
            set_done = 1;                           /* 0x0A3F8C bra.w $a431e */
        } else if (ch == 3u) {                      /* 0x0A3F90..0x0A3F94 cmpi.w #$3, d0 ; bne.w $a431e */
            if (call_fade_in(m, r, 3u, &d0, &d1, &a0, &a1, &a3, 0x000A3FAEu) < 0) { /* 0x0A3F98..0x0A3FB2 */
                return -1;
            }
            set_done = 1;                           /* 0x0A3FB6 bra.w $a431e */
        } else {
            set_done = 1;
        }
        break;
    }

    case 0x000A3FBAu:                               /* op 0x07: fade-out + velocity params */
        d1 = (d1 & 0xFFFFFF00u) | rd8(m, a1++);     /* 0x0A3FBA..0x0A3FBC */
        a3 = rd32(m, a1);                           /* 0x0A3FBE */
        a1 += 4u;
        wr8(m, a2 + 7u, rd8(m, a1++));              /* 0x0A3FC0 */
        wr8(m, a2 + 6u, rd8(m, a1++));              /* 0x0A3FC4 */
        wr8(m, a2 + 8u, rd8(m, a1++));              /* 0x0A3FC8 */
        wr8(m, a2 + 10u, rd8(m, a1++));             /* 0x0A3FCC */
        goto fade_out_common;                       /* 0x0A3FD0 bra.b $a3fe0 */

    case 0x000A3FD2u: {                             /* op 0x05: fade-out palettes via Pb_003020 */
        uint32_t save_blk;
        uint16_t ch;
        d1 = (d1 & 0xFFFFFF00u) | rd8(m, a1++);     /* 0x0A3FD2..0x0A3FD4 */
        a3 = rd32(m, a1);                           /* 0x0A3FD6 */
        a1 += 4u;
        wr8(m, a2 + 7u, rd8(m, a1++));              /* 0x0A3FD8 */
        wr8(m, a2 + 6u, 0u);                        /* 0x0A3FDC */
fade_out_common:
        r->a[7] -= 16u;                             /* 0x0A3FE0 movem.l d0/a1-a3, -(a7) */
        save_blk = r->a[7];
        wr32(m, save_blk + 0u, d0);
        wr32(m, save_blk + 4u, a1);
        wr32(m, save_blk + 8u, a2);
        wr32(m, save_blk + 12u, a3);

        if (rd16(m, 0x0041F80Cu) == 4u) {           /* 0x0A3FE4..0x0A3FEC cmpi.w #$4, $41f80c.l ; bne.b $a400a */
            push_word(m, r, 0x0010u);               /* 0x0A3FEE..0x0A4006 */
            push_word(m, r, 5u);
            push_word(m, r, 0x01A0u);
            push_long(m, r, 0x00084474u);
            r->d[1] = d1;
            r->a[1] = a1;
            r->a[3] = a3;
            push_long(m, r, 0x000A4006u);
            if (Pb_003020(m, r) < 0) {
                return -1;
            }
            r->a[7] += 10u;
        }
        if (rd16(m, 0x0041F80Cu) < 8u) {            /* 0x0A400A..0x0A4012 cmpi.w #$8, $41f80c.l ; bcc.b $a4068 */
            uint16_t off = (uint16_t)(rd16(m, 0x0041F80Eu) << 3); /* 0x0A4014..0x0A4020 */
            uint32_t pal_ptr;
            if (rd8(m, 0x0041F85Eu) != 1u) {        /* 0x0A4022..0x0A402A cmpi.b #$1, $41f85e.l ; beq.b $a4030 */
                off = (uint16_t)(off + 4u);         /* 0x0A402C addi.w #$4, d0 */
            }
            /* DATA 0x0A4114-0x0A4153: 16-entry palette pointer table read by 0x0A4030 */
            pal_ptr = rd32(m, 0x000A4114u + (uint32_t)(int32_t)(int16_t)off); /* 0x0A4030 movea.l (a3, d0.w), a3 */
            push_word(m, r, 0x0010u);               /* 0x0A4034..0x0A4048 */
            push_word(m, r, 5u);
            push_word(m, r, 0x01A1u);
            push_long(m, r, pal_ptr);
            r->d[0] = set_word(d0, off);
            r->d[1] = d1;
            r->a[1] = a1;
            r->a[3] = pal_ptr;
            push_long(m, r, 0x000A4048u);
            if (Pb_003020(m, r) < 0) {
                return -1;
            }
            r->a[7] += 10u;

            push_word(m, r, 0x0010u);               /* 0x0A404C..0x0A4064 */
            push_word(m, r, 5u);
            push_word(m, r, 0x01A2u);
            push_long(m, r, 0x00085BF4u);
            push_long(m, r, 0x000A4064u);
            if (Pb_003020(m, r) < 0) {
                return -1;
            }
            r->a[7] += 10u;
        }

        d0 = rd32(m, save_blk + 0u);                /* 0x0A4068 movem.l (a7)+, d0/a1-a3 */
        a1 = rd32(m, save_blk + 4u);
        a2 = rd32(m, save_blk + 8u);
        a3 = rd32(m, save_blk + 12u);
        r->a[7] += 16u;
        r->d[0] = d0;
        r->a[1] = a1;
        r->a[2] = a2;
        r->a[3] = a3;

        ch = (uint16_t)d0;
        if (ch == 0u) {                             /* 0x0A406C..0x0A4070 cmpi.w #$0, d0 ; bne.w $a4096 */
            if (call_fade_out(m, r, 0u, &d0, d1, a1, a3, &a0, 0x000A408Au) < 0) { /* 0x0A4074..0x0A408E */
                return -1;
            }
            set_done = 1;                           /* 0x0A4092 bra.w $a431e */
        } else if (ch == 1u) {                      /* 0x0A4096..0x0A409A cmpi.w #$1, d0 ; bne.w $a40c0 */
            if (call_fade_out(m, r, 1u, &d0, d1, a1, a3, &a0, 0x000A40B4u) < 0) { /* 0x0A409E..0x0A40B8 */
                return -1;
            }
            set_done = 1;                           /* 0x0A40BC bra.w $a431e */
        } else if (ch == 2u) {                      /* 0x0A40C0..0x0A40C4 cmpi.w #$2, d0 ; bne.w $a40ea */
            if (call_fade_out(m, r, 2u, &d0, d1, a1, a3, &a0, 0x000A40DEu) < 0) { /* 0x0A40C8..0x0A40E2 */
                return -1;
            }
            set_done = 1;                           /* 0x0A40E6 bra.w $a431e */
        } else if (ch == 3u) {                      /* 0x0A40EA..0x0A40EE cmpi.w #$3, d0 ; bne.w $a431e */
            if (call_fade_out(m, r, 3u, &d0, d1, a1, a3, &a0, 0x000A4108u) < 0) { /* 0x0A40F2..0x0A410C */
                return -1;
            }
            set_done = 1;                           /* 0x0A4110 bra.w $a431e */
        } else {
            set_done = 1;
        }
        break;
    }

    case 0x000A4154u: {                             /* op 0x08: step velocity via Pb_0B4E1C and tick timers */
        uint8_t c6 = rd8(m, a2 + 6u);               /* 0x0A4154 tst.b $6(a2) */
        uint8_t c7;
        if (c6 != 0u) {                             /* 0x0A4158 beq.b $a4170 */
            push_long(m, r, a0);                    /* 0x0A415A movem.l a0, -(a7) */
            r->d[1] = d1;
            r->a[0] = a2;                           /* 0x0A415E movea.l a2, a0 */
            r->a[1] = a1;
            r->a[2] = a2;
            r->a[3] = a3;
            push_long(m, r, 0x000A4166u);           /* 0x0A4160 jsr $b4e1c.l */
            if (Pb_0B4E1C(m, r) < 0) {
                return -1;
            }
            d0 = r->d[0];
            d1 = r->d[1];
            a0 = rd32(m, r->a[7]);                  /* 0x0A4166 movem.l (a7)+, a0 */
            r->a[7] += 4u;
            wr8(m, a2 + 6u, (uint8_t)(c6 - 1u));    /* 0x0A416A subi.b #$1, $6(a2) */
        }
        c7 = rd8(m, a2 + 7u);                       /* 0x0A4170 tst.b $7(a2) */
        if (c7 == 0u) {                             /* 0x0A4174 beq.w $a431e */
            set_done = 1;
        } else {
            c7 = (uint8_t)(c7 - 1u);                /* 0x0A4178 subi.b #$1, $7(a2) */
            wr8(m, a2 + 7u, c7);
            if (c7 == 0u) {                         /* 0x0A417E beq.w $a431e */
                set_done = 1;
            } else {
                set_done = 0;                       /* 0x0A4182 bra.w $a432c */
            }
        }
        break;
    }

    case 0x000A3D78u: {                             /* op 0x09: init ending sprites and palette */
        uint32_t save_d0, tbl_entry;
        uint16_t y1, y2;

        push_long(m, r, d0);                        /* 0x0A3D78 movem.l d0, -(a7) */
        save_d0 = r->a[7];

        r->d[1] = d1;                               /* 0x0A3D7C..0x0A3D90 */
        r->a[1] = a1;
        r->a[3] = a3;
        if (call_002E0E(m, r, 0x01A0u, 0x000031FAu, 0x000A3D90u) < 0) {
            return -1;
        }

        if (call_002E0E(m, r, 0x01A2u, 0x000031FAu, 0x000A3DA8u) < 0) { /* 0x0A3D94..0x0A3DA8 */
            return -1;
        }

        if (rd16(m, 0x0041F80Cu) == 4u) {           /* 0x0A3DAC..0x0A3DE6 */
            a2 = 0x0041CDF0u;
            wr16(m, a2 + 0xCu, 0x0020u);
            wr16(m, a2 + 0xEu, 0x0020u);
            wr32(m, a2, 0x00014842u);
            push_word(m, r, 0x0010u);
            push_word(m, r, 5u);
            push_word(m, r, 0x01A0u);
            push_long(m, r, 0x00084474u);
            r->a[2] = a2;
            if (call_002FF4(m, r, 0x000A3DE6u) < 0) {
                return -1;
            }
            r->a[7] += 10u;
        }

        a2 = 0x0041CE00u;                           /* 0x0A3DEA */
        tbl_entry = rd32(m, 0x000A3968u + (uint32_t)(int32_t)(int16_t)rd16(m, 0x0041F80Eu) * 4u); /* 0x0A3DF0..0x0A3DFC */
        d1 = set_word(d1, rd16(m, 0x0041F80Eu));    /* 0x0A3DF6 move.w $41f80e.l, d1 */
        r->d[1] = d1;
        r->a[1] = tbl_entry;
        r->a[2] = a2;
        if (rd8(m, 0x0041F85Eu) == 1u) {            /* 0x0A3E00..0x0A3E08 cmpi.b #$1, $41f85e.l ; bne.b $a3e22 */
            if (call_002E0E(m, r, 0x01A1u, rd32(m, tbl_entry + 0xCu), 0x000A3E1Cu) < 0) { /* 0x0A3E0A..0x0A3E20 */
                return -1;
            }
        } else {
            if (call_002E0E(m, r, 0x01A1u, rd32(m, tbl_entry + 0x20u), 0x000A3E34u) < 0) { /* 0x0A3E22..0x0A3E34 */
                return -1;
            }
        }
        a1 = tbl_entry;

        wr32(m, a2, rd32(m, tbl_entry + 0x10u));    /* 0x0A3E38 move.l $10(a1), (a2) */
        wr16(m, a2 + 0xCu, 0x0140u);                /* 0x0A3E3C move.w #$140, $c(a2) */
        y1 = rd16(m, 0x000A3AA8u + (uint32_t)(int32_t)(int16_t)rd16(m, 0x0041F80Cu) * 4u + 2u); /* 0x0A3E42..0x0A3E4E */
        y2 = rd16(m, 0x000A3AC8u + (uint32_t)(int32_t)(int16_t)rd16(m, 0x0041F80Eu) * 4u + 2u); /* 0x0A3E52..0x0A3E5E */
        wr16(m, a2 + 0xEu, (uint16_t)(y1 - y2));    /* 0x0A3E62..0x0A3E64 */
        d0 = rd32(m, save_d0);                      /* 0x0A3E68 movem.l (a7)+, d0 */
        r->a[7] += 4u;
        set_done = 1;                               /* 0x0A3E6C bra.w $a431e */
        break;
    }

    case 0x000A3E70u: {                             /* op 0x0A: slide 0x41CE00+0xC left by 0x10 until target */
        uint16_t x1 = rd16(m, 0x000A3AA8u + (uint32_t)(int32_t)(int16_t)rd16(m, 0x0041F80Cu) * 4u); /* 0x0A3E70..0x0A3E7C */
        uint16_t x2 = rd16(m, 0x000A3AC8u + (uint32_t)(int32_t)(int16_t)rd16(m, 0x0041F80Eu) * 4u); /* 0x0A3E80..0x0A3E8C */
        uint16_t target_x = (uint16_t)(x1 - x2);    /* 0x0A3E90 sub.w d2, d1 */
        uint16_t cur_x;

        a2 = 0x0041CE00u;                           /* 0x0A3E92 */
        cur_x = (uint16_t)(rd16(m, a2 + 0xCu) - 0x0010u); /* 0x0A3E98 subi.w #$10, $c(a2) */
        wr16(m, a2 + 0xCu, cur_x);
        if (target_x >= cur_x) {                    /* 0x0A3E9E..0x0A3EA2 cmp.w $c(a2), d1 ; bcs.w $a432c */
            wr16(m, a2 + 0xCu, target_x);           /* 0x0A3EA6 move.w d1, $c(a2) */
            set_done = 1;                           /* 0x0A3EAA bra.w $a431e */
        }
        break;
    }

    case 0x000A3EAEu: {                             /* op 0x0B: fade in text palette via 002FF4 */
        uint32_t save_d0;
        push_long(m, r, d0);                        /* 0x0A3EAE movem.l d0, -(a7) */
        save_d0 = r->a[7];
        push_word(m, r, 0x0010u);                   /* 0x0A3EB2..0x0A3EC4 */
        push_word(m, r, 5u);
        push_word(m, r, 0x01A2u);
        push_long(m, r, 0x00085BF4u);
        r->d[1] = d1;
        r->a[1] = a1;
        r->a[3] = a3;
        if (call_002FF4(m, r, 0x000A3ECAu) < 0) {
            return -1;
        }
        r->a[7] += 10u;                             /* 0x0A3ECA lea.l $a(a7), a7 */
        d0 = rd32(m, save_d0);                      /* 0x0A3ECE movem.l (a7)+, d0 */
        r->a[7] += 4u;
        set_done = 1;                               /* 0x0A3ED2 bra.w $a431e */
        break;
    }

    case 0x000A3ED6u:                               /* op 0x0C: increment 0x41F7DA until >= 0x20 */
        wr16(m, 0x0041F7DAu, (uint16_t)(rd16(m, 0x0041F7DAu) + 1u)); /* 0x0A3ED6 */
        if (rd16(m, 0x0041F7DAu) >= 0x0020u) {      /* 0x0A3EDE..0x0A3EE6 cmpi.w #$20, $41f7da.l ; bcs.w $a432c */
            set_done = 1;                           /* 0x0A3EEA bra.w $a431e */
        }
        break;

    case 0x000A430Au:                               /* op 0x0D: mark channel finished in high nibble */
    case_done_both:
        d1 = (d1 & 0xFFFFFF00u) | (uint8_t)(rd8(m, 0x0041F87Au) | (uint8_t)(1u << (((uint16_t)d0 + 4u) & 31u))); /* 0x0A430A..0x0A4318 */
        wr8(m, 0x0041F87Au, (uint8_t)d1);
        set_done = 1;
        break;

    default:
        return -1;
    }

    if (set_done) {                                 /* 0x0A431E..0x0A4326 */
        d1 = (d1 & 0xFFFFFF00u) | (uint8_t)(rd8(m, 0x0041F87Au) | (uint8_t)(1u << ((uint16_t)d0 & 31u)));
        wr8(m, 0x0041F87Au, (uint8_t)d1);
    }

    r->d[1] = d1;
    r->a[1] = a1;

    if (rd16(m, 0x0041F80Cu) < 8u) {                /* 0x0A432C..0x0A4334 cmpi.w #$8, $41f80c.l ; bcc.b $a4390 */
        if (rd16(m, 0x0041F774u) >= 7u) {           /* 0x0A4336..0x0A433E cmpi.w #$7, $41f774.l ; bcs.b $a4390 */
            uint32_t spr = 0x0041CDF0u;             /* 0x0A4340 lea.l $41cdf0.l, a2 */

            push_word(m, r, 0u);                    /* 0x0A4346..0x0A4362 */
            push_word(m, r, 0x01A0u);
            push_word(m, r, rd16(m, spr + 0xEu));
            push_word(m, r, rd16(m, spr + 0xCu));
            push_word(m, r, 0u);
            push_long(m, r, rd32(m, spr));
            r->a[2] = spr;
            push_long(m, r, 0x000A4362u);
            if (Pb_002A70(m, r) < 0) {
                return -1;
            }
            r->a[7] += 14u;

            spr += 0x10u;                           /* 0x0A4366 adda.l #$10, a2 */
            push_word(m, r, 0u);                    /* 0x0A436C..0x0A4388 */
            push_word(m, r, 0x01A1u);
            push_word(m, r, rd16(m, spr + 0xEu));
            push_word(m, r, rd16(m, spr + 0xCu));
            push_word(m, r, 0u);
            push_long(m, r, rd32(m, spr));
            r->a[2] = spr;
            push_long(m, r, 0x000A4388u);
            if (Pb_002A70(m, r) < 0) {
                return -1;
            }
            r->a[7] += 14u;

            push_long(m, r, 0x000A4390u);           /* 0x0A438C bsr.w $a4396 */
            if (pb_0A4396(m, r) < 0) {
                return -1;
            }
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x0A4390 movem.l (a7)+, d0-d4/a0-a4 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->a[0] = rd32(m, save_sp + 20u);
    r->a[1] = rd32(m, save_sp + 24u);
    r->a[2] = rd32(m, save_sp + 28u);
    r->a[3] = rd32(m, save_sp + 32u);
    r->a[4] = rd32(m, save_sp + 36u);
    r->a[7] = sp + 4u;                              /* 0x0A4394 rts */
    return 0;
}
