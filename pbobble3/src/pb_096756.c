/* ROM 0x096756: dispatch stage-select state machine A5+0x3084 via jump table at 0x096770 (states 0..6 reached). */
#include "pb_auto.h"

/* ROM 0x002FF4: allocate sprite/tile object slot via Pb_002F00 using descriptor table at 0x0031FA. */
static int sub_002FF4(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;
    int rc;

    push_long(m, r, r->a[6]);                   /* 0x002FF4 link.w a6, #$0 */
    r->a[6] = r->a[7];
    r->a[7] -= 16u;                             /* 0x002FF8 movem.l d1-d2/a0-a1, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->d[2]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);

    r->a[1] = rd32(m, r->a[6] + 0x08u);         /* 0x002FFC movea.l $8(a6), a1 */
    d0w = rd16(m, r->a[6] + 0x0Cu);             /* 0x003000 move.w $c(a6), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[6] + 0x0Eu)); /* 0x003004 move.w $e(a6), d1 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[6] + 0x10u)); /* 0x003008 move.w $10(a6), d2 */
    r->a[0] = 0x000031FAu;                      /* 0x00300C lea.l $31fa(pc), a0 */
    d0w = (uint16_t)(d0w << 6);                 /* 0x003010 lsl.w #$6, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    push_long(m, r, 0x00003016u);               /* 0x003012 jsr $2f00(pc) */
    if ((rc = Pb_002F00(m, r)) < 0) return rc;
    r->d[0] = r->a[0];                          /* 0x003016 move.l a0, d0 */

    r->d[1] = rd32(m, r->a[7] + 0u);            /* 0x003018 movem.l (a7)+, d1-d2/a0-a1 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] = r->a[6];                          /* 0x00301C unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                              /* 0x00301E rts */
    return 0;
}

/* ROM 0x003E00: stop/release sound resource by id at SP+4 via DPRAM 0xC00480 and Pb_003C32. */
static int sub_003E00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, a1, a2;
    uint16_t d0w, d1w, target_off;
    uint8_t d2b;
    int rc;

    r->a[7] -= 24u;                             /* 0x003E00 movem.l d0-d2/a0-a2, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);
    wr32(m, r->a[7] + 20u, r->a[2]);

    d0w = rd16(m, r->a[7] + 0x1Cu);             /* 0x003E04 move.w $1c(a7), d0 */
    a1 = 0x00C00000u;                           /* 0x003E08 lea.l $c00000.l, a1 */
    d1w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1); /* 0x003E0E..0x003E12 */
    a0 = rd32(m, a5 - 0x1B5Cu);                 /* 0x003E14 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x003E18 */
    d0w = (uint16_t)rd8(m, a0);                 /* 0x003E1C..0x003E1E */
    a0 += 1u;
    target_off = rd16(m, 0x00003E38u + (uint32_t)d0w * 2u); /* 0x003E20 */

    r->d[0] = (uint32_t)target_off;
    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = a0;
    r->a[1] = a1;

    push_long(m, r, 0x00003E2Cu);               /* 0x003E28 jsr $3e38(pc, d0.w) */
    if ((uint32_t)(0x00003E38 + (int16_t)target_off) == 0x00003E42u) {
        d0w = (uint16_t)(rd8(m, a0) & 0x7Fu);   /* 0x003E42..0x003E46 */
        a2 = a5 - 0x1B54u;                      /* 0x003E4A */
        d2b = rd8(m, a2 + (uint32_t)d0w);       /* 0x003E4E */
        r->d[0] = (uint32_t)d0w;
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;
        r->a[2] = a2;
        if (d2b != 0u) {                        /* 0x003E52 */
            wr8(m, a2 + (uint32_t)d0w, 0u);     /* 0x003E54 */
            a2 = a5 - 0x1AD4u;                  /* 0x003E58 */
            wr16(m, a2, 0x0486u);               /* 0x003E5C */
            wr8(m, a2 + 2u, d2b);               /* 0x003E60 */
            wr8(m, a2 + 3u, 0u);                /* 0x003E62 */
            r->a[2] = a2 + 4u;
            push_long(m, r, 0x00003E6Au);       /* 0x003E66 bsr.w $3c32 */
            if ((rc = Pb_003C32(m, r)) < 0) return rc;
            a2 = a5 - 0x1AD4u;                  /* 0x003E6A */
            wr16(m, a2, 0x0382u);               /* 0x003E6E */
            wr8(m, a2 + 2u, d2b);               /* 0x003E72 */
            r->a[2] = a2 + 3u;
            push_long(m, r, 0x00003E78u);       /* 0x003E74 bsr.w $3c32 */
            if ((rc = Pb_003C32(m, r)) < 0) return rc;
        }
        r->a[7] += 4u;                          /* 0x003E78 rts */
    } else if ((uint32_t)(0x00003E38 + (int16_t)target_off) == 0x00003E7Au) {
        d0w = (uint16_t)((((int16_t)rd8(m, a0) - 1) << 3) + rd8(m, a0 + 2u)); /* 0x003E7A..0x003E84 (approx low byte add) */
        a2 = (uint32_t)((int32_t)a5 + (int16_t)0xFB5Fu + (int16_t)d0w); /* 0x003E88 */
        d0w = (uint16_t)rd8(m, a2);
        r->d[0] = (uint32_t)d0w;
        r->a[2] = a2;
        if (d0w != 0u) {
            wr8(m, a2, 0u);
            a2 = a5 - 0x1AD4u;
            wr16(m, a2, 0x058Fu);
            wr8(m, a2 + 2u, rd8(m, a0));
            wr8(m, a2 + 3u, rd8(m, a0 + 2u));
            wr8(m, a2 + 4u, (uint8_t)d0w);
            r->a[2] = a2 + 5u;
            push_long(m, r, 0x00003EA8u);
            if ((rc = Pb_003C32(m, r)) < 0) return rc;
        }
        r->a[7] += 4u;                          /* 0x003EA8 rts */
    } else if ((uint32_t)(0x00003E38 + (int16_t)target_off) == 0x00003EAAu) {
        r->a[7] += 4u;                          /* 0x003EAA rts */
    } else {
        return -1;
    }

    d1w = (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1]); /* 0x003E2C add.w d1, d1 */
    wr16(m, a1 + 0x480u, d1w);                  /* 0x003E2E move.w d1, $480(a1) */

    r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x003E32 movem.l (a7)+, d0-d2/a0-a2 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[7] += 24u;
    r->a[7] += 4u;                              /* 0x003E36 rts */
    return 0;
}

/* ROM 0x00593C: clear all tilemaps and sprite/playfield state via Pb_00580C..Pb_0058DA. */
static int sub_00593C(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x00005940u);               /* 0x00593C jsr $580c.w */
    if ((rc = Pb_00580C(m, r)) < 0) return rc;
    push_long(m, r, 0x00005944u);               /* 0x005940 jsr $585c.w */
    if ((rc = Pb_00585C(m, r)) < 0) return rc;
    push_long(m, r, 0x00005948u);               /* 0x005944 jsr $5886.w */
    if ((rc = Pb_005886(m, r)) < 0) return rc;
    push_long(m, r, 0x0000594Cu);               /* 0x005948 jsr $58b0.w */
    if ((rc = Pb_0058B0(m, r)) < 0) return rc;
    push_long(m, r, 0x00005950u);               /* 0x00594C jsr $58da.w */
    if ((rc = Pb_0058DA(m, r)) < 0) return rc;
    r->a[7] += 4u;                              /* 0x005950 rts */
    return 0;
}

/* ROM 0x08A516: reset sorted-sprite queue count A5+0xA0C. */
static int sub_08A516(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[5] + 0x0A0Cu, 0u);             /* 0x08A516 clr.w $a0c(a5) */
    r->a[7] += 4u;                              /* 0x08A51A rts */
    return 0;
}

