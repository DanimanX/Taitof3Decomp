/* ROM 0x062D96: ending background task loop; advances background script slot 0 (D0=0x8002) via 0x05DBD6 and yields one frame via jsr $A86. */
#include "kk_auto.h"

/* ROM 0x0024D6: clear tilemap/VRAM at 0x610000 and palette/scroll RAM at 0x62A000. */
static int sKk_0024D6(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00610000u;                                         /* 0x0024D6 lea.l $610000.l,a0 */
    r->d[1] = 0x00001000u;                                         /* 0x0024DC move.l #$1000,d1 */
    push_long(m, r, 0x000024E8u);                                  /* 0x0024E2 jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0) {
        return -1;
    }
    r->a[0] = 0x0062A000u;                                         /* 0x0024E8 lea.l $62a000.l,a0 */
    r->d[1] = 0x00000200u;                                         /* 0x0024EE move.l #$200,d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                          /* 0x0024F4 move.w #$3f,d0 */
    return Kk_001FC6(m, r);                                        /* 0x0024F8 jmp $1fc6.l */
}

/* 0x0024FE (no capture reaches it yet, not counted): clear tilemap/VRAM at 0x611000 and RAM at 0x62A200. */
static int sKk_0024FE(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00611000u;                                         /* 0x0024FE lea.l $611000.l,a0 */
    r->d[1] = 0x00001000u;                                         /* 0x002504 move.l #$1000,d1 */
    push_long(m, r, 0x00002510u);                                  /* 0x00250A jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0) {
        return -1;
    }
    r->a[0] = 0x0062A200u;                                         /* 0x002510 lea.l $62a200.l,a0 */
    r->d[1] = 0x00000200u;                                         /* 0x002516 move.l #$200,d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                          /* 0x00251C move.w #$3f,d0 */
    return Kk_001FC6(m, r);                                        /* 0x002520 jmp $1fc6.l */
}

/* 0x0025CA (no capture reaches it yet, not counted): mask words at A0 with 0xFE00 for D1/2 words. */
static int sKk_0025CA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d0w = 0xFE00u;                                        /* 0x0025CA move.w #$fe00,d0 */
    uint16_t d1w = (uint16_t)((r->d[1] >> 1) - 1u);                /* 0x0025CE..0x0025D0 lsr.l #$1,d1 ; subq.w #$1,d1 */
    r->d[0] = set_word(r->d[0], d0w);
    do {
        wr16(m, a0, (uint16_t)(rd16(m, a0) & d0w));                /* 0x0025D2 and.w d0,(a0)+ */
        a0 += 2u;
    } while (d1w-- != 0u);                                         /* 0x0025D4 dbra d1,$25d2 */
    r->a[0] = a0;
    r->d[1] = set_word(r->d[1], 0xFFFFu);
    r->a[7] += 4u;                                                 /* 0x0025D8 rts */
    return 0;
}

/* 0x002526 (no capture reaches it yet, not counted): clear tilemap/VRAM at 0x612000 and associated RAM ranges. */
static int sKk_002526(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00612000u;                                         /* 0x002526 lea.l $612000.l,a0 */
    r->d[1] = 0x00001000u;                                         /* 0x00252C move.l #$1000,d1 */
    push_long(m, r, 0x00002538u);                                  /* 0x002532 jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0) {
        return -1;
    }
    r->a[0] = 0x0062A400u;                                         /* 0x002538 lea.l $62a400.l,a0 */
    r->d[1] = 0x00000200u;                                         /* 0x00253E move.l #$200,d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                          /* 0x002544 move.w #$3f,d0 */
    push_long(m, r, 0x0000254Eu);                                  /* 0x002548 jsr $1fc6.l */
    if (Kk_001FC6(m, r) < 0) {
        return -1;
    }
    r->a[0] = 0x00624400u;                                         /* 0x00254E lea.l $624400.l,a0 */
    r->d[1] = 0x00000200u;                                         /* 0x002554 move.l #$200,d1 */
    push_long(m, r, 0x0000255Eu);                                  /* 0x00255A jsr $25ca(pc) */
    sKk_0025CA(m, r);
    r->a[0] = 0x00628400u + (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u); /* 0x00255E..0x002564 */
    r->d[0] = set_word(r->d[0], 0x0080u);                          /* 0x002568 move.w #$80,d0 */
    r->d[1] = 0x000001C0u;                                         /* 0x00256C move.l #$1c0,d1 */
    return Kk_001FC6(m, r);                                        /* 0x002572 jmp $1fc6.l */
}

