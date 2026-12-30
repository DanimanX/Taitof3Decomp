/* ROM 0x0A3084: run attract/demo sub-state 0x08FD3C, and if A5+0x2FEC is non-zero reset audio via 0x0A3122 and reset game state vars. */
#include "pb_auto.h"

/* ROM 0x00593C: clear all scroll/text/playfield RAM layers. */
static int sub_00593C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00005940u);                   /* 0x00593C jsr $580c.w */
    if (Pb_00580C(m, r) < 0) return -1;
    push_long(m, r, 0x00005944u);                   /* 0x005940 jsr $585c.w */
    if (Pb_00585C(m, r) < 0) return -1;
    push_long(m, r, 0x00005948u);                   /* 0x005944 jsr $5886.w */
    if (Pb_005886(m, r) < 0) return -1;
    push_long(m, r, 0x0000594Cu);                   /* 0x005948 jsr $58b0.w */
    if (Pb_0058B0(m, r) < 0) return -1;
    push_long(m, r, 0x00005950u);                   /* 0x00594C jsr $58da.w */
    if (Pb_0058DA(m, r) < 0) return -1;
    r->a[7] += 4u;                                  /* 0x005950 rts */
    return 0;
}

static int sub_08FD82(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0008FD88u);                   /* 0x08FD82 jsr $593c.l */
    if (sub_00593C(m, r) < 0) return -1;
    wr16(m, r->a[5] + 0x2FE8u, (uint16_t)(rd16(m, r->a[5] + 0x2FE8u) + 1u)); /* 0x08FD88 addq.w #1, $2fe8(a5) */
    r->a[7] += 4u;                                  /* 0x08FD8C rts */
    return 0;
}

static int sub_08FE56(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 0x0000u);                       /* 0x08FE56 move.w #$0, -(a7) */
    push_word(m, r, 0x01A0u);                       /* 0x08FE5A move.w #$1a0, -(a7) */
    push_word(m, r, 0x0030u);                       /* 0x08FE5E move.w #$30, -(a7) */
    push_word(m, r, 0x00B0u);                       /* 0x08FE62 move.w #$b0, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x08FE66 move.w #$0, -(a7) */
    push_long(m, r, 0x00014884u);                   /* 0x08FE6A move.l #$14884, -(a7) */
    push_long(m, r, 0x0008FE76u);                   /* 0x08FE70 jsr $2a70.l */
    if (Pb_002A70(m, r) < 0) return -1;
    r->a[7] += 14u;                                 /* 0x08FE76 lea $e(a7), a7 */

    if (rd16(m, 0x001FFFFEu) == 1u) {               /* 0x08FE7A..0x08FE82 cmpi.w #1, $1ffffe.l ; bne.b $8fea8 */
        /* 0x08FE84 (no capture reaches it yet, not counted) */
        push_word(m, r, 0x0000u);
        push_word(m, r, 0x01A1u);
        push_word(m, r, 0x0010u);
        push_word(m, r, 0x0008u);
        push_word(m, r, 0x0000u);
        push_long(m, r, 0x000149C6u);
        push_long(m, r, 0x0008FEA4u);
        if (Pb_002A70(m, r) < 0) return -1;
        r->a[7] += 14u;
    }

    r->a[7] += 4u;                                  /* 0x08FEA8 rts */
    return 0;
}

static int sub_08FDA2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int16_t timer;

    push_long(m, r, 0x0008FDA6u);                   /* 0x08FDA2 bsr.w $8fe56 */
    if (sub_08FE56(m, r) < 0) return -1;

    timer = (int16_t)(rd16(m, a5 + 0x2FEAu) - 1u);  /* 0x08FDA6 subq.w #$1, $2fea(a5) */
    wr16(m, a5 + 0x2FEAu, (uint16_t)timer);
    if (timer < 0) {                                /* 0x08FDAA bpl.b $8fdb6 */
        wr16(m, a5 + 0x2FEAu, 0x012Bu);             /* 0x08FDAC move.w #$12b, $2fea(a5) */
        wr16(m, a5 + 0x2FE8u, (uint16_t)(rd16(m, a5 + 0x2FE8u) + 1u)); /* 0x08FDB2 addq.w #1, $2fe8(a5) */
    }

    r->a[7] += 4u;                                  /* 0x08FDB6 rts */
    return 0;
}