/* ROM 0x08ABB4: allocate palette/tile anim slots from descriptor list (A0) with speed D0.w. */
static int sub_08ABB4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], d3;
    uint16_t d4w = (uint16_t)r->d[0], d1w, d2w;
    int rc;

    r->a[7] -= 24u;                             /* 0x08ABB4 movem.l d0-d4/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->a[0]);

    r->d[4] = set_word(r->d[4], d4w);           /* 0x08ABB8 */
    for (;;) {
        d3 = rd32(m, a0);                       /* 0x08ABBA */
        a0 += 4u;
        r->a[0] = a0;
        r->d[3] = d3;
        if (d3 == 0u) {                         /* 0x08ABBC */
            break;
        }
        d1w = rd16(m, a0);                      /* 0x08ABBE..0x08ABC2 */
        d2w = rd16(m, a0 + 2u);                 /* 0x08ABC4 */
        a0 += 4u;
        r->a[0] = a0;
        r->d[1] = (uint32_t)d1w;
        r->d[2] = (uint32_t)d2w;
        push_word(m, r, d2w);                   /* 0x08ABC6 */
        push_word(m, r, d4w);                   /* 0x08ABC8 */
        push_word(m, r, d1w);                   /* 0x08ABCA */
        push_long(m, r, d3);                    /* 0x08ABCC */
        push_long(m, r, 0x0008ABD4u);           /* 0x08ABCE jsr $2ff4.l */
        if ((rc = sub_002FF4(m, r)) < 0) return rc;
        r->a[7] += 10u;                         /* 0x08ABD4 */
    }

    r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x08ABDA */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->a[0] = rd32(m, r->a[7] + 20u);
    r->a[7] += 24u;
    r->a[7] += 4u;                              /* 0x08ABDE rts */
    return 0;
}

/* ROM 0x08BCB4: set up fade-out to black on all 4 playfield and 4 sprite layers. */
static int sub_08BCB4(const f3mem_t *m, f3regs_t *r)
{
    static const uint32_t ret_bd66[4] = { 0x0008BCC6u, 0x0008BCDCu, 0x0008BCF2u, 0x0008BD08u };
    static const uint32_t ret_bdb8[4] = { 0x0008BD1Eu, 0x0008BD34u, 0x0008BD4Au, 0x0008BD60u };
    uint16_t i;
    int rc;

    for (i = 0u; i < 4u; i++) {
        push_word(m, r, 0x00E7u);
        push_word(m, r, 0u);
        push_word(m, r, i);
        push_long(m, r, ret_bd66[i]);           /* 0x08BCC0..0x08BD02 jsr $8bd66.l */
        if ((rc = Pb_08BD66(m, r)) < 0) return rc;
        r->a[7] += 6u;
    }
    for (i = 0u; i < 4u; i++) {
        push_word(m, r, 0x00E7u);
        push_word(m, r, 0u);
        push_word(m, r, i);
        push_long(m, r, ret_bdb8[i]);           /* 0x08BD18..0x08BD5A jsr $8bdb8.l */
        if ((rc = Pb_08BDB8(m, r)) < 0) return rc;
        r->a[7] += 6u;
    }
    r->a[7] += 4u;                              /* 0x08BD64 rts */
    return 0;
}

/* ROM 0x08CAE8: switch background music track to arg0, stopping current track A5+0x2EDE if active. */
static int sub_08CAE8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;
    int16_t d1w;
    int rc;

    push_long(m, r, r->a[6]);                   /* 0x08CAE8 link.w a6, #$0 */
    r->a[6] = r->a[7];
    r->a[7] -= 8u;                              /* 0x08CAEC movem.l d0-d1, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);

    d0w = rd16(m, r->a[6] + 0x08u);             /* 0x08CAF0 */
    d1w = (int16_t)rd16(m, a5 + 0x2EDEu);       /* 0x08CAF4 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], (uint16_t)d1w);
    if (d1w < 0 || (uint16_t)d1w != d0w) {      /* 0x08CAF8..0x08CAFC */
        if (d1w >= 0) {
            push_word(m, r, (uint16_t)d1w);     /* 0x08CAFE */
            push_long(m, r, 0x0008CB06u);       /* 0x08CB00 jsr $3e00.l */
            if ((rc = sub_003E00(m, r)) < 0) return rc;
            r->a[7] += 2u;                      /* 0x08CB06 */
        }
        wr16(m, a5 + 0x2EDEu, d0w);             /* 0x08CB0A */
        push_word(m, r, d0w);                   /* 0x08CB0E */
        push_long(m, r, 0x0008CB16u);           /* 0x08CB10 jsr $3c72.l */
        if ((rc = Pb_003C72(m, r)) < 0) return rc;
        r->a[7] += 2u;                          /* 0x08CB16 */
    }

    r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x08CB1A */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] = r->a[6];                          /* 0x08CB1E */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                              /* 0x08CB20 rts */
    return 0;
}

/* ROM 0x09743E: look up board slot D0.w position (X -> D0.w, Y -> D1.w) from table at 0x097450. */
static int sub_09743E(const f3mem_t *m, f3regs_t *r)
{
    int32_t idx = (int32_t)(int16_t)r->d[0] * 4;
    r->d[1] = set_word(r->d[1], rd16(m, (uint32_t)(0x00097452 + idx)));
    r->d[0] = set_word(r->d[0], rd16(m, (uint32_t)(0x00097450 + idx)));
    r->a[7] += 4u;                              /* 0x09744E rts */
    return 0;
}

/* ROM 0x0979A2: clip sprite arg0 at board-relative (arg1, arg2) against camera A5+0x3064/0x3068 and draw via Pb_002A70. */
static int sub_0979A2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0;
    int16_t d0w, d1w, d2w, d3w;
    int rc;

    push_long(m, r, r->a[6]);                   /* 0x0979A2 */
    r->a[6] = r->a[7];
    r->a[7] -= 28u;                             /* 0x0979A6 */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->d[5]);
    wr32(m, r->a[7] + 24u, r->a[0]);

    a0 = rd32(m, r->a[6] + 0x08u);
    d0w = (int16_t)(rd16(m, r->a[6] + 0x0Cu) + 0x00A0u);
    d1w = (int16_t)(0x0098u - rd16(m, r->a[6] + 0x0Eu));
    d2w = (int16_t)((rd8(m, a0 + 1u) + 1) << 3);
    d3w = (int16_t)((rd8(m, a0) + 1) << 4);
    d0w = (int16_t)(d0w - d2w - (int16_t)rd16(m, a5 + 0x3064u));
    d1w = (int16_t)(d1w - d3w + (int16_t)rd16(m, a5 + 0x3068u));

    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], (uint16_t)d0w);
    r->d[1] = set_word(r->d[1], (uint16_t)d1w);
    r->d[2] = (uint32_t)(uint16_t)d2w;
    r->d[3] = (uint32_t)(uint16_t)d3w;

    if (d0w <= 0x0140 && d1w <= 0x00E8) {
        d2w = (int16_t)(-(int16_t)((uint16_t)d2w << 1));
        d3w = (int16_t)(-d3w);
        r->d[2] = set_word(r->d[2], (uint16_t)d2w);
        r->d[3] = set_word(r->d[3], (uint16_t)d3w);
        if (d0w > d2w && d1w > d3w) {
            push_word(m, r, rd16(m, r->a[6] + 0x12u));
            push_word(m, r, rd16(m, r->a[6] + 0x14u));
            push_word(m, r, (uint16_t)d1w);
            push_word(m, r, (uint16_t)d0w);
            push_word(m, r, rd16(m, r->a[6] + 0x10u));
            push_long(m, r, a0);
            push_long(m, r, 0x00097A0Eu);       /* 0x097A08 jsr $2a70.l */
            if ((rc = Pb_002A70(m, r)) < 0) return rc;
            r->a[7] += 14u;
        }
    }

    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->a[0] = rd32(m, r->a[7] + 24u);
    r->a[7] += 28u;
    r->a[7] = r->a[6];
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                              /* 0x097A18 rts */
    return 0;
}