/* ROM 0x05EDCE: load screen layout entry D0 from table 0x05E70E into plane VRAM. */
static int sKk_05EDCE(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w, mode;
    uint32_t d1, a0;

    r->a[7] -= 12u;                                                /* 0x05EDCE movem.l d0-d1/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    d1 = r->d[0];                                                  /* 0x05EDD2 move.l d0,d1 */
    r->d[1] = d1;
    d0w = (uint16_t)((uint16_t)r->d[0] << 4);                      /* 0x05EDD4 lsl.w #$4,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    a0 = 0x0005E70Eu + (uint32_t)(int32_t)(int16_t)d0w;            /* 0x05EDD6 lea.l $5e70e(pc,d0.w),a0 */
    r->a[0] = a0;
    mode = rd16(m, a0);                                            /* 0x05EDDC..0x05EDF4 */
    if (mode == 0u) {
        r->a[1] = 0x00610000u;                                     /* 0x05EE08 lea.l $610000.l,a1 */
        r->a[2] = 0x000024D6u;                                     /* 0x05EE0E lea.l $24d6.l,a2 */
    } else if (mode == 1u) {
        r->a[1] = 0x00611000u;                                     /* 0x05EE18 lea.l $611000.l,a1 */
        r->a[2] = 0x000024FEu;                                     /* 0x05EE1E lea.l $24fe.l,a2 */
    } else if (mode == 2u) {
        r->a[1] = 0x00612000u;                                     /* 0x05EE28 lea.l $612000.l,a1 */
        r->a[2] = 0x00002526u;                                     /* 0x05EE2E lea.l $2526.l,a2 */
    } else {
        r->a[1] = 0x00613000u;                                     /* 0x05EDF8 lea.l $613000.l,a1 */
        r->a[2] = 0x00002578u;                                     /* 0x05EDFE lea.l $2578.l,a2 */
    }
    d1 = (d1 << 16) | (d1 >> 16);                                  /* 0x05EE34 swap d1 */
    r->d[1] = d1;
    if ((d1 & 0x8000u) == 0u) {                                    /* 0x05EE36..0x05EE38 tst.w d1 ; bmi.w $5ee46 */
        push_long(m, r, r->a[1]);                                  /* 0x05EE3C movem.l a0-a1,-(a7) */
        push_long(m, r, r->a[0]);
        push_long(m, r, 0x0005EE42u);                              /* 0x05EE40 jsr (a2) */
        int rc;
        if (r->a[2] == 0x000024D6u) rc = sKk_0024D6(m, r);
        else if (r->a[2] == 0x000024FEu) rc = sKk_0024FE(m, r);
        else if (r->a[2] == 0x00002526u) rc = sKk_002526(m, r);
        else rc = Kk_002578(m, r);
        if (rc < 0) return -1;
        r->a[0] = rd32(m, r->a[7] + 0u);                           /* 0x05EE42 movem.l (a7)+,a0-a1 */
        r->a[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        a0 = r->a[0];
    }
    push_word(m, r, rd16(m, a0 + 2u));                             /* 0x05EE46..0x05EE4A */
    r->d[0] = (uint32_t)rd16(m, a0 + 4u);                          /* 0x05EE4C..0x05EE4E */
    r->a[1] += (uint32_t)(int32_t)(int16_t)r->d[0];                /* 0x05EE52 adda.w d0,a1 */
    push_long(m, r, r->a[1]);                                      /* 0x05EE54 move.l a1,-(a7) */
    r->d[0] = rd32(m, a0 + 6u);                                    /* 0x05EE56 move.l $6(a0),d0 */
    push_long(m, r, r->d[0]);                                      /* 0x05EE5A move.l d0,-(a7) */
    if ((int32_t)rd32(m, a0 + 0x0Au) < 0) {                        /* 0x05EE5C..0x05EE60 */
        /* 0x05EE74 (no capture reaches it yet, not counted) */
        push_long(m, r, 0x0005EE7Au);
        if (Kk_003F94(m, r) < 0)
            return -1;
    } else {
        push_long(m, r, 0x0005EE6Au);                              /* 0x05EE64 jsr $3fbe.l */
        if (Kk_003FBE(m, r) < 0)
            return -1;
    }
    r->a[7] += 10u;                                                /* 0x05EE6A lea.l $a(a7),a7 */
    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x05EE6E movem.l (a7)+,d0-d1/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] += 16u;                                                /* 0x05EE72 rts */
    return 0;
}