static int sub_08FEAA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = 0u;                               /* 0x08FEAA moveq #$0, d0 */

    if ((rd8(m, 0x0041F85Eu) & 0x01u) != 0u &&      /* 0x08FEAC btst.b #0, $41f85e.l */
        (rd8(m, a5 - 0x06ABu) & 0x10u) != 0u) {     /* 0x08FEB6 btst.b #4, -$6ab(a5) */
        d0 = 1u;                                    /* 0x08FEBE moveq #$1, d0 */
    } else if ((rd8(m, 0x0041F85Eu) & 0x02u) != 0u && /* 0x08FEC2 btst.b #1, $41f85e.l */
               (rd8(m, a5 - 0x06A7u) & 0x10u) != 0u) { /* 0x08FECC btst.b #4, -$6a7(a5) */
        d0 = 1u;                                    /* 0x08FED4 moveq #$1, d0 */
    }

    r->d[0] = d0;
    r->a[7] += 4u;                                  /* 0x08FED6 rts */
    return 0;
}

static int sub_08FDB8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    push_long(m, r, 0x0008FDBCu);                   /* 0x08FDB8 bsr.w $8fe56 */
    if (sub_08FE56(m, r) < 0) return -1;
    push_long(m, r, 0x0008FDC0u);                   /* 0x08FDBC bsr.w $8feaa */
    if (sub_08FEAA(m, r) < 0) return -1;

    if ((uint8_t)r->d[0] == 0u) {                   /* 0x08FDC0..0x08FDC2 tst.b d0 ; bne.b $8fdca */
        int16_t timer = (int16_t)(rd16(m, a5 + 0x2FEAu) - 1u); /* 0x08FDC4 subq.w #1, $2fea(a5) */
        wr16(m, a5 + 0x2FEAu, (uint16_t)timer);
        if (timer >= 0) {                           /* 0x08FDC8 bpl.b $8fdd4 */
            r->a[7] += 4u;                          /* 0x08FDD4 rts */
            return 0;
        }
    }

    wr16(m, a5 + 0x2FEAu, 0x012Bu);                 /* 0x08FDCA move.w #$12b, $2fea(a5) */
    wr16(m, a5 + 0x2FE8u, (uint16_t)(rd16(m, a5 + 0x2FE8u) + 1u)); /* 0x08FDD0 addq.w #1, $2fe8(a5) */
    r->a[7] += 4u;                                  /* 0x08FDD4 rts */
    return 0;
}

/* ROM 0x08FD42: dispatch sub-state handler from table 0x08FD56 indexed by A5+0x2FE8. */
static int sub_08FD42(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t idx = rd16(m, a5 + 0x2FE8u);           /* 0x08FD42 move.w $2fe8(a5), d0 */
    uint32_t fn;

    r->d[0] = set_word(r->d[0], idx);
    fn = rd32(m, 0x0008FD56u + (uint32_t)(int32_t)(int16_t)idx * 4u); /* 0x08FD46 move.l $8fd56(pc, d0.w*4), d0 */
    r->d[0] = fn;
    if (fn != 0u) {                                 /* 0x08FD4E beq.b $8fd54 */
        r->a[0] = fn;                               /* 0x08FD50 movea.l d0, a0 */
        push_long(m, r, 0x0008FD54u);               /* 0x08FD52 jsr (a0) */
        switch (fn) {
        case 0x0008FD82u:
            if (sub_08FD82(m, r) < 0) return -1;
            break;
        case 0x0008FDA2u:
            if (sub_08FDA2(m, r) < 0) return -1;
            break;
        case 0x0008FDB8u:
            if (sub_08FDB8(m, r) < 0) return -1;
            break;
        default:
            /* 0x08FD72 / 0x08FD8E / 0x08FDD6 (no capture reaches it yet, not counted) */
            return -1;
        }
    }

    r->a[7] += 4u;                                  /* 0x08FD54 rts */
    return 0;
}

/* ROM 0x08FD3C: call sub-state dispatcher 0x08FD42. */
static int sub_08FD3C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0008FD40u);                   /* 0x08FD3C bsr.w $8fd42 */
    if (sub_08FD42(m, r) < 0) return -1;
    r->a[7] += 4u;                                  /* 0x08FD40 rts */
    return 0;
}