/* ROM 0x097A1A: clip sorted sprite arg0 at board-relative (arg1, arg2) against camera A5+0x3064/0x3068 and queue via Pb_08A5E2. */
static int sub_097A1A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0;
    int16_t d0w, d1w, d2w, d3w;
    int rc;

    push_long(m, r, r->a[6]);                   /* 0x097A1A */
    r->a[6] = r->a[7];
    r->a[7] -= 28u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->d[5]);
    wr32(m, r->a[7] + 24u, r->a[0]);

    a0 = rd32(m, r->a[6] + 0x08u);
    d0w = (int16_t)(rd16(m, r->a[6] + 0x0Cu) + 0x00A0u);
    d1w = (int16_t)(0x0098u - rd16(m, r->a[6] + 0x0Eu));
    d2w = (int16_t)((rd8(m, a0 + 1u) + 1) << 3);
    d3w = (int16_t)((rd8(m, a0) + 1) << 4);
    d0w = (int16_t)(d0w - d2w - (int16_t)rd16(m, a5 + 0x3064u));
    d1w = (int16_t)(d1w - d3w + (int16_t)rd16(m, a5 + 0x3068u));

    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], (uint16_t)d0w);
    r->d[1] = set_word(r->d[1], (uint16_t)d1w);
    r->d[2] = (uint32_t)(uint16_t)d2w;
    r->d[3] = (uint32_t)(uint16_t)d3w;

    if (d0w <= 0x0140 && d1w <= 0x00E8) {
        d2w = (int16_t)(-(int16_t)((uint16_t)d2w << 1));
        d3w = (int16_t)(-d3w);
        r->d[2] = set_word(r->d[2], (uint16_t)d2w);
        r->d[3] = set_word(r->d[3], (uint16_t)d3w);
        if (d0w > d2w && d1w > d3w) {
            d2w = (int16_t)(-(int16_t)rd16(m, r->a[6] + 0x16u));
            r->d[2] = set_word(r->d[2], (uint16_t)d2w);
            push_word(m, r, (uint16_t)d2w);
            push_word(m, r, rd16(m, r->a[6] + 0x14u));
            push_word(m, r, rd16(m, r->a[6] + 0x12u));
            push_word(m, r, rd16(m, r->a[6] + 0x10u));
            push_word(m, r, (uint16_t)d1w);
            push_word(m, r, (uint16_t)d0w);
            push_long(m, r, a0);
            push_long(m, r, 0x00097A8Eu);       /* 0x097A88 jsr $8a5e2.l */
            if ((rc = Pb_08A5E2(m, r)) < 0) return rc;
            r->a[7] += 16u;
        }
    }

    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->a[0] = rd32(m, r->a[7] + 24u);
    r->a[7] += 28u;
    r->a[7] = r->a[6];
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                              /* 0x097A98 rts */
    return 0;
}

/* ROM 0x0974DC: clamp camera Y A5+0x3068 and camera X A5+0x3064 to stage bounds. */
static int sub_0974DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int16_t d0w = (int16_t)rd16(m, a5 + 0x3068u);

    if (d0w > 0x0148) {
        d0w = 0x0148;
        wr16(m, a5 + 0x306Au, 0u);
    }
    if (d0w < (int16_t)0xFFE0u) {
        d0w = (int16_t)0xFFE0u;
        wr16(m, a5 + 0x306Au, 0u);
    }
    wr16(m, a5 + 0x3068u, (uint16_t)d0w);

    d0w = (int16_t)rd16(m, a5 + 0x3064u);
    if (d0w < (int16_t)rd16(m, a5 + 0x306Cu)) d0w = (int16_t)rd16(m, a5 + 0x306Cu);
    if (d0w > (int16_t)rd16(m, a5 + 0x306Eu)) d0w = (int16_t)rd16(m, a5 + 0x306Eu);
    wr16(m, a5 + 0x3064u, (uint16_t)d0w);

    r->d[0] = set_word(r->d[0], (uint16_t)d0w);
    r->a[7] += 4u;                              /* 0x09751C rts */
    return 0;
}

/* ROM 0x0974C0: copy camera X/Y A5+0x3064/0x3068 to playfield scroll A5-0x650/-0x648. */
static int sub_0974C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = (uint16_t)(rd16(m, a5 + 0x3064u) - 0x00A0u);
    wr16(m, a5 - 0x0650u, d0w);
    d0w = (uint16_t)(-(int16_t)rd16(m, a5 + 0x3068u) - 0x0100u);
    wr16(m, a5 - 0x0648u, d0w);
    r->d[0] = set_word(r->d[0], d0w);
    r->a[7] += 4u;                              /* 0x0974DA rts */
    return 0;
}

/* ROM 0x09751E: draw initial map tile chunks around camera X A5+0x3064 via Pb_005188/Pb_0051AA. */
static int sub_09751E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int16_t d0w = (int16_t)rd16(m, a5 + 0x3064u);
    int16_t d1w, d7w;
    uint32_t d0, a0 = 0x00097648u, a1;
    int rc;

    d0 = (uint32_t)(int32_t)d0w;                /* 0x097522 ext.l d0 */
    {
        int32_t q = (int32_t)d0 / 0x40;
        int32_t rem = (int32_t)d0 % 0x40;
        d0 = ((uint32_t)(uint16_t)rem << 16) | (uint16_t)q; /* 0x097524 divs.w #$40, d0 */
    }
    d0w = (int16_t)d0;
    d1w = d0w;                                  /* 0x097528 move.w d0, d1 */
    r->d[0] = d0;
    r->d[1] = set_word(r->d[1], (uint16_t)d1w);
    r->a[0] = a0;                               /* 0x09752A lea.l $97648(pc), a0 */

    d7w = 3;                                    /* 0x09752E moveq #$3, d7 */
    for (;;) {
        int32_t d2 = (int32_t)d1w * 0x10;       /* 0x097530..0x097532 muls.w #$10, d2 */
        a1 = (uint32_t)((int32_t)a0 + (int32_t)(int16_t)d2); /* 0x097536..0x097538 */
        r->d[2] = (uint32_t)d2;
        r->a[1] = a1;
        r->d[7] = set_word(r->d[7], (uint16_t)d7w);

        push_word(m, r, 0u);                    /* 0x09753A */
        push_word(m, r, 0u);
        push_word(m, r, 0u);
        push_word(m, r, rd16(m, a1 + 0x0Eu));
        push_word(m, r, 0u);
        push_word(m, r, rd16(m, a1 + 0x0Cu));
        push_long(m, r, 0x00612000u);
        push_long(m, r, 0x00097558u);           /* 0x097552 jsr $5188.l */
        if ((rc = Pb_005188(m, r)) < 0) return rc;
        r->a[7] += 4u;                          /* 0x097558 */
        push_word(m, r, rd16(m, a1 + 0x0Au));
        push_word(m, r, rd16(m, a1 + 0x08u));
        push_word(m, r, rd16(m, a1 + 0x06u));
        push_word(m, r, rd16(m, a1 + 0x04u));
        push_long(m, r, rd32(m, a1));
        push_long(m, r, 0x00097572u);           /* 0x09756C jsr $51aa.l */
        if ((rc = Pb_0051AA(m, r)) < 0) return rc;
        r->a[7] += 24u;                         /* 0x097572 */

        d1w = (int16_t)(d1w + 1);               /* 0x097576 */
        r->d[1] = set_word(r->d[1], (uint16_t)d1w);
        if (d1w >= 7) {                         /* 0x097578..0x09757C dbge d7, $97530 */
            break;
        }
        d7w--;
        if (d7w < 0) {
            break;
        }
    }
    r->d[7] = set_word(r->d[7], (uint16_t)d7w);

    d7w = 3;                                    /* 0x097580 moveq #$3, d7 */
    do {
        r->d[7] = set_word(r->d[7], (uint16_t)d7w);
        d0w = (int16_t)(d0w - 1);               /* 0x097582 */
        r->d[0] = set_word(r->d[0], (uint16_t)d0w);
        if (d0w < (int16_t)0xFFF9u) {           /* 0x097584..0x097588 */
            break;
        }
        {
            int32_t d2 = (int32_t)d0w * 0x10;   /* 0x09758C..0x09758E muls.w #$10, d2 */
            a1 = (uint32_t)((int32_t)a0 + (int32_t)(int16_t)d2);
            r->d[2] = (uint32_t)d2;
            r->a[1] = a1;
        }
        push_word(m, r, 0u);                    /* 0x097596 */
        push_word(m, r, 0u);
        push_word(m, r, 0u);
        push_word(m, r, rd16(m, a1 + 0x0Eu));
        push_word(m, r, 0u);
        push_word(m, r, rd16(m, a1 + 0x0Cu));
        push_long(m, r, 0x00612000u);
        push_long(m, r, 0x000975B4u);           /* 0x0975AE jsr $5188.l */
        if ((rc = Pb_005188(m, r)) < 0) return rc;
        r->a[7] += 4u;
        push_word(m, r, rd16(m, a1 + 0x0Au));
        push_word(m, r, rd16(m, a1 + 0x08u));
        push_word(m, r, rd16(m, a1 + 0x06u));
        push_word(m, r, rd16(m, a1 + 0x04u));
        push_long(m, r, rd32(m, a1));
        push_long(m, r, 0x000975CEu);           /* 0x0975C8 jsr $51aa.l */
        if ((rc = Pb_0051AA(m, r)) < 0) return rc;
        r->a[7] += 24u;
        d7w--;
    } while (d7w >= 0);                         /* 0x0975D2 dbra d7, $97582 */
    if (d7w < 0) {
        r->d[7] = set_word(r->d[7], 0xFFFFu);
    }
    r->a[7] += 4u;                              /* 0x0975D6 rts */
    return 0;
}