/* ROM 0x05DBD6: advance background script slot (D0>=0 steps, D0<0 initializes). */
static int sKk_05DBD6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7] - 24u;                                   /* 0x05DBD6 movem.l d1-d3/a0-a2,-(a7) */
    uint32_t a0, a1, d0;
    uint16_t slot, w;

    r->a[7] = sp;
    wr32(m, sp + 0u, r->d[1]);
    wr32(m, sp + 4u, r->d[2]);
    wr32(m, sp + 8u, r->d[3]);
    wr32(m, sp + 12u, r->a[0]);
    wr32(m, sp + 16u, r->a[1]);
    wr32(m, sp + 20u, r->a[2]);

    if ((int32_t)r->d[0] < 0) {                                    /* 0x05DBDA..0x05DBDC tst.l d0 ; bmi.w $5dcb8 */
        /* 0x05DCB8 (no capture reaches it yet, not counted) */
        return -1;
    }

    d0 = (r->d[0] << 16) | (r->d[0] >> 16);                        /* 0x05DBEA swap d0 */
    slot = (uint16_t)(d0 & 0x0003u);                               /* 0x05DBEC andi.w #$3,d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(slot << 2);               /* 0x05DBF0..0x05DBF2 */
    r->d[0] = d0;
    a0 = rd32(m, 0x0005DE60u + (uint32_t)(int32_t)(int16_t)(slot << 2)); /* 0x05DBF4..0x05DBF8 */
    r->a[0] = a0;

    if ((int32_t)rd32(m, a0) < 0) {                                /* 0x05DBFC..0x05DBFE (no capture reaches it yet, not counted) */
        goto done;
    }

    a1 = rd32(m, a0 + 4u);                                         /* 0x05DC00 movea.l $4(a0),a1 */
    r->a[1] = a1;
    w = rd16(m, a1);                                               /* 0x05DC04 move.w (a1),d0 */
    d0 = set_word(d0, w);
    r->d[0] = d0;
    if (rd8(m, a0 + 8u) != (uint8_t)w) {                           /* 0x05DC06..0x05DC0A (no capture reaches it yet, not counted) */
        wr8(m, a0 + 8u, (uint8_t)(rd8(m, a0 + 8u) + 1u));          /* 0x05DC0E addq.b #$1,$8(a0) */
        goto done;
    }

    w = rd16(m, a1 + 2u);                                          /* 0x05DC16 move.w $2(a1),d0 */
    uint16_t hi = (uint16_t)(w & 0xFF00u);                         /* 0x05DC1A andi.w #$ff00,d0 */
    d0 = set_word(d0, hi);
    r->d[0] = d0;
    if ((int16_t)hi < 0) {                                         /* 0x05DC1E..0x05DC20 (no capture reaches it yet, not counted) */
        d0 = ((uint32_t)hi << 16) | (uint32_t)(w & 0x00FFu);       /* 0x05DC54..0x05DC6E */
        r->d[0] = d0;
        push_long(m, r, 0x0005DC76u);                              /* 0x05DC72 jsr $5edce(pc) */
        if (sKk_05EDCE(m, r) < 0) {
            return -1;
        }
    } else if (hi == 0u) {                                         /* 0x05DC24 beq.w $5dc5a */
        d0 = (uint32_t)(w & 0x00FFu);                              /* 0x05DC5A..0x05DC6E */
        r->d[0] = d0;
        push_long(m, r, 0x0005DC76u);                              /* 0x05DC72 jsr $5edce(pc) */
        if (sKk_05EDCE(m, r) < 0) {
            return -1;
        }
    } else if (hi == 0x0100u) {                                    /* 0x05DC2C..0x05DC38 (no capture reaches it yet, not counted) */
        push_long(m, r, 0x0005DC46u);                              /* 0x05DC40 jsr $24fe.l */
        if (sKk_0024FE(m, r) < 0) {
            return -1;
        }
    } else {
        push_long(m, r, 0x0005DC50u);                              /* 0x05DC4A jsr $24d6.l */
        if (sKk_0024D6(m, r) < 0) {
            return -1;
        }
    }

    wr8(m, a0 + 8u, 0u);                                           /* 0x05DC76 move.b #$0,$8(a0) */
    a1 = rd32(m, a0 + 4u) + 4u;                                    /* 0x05DC7C..0x05DC80 */
    r->a[1] = a1;
    wr32(m, a0 + 4u, a1);                                          /* 0x05DC82 move.l a1,$4(a0) */
    if ((int16_t)rd16(m, a1) < 0) {                                /* 0x05DC86..0x05DC88 (no capture reaches it yet, not counted) */
        if ((int8_t)rd8(m, a0 + 9u) < 0) {                         /* 0x05DC8C..0x05DC90 tst.b $9(a0) ; bpl.w $5dc98 */
            wr32(m, a0 + 4u, rd32(m, a0));                         /* 0x05DCA6 move.l (a0),$4(a0) */
            r->d[0] = set_word(r->d[0], 0xFFFFu);                  /* 0x05DCAA move.w #$ffff,d0 */
        } else {
            wr32(m, a0, 0xFFFFFFFFu);                              /* 0x05DC98 move.l #$ffffffff,(a0) */
            r->d[0] = set_word(r->d[0], 0xFFF7u);                  /* 0x05DC9E move.w #$fff7,d0 */
        }
    } else {
        r->d[0] = 0u;                                              /* 0x05DCB2 moveq #$0,d0 */
    }

