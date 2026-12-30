/* ROM 0x09A6A6: clear 0x413000 slots, dispatch character intro setup by 0x41F858/59, tick tasks, and set state 0x09A6C0. */
#include "pb_auto.h"

/* ROM 0x002EE4: clear the first word of 32 6-byte slots at 0x413000. */
static int sub_002EE4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = 0x00413000u;                      /* 0x002EE8 lea.l $413000.l, a0 */
    uint16_t d0_w;

    r->a[7] = sp - 8u;                              /* 0x002EE4 movem.l d0/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);

    for (d0_w = 0x1Fu; ; d0_w--) {                  /* 0x002EEE..0x002EF6 */
        wr16(m, a0, 0u);                            /* 0x002EF0 clr.w (a0) */
        a0 += 6u;                                   /* 0x002EF2 lea.l $6(a0), a0 */
        if (d0_w == 0u) {
            break;
        }
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x002EFA movem.l (a7)+, d0/a0 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;                              /* 0x002EFE rts */
    return 0;
}

/* 0x003E42 (no capture reaches it yet, not counted): stop cached sound channel note and emit stop/release packets to C00480 ring. */
static int sub_003E42(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint8_t ch = (uint8_t)(rd8(m, a0) & 0x7Fu);     /* 0x003E42..0x003E46 */
    uint32_t cache_addr = a5 - 0x1B54u + ch;        /* 0x003E4A lea.l -$1b54(a5), a2 */
    uint8_t note = rd8(m, cache_addr);              /* 0x003E4E move.b (a2, d0.w), d2 */
    uint32_t a2;

    r->d[0] = ch;                                   /* 0x003E42 moveq #0, d0 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | note;
    r->a[2] = a5 - 0x1B54u;

    if (note != 0u) {                               /* 0x003E52 beq.b $3e78 */
        wr8(m, cache_addr, 0u);                     /* 0x003E54 clr.b (a2, d0.w) */

        a2 = a5 - 0x1AD4u;                          /* 0x003E58 lea.l -$1ad4(a5), a2 */
        wr16(m, a2, 0x0486u);                       /* 0x003E5C move.w #$486, (a2)+ */
        wr8(m, a2 + 2u, note);                      /* 0x003E60 move.b d2, (a2)+ */
        wr8(m, a2 + 3u, 0u);                        /* 0x003E62 move.b #$0, (a2)+ */
        r->a[2] = a2 + 4u;
        push_long(m, r, 0x00003E6Au);               /* 0x003E66 bsr.w $3c32 */
        if (Pb_003C32(m, r) < 0) {
            return -1;
        }

        a2 = a5 - 0x1AD4u;                          /* 0x003E6A lea.l -$1ad4(a5), a2 */
        wr16(m, a2, 0x0382u);                       /* 0x003E6E move.w #$382, (a2)+ */
        wr8(m, a2 + 2u, note);                      /* 0x003E72 move.b d2, (a2)+ */
        r->a[2] = a2 + 3u;
        push_long(m, r, 0x00003E78u);               /* 0x003E74 bsr.w $3c32 */
        if (Pb_003C32(m, r) < 0) {
            return -1;
        }
    }

    r->a[7] += 4u;                                  /* 0x003E78 rts */
    return 0;
}

/* ROM 0x003E00: execute sound command script ID (SP+4.w) against C00480 ring. */
static int sub_003E00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 24u;
    uint16_t id, d1_w, disp;
    uint32_t a0, a1;
    uint8_t cmd;

    r->a[7] = save_sp;                              /* 0x003E00 movem.l d0-d2/a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[0]);
    wr32(m, save_sp + 16u, r->a[1]);
    wr32(m, save_sp + 20u, r->a[2]);

    id = rd16(m, sp + 4u);                          /* 0x003E04 move.w $1c(a7), d0 */
    a1 = 0x00C00000u;                               /* 0x003E08 lea.l $c00000.l, a1 */
    d1_w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);   /* 0x003E0E..0x003E12 */
    a0 = rd32(m, a5 - 0x1B5Cu);                     /* 0x003E14 movea.l -$1b5c(a5), a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)id * 4)); /* 0x003E18 movea.l (a0, d0.w*4), a0 */
    cmd = rd8(m, a0);                               /* 0x003E1C..0x003E1E moveq #0, d0 ; move.b (a0)+, d0 */
    a0 += 1u;
    disp = rd16(m, 0x00003E38u + (uint32_t)cmd * 2u); /* 0x003E20 move.w $3e38(pc, d0.w*2), d0 */

    r->d[0] = disp;
    r->d[1] = set_word(r->d[1], d1_w);
    r->a[0] = a0;
    r->a[1] = a1;

    push_long(m, r, 0x00003E2Cu);                   /* 0x003E28 jsr $3e38(pc, d0.w) */
    switch (0x00003E38u + (uint32_t)(int32_t)(int16_t)disp) {
    case 0x00003E42u:
        /* 0x003E42 (no capture reaches it yet, not counted) */
        if (sub_003E42(m, r) < 0) {
            return -1;
        }
        break;
    case 0x00003E7Au:
        if (Pb_003E7A(m, r) < 0) {
            return -1;
        }
        break;
    case 0x00003EAAu:
        /* 0x003EAA (no capture reaches it yet, not counted) */
        r->a[7] += 4u;                              /* 0x003EAA rts */
        break;
    default:
        return -1;
    }

    d1_w = (uint16_t)r->d[1];
    d1_w = (uint16_t)(d1_w + d1_w);                 /* 0x003E2C add.w d1, d1 */
    wr16(m, a1 + 0x480u, d1_w);                     /* 0x003E2E move.w d1, $480(a1) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x003E32 movem.l (a7)+, d0-d2/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[1] = rd32(m, save_sp + 16u);
    r->a[2] = rd32(m, save_sp + 20u);
    r->a[7] = sp + 4u;                              /* 0x003E36 rts */
    return 0;
}