/* ROM 0x0973AC: load stage node-type table pointer for A5+0x305C into A0. */
static int sub_0973AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;
    push_long(m, r, r->d[0]);
    d0w = rd16(m, a5 + 0x305Cu);
    r->a[0] = rd32(m, 0x00098768u + (uint32_t)((int32_t)(int16_t)d0w * 4));
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0973C4: load stage node-icon table pointer for A5+0x305C into A0. */
static int sub_0973C4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;
    push_long(m, r, r->d[0]);
    d0w = rd16(m, a5 + 0x305Cu);
    r->a[0] = rd32(m, 0x000987ACu + (uint32_t)((int32_t)(int16_t)d0w * 4));
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x096DA0: draw cleared-stage node markers from A5+0x3074.. list. */
static int sub_096DA0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a1, d6 = 0u;
    int16_t d7w;
    int rc;

    push_long(m, r, 0x00096DA4u);
    if ((rc = sub_0973C4(m, r)) < 0) return rc;
    a1 = a5 + 0x3074u;
    for (;;) {
        d7w = (int16_t)rd16(m, a1);
        a1 += 2u;
        r->a[1] = a1;
        r->d[7] = set_word(r->d[7], (uint16_t)d7w);
        if (d7w < 0) break;
        r->d[0] = set_word(r->d[0], (uint16_t)d7w);
        push_long(m, r, 0x00096DB4u);
        if ((rc = sub_09743E(m, r)) < 0) return rc;
        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 0x18u));
        d6 = (d6 & 0xFFFFFF00u) | rd8(m, r->a[0] + (uint32_t)(int32_t)d7w);
        r->d[6] = d6;
        push_word(m, r, 0x01A2u);
        push_word(m, r, 0u);
        push_word(m, r, 0u);
        push_word(m, r, (uint16_t)r->d[1]);
        push_word(m, r, (uint16_t)r->d[0]);
        push_long(m, r, rd32(m, 0x00096DE0u + (uint32_t)((int32_t)(int16_t)d6 * 4)));
        push_long(m, r, 0x00096DD8u);
        if ((rc = sub_0979A2(m, r)) < 0) return rc;
        r->a[7] += 14u;
    }
    r->d[6] = d6;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x096CAE: draw current destination cursor / flag marker at A5+0x3072. */
static int sub_096CAE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], d2;
    uint16_t d7w, d6w, d3w;
    int rc;

    r->a[0] = 0x00096D10u;
    d7w = (uint16_t)((rd16(m, a5 + 0x3070u) << 1) + rd16(m, a5 + 0x3086u));
    r->d[7] = set_word(r->d[7], d7w);
    d6w = (uint16_t)rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)d7w);
    r->d[6] = (uint32_t)d6w;
    wr16(m, a5 + 0x3072u, d6w);
    r->d[2] = 0u;
    push_long(m, r, 0x00096CCCu);
    if ((rc = sub_0973C4(m, r)) < 0) return rc;
    r->a[1] = r->a[0];
    r->a[2] = 0x00096D9Au;
    r->d[0] = set_word(r->d[0], d6w);
    d2 = (uint32_t)rd8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)d6w);
    r->d[2] = d2;
    d3w = rd16(m, r->a[2] + (uint32_t)((int32_t)(int16_t)d2 * 2));
    r->d[3] = set_word(r->d[3], d3w);

    if (rd8(m, a5 + 0x308Bu) == 0u) {
        push_long(m, r, 0x00096CE6u);
        r->a[0] = 0x00096D8Eu;
        push_long(m, r, 0x00096D50u);
        if ((rc = sub_09743E(m, r)) < 0) return rc;
        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 0x18u));
        push_word(m, r, 0x01A2u);
        push_word(m, r, 0u);
        push_word(m, r, 0u);
        push_word(m, r, (uint16_t)r->d[1]);
        push_word(m, r, (uint16_t)r->d[0]);
        push_long(m, r, 0x00015FE4u);
        push_long(m, r, 0x00096D6Eu);
        if ((rc = sub_0979A2(m, r)) < 0) return rc;
        r->a[7] += 14u;
        push_word(m, r, (uint16_t)r->d[3]);
        push_word(m, r, 0u);
        push_word(m, r, 0u);
        push_word(m, r, (uint16_t)r->d[1]);
        push_word(m, r, (uint16_t)r->d[0]);
        push_long(m, r, rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)r->d[2] * 4)));
        push_long(m, r, 0x00096D88u);
        if ((rc = sub_0979A2(m, r)) < 0) return rc;
        r->a[7] += 14u;
        r->a[7] += 4u;
        r->a[7] += 4u;
        return 0;
    }

    /* 0x096CE8 (no capture reaches it yet, not counted) */
    return -1;
}

/* ROM 0x096C62: draw player signpost/arrow at current node A5+0x3070. */
static int sub_096C62(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x3070u));
    push_long(m, r, 0x00096C6Au);
    if ((rc = sub_09743E(m, r)) < 0) return rc;
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 0x20u));
    push_word(m, r, 0x01A2u);
    push_word(m, r, rd16(m, a5 + 0x3086u));
    push_word(m, r, 0u);
    push_word(m, r, (uint16_t)r->d[1]);
    push_word(m, r, (uint16_t)r->d[0]);
    push_long(m, r, 0x00016272u);
    push_long(m, r, 0x00096C88u);
    if ((rc = sub_0979A2(m, r)) < 0) return rc;
    r->a[7] += 14u;

    r->d[2] = set_word(r->d[2], 0x01A3u);
    push_word(m, r, 0x01A3u);
    push_word(m, r, rd16(m, a5 + 0x3086u));
    push_word(m, r, 0u);
    push_word(m, r, (uint16_t)r->d[1]);
    push_word(m, r, (uint16_t)r->d[0]);
    push_long(m, r, 0x00015EF2u);
    push_long(m, r, 0x00096CA8u);
    if ((rc = sub_0979A2(m, r)) < 0) return rc;
    r->a[7] += 14u;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x096E32: draw 8 orbiting background sprites around (D0.w, D1.w) for a map node. */