done:
    sp = r->a[7];                                                  /* 0x05DBE4 movem.l (a7)+,d1-d3/a0-a2 */
    r->d[1] = rd32(m, sp + 0u);
    r->d[2] = rd32(m, sp + 4u);
    r->d[3] = rd32(m, sp + 8u);
    r->a[0] = rd32(m, sp + 12u);
    r->a[1] = rd32(m, sp + 16u);
    r->a[2] = rd32(m, sp + 20u);
    r->a[7] = sp + 24u;
    r->a[7] += 4u;                                                 /* 0x05DBE8 rts */
    return 0;
}

int Kk_062D96(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x062D96u: goto L_062D96;
    case 0x062DAAu:
        /* 0x062DAA (no capture reaches it yet, not counted) */
        r->a[7] += 2u;                                             /* 0x062DAA addq.l #$2,a7 */
        goto L_062D96;                                             /* 0x062DAC bra.w $62d96 */
    default:
        return -1;
    }

L_062D96:
    r->d[0] = 0x00008002u;                                         /* 0x062D96 move.l #$8002,d0 */
    push_long(m, r, 0x00062DA2u);                                  /* 0x062D9C jsr $5dbd6.l */
    if (sKk_05DBD6(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 0x0001u);                                      /* 0x062DA2 move.w #$1,-(a7) */
    push_long(m, r, 0x00062DAAu);                                  /* 0x062DA6 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}