static int call_sound_cmd(const f3mem_t *m, f3regs_t *r, uint16_t id, uint32_t ret_pc)
{
    push_word(m, r, id);
    push_long(m, r, ret_pc);
    if (sub_003E00(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;
    return 0;
}

/* ROM 0x08CC16: load palette setup from base table 0x0BA306 using D0.w and D1.w. */
static int sub_08CC16(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[0]);                       /* 0x08CC16 movem.l a0, -(a7) */
    r->a[0] = 0x000BA306u;                          /* 0x08CC1A lea.l $ba306.l, a0 */
    push_long(m, r, 0x0008CC24u);                   /* 0x08CC20 bsr.w $8cc2a */
    if (Pb_08CC2A(m, r) < 0) {
        return -1;
    }
    r->a[0] = rd32(m, r->a[7]);                     /* 0x08CC24 movem.l (a7)+, a0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x08CC28 rts */
    return 0;
}

/* ROM 0x09C668: character 0 intro setup (palette 0, clear FG1, sound 0x3C/0x1D/0x1E). */
static int sub_09C668(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], 0u);                /* 0x09C668 move.w #$0, d0 */
    r->d[1] = set_word(r->d[1], 3u);                /* 0x09C66C move.w #$3, d1 */
    push_long(m, r, 0x0009C676u);                   /* 0x09C670 jsr $8cc16.l */
    if (sub_08CC16(m, r) < 0) { return -1; }
    push_long(m, r, 0x0009C67Cu);                   /* 0x09C676 jsr $585c.l */
    if (Pb_00585C(m, r) < 0) { return -1; }
    if (call_sound_cmd(m, r, 0x3Cu, 0x0009C686u) < 0) { return -1; } /* 0x09C67C..0x09C686 */
    if (call_sound_cmd(m, r, 0x1Du, 0x0009C694u) < 0) { return -1; } /* 0x09C68A..0x09C694 */
    if (call_sound_cmd(m, r, 0x1Eu, 0x0009C6A2u) < 0) { return -1; } /* 0x09C698..0x09C6A2 */
    r->a[7] += 4u;                                  /* 0x09C6A6 rts */
    return 0;
}

/* ROM 0x09CCC4: character 1 intro setup (palette 1, clear FG1, sound 0x55/0x32). */
static int sub_09CCC4(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], 1u);                /* 0x09CCC4 move.w #$1, d0 */
    r->d[1] = set_word(r->d[1], 3u);                /* 0x09CCC8 move.w #$3, d1 */
    push_long(m, r, 0x0009CCD2u);                   /* 0x09CCCC jsr $8cc16.l */
    if (sub_08CC16(m, r) < 0) { return -1; }
    push_long(m, r, 0x0009CCD8u);                   /* 0x09CCD2 jsr $585c.l */
    if (Pb_00585C(m, r) < 0) { return -1; }
    if (call_sound_cmd(m, r, 0x55u, 0x0009CCE2u) < 0) { return -1; } /* 0x09CCD8..0x09CCE2 */
    if (call_sound_cmd(m, r, 0x32u, 0x0009CCF0u) < 0) { return -1; } /* 0x09CCE6..0x09CCF0 */
    r->a[7] += 4u;                                  /* 0x09CCF4 rts */
    return 0;
}