static int sub_096E32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], d3;
    uint16_t d0w = (uint16_t)r->d[0], d1w = (uint16_t)r->d[1], d2w = (uint16_t)r->d[2];
    uint16_t d4w, d5w, d6w;
    int16_t d7w = 7;
    int rc;

    r->a[7] -= 32u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->d[5]);
    wr32(m, r->a[7] + 24u, r->d[6]);
    wr32(m, r->a[7] + 28u, r->d[7]);

    d6w = (uint16_t)(-(int16_t)rd16(m, a5 - 0x0622u)) & 0x00FFu;
    r->d[6] = set_word(r->d[6], d6w);
    do {
        d5w = rd16(m, 0x00096E8Eu + (uint32_t)d6w * 4u);
        d4w = rd16(m, 0x00096E8Cu + (uint32_t)d6w * 4u);
        d3 = ((uint32_t)d6w) << 9;
        d3 = (d3 >> 16) | (d3 << 16);
        d3 = (d3 & 0xFFFF0000u) | (uint16_t)((uint16_t)d3 ^ 1u);
        d4w = (uint16_t)(d4w + d0w);
        d5w = (uint16_t)(d5w + d1w);
        r->d[3] = d3;
        r->d[4] = set_word(r->d[4], d4w);
        r->d[5] = set_word(r->d[5], d5w);
        r->d[7] = set_word(r->d[7], (uint16_t)d7w);

        push_word(m, r, d5w);
        push_word(m, r, d2w);
        push_word(m, r, (uint16_t)d3);
        push_word(m, r, 0u);
        push_word(m, r, d5w);
        push_word(m, r, d4w);
        push_long(m, r, r->a[0]);
        push_long(m, r, 0x00096E7Au);
        if ((rc = sub_097A1A(m, r)) < 0) return rc;
        r->a[7] += 16u;
        d6w = (d6w & 0xFF00u) | (uint8_t)(d6w + 0x20u);
        r->d[6] = set_word(r->d[6], d6w);
        d7w--;
    } while (d7w >= 0);

    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->d[6] = rd32(m, r->a[7] + 24u);
    r->d[7] = rd32(m, r->a[7] + 28u);
    r->a[7] += 32u;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x096DEC: draw animated decorative sprite rings for all 28 map nodes. */
static int sub_096DEC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a1 = 0x00097308u, a2 = 0x000972B8u, a3 = 0x000972E0u, a4, target, q;
    uint32_t d6 = 0u, d7 = 0u, d0;
    uint8_t b;
    int rc;

    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;
    push_long(m, r, 0x00096DFCu);
    if ((rc = sub_0973AC(m, r)) < 0) return rc;
    a4 = r->a[0];
    r->a[4] = a4;

    do {
        b = rd8(m, a4);
        a4 += 1u;
        r->a[4] = a4;
        d6 = (d6 & 0xFFFFFF00u) | b;
        r->d[6] = d6;
        if ((int8_t)b >= 0) {
            r->a[0] = rd32(m, a3 + (uint32_t)((int32_t)(int16_t)d6 * 4));
            d0 = (uint32_t)rd16(m, a5 - 0x0622u) >> 2;
            r->d[0] = d0;
            target = rd32(m, a2 + (uint32_t)((int32_t)(int16_t)d6 * 4));
            push_long(m, r, 0x00096E18u);
            if (target == 0x0009728Cu) {
                d0 = set_word(d0, (uint16_t)(d0 & 1u));
                d0 = rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)d0 * 4));
                r->a[7] += 4u;
            } else if (target == 0x00097296u) {
                d0 = set_word(d0, (uint16_t)(d0 & 3u));
                d0 = rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)d0 * 4));
                r->a[7] += 4u;
            } else if (target == 0x000972A0u) {
                q = d0 / 5u;
                d0 = ((d0 % 5u) << 16) | q;
                d0 = (d0 >> 16) | (d0 << 16);
                d0 = rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)d0 * 4));
                r->a[7] += 4u;
            } else if (target == 0x000972ACu) {
                q = d0 / 7u;
                d0 = ((d0 % 7u) << 16) | q;
                d0 = (d0 >> 16) | (d0 << 16);
                d0 = rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)d0 * 4));
                r->a[7] += 4u;
            } else {
                return -1;
            }
            r->d[0] = d0;
            r->a[0] = d0;
            r->d[0] = set_word(d0, (uint16_t)d7);
            push_long(m, r, 0x00096E20u);
            if ((rc = sub_09743E(m, r)) < 0) return rc;
            r->d[2] = set_word(r->d[2], rd16(m, a1 + (uint32_t)((int32_t)(int16_t)d6 * 2)));
            push_long(m, r, 0x00096E28u);
            if ((rc = sub_096E32(m, r)) < 0) return rc;
        }
        d7 = set_word(d7, (uint16_t)((uint16_t)d7 + 1u));
        r->d[7] = d7;
    } while ((int16_t)d7 <= 0x001B);

    r->a[7] += 4u;
    return 0;
}

/* ROM 0x096B92: draw 27 static map node labels/tiles via sub_097A1A. */
static int sub_096B92(const f3mem_t *m, f3regs_t *r)
{
    int16_t d7w = 0x1A;
    int rc;

    do {
        r->d[7] = set_word(r->d[7], (uint16_t)d7w);
        r->d[0] = set_word(r->d[0], (uint16_t)(d7w + 1));
        push_long(m, r, 0x00096B9Cu);
        if ((rc = sub_09743E(m, r)) < 0) return rc;
        push_word(m, r, (uint16_t)r->d[1]);
        push_word(m, r, 0x01A1u);
        push_word(m, r, 0u);
        push_word(m, r, 0u);
        push_word(m, r, (uint16_t)r->d[1]);
        push_word(m, r, (uint16_t)r->d[0]);
        push_long(m, r, rd32(m, 0x00096BC4u + (uint32_t)(int32_t)d7w * 4u));
        push_long(m, r, 0x00096BBAu);
        if ((rc = sub_097A1A(m, r)) < 0) return rc;
        r->a[7] += 16u;
        d7w--;
    } while (d7w >= 0);
    r->d[7] = set_word(r->d[7], 0xFFFFu);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x096C30: draw start node plaque when A5+0x3070 == 0. */
static int sub_096C30(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    if (rd16(m, a5 + 0x3070u) == 0u) {
        r->d[0] = 0u;
        push_long(m, r, 0x00096C3Cu);
        if ((rc = sub_09743E(m, r)) < 0) return rc;
        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 0x20u));
        push_word(m, r, (uint16_t)r->d[1]);
        push_word(m, r, 0x01A1u);
        push_word(m, r, 0u);
        push_word(m, r, 0u);
        push_word(m, r, (uint16_t)r->d[1]);
        push_word(m, r, (uint16_t)r->d[0]);
        push_long(m, r, 0x00015F6Cu);
        push_long(m, r, 0x00096C5Cu);
        if ((rc = sub_097A1A(m, r)) < 0) return rc;
        r->a[7] += 16u;
    }
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x096AA2: draw active player character sprite on the map. */
static int sub_096AA2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], ptr;
    uint16_t d0w, d1w, d2w, d3w;
    int rc;

    r->a[0] = 0x00097C84u;
    r->a[1] = 0x00097C74u;
    r->a[2] = 0x00097CA4u;
    r->a[3] = 0x00096AFCu;
    d0w = (uint16_t)rd8(m, a5 + 0x308Au);
    ptr = rd32(m, r->a[3] + (uint32_t)d0w * 4u);
    d0w = (uint16_t)rd8(m, ptr);
    r->d[0] = (uint32_t)d0w;
    d1w = (uint16_t)(rd16(m, a5 + 0x3090u) - 1u);
    r->d[1] = set_word(r->d[1], d1w);
    d2w = rd16(m, a5 + 0x3086u);
    d3w = rd16(m, r->a[2] + (uint32_t)d0w * 2u);
    d2w ^= d3w;
    r->d[2] = set_word(r->d[2], d2w);
    d3w = rd16(m, a5 + 0x308Eu);
    r->a[3] = 0x00097CB4u + (uint32_t)d0w * 4u;
    d3w = (uint16_t)(d3w + rd16(m, r->a[3] + (uint32_t)((int32_t)(int16_t)d2w * 2)));
    r->d[3] = set_word(r->d[3], d3w);

    push_word(m, r, d1w);
    push_word(m, r, rd16(m, r->a[1] + (uint32_t)d0w * 2u));
    push_word(m, r, d2w);
    push_word(m, r, 0u);
    push_word(m, r, d1w);
    push_word(m, r, d3w);
    push_long(m, r, rd32(m, r->a[0] + (uint32_t)d0w * 4u));
    push_long(m, r, 0x00096AF6u);
    if ((rc = sub_097A1A(m, r)) < 0) return rc;
    r->a[7] += 16u;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x096B74: draw entire stage-select map scene. */