/* ROM 0x003EAC: flush all active sound channels in A5-0x1B54 buffer to C00000 ring. */
static int sub_003EAC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 32u;
    uint16_t d1w, d2w, d3w;

    r->a[7] = save_sp;                              /* 0x003EAC movem.l d0-d4/a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->a[0]);
    wr32(m, save_sp + 24u, r->a[1]);
    wr32(m, save_sp + 28u, r->a[2]);

    r->a[1] = 0x00C00000u;                          /* 0x003EB0 lea.l $c00000.l, a1 */
    d1w = (uint16_t)(rd16(m, 0x00C00480u) >> 1);    /* 0x003EB6..0x003EBA move.w $480(a1), d1 ; lsr.w #1, d1 */
    r->d[1] = set_word(r->d[1], d1w);
    d3w = 0u;                                       /* 0x003EBC moveq #$0, d3 */
    r->d[3] = 0u;
    r->d[0] = 0u;                                   /* 0x003EBE moveq #$0, d0 */
    d2w = 0x007Fu;                                  /* 0x003EC0 moveq #$7f, d2 */
    r->d[2] = 0x007Fu;

    for (;;) {
        uint32_t tbl = a5 - 0x1B54u;                /* 0x003EC2 lea.l -$1b54(a5), a2 */
        uint32_t slot = tbl + (uint32_t)(int32_t)(int16_t)d3w;
        uint8_t d4b = rd8(m, slot);                 /* 0x003EC6 move.b (a2, d3.w), d4 */

        r->a[2] = tbl;
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;
        if (d4b != 0u) {                            /* 0x003ECA beq.b $3ef0 */
            uint32_t pkt = a5 - 0x1AD4u;
            wr8(m, slot, 0u);                       /* 0x003ECC clr.b (a2, d3.w) */

            wr16(m, pkt + 0u, 0x0486u);             /* 0x003ED0..0x003ED4 lea -$1ad4(a5),a2 ; move.w #$486,(a2)+ */
            wr8(m, pkt + 2u, d4b);                  /* 0x003ED8 move.b d4, (a2)+ */
            wr8(m, pkt + 3u, 0u);                   /* 0x003EDA move.b #$0, (a2)+ */
            r->a[2] = pkt + 4u;
            push_long(m, r, 0x00003EE2u);           /* 0x003EDE bsr.w $3c32 */
            if (Pb_003C32(m, r) < 0) return -1;

            wr16(m, pkt + 0u, 0x0382u);             /* 0x003EE2..0x003EE6 lea -$1ad4(a5),a2 ; move.w #$382,(a2)+ */
            wr8(m, pkt + 2u, d4b);                  /* 0x003EEA move.b d4, (a2)+ */
            r->a[2] = pkt + 3u;
            push_long(m, r, 0x00003EF0u);           /* 0x003EEC bsr.w $3c32 */
            if (Pb_003C32(m, r) < 0) return -1;
            d1w = (uint16_t)r->d[1];
        }

        d3w = (uint16_t)(d3w + 1u);                 /* 0x003EF0 addq.w #$1, d3 */
        r->d[3] = set_word(r->d[3], d3w);
        d2w = (uint16_t)(d2w - 1u);                 /* 0x003EF2 dbra d2, $3ec2 */
        r->d[2] = set_word(r->d[2], d2w);
        if (d2w == 0xFFFFu) {
            break;
        }
    }

    d1w = (uint16_t)(d1w + d1w);                    /* 0x003EF6 add.w d1, d1 */
    wr16(m, 0x00C00480u, d1w);                      /* 0x003EF8 move.w d1, $480(a1) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x003EFC movem.l (a7)+, d0-d4/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->a[0] = rd32(m, save_sp + 20u);
    r->a[1] = rd32(m, save_sp + 24u);
    r->a[2] = rd32(m, save_sp + 28u);
    r->a[7] = sp + 4u;                              /* 0x003F00 rts */
    return 0;
}

/* ROM 0x0A3122: stop active music/channels depending on 0x41F7F2. */
static int sub_0A3122(const f3mem_t *m, f3regs_t *r)
{
    int16_t track = (int16_t)rd16(m, 0x0041F7F2u);  /* 0x0A3122 tst.w $41f7f2.l */

    if (track <= 0) {                               /* 0x0A3128..0x0A312A bmi.b/beq.b $a311a */
        push_long(m, r, 0x000A3120u);               /* 0x0A311A jsr $3eac.l */
        if (sub_003EAC(m, r) < 0) return -1;
        r->a[7] += 4u;                              /* 0x0A3120 rts */
        return 0;
    }

    /* 0x0A312C (no capture reaches it yet, not counted) */
    return -1;
}

int Pb_0A3084(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000A308Au);                   /* 0x0A3084 jsr $8fd3c.l */
    if (sub_08FD3C(m, r) < 0) {
        return -1;
    }

    if (rd8(m, 0x0040AFECu) != 0u) {                /* 0x0A308A..0x0A3090 tst.b $40afec.l ; beq.b $a30b0 */
        push_long(m, r, 0x000A3096u);               /* 0x0A3092 bsr.w $a3122 */
        if (sub_0A3122(m, r) < 0) {
            return -1;
        }
        wr16(m, 0x0041F7DAu, 0u);                   /* 0x0A3096 clr.w $41f7da.l */
        wr16(m, 0x0041F774u, 0u);                   /* 0x0A309C clr.w $41f774.l */
        wr16(m, 0x0041F772u, 0x000Bu);              /* 0x0A30A2 move.w #$b, $41f772.l */
        wr8(m, 0x00407B90u, 0u);                    /* 0x0A30AA clr.b $407b90.l */
    }

    r->a[7] += 4u;                                  /* 0x0A30B0 rts */
    return 0;
}