/* ROM 0x09B678: character 2 intro setup (palette 2, sound 0x1F/0x20). */
static int sub_09B678(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], 2u);                /* 0x09B678 move.w #$2, d0 */
    r->d[1] = set_word(r->d[1], 3u);                /* 0x09B67C move.w #$3, d1 */
    push_long(m, r, 0x0009B686u);                   /* 0x09B680 jsr $8cc16.l */
    if (sub_08CC16(m, r) < 0) { return -1; }
    if (call_sound_cmd(m, r, 0x1Fu, 0x0009B690u) < 0) { return -1; } /* 0x09B686..0x09B690 */
    if (call_sound_cmd(m, r, 0x20u, 0x0009B69Eu) < 0) { return -1; } /* 0x09B694..0x09B69E */
    r->a[7] += 4u;                                  /* 0x09B6A2 rts */
    return 0;
}

/* ROM 0x09D6FE: character 3 intro setup (palette 3, clear FG3, sound 0x52). */
static int sub_09D6FE(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], 3u);                /* 0x09D6FE move.w #$3, d0 */
    r->d[1] = set_word(r->d[1], 3u);                /* 0x09D702 move.w #$3, d1 */
    push_long(m, r, 0x0009D70Cu);                   /* 0x09D706 jsr $8cc16.l */
    if (sub_08CC16(m, r) < 0) { return -1; }
    push_long(m, r, 0x0009D712u);                   /* 0x09D70C jsr $58b0.l */
    if (Pb_0058B0(m, r) < 0) { return -1; }
    if (call_sound_cmd(m, r, 0x52u, 0x0009D71Cu) < 0) { return -1; } /* 0x09D712..0x09D71C */
    r->a[7] += 4u;                                  /* 0x09D720 rts */
    return 0;
}

/* ROM 0x09E9D4: character 4 intro setup (palette 4, clear FG1/FG2, sound 0x45). */
static int sub_09E9D4(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], 4u);                /* 0x09E9D4 move.w #$4, d0 */
    r->d[1] = set_word(r->d[1], 3u);                /* 0x09E9D8 move.w #$3, d1 */
    push_long(m, r, 0x0009E9E2u);                   /* 0x09E9DC jsr $8cc16.l */
    if (sub_08CC16(m, r) < 0) { return -1; }
    push_long(m, r, 0x0009E9E8u);                   /* 0x09E9E2 jsr $585c.l */
    if (Pb_00585C(m, r) < 0) { return -1; }
    push_long(m, r, 0x0009E9EEu);                   /* 0x09E9E8 jsr $5886.l */
    if (Pb_005886(m, r) < 0) { return -1; }
    if (call_sound_cmd(m, r, 0x45u, 0x0009E9F8u) < 0) { return -1; } /* 0x09E9EE..0x09E9F8 */
    r->a[7] += 4u;                                  /* 0x09E9FC rts */
    return 0;
}

/* ROM 0x09E252: character 5 intro setup (palette 5, sound 0x64, clear FG1/FG2). */
static int sub_09E252(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], 5u);                /* 0x09E252 move.w #$5, d0 */
    r->d[1] = set_word(r->d[1], 3u);                /* 0x09E256 move.w #$3, d1 */
    push_long(m, r, 0x0009E260u);                   /* 0x09E25A jsr $8cc16.l */
    if (sub_08CC16(m, r) < 0) { return -1; }
    if (call_sound_cmd(m, r, 0x64u, 0x0009E26Au) < 0) { return -1; } /* 0x09E260..0x09E26A */
    push_long(m, r, 0x0009E274u);                   /* 0x09E26E jsr $585c.l */
    if (Pb_00585C(m, r) < 0) { return -1; }
    push_long(m, r, 0x0009E27Au);                   /* 0x09E274 jsr $5886.l */
    if (Pb_005886(m, r) < 0) { return -1; }
    r->a[7] += 4u;                                  /* 0x09E27A rts */
    return 0;
}

/* ROM 0x09BE28: character 6 intro setup (palette 6, clear FG1, sound 0x31). */
static int sub_09BE28(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], 6u);                /* 0x09BE28 move.w #$6, d0 */
    r->d[1] = set_word(r->d[1], 3u);                /* 0x09BE2C move.w #$3, d1 */
    push_long(m, r, 0x0009BE36u);                   /* 0x09BE30 jsr $8cc16.l */
    if (sub_08CC16(m, r) < 0) { return -1; }
    push_long(m, r, 0x0009BE3Cu);                   /* 0x09BE36 jsr $585c.l */
    if (Pb_00585C(m, r) < 0) { return -1; }
    if (call_sound_cmd(m, r, 0x31u, 0x0009BE46u) < 0) { return -1; } /* 0x09BE3C..0x09BE46 */
    r->a[7] += 4u;                                  /* 0x09BE4A rts */
    return 0;
}