static int sub_096B74(const f3mem_t *m, f3regs_t *r)
{
    int rc;
    push_long(m, r, 0x00096B78u); if ((rc = sub_096DA0(m, r)) < 0) return rc;
    push_long(m, r, 0x00096B7Cu); if ((rc = sub_096CAE(m, r)) < 0) return rc;
    push_long(m, r, 0x00096B80u); if ((rc = sub_096C62(m, r)) < 0) return rc;
    push_long(m, r, 0x00096B84u); if ((rc = sub_096DEC(m, r)) < 0) return rc;
    push_long(m, r, 0x00096B88u); if ((rc = sub_096B92(m, r)) < 0) return rc;
    push_long(m, r, 0x00096B8Cu); if ((rc = sub_096C30(m, r)) < 0) return rc;
    push_long(m, r, 0x00096B90u); if ((rc = sub_096AA2(m, r)) < 0) return rc;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0977CC: scroll map sky tilemap layer at 0x613000 and update A5-0x638. */
static int sub_0977CC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], d0;
    uint32_t v30bc = rd32(m, a5 + 0x30BCu) - 0x4000u;
    int32_t v30c0 = (int32_t)(rd32(m, a5 + 0x30C0u) - 0x4000u);
    uint16_t d1w, d2w;
    int rc;

    wr32(m, a5 + 0x30BCu, v30bc);
    wr32(m, a5 + 0x30C0u, (uint32_t)v30c0);
    if (v30c0 < 0) {
        wr32(m, a5 + 0x30C0u, (uint32_t)v30c0 + 0x00200000u);
        wr16(m, a5 + 0x30C4u, (uint16_t)(rd16(m, a5 + 0x30C4u) - 2u));
        d0 = 0u;
        d1w = rd16(m, a5 + 0x30C4u) & 0x001Fu;
        d2w = rd16(m, a5 + 0x30C6u);
        r->d[0] = d0;
        r->d[1] = set_word(r->d[1], d1w);
        r->d[2] = set_word(r->d[2], d2w);

        r->a[7] -= 8u;
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);

        push_word(m, r, 0u);
        push_word(m, r, 0u);
        push_word(m, r, 0u);
        push_word(m, r, 0x0020u);
        d0 = (uint32_t)(int32_t)(int16_t)((uint16_t)(d1w << 7)) + 0x00613000u;
        r->d[0] = d0;
        r->d[1] = set_word(r->d[1], (uint16_t)(d1w << 7));
        push_long(m, r, d0);
        push_long(m, r, rd32(m, 0x00097844u + (uint32_t)((int32_t)(int16_t)d2w * 4)));
        push_long(m, r, 0x00097826u);
        if ((rc = Pb_0053A0(m, r)) < 0) return rc;
        r->a[7] += 16u;

        r->d[0] = rd32(m, r->a[7] + 0u);
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;

        d2w = (uint16_t)(d2w + 1u);
        if ((int16_t)d2w < 0x15) {
            r->d[2] = set_word(r->d[2], d2w);
        } else {
            d2w = 0u;
            r->d[2] = 0u;
        }
        wr16(m, a5 + 0x30C6u, d2w);
    }
    wr32(m, a5 - 0x0638u, v30bc);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x097B06: draw character name panel and portrait for A5+0x308A. */
static int sub_097B06(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], d1, ptr;
    uint16_t d0w, d5w, d6w, d7w;
    int rc;

    d7w = (uint16_t)rd8(m, a5 + 0x308Au);
    r->d[7] = (uint32_t)d7w;
    r->a[0] = 0x00096AFCu;
    ptr = rd32(m, r->a[0] + (uint32_t)d7w * 4u);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, ptr);
    d0w = (uint16_t)r->d[0];
    r->a[0] = 0x00097B7Eu;
    d1 = rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)d0w * 4));
    r->d[1] = d1;
    r->a[0] = 0x00097B76u;
    d5w = rd16(m, r->a[0] + (uint32_t)d7w * 4u);
    d6w = rd16(m, r->a[0] + 2u + (uint32_t)d7w * 4u);
    r->d[5] = set_word(r->d[5], d5w);
    r->d[6] = set_word(r->d[6], d6w);

    r->a[7] -= 8u;
    wr32(m, r->a[7] + 0u, r->d[5]);
    wr32(m, r->a[7] + 4u, r->d[6]);

    d5w = (uint16_t)(d5w - 8u);
    d6w = (uint16_t)(d6w - 8u);
    r->d[5] = set_word(r->d[5], d5w);
    r->d[6] = set_word(r->d[6], d6w);

    push_word(m, r, 0u);
    push_word(m, r, 0x01B1u);
    push_word(m, r, d6w);
    push_word(m, r, d5w);
    push_word(m, r, 0u);
    push_long(m, r, 0x0001F06Au);
    push_long(m, r, 0x00097B4Cu);
    if ((rc = Pb_002A70(m, r)) < 0) return rc;
    r->a[7] += 14u;

    r->d[5] = rd32(m, r->a[7] + 0u);
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    r->a[0] = 0x00097B9Eu;
    push_word(m, r, 0u);
    push_word(m, r, rd16(m, r->a[0] + (uint32_t)((int32_t)(int16_t)d0w * 2)));
    push_word(m, r, (uint16_t)r->d[6]);
    push_word(m, r, (uint16_t)r->d[5]);
    push_word(m, r, 0u);
    push_long(m, r, d1);
    push_long(m, r, 0x00097B70u);
    if ((rc = Pb_002A70(m, r)) < 0) return rc;
    r->a[7] += 14u;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x097BAE: draw "TIME" label and 1- or 2-digit countdown D0.w for stage select. */
static int sub_097BAE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], d0, q;
    uint16_t d1w, d2w, tens;
    int rc;

    d2w = (uint16_t)rd8(m, a5 + 0x308Au);
    r->a[0] = 0x00097B76u;
    d1w = rd16(m, r->a[0] + (uint32_t)d2w * 4u);
    d2w = (uint16_t)(rd16(m, r->a[0] + 2u + (uint32_t)d2w * 4u) - 0x28u);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = (uint32_t)d2w;

    r->a[7] -= 12u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);

    r->a[0] = 0x00097C6Cu;
    r->d[0] = set_word(r->d[0], d1w);
    r->d[1] = set_word(r->d[1], d2w);
    r->d[2] = set_word(r->d[2], 0x01A0u);
    push_long(m, r, 0x00097BDCu);
    if ((rc = Pb_08A8A8(m, r)) < 0) return rc;

    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;

    d1w = (uint16_t)((uint16_t)r->d[1] + 0x10u - 4u);
    d2w = (uint16_t)((uint16_t)r->d[2] + 0x10u);
    r->a[0] = 0x00097C44u;

    d0 = (uint32_t)(int32_t)(int16_t)r->d[0];
    q = d0 / 0x3Cu;
    if (q <= 0xFFFFu) d0 = ((d0 % 0x3Cu) << 16) | q;
    d0 = (uint32_t)(int32_t)(int16_t)d0;
    q = d0 / 0xAu;
    if (q <= 0xFFFFu) d0 = ((d0 % 0xAu) << 16) | q;
    r->d[0] = d0;
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);

    tens = (uint16_t)d0;
    if (tens != 0u) {
        d1w = (uint16_t)(d1w - 4u);
        r->d[1] = set_word(r->d[1], d1w);
        push_word(m, r, 0u);
        push_word(m, r, 0x01A0u);
        push_word(m, r, d2w);
        push_word(m, r, d1w);
        push_word(m, r, 0u);
        push_long(m, r, rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)tens * 4)));
        push_long(m, r, 0x00097C1Cu);
        if ((rc = Pb_002A70(m, r)) < 0) return rc;
        r->a[7] += 14u;
        d1w = (uint16_t)(d1w + 8u);
        r->d[1] = set_word(r->d[1], d1w);
    }

    d0 = (d0 >> 16) | (d0 << 16);
    r->d[0] = d0;
    push_word(m, r, 0u);
    push_word(m, r, 0x01A0u);
    push_word(m, r, d2w);
    push_word(m, r, d1w);
    push_word(m, r, 0u);
    push_long(m, r, rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)d0 * 4)));
    push_long(m, r, 0x00097C3Eu);
    if ((rc = Pb_002A70(m, r)) < 0) return rc;
    r->a[7] += 14u;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0967A8: state 0 — clear tilemaps/sprites and advance state. */
static int sub_0967A8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;
    push_long(m, r, 0x000967AEu);               /* 0x0967A8 jsr $593c.l */
    if ((rc = sub_00593C(m, r)) < 0) return rc;
    wr16(m, a5 + 0x3084u, (uint16_t)(rd16(m, a5 + 0x3084u) + 1u)); /* 0x0967AE */
    r->a[7] += 4u;                              /* 0x0967B2 rts */
    return 0;
}

/* ROM 0x0967B4: state 1 — fade out layers, clear scrolls, and advance state. */
static int sub_0967B4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;
    push_long(m, r, 0x000967BAu);               /* 0x0967B4 jsr $8bcb4.l */
    if ((rc = sub_08BCB4(m, r)) < 0) return rc;
    wr16(m, a5 - 0x0640u, 0u);                  /* 0x0967BA clr.w -$640(a5) */
    wr16(m, a5 - 0x0638u, 0u);                  /* 0x0967BE clr.w -$638(a5) */
    wr16(m, a5 + 0x3084u, (uint16_t)(rd16(m, a5 + 0x3084u) + 1u)); /* 0x0967C2 */
    r->a[7] += 4u;                              /* 0x0967C6 rts */
    return 0;
}

/* ROM 0x0967C8: state 2 — initialize stage-select map variables, palette slots, cursor, and BGM. */
static int sub_0967C8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0, a1;
    int16_t d7w;
    uint16_t d6w;
    int rc;

    push_long(m, r, 0x000967CEu);               /* 0x0967C8 jsr $8a516.l */
    if ((rc = sub_08A516(m, r)) < 0) return rc;
    wr32(m, a5 - 0x0638u, 0u);                  /* 0x0967CE clr.l -$638(a5) */

    /* 0x0967D2 bsr.w $976b8 */
    push_long(m, r, 0x000967D6u);
    wr32(m, a5 + 0x30BCu, 0u);                  /* 0x0976B8 */
    wr32(m, a5 + 0x30C0u, 0u);                  /* 0x0976BC */
    wr16(m, a5 + 0x30C6u, 0u);                  /* 0x0976C0 */
    wr16(m, a5 + 0x30C4u, 0u);                  /* 0x0976C4 */
    r->a[7] += 4u;                              /* 0x0976C8 rts */

    /* 0x0967D6 bsr.w $973dc */
    push_long(m, r, 0x000967DAu);
    a0 = a5 + 0x3074u;                          /* 0x0973DC */
    r->a[0] = a0;
    {
        uint16_t d0w = 0u;
        while ((int16_t)rd16(m, a0 + (uint32_t)d0w * 2u) >= 0) {
            d0w++;
        }
        if ((int16_t)d0w >= 7) {
            d0w = 6u;
        }
        r->d[0] = (uint32_t)d0w;
        wr16(m, a0 + (uint32_t)d0w * 2u, rd16(m, a5 + 0x3070u)); /* 0x0973F6 */
        wr16(m, a0 + 2u + (uint32_t)d0w * 2u, 0xFFFFu); /* 0x0973FC */
    }
    r->a[7] += 4u;                              /* 0x097402 rts */

    /* 0x0967DA bsr.w $97898 */
    push_long(m, r, 0x000967DEu);
    a0 = a5 + 0x3092u;                          /* 0x097898 */
    a1 = 0x000978B6u;                           /* 0x09789C */
    d7w = 2;                                    /* 0x0978A0 */
    do {
        wr16(m, a0, rd16(m, a1)); a0 += 2u; a1 += 2u; /* 0x0978A4 */
        wr16(m, a0, 0u);          a0 += 2u;           /* 0x0978A6 */
        wr16(m, a0, rd16(m, a1)); a0 += 2u; a1 += 2u; /* 0x0978A8 */
        wr16(m, a0, 0u);          a0 += 2u;           /* 0x0978AA */
        wr16(m, a0, rd16(m, a1)); a0 += 2u; a1 += 2u; /* 0x0978AC */
        wr32(m, a0, rd32(m, a1)); a0 += 4u; a1 += 4u; /* 0x0978AE */
        d7w--;
    } while (d7w >= 0);                         /* 0x0978B0 */
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[7] = set_word(r->d[7], 0xFFFFu);
    r->a[7] += 4u;                              /* 0x0978B4 rts */

    wr8(m, a5 + 0x308Bu, 0u);                   /* 0x0967DE */
    wr16(m, a5 + 0x3086u, 0u);                  /* 0x0967E2 */
    r->a[0] = 0x00096D10u;                      /* 0x0967E6 */
    d7w = (int16_t)((rd16(m, a5 + 0x3070u) << 1) + rd16(m, a5 + 0x3086u)); /* 0x0967EA..0x0967F0 */
    r->d[7] = set_word(r->d[7], (uint16_t)d7w);
    d6w = (uint16_t)rd8(m, r->a[0] + (uint32_t)(int32_t)d7w); /* 0x0967F4..0x0967F6 */
    r->d[6] = (uint32_t)d6w;
    wr16(m, a5 + 0x3072u, d6w);                 /* 0x0967FA */

    /* 0x0967FE bsr.w $96a90 */
    push_long(m, r, 0x00096802u);
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x3070u)); /* 0x096A90 */
    push_long(m, r, 0x00096A98u);
    if ((rc = sub_09743E(m, r)) < 0) return rc;
    wr16(m, a5 + 0x308Eu, (uint16_t)r->d[0]);   /* 0x096A98 */
    wr16(m, a5 + 0x3090u, (uint16_t)r->d[1]);   /* 0x096A9C */
    r->a[7] += 4u;                              /* 0x096AA0 rts */

    push_word(m, r, 0x00B5u);                   /* 0x096802 */
    push_long(m, r, 0x0009680Cu);               /* 0x096806 jsr $8cae8.l */
    if ((rc = sub_08CAE8(m, r)) < 0) return rc;
    r->a[7] += 2u;                              /* 0x09680C */
    wr16(m, a5 + 0x3084u, (uint16_t)(rd16(m, a5 + 0x3084u) + 1u)); /* 0x096810 */
    r->a[7] += 4u;                              /* 0x096814 rts */
    return 0;
}

/* ROM 0x096816: state 3 — advance state. */
static int sub_096816(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    wr16(m, a5 + 0x3084u, (uint16_t)(rd16(m, a5 + 0x3084u) + 1u)); /* 0x096816 */
    r->a[7] += 4u;                              /* 0x09681A rts */
    return 0;
}