/* ROM 0x09AC9A: character 7 intro setup (palette 7, sound 0x4B/0x4C/0x2A/0x2D). */
static int sub_09AC9A(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 7u;                                   /* 0x09AC9A moveq #$7, d0 */
    r->d[1] = 3u;                                   /* 0x09AC9C moveq #$3, d1 */
    push_long(m, r, 0x0009ACA4u);                   /* 0x09AC9E jsr $8cc16.l */
    if (sub_08CC16(m, r) < 0) { return -1; }
    if (call_sound_cmd(m, r, 0x4Bu, 0x0009ACAEu) < 0) { return -1; } /* 0x09ACA4..0x09ACAE */
    if (call_sound_cmd(m, r, 0x4Cu, 0x0009ACBCu) < 0) { return -1; } /* 0x09ACB2..0x09ACBC */
    if (call_sound_cmd(m, r, 0x2Au, 0x0009ACCAu) < 0) { return -1; } /* 0x09ACC0..0x09ACCA */
    if (call_sound_cmd(m, r, 0x2Du, 0x0009ACD8u) < 0) { return -1; } /* 0x09ACCE..0x09ACD8 */
    r->a[7] += 4u;                                  /* 0x09ACDC rts */
    return 0;
}

/* ROM 0x09F436: character 8/9 intro setup (palette 8, clear FG1, sound 0x6A). */
static int sub_09F436(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], 8u);                /* 0x09F436 move.w #$8, d0 */
    r->d[1] = set_word(r->d[1], 3u);                /* 0x09F43A move.w #$3, d1 */
    push_long(m, r, 0x0009F444u);                   /* 0x09F43E jsr $8cc16.l */
    if (sub_08CC16(m, r) < 0) { return -1; }
    push_long(m, r, 0x0009F44Au);                   /* 0x09F444 jsr $585c.l */
    if (Pb_00585C(m, r) < 0) { return -1; }
    if (call_sound_cmd(m, r, 0x6Au, 0x0009F454u) < 0) { return -1; } /* 0x09F44A..0x09F454 */
    r->a[7] += 4u;                                  /* 0x09F458 rts */
    return 0;
}

/* ROM 0x09A6D6: look up side character ID from 0x09A8E8[A5+0x30FA], run handler 0x09A6FA[id], and set A5+0x30FC. */
static int sub_09A6D6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t side = rd16(m, a5 + 0x30FAu);          /* 0x09A6DC move.w $30fa(a5), d0 */
    uint32_t ptr = rd32(m, 0x0009A8E8u + (uint32_t)((int32_t)(int16_t)side * 4)); /* 0x09A6D6..0x09A6E0 */
    uint16_t d0_w = (uint16_t)(rd8(m, ptr) & 0x0Fu); /* 0x09A6E4..0x09A6E6 move.b (a0), d0 ; andi.w #$f, d0 */
    uint32_t handler = rd32(m, 0x0009A6FAu + (uint32_t)((int32_t)(int16_t)d0_w * 4)); /* 0x09A6EA..0x09A6EE */

    r->d[0] = set_word(r->d[0], d0_w);
    r->a[0] = handler;

    push_long(m, r, 0x0009A6F4u);                   /* 0x09A6F2 jsr (a0) */
    switch (handler) {
    case 0x0009C668u: if (sub_09C668(m, r) < 0) { return -1; } break;
    case 0x0009CCC4u: if (sub_09CCC4(m, r) < 0) { return -1; } break;
    case 0x0009B678u: if (sub_09B678(m, r) < 0) { return -1; } break;
    case 0x0009D6FEu: if (sub_09D6FE(m, r) < 0) { return -1; } break;
    case 0x0009E9D4u: if (sub_09E9D4(m, r) < 0) { return -1; } break;
    case 0x0009E252u: if (sub_09E252(m, r) < 0) { return -1; } break;
    case 0x0009BE28u: if (sub_09BE28(m, r) < 0) { return -1; } break;
    case 0x0009AC9Au: if (sub_09AC9A(m, r) < 0) { return -1; } break;
    case 0x0009F436u: if (sub_09F436(m, r) < 0) { return -1; } break;
    default: return -1;
    }

    wr8(m, a5 + 0x30FCu, 0xFFu);                    /* 0x09A6F4 st.b $30fc(a5) */
    r->a[7] += 4u;                                  /* 0x09A6F8 rts */
    return 0;
}

int Pb_09A6A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    push_long(m, r, 0x0009A6ACu);                   /* 0x09A6A6 jsr $2ee4.l */
    if (sub_002EE4(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x0009A6B0u);                   /* 0x09A6AC bsr.w $9a6d6 */
    if (sub_09A6D6(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x0009A6B6u);                   /* 0x09A6B0 jsr $8a6c0.l */
    if (Pb_08A6C0(m, r) < 0) {
        return -1;
    }

    wr32(m, a5 + 0x30ECu, 0x0009A6C0u);             /* 0x09A6B6 move.l #$9a6c0, $30ec(a5) */
    r->a[7] += 4u;                                  /* 0x09A6BE rts */
    return 0;
}