/* ROM 0x09681C: state 4 — load stage-select palettes and start anim slots. */
static int sub_09681C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4;
    int16_t d7w;
    uint16_t d0w;
    uint32_t a0;
    int rc;

    r->a[0] = 0x00098624u;                      /* 0x09681C */
    r->d[0] = set_word(r->d[0], 5u);            /* 0x096820 */
    push_long(m, r, 0x0009682Au);               /* 0x096824 jsr $8abb4.l */
    if ((rc = sub_08ABB4(m, r)) < 0) return rc;

    /* 0x09682A bsr.w $97926 */
    r->d[0] = set_word(r->d[0], 5u);
    push_long(m, r, 0x00096832u);
    r->a[7] -= 20u;                             /* 0x097926 movem.l d0-d1/d7/a0/a4, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[7]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[4]);
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]); /* 0x09792A */
    a4 = a5 + 0x3092u;                          /* 0x09792C */
    r->a[4] = a4;
    d7w = 2;                                    /* 0x097930 */
    do {
        r->d[7] = set_word(r->d[7], (uint16_t)d7w);
        d0w = rd16(m, a4 + 6u);                 /* 0x097934 */
        r->d[0] = set_word(r->d[0], d0w);
        a0 = rd32(m, a4 + 0x0Au);               /* 0x097938 */
        a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x09793C */
        r->a[0] = a0;
        push_word(m, r, 0x0010u);               /* 0x097940 */
        push_word(m, r, (uint16_t)r->d[1]);     /* 0x097944 */
        push_word(m, r, rd16(m, a4 + 8u));      /* 0x097946 */
        push_long(m, r, a0);                    /* 0x09794A */
        push_long(m, r, 0x00097952u);           /* 0x09794C jsr $2ff4.l */
        if ((rc = sub_002FF4(m, r)) < 0) return rc;
        r->a[7] += 10u;                         /* 0x097952 */
        a4 += 0x0Eu;                            /* 0x097956 */
        r->a[4] = a4;
        d7w--;
    } while (d7w >= 0);                         /* 0x09795A */
    r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x09795E */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->a[7] += 4u;                              /* 0x097962 rts */

    r->a[0] = 0x0009861Cu;                      /* 0x096832 */
    d0w = (uint16_t)rd8(m, a5 + 0x308Au);       /* 0x096838..0x09683A */
    r->a[0] = rd32(m, r->a[0] + (uint32_t)d0w * 4u); /* 0x09683E */
    r->d[0] = 5u;                               /* 0x096842 */
    push_long(m, r, 0x0009684Cu);               /* 0x096846 jsr $8abb4.l */
    if ((rc = sub_08ABB4(m, r)) < 0) return rc;

    wr16(m, a5 + 0x3088u, 0x001Fu);             /* 0x09684C */
    wr16(m, a5 + 0x3084u, (uint16_t)(rd16(m, a5 + 0x3084u) + 1u)); /* 0x096852 */
    r->a[7] += 4u;                              /* 0x096856 rts */
    return 0;
}

/* ROM 0x096858: state 5 — draw initial sky and map tilemaps and center camera. */
static int sub_096858(const f3mem_t *m, f3regs_t *r)
{
    static const uint32_t sky_src[8] = {
        0x00026F4Cu, 0x00026F8Au, 0x00026FBCu, 0x00026FEEu,
        0x0002701Au, 0x00027034u, 0x00027060u, 0x00027092u
    };
    static const uint32_t sky_ret[8] = {
        0x000976E6u, 0x00097706u, 0x00097726u, 0x00097746u,
        0x00097766u, 0x00097786u, 0x000977A6u, 0x000977C6u
    };
    uint32_t a5 = r->a[5];
    uint16_t i, d0w, d1w;
    int rc;

    /* 0x096858 bsr.w $976ca */
    push_long(m, r, 0x0009685Cu);
    for (i = 0u; i < 8u; i++) {
        push_word(m, r, 0u);
        push_word(m, r, 0u);
        push_word(m, r, 0u);
        push_word(m, r, 0x0020u);
        push_long(m, r, 0x00613000u + (uint32_t)i * 0x100u);
        push_long(m, r, sky_src[i]);
        push_long(m, r, sky_ret[i]);
        if ((rc = Pb_0053A0(m, r)) < 0) return rc;
        r->a[7] += 16u;
    }
    r->a[7] += 4u;                              /* 0x0977CA rts */

    /* 0x09685C bsr.w $97404 */
    push_long(m, r, 0x00096860u);
    /* 0x097404 bsr.w $97412 */
    push_long(m, r, 0x00097408u);
    wr32(m, a5 + 0x3064u, 0u);                  /* 0x097412 */
    wr32(m, a5 + 0x3068u, 0u);                  /* 0x097416 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x3070u)); /* 0x09741A */
    push_long(m, r, 0x00097422u);               /* 0x09741E bsr.w $9743e */
    if ((rc = sub_09743E(m, r)) < 0) return rc;
    d0w = (uint16_t)r->d[0];
    d1w = (uint16_t)r->d[1];
    wr16(m, a5 + 0x3064u, d0w);                 /* 0x097422 */
    wr16(m, a5 + 0x3068u, d1w);                 /* 0x097426 */
    d1w = (uint16_t)(d0w + 0x0060u);            /* 0x09742A, 0x097430 */
    d0w = (uint16_t)(d0w - 0x0060u);            /* 0x09742C */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    wr16(m, a5 + 0x306Cu, d0w);                 /* 0x097434 */
    wr16(m, a5 + 0x306Eu, d1w);                 /* 0x097438 */
    r->a[7] += 4u;                              /* 0x09743C rts */

    push_long(m, r, 0x0009740Cu);               /* 0x097408 bsr.w $974c0 */
    if ((rc = sub_0974C0(m, r)) < 0) return rc;
    push_long(m, r, 0x00097410u);               /* 0x09740C bsr.w $9751e */
    if ((rc = sub_09751E(m, r)) < 0) return rc;
    r->a[7] += 4u;                              /* 0x097410 rts */

    wr16(m, a5 + 0x3084u, (uint16_t)(rd16(m, a5 + 0x3084u) + 1u)); /* 0x096860 */
    r->a[7] += 4u;                              /* 0x096864 rts */
    return 0;
}

/* ROM 0x096866: state 6 — main gameplay board/character/timer update until 0x293 ticks elapse. */
static int sub_096866(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int16_t timer;
    int rc;

    push_long(m, r, 0x0009686Au); if ((rc = sub_0974DC(m, r)) < 0) return rc;
    push_long(m, r, 0x0009686Eu); if ((rc = sub_0974C0(m, r)) < 0) return rc;
    push_long(m, r, 0x00096872u); if ((rc = sub_096B74(m, r)) < 0) return rc;
    push_long(m, r, 0x00096876u); if ((rc = sub_0977CC(m, r)) < 0) return rc;
    push_long(m, r, 0x0009687Cu); if ((rc = Pb_08A51C(m, r)) < 0) return rc;
    push_long(m, r, 0x00096880u); if ((rc = sub_097B06(m, r)) < 0) return rc;
    r->d[0] = set_word(r->d[0], 0x0293u);
    push_long(m, r, 0x00096888u); if ((rc = sub_097BAE(m, r)) < 0) return rc;
    timer = (int16_t)(rd16(m, a5 + 0x3088u) - 1u);
    wr16(m, a5 + 0x3088u, (uint16_t)timer);
    if (timer < 0) {
        wr16(m, a5 + 0x3088u, 0x0293u);
        wr16(m, a5 + 0x3084u, (uint16_t)(rd16(m, a5 + 0x3084u) + 1u));
    }
    r->a[7] += 4u;
    return 0;
}

int Pb_096756(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = rd16(m, a5 + 0x3084u);       /* 0x09675A move.w $3084(a5), d0 */
    uint32_t a0 = 0x00096770u + (uint32_t)((int32_t)(int16_t)d0w * 4); /* 0x096756..0x09675E */
    uint32_t target = rd32(m, a0);              /* 0x096762 tst.l (a0) */
    int rc;

    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], d0w);
    if (target != 0u) {                         /* 0x096764 beq.b $9676c */
        push_long(m, r, 0x0009676Au);           /* 0x096766 jsr ([a0]) */
        switch (target) {
        case 0x000967A8u: rc = sub_0967A8(m, r); break;
        case 0x000967B4u: rc = sub_0967B4(m, r); break;
        case 0x000967C8u: rc = sub_0967C8(m, r); break;
        case 0x00096816u: rc = sub_096816(m, r); break;
        case 0x0009681Cu: rc = sub_09681C(m, r); break;
        case 0x00096858u: rc = sub_096858(m, r); break;
        case 0x00096866u: rc = sub_096866(m, r); break;
        default:
            /* 0x09689A..0x096A06 (no capture reaches it yet, not counted) */
            return -1;
        }
        if (rc < 0) {
            return rc;
        }
        r->d[0] = 1u;                           /* 0x09676A moveq #$1, d0 */
    }
    r->a[7] += 4u;                              /* 0x09676C rts */
    return 0;
}
