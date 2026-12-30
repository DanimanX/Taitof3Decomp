/* ROM 0x0A0E60: run stage/map select screen state machine (09674A) and handle exit/music transition if $40B08D is set. */
#include "pb_auto.h"

/* ROM 0x003C32 (no capture reaches it yet, not counted): copy length-prefixed packet at A5-0x1AD4 into ring buffer A1 at D1.w. */
static int sub_003C32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = r->a[1];
    uint32_t a2 = a5 - 0x1AD4u;
    uint32_t d1 = r->d[1];
    uint32_t d0 = rd8(m, a2);

    a2 += 1u;
    wr8(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d1, (uint8_t)d0);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 - 1u);
    for (;;) {
        uint16_t cnt;
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)(d1 + 1u) & 0x03FFu);
        cnt = (uint16_t)(d0 - 1u);
        d0 = (d0 & 0xFFFF0000u) | cnt;
        if (cnt == 0xFFFFu) {
            break;
        }
        wr8(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d1, rd8(m, a2));
        a2 += 1u;
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[2] = a2;
    r->a[7] += 4u;
    return 0;
}

/* 0x003E00 (no capture reaches it yet, not counted): stop/release sound entry arg0(SP+4) on C00480 ring. */
static int sub_003E00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t save_sp = sp - 24u;
    uint16_t idx = rd16(m, sp + 4u);
    uint32_t a1 = 0x00C00000u;
    uint16_t d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);
    uint32_t a0 = rd32(m, rd32(m, a5 - 0x1B5Cu) + (uint32_t)((int32_t)(int16_t)idx * 4));
    uint8_t cmd = rd8(m, a0);
    int16_t disp = (int16_t)rd16(m, 0x00003E38u + (uint32_t)cmd * 2u);
    uint32_t target = (uint32_t)((int32_t)0x00003E38u + (int32_t)disp);

    r->a[7] = save_sp;                                         /* 0x003E00 movem.l d0-d2/a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[0]);
    wr32(m, save_sp + 16u, r->a[1]);
    wr32(m, save_sp + 20u, r->a[2]);

    a0 += 1u;
    r->d[0] = (uint16_t)disp;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->a[0] = a0;
    r->a[1] = a1;
    push_long(m, r, 0x00003E2Cu);                              /* 0x003E28 jsr $3e38(pc, d0.w) */
    if (target == 0x00003E42u) {
        uint8_t ch = rd8(m, a0) & 0x7Fu;
        uint8_t d2b = rd8(m, a5 - 0x1B54u + ch);
        r->d[0] = ch;
        if (d2b != 0u) {
            uint32_t a2;
            r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;
            wr8(m, a5 - 0x1B54u + ch, 0u);
            a2 = a5 - 0x1AD4u;
            wr16(m, a2, 0x0486u);
            wr8(m, a2 + 2u, d2b);
            wr8(m, a2 + 3u, 0u);
            r->a[2] = a2 + 4u;
            push_long(m, r, 0x00003E6Au);
            sub_003C32(m, r);
            a2 = a5 - 0x1AD4u;
            wr16(m, a2, 0x0382u);
            wr8(m, a2 + 2u, d2b);
            r->a[2] = a2 + 3u;
            push_long(m, r, 0x00003E78u);
            sub_003C32(m, r);
        }
        r->a[7] += 4u;
    } else if (target == 0x00003E7Au) {
        uint16_t slot = (uint16_t)(((uint16_t)(rd8(m, a0) - 1u)) << 3);
        uint32_t ea;
        uint8_t v;
        slot = (uint16_t)((slot & 0xFF00u) | (uint8_t)((uint8_t)slot + rd8(m, a0 + 2u)));
        ea = a5 + (uint32_t)(int32_t)(int16_t)0xFB5Fu + (uint32_t)(int32_t)(int16_t)slot;
        v = rd8(m, ea);
        r->d[0] = v;
        if (v != 0u) {
            uint32_t a2 = a5 - 0x1AD4u;
            wr8(m, ea, 0u);
            wr16(m, a2, 0x058Fu);
            wr8(m, a2 + 2u, rd8(m, a0));
            wr8(m, a2 + 3u, rd8(m, a0 + 2u));
            wr8(m, a2 + 4u, v);
            r->a[2] = a2 + 5u;
            push_long(m, r, 0x00003EA8u);
            sub_003C32(m, r);
        }
        r->a[7] += 4u;
    } else if (target == 0x00003EAAu) {
        r->a[7] += 4u;
    } else {
        return -1;
    }

    wr16(m, a1 + 0x480u, (uint16_t)((r->d[1] & 0xFFFFu) << 1)); /* 0x003E2C..0x003E2E */
    r->d[0] = rd32(m, save_sp + 0u);                           /* 0x003E32 movem.l (a7)+, d0-d2/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[1] = rd32(m, save_sp + 16u);
    r->a[2] = rd32(m, save_sp + 20u);
    r->a[7] = sp + 4u;                                         /* 0x003E36 rts */
    return 0;
}

/* 0x003EAC (no capture reaches it yet, not counted): stop all active sound channels in A5-0x1B54. */
static int sub_003EAC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t save_sp = sp - 32u;
    uint32_t a1 = 0x00C00000u;
    uint16_t d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);
    uint16_t d3 = 0u;
    uint16_t d2 = 0x7Fu;

    r->a[7] = save_sp;                                         /* 0x003EAC movem.l d0-d4/a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->a[0]);
    wr32(m, save_sp + 24u, r->a[1]);
    wr32(m, save_sp + 28u, r->a[2]);

    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->a[1] = a1;
    for (;;) {
        uint8_t ch = rd8(m, a5 - 0x1B54u + d3);
        if (ch != 0u) {
            uint32_t a2 = a5 - 0x1AD4u;
            wr8(m, a5 - 0x1B54u + d3, 0u);
            wr16(m, a2, 0x0486u);
            wr8(m, a2 + 2u, ch);
            wr8(m, a2 + 3u, 0u);
            r->a[2] = a2 + 4u;
            push_long(m, r, 0x00003EE2u);
            sub_003C32(m, r);
            a2 = a5 - 0x1AD4u;
            wr16(m, a2, 0x0382u);
            wr8(m, a2 + 2u, ch);
            r->a[2] = a2 + 3u;
            push_long(m, r, 0x00003EF0u);
            sub_003C32(m, r);
        }
        d3++;
        d2--;
        if (d2 == 0xFFFFu) {
            break;
        }
    }

    wr16(m, a1 + 0x480u, (uint16_t)((r->d[1] & 0xFFFFu) << 1));
    r->d[0] = rd32(m, save_sp + 0u);
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->a[0] = rd32(m, save_sp + 20u);
    r->a[1] = rd32(m, save_sp + 24u);
    r->a[2] = rd32(m, save_sp + 28u);
    r->a[7] = sp + 4u;
    return 0;
}

/* 0x0A3122 (no capture reaches it yet, not counted): stop pending music at $41F7F2 (or all sound) and resolve pointer A1 by D0.w. */
static int sub_0A3122(const f3mem_t *m, f3regs_t *r)
{
    int16_t track = (int16_t)rd16(m, 0x0041F7F2u);

    if (track <= 0) {                                          /* 0x0A3122..0x0A312A */
        push_long(m, r, 0x000A3120u);                          /* 0x0A311A jsr $3eac.l */
        sub_003EAC(m, r);
    } else {
        push_word(m, r, (uint16_t)track);                      /* 0x0A312C move.w $41f7f2.l, -(a7) */
        push_long(m, r, 0x000A3138u);                          /* 0x0A3132 jsr $3e00.l */
        if (sub_003E00(m, r) < 0) {
            return -1;
        }
        r->a[7] += 2u;                                         /* 0x0A3138 lea.l $2(a7), a7 */
    }
    r->a[7] += 4u;                                             /* 0x0A3120 rts */
    return 0;
}

/* ROM 0x002FF4: register sprite/object slot via Pb_002F00 using table 0x0031FA. */
static int sub_002FF4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t save_sp = a6_frame - 16u;
    uint16_t d0;

    wr32(m, a6_frame, r->a[6]);                                /* 0x002FF4 link.w a6, #$0 */
    r->a[6] = a6_frame;
    r->a[7] = save_sp;                                         /* 0x002FF8 movem.l d1-d2/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[1]);
    wr32(m, save_sp + 4u, r->d[2]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);

    r->a[1] = rd32(m, a6_frame + 8u);                          /* 0x002FFC movea.l $8(a6), a1 */
    d0 = rd16(m, a6_frame + 12u);                              /* 0x003000 move.w $c(a6), d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a6_frame + 14u); /* 0x003004 move.w $e(a6), d1 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, a6_frame + 16u); /* 0x003008 move.w $10(a6), d2 */
    r->a[0] = 0x000031FAu;                                     /* 0x00300C lea.l $31fa(pc), a0 */
    d0 = (uint16_t)(d0 << 6);                                  /* 0x003010 lsl.w #$6, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    push_long(m, r, 0x00003016u);                              /* 0x003012 jsr $2f00(pc) */
    Pb_002F00(m, r);
    r->d[0] = r->a[0];                                         /* 0x003016 move.l a0, d0 */

    r->d[1] = rd32(m, save_sp + 0u);                           /* 0x003018 movem.l (a7)+, d1-d2/a0-a1 */
    r->d[2] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[1] = rd32(m, save_sp + 12u);
    r->a[6] = rd32(m, a6_frame);                               /* 0x00301C unlk a6 */
    r->a[7] = sp + 4u;                                         /* 0x00301E rts */
    return 0;
}

/* ROM 0x00593C: clear/reset playfield layers via Pb_00580C..Pb_0058DA. */
static int sub_00593C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00005940u); Pb_00580C(m, r);
    push_long(m, r, 0x00005944u); Pb_00585C(m, r);
    push_long(m, r, 0x00005948u); Pb_005886(m, r);
    push_long(m, r, 0x0000594Cu); Pb_0058B0(m, r);
    push_long(m, r, 0x00005950u); Pb_0058DA(m, r);
    r->a[7] += 4u;                                             /* 0x005950 rts */
    return 0;
}

/* ROM 0x08ABB4: batch-register palette/GFX entries from A0 list using D0.w slot index via 002FF4. */
static int sub_08ABB4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 24u;
    uint32_t a0 = r->a[0];
    uint16_t d4 = (uint16_t)r->d[0];
    uint32_t d3;

    r->a[7] = save_sp;                                         /* 0x08ABB4 movem.l d0-d4/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, a0);

    for (;;) {
        d3 = rd32(m, a0);                                      /* 0x08ABBA move.l (a0)+, d3 */
        a0 += 4u;
        if (d3 == 0u) {                                        /* 0x08ABBC beq.b $8abda */
            break;
        }
        {
            uint32_t d1 = rd16(m, a0);                         /* 0x08ABBE..0x08ABC2 */
            uint32_t d2 = rd16(m, a0 + 2u);                    /* 0x08ABC0..0x08ABC4 */
            a0 += 4u;
            r->d[1] = d1;
            r->d[2] = d2;
            r->d[3] = d3;
            r->d[4] = (r->d[4] & 0xFFFF0000u) | d4;
            r->a[0] = a0;
            push_word(m, r, (uint16_t)d2);                     /* 0x08ABC6 move.w d2, -(a7) */
            push_word(m, r, d4);                               /* 0x08ABC8 move.w d4, -(a7) */
            push_word(m, r, (uint16_t)d1);                     /* 0x08ABCA move.w d1, -(a7) */
            push_long(m, r, d3);                               /* 0x08ABCC move.l d3, -(a7) */
            push_long(m, r, 0x0008ABD4u);                      /* 0x08ABCE jsr $2ff4.l */
            sub_002FF4(m, r);
            r->a[7] += 10u;                                    /* 0x08ABD4 lea.l $a(a7), a7 */
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                           /* 0x08ABDA movem.l (a7)+, d0-d4/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->a[0] = rd32(m, save_sp + 20u);
    r->a[7] = sp + 4u;                                         /* 0x08ABDE rts */
    return 0;
}

/* ROM 0x08BCB4: mark tilemap/VRAM regions dirty across all 4 layers via Pb_08BD66 and Pb_08BDB8. */
static int sub_08BCB4(const f3mem_t *m, f3regs_t *r)
{
    uint16_t i;
    for (i = 0u; i < 4u; i++) {
        push_word(m, r, 0x00E7u);
        push_word(m, r, 0x0000u);
        push_word(m, r, i);
        push_long(m, r, 0x0008BCC6u + (uint32_t)i * 0x16u);
        Pb_08BD66(m, r);
        r->a[7] += 6u;
    }
    for (i = 0u; i < 4u; i++) {
        push_word(m, r, 0x00E7u);
        push_word(m, r, 0x0000u);
        push_word(m, r, i);
        push_long(m, r, 0x0008BD1Eu + (uint32_t)i * 0x16u);
        Pb_08BDB8(m, r);
        r->a[7] += 6u;
    }
    r->a[7] += 4u;                                             /* 0x08BD64 rts */
    return 0;
}

/* ROM 0x08CAE8: stop previous BGM in A5+0x2EDE (if >= 0) and start sound command arg0(SP+4). */
static int sub_08CAE8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t a6_frame = sp - 4u;
    uint32_t save_sp = a6_frame - 8u;
    uint16_t d0, d1;

    wr32(m, a6_frame, r->a[6]);                                /* 0x08CAE8 link.w a6, #$0 */
    r->a[6] = a6_frame;
    r->a[7] = save_sp;                                         /* 0x08CAEC movem.l d0-d1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);

    d0 = rd16(m, a6_frame + 8u);                               /* 0x08CAF0 move.w $8(a6), d0 */
    d1 = rd16(m, a5 + 0x2EDEu);                                /* 0x08CAF4 move.w $2ede(a5), d1 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;

    if ((int16_t)d1 < 0 || d0 != d1) {                         /* 0x08CAF8..0x08CAFC */
        if ((int16_t)d1 >= 0) {
            push_word(m, r, d1);                               /* 0x08CAFE move.w d1, -(a7) */
            push_long(m, r, 0x0008CB06u);                      /* 0x08CB00 jsr $3e00.l */
            if (sub_003E00(m, r) < 0) {
                return -1;
            }
            r->a[7] += 2u;                                     /* 0x08CB06 lea.l $2(a7), a7 */
        }
        wr16(m, a5 + 0x2EDEu, d0);                             /* 0x08CB0A move.w d0, $2ede(a5) */
        push_word(m, r, d0);                                   /* 0x08CB0E move.w d0, -(a7) */
        push_long(m, r, 0x0008CB16u);                          /* 0x08CB10 jsr $3c72.l */
        Pb_003C72(m, r);
        r->a[7] += 2u;                                         /* 0x08CB16 lea.l $2(a7), a7 */
    }

    r->d[0] = rd32(m, save_sp + 0u);                           /* 0x08CB1A movem.l (a7)+, d0-d1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[6] = rd32(m, a6_frame);                               /* 0x08CB1E unlk a6 */
    r->a[7] = sp + 4u;                                         /* 0x08CB20 rts */
    return 0;
}

/* ROM 0x09743E: look up map node world position (X in D0.w, Y in D1.w) by node index D0.w. */
static int sub_09743E(const f3mem_t *m, f3regs_t *r)
{
    int16_t idx = (int16_t)(r->d[0] & 0xFFFFu);
    uint16_t y = rd16(m, 0x00097452u + (uint32_t)(idx * 4));   /* 0x09743E move.w $97452(pc, d0.w*4), d1 */
    uint16_t x = rd16(m, 0x00097450u + (uint32_t)(idx * 4));   /* 0x097446 move.w $97450(pc, d0.w*4), d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | y;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | x;
    r->a[7] += 4u;                                             /* 0x09744E rts */
    return 0;
}

/* ROM 0x0973AC: return map node sprite table pointer A0 for stage group A5+0x305C. */
static int sub_0973AC(const f3mem_t *m, f3regs_t *r)
{
    int16_t idx = (int16_t)rd16(m, r->a[5] + 0x305Cu);
    r->a[0] = rd32(m, 0x00098768u + (uint32_t)(idx * 4));      /* 0x0973AC..0x0973BE */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0973C4: return map node style table pointer A0 for stage group A5+0x305C. */
static int sub_0973C4(const f3mem_t *m, f3regs_t *r)
{
    int16_t idx = (int16_t)rd16(m, r->a[5] + 0x305Cu);
    r->a[0] = rd32(m, 0x000987ACu + (uint32_t)(idx * 4));      /* 0x0973C4..0x0973D6 */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0973DC: append current node A5+0x3070 to visited list at A5+0x3074 (terminated by -1). */
static int sub_0973DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 + 0x3074u;
    uint32_t d0 = 0u;

    while ((int16_t)rd16(m, a0 + (uint32_t)(int16_t)d0 * 2u) >= 0) { /* 0x0973E2..0x0973EA */
        d0 = (uint16_t)(d0 + 1u);
    }
    if ((int16_t)d0 >= 7) {                                    /* 0x0973EC..0x0973F2 */
        d0 = 6u;
    }
    wr16(m, a0 + (uint32_t)(int16_t)d0 * 2u, rd16(m, a5 + 0x3070u)); /* 0x0973F6 */
    wr16(m, a0 + 2u + (uint32_t)(int16_t)d0 * 2u, 0xFFFFu);    /* 0x0973FC */
    r->a[0] = a0;
    r->d[0] = d0;
    r->a[7] += 4u;                                             /* 0x097402 rts */
    return 0;
}

/* ROM 0x0974C0: compute playfield scroll offsets A5-0x650 and A5-0x648 from camera A5+0x3064/0x3068. */
static int sub_0974C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t x = (uint16_t)(rd16(m, a5 + 0x3064u) - 0xA0u);
    uint16_t y = (uint16_t)((uint16_t)(-(int16_t)rd16(m, a5 + 0x3068u)) - 0x100u);

    wr16(m, a5 - 0x0650u, x);                                  /* 0x0974C0..0x0974C8 */
    wr16(m, a5 - 0x0648u, y);                                  /* 0x0974CC..0x0974D6 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | y;
    r->a[7] += 4u;                                             /* 0x0974DA rts */
    return 0;
}

/* ROM 0x0974DC: clamp camera position A5+0x3068 ([-32, 328]) and A5+0x3064 ([min, max]). */
static int sub_0974DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int16_t d0 = (int16_t)rd16(m, a5 + 0x3068u);
    int16_t min_x, max_x;

    if (d0 > 0x0148) {                                         /* 0x0974E0..0x0974EA */
        d0 = 0x0148;
        wr16(m, a5 + 0x306Au, 0u);
    }
    if (d0 < -0x20) {                                          /* 0x0974EE..0x0974F8 */
        d0 = -0x20;
        wr16(m, a5 + 0x306Au, 0u);
    }
    wr16(m, a5 + 0x3068u, (uint16_t)d0);                       /* 0x0974FC */

    d0 = (int16_t)rd16(m, a5 + 0x3064u);                       /* 0x097500 */
    min_x = (int16_t)rd16(m, a5 + 0x306Cu);
    if (d0 < min_x) {                                          /* 0x097504..0x09750A */
        d0 = min_x;
    }
    max_x = (int16_t)rd16(m, a5 + 0x306Eu);
    if (d0 > max_x) {                                          /* 0x09750E..0x097514 */
        d0 = max_x;
    }
    wr16(m, a5 + 0x3064u, (uint16_t)d0);                       /* 0x097518 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)d0;
    r->a[7] += 4u;                                             /* 0x09751C rts */
    return 0;
}

/* ROM 0x09751E: stream background map columns around camera X/0x40 using Pb_005188 and Pb_0051AA. */
static int sub_09751E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int16_t cam_x = (int16_t)rd16(m, a5 + 0x3064u);
    int16_t col0 = (int16_t)((int32_t)cam_x / 0x40);
    int16_t col = col0;
    uint32_t a0 = 0x00097648u;
    uint16_t d7 = 3u;
    uint32_t d0 = ((uint32_t)(uint16_t)((int32_t)cam_x % 0x40) << 16) | (uint16_t)col0;
    uint32_t d1 = (r->d[1] & 0xFFFF0000u) | (uint16_t)col0;
    uint32_t d2 = r->d[2];
    uint32_t a1 = r->a[1];

    for (;;) {                                                 /* 0x097530..0x09757C */
        int32_t off = (int32_t)(int16_t)col * 0x10;
        d2 = (uint32_t)off;                                    /* 0x097532 muls.w #$10, d2 */
        a1 = (uint32_t)((int32_t)a0 + (int32_t)(int16_t)off);
        push_word(m, r, 0u);
        push_word(m, r, 0u);
        push_word(m, r, 0u);
        push_word(m, r, rd16(m, a1 + 0x0Eu));
        push_word(m, r, 0u);
        push_word(m, r, rd16(m, a1 + 0x0Cu));
        push_long(m, r, 0x00612000u);
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
        r->a[0] = a0;
        r->a[1] = a1;
        push_long(m, r, 0x00097558u);
        Pb_005188(m, r);
        r->a[7] += 4u;
        push_word(m, r, rd16(m, a1 + 0x0Au));
        push_word(m, r, rd16(m, a1 + 0x08u));
        push_word(m, r, rd16(m, a1 + 0x06u));
        push_word(m, r, rd16(m, a1 + 0x04u));
        push_long(m, r, rd32(m, a1));
        push_long(m, r, 0x00097572u);
        Pb_0051AA(m, r);
        r->a[7] += 0x18u;
        d0 = r->d[0];
        d1 = r->d[1];
        d2 = r->d[2];
        a1 = r->a[1];
        col++;
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)col;               /* 0x097576 addq.w #$1, d1 */
        if (col >= 7) {                                        /* 0x097578..0x09757C dbge d7, $97530 */
            break;
        }
        d7--;
        if (d7 == 0xFFFFu) {
            break;
        }
    }

    d7 = 3u;                                                   /* 0x097580 moveq #$3, d7 */
    col = col0;
    for (;;) {                                                 /* 0x097582..0x0975D2 */
        int32_t off;
        col--;
        if (col < -7) {                                        /* 0x097584..0x097588 */
            break;
        }
        off = (int32_t)(int16_t)col * 0x10;
        d2 = (uint32_t)off;                                    /* 0x09758E muls.w #$10, d2 */
        a1 = (uint32_t)((int32_t)a0 + (int32_t)(int16_t)off);
        push_word(m, r, 0u);
        push_word(m, r, 0u);
        push_word(m, r, 0u);
        push_word(m, r, rd16(m, a1 + 0x0Eu));
        push_word(m, r, 0u);
        push_word(m, r, rd16(m, a1 + 0x0Cu));
        push_long(m, r, 0x00612000u);
        r->d[0] = (d0 & 0xFFFF0000u) | (uint16_t)col;
        r->d[1] = d1;
        r->d[2] = d2;
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
        r->a[0] = a0;
        r->a[1] = a1;
        push_long(m, r, 0x000975B4u);
        Pb_005188(m, r);
        r->a[7] += 4u;
        push_word(m, r, rd16(m, a1 + 0x0Au));
        push_word(m, r, rd16(m, a1 + 0x08u));
        push_word(m, r, rd16(m, a1 + 0x06u));
        push_word(m, r, rd16(m, a1 + 0x04u));
        push_long(m, r, rd32(m, a1));
        push_long(m, r, 0x000975CEu);
        Pb_0051AA(m, r);
        r->a[7] += 0x18u;
        d0 = r->d[0];
        d1 = r->d[1];
        d2 = r->d[2];
        a1 = r->a[1];
        d7--;
        if (d7 == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = (d0 & 0xFFFF0000u) | (uint16_t)col;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                             /* 0x0975D6 rts */
    return 0;
}

/* ROM 0x0979A2: draw sprite at world coordinates (arg1, arg2) via Pb_002A70 if within screen bounds. */
static int sub_0979A2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t a6_frame = sp - 4u;
    uint32_t save_sp = a6_frame - 28u;
    uint32_t a0 = rd32(m, a6_frame + 8u);
    int16_t d0 = (int16_t)(rd16(m, a6_frame + 12u) + 0xA0);
    int16_t d1 = (int16_t)(0x98 - (int16_t)rd16(m, a6_frame + 14u));
    int16_t d2 = (int16_t)((rd8(m, a0 + 1u) + 1u) << 3);
    int16_t d3 = (int16_t)((rd8(m, a0) + 1u) << 4);

    wr32(m, a6_frame, r->a[6]);                                /* 0x0979A2 link.w a6, #$0 */
    r->a[6] = a6_frame;
    r->a[7] = save_sp;                                         /* 0x0979A6 movem.l d0-d5/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[5]);
    wr32(m, save_sp + 24u, r->a[0]);

    d0 = (int16_t)(d0 - d2 - (int16_t)rd16(m, a5 + 0x3064u));
    d1 = (int16_t)(d1 - d3 + (int16_t)rd16(m, a5 + 0x3068u));

    if (d0 <= 0x0140 && d1 <= 0x00E8) {                        /* 0x0979DC..0x0979E6 */
        int16_t min_x = (int16_t)(-(int16_t)(d2 << 1));
        int16_t min_y = (int16_t)(-d3);
        if (d0 > min_x && d1 > min_y) {                        /* 0x0979EE..0x0979F4 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)d0;
            r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)d1;
            r->d[2] = (uint16_t)min_x;
            r->d[3] = (uint16_t)min_y;
            r->a[0] = a0;
            push_word(m, r, rd16(m, a6_frame + 18u));          /* 0x0979F6 move.w $12(a6), -(a7) */
            push_word(m, r, rd16(m, a6_frame + 20u));          /* 0x0979FA move.w $14(a6), -(a7) */
            push_word(m, r, (uint16_t)d1);                     /* 0x0979FE move.w d1, -(a7) */
            push_word(m, r, (uint16_t)d0);                     /* 0x097A00 move.w d0, -(a7) */
            push_word(m, r, rd16(m, a6_frame + 16u));          /* 0x097A02 move.w $10(a6), -(a7) */
            push_long(m, r, a0);                               /* 0x097A06 move.l a0, -(a7) */
            push_long(m, r, 0x00097A0Eu);                      /* 0x097A08 jsr $2a70.l */
            Pb_002A70(m, r);
            r->a[7] += 14u;                                    /* 0x097A0E lea.l $e(a7), a7 */
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                           /* 0x097A12 movem.l (a7)+, d0-d5/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[5] = rd32(m, save_sp + 20u);
    r->a[0] = rd32(m, save_sp + 24u);
    r->a[6] = rd32(m, a6_frame);                               /* 0x097A16 unlk a6 */
    r->a[7] = sp + 4u;                                         /* 0x097A18 rts */
    return 0;
}

/* ROM 0x097A1A: draw flipped/scaled sprite at world coordinates via Pb_08A5E2 if within screen bounds. */
static int sub_097A1A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t a6_frame = sp - 4u;
    uint32_t save_sp = a6_frame - 28u;
    uint32_t a0 = rd32(m, a6_frame + 8u);
    int16_t d0 = (int16_t)(rd16(m, a6_frame + 12u) + 0xA0);
    int16_t d1 = (int16_t)(0x98 - (int16_t)rd16(m, a6_frame + 14u));
    int16_t d2 = (int16_t)((rd8(m, a0 + 1u) + 1u) << 3);
    int16_t d3 = (int16_t)((rd8(m, a0) + 1u) << 4);

    wr32(m, a6_frame, r->a[6]);                                /* 0x097A1A link.w a6, #$0 */
    r->a[6] = a6_frame;
    r->a[7] = save_sp;                                         /* 0x097A1E movem.l d0-d5/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[5]);
    wr32(m, save_sp + 24u, r->a[0]);

    d0 = (int16_t)(d0 - d2 - (int16_t)rd16(m, a5 + 0x3064u));
    d1 = (int16_t)(d1 - d3 + (int16_t)rd16(m, a5 + 0x3068u));

    if (d0 <= 0x0140 && d1 <= 0x00E8) {                        /* 0x097A54..0x097A5E */
        int16_t min_x = (int16_t)(-(int16_t)(d2 << 1));
        int16_t min_y = (int16_t)(-d3);
        if (d0 > min_x && d1 > min_y) {                        /* 0x097A66..0x097A6C */
            uint16_t neg_arg = (uint16_t)(-(int16_t)rd16(m, a6_frame + 22u));
            r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)d0;
            r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)d1;
            r->d[2] = neg_arg;
            r->d[3] = (uint16_t)min_y;
            r->a[0] = a0;
            push_word(m, r, neg_arg);                          /* 0x097A74 move.w d2, -(a7) */
            push_word(m, r, rd16(m, a6_frame + 20u));          /* 0x097A76 move.w $14(a6), -(a7) */
            push_word(m, r, rd16(m, a6_frame + 18u));          /* 0x097A7A move.w $12(a6), -(a7) */
            push_word(m, r, rd16(m, a6_frame + 16u));          /* 0x097A7E move.w $10(a6), -(a7) */
            push_word(m, r, (uint16_t)d1);                     /* 0x097A82 move.w d1, -(a7) */
            push_word(m, r, (uint16_t)d0);                     /* 0x097A84 move.w d0, -(a7) */
            push_long(m, r, a0);                               /* 0x097A86 move.l a0, -(a7) */
            push_long(m, r, 0x00097A8Eu);                      /* 0x097A88 jsr $8a5e2.l */
            Pb_08A5E2(m, r);
            r->a[7] += 16u;                                    /* 0x097A8E lea.l $10(a7), a7 */
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                           /* 0x097A92 movem.l (a7)+, d0-d5/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[5] = rd32(m, save_sp + 20u);
    r->a[0] = rd32(m, save_sp + 24u);
    r->a[6] = rd32(m, a6_frame);                               /* 0x097A96 unlk a6 */
    r->a[7] = sp + 4u;                                         /* 0x097A98 rts */
    return 0;
}

/* ROM 0x096E32: draw 8 rotating ring sprites around world (D0.w, D1.w) at angle A5-0x622. */
static int sub_096E32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp = r->a[7] - 32u;
    uint16_t d0 = (uint16_t)r->d[0];
    uint16_t d1 = (uint16_t)r->d[1];
    uint16_t d2 = (uint16_t)r->d[2];
    uint32_t a0 = r->a[0];
    uint16_t d6 = (uint16_t)((-(int16_t)rd16(m, r->a[5] - 0x0622u)) & 0xFFu);
    uint16_t d7 = 7u;

    r->a[7] = save_sp;                                         /* 0x096E32 movem.l d0-d7, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[5]);
    wr32(m, save_sp + 24u, r->d[6]);
    wr32(m, save_sp + 28u, r->d[7]);

    for (;;) {                                                 /* 0x096E44..0x096E82 */
        int16_t d5 = (int16_t)rd16(m, 0x00096E8Eu + (uint32_t)d6 * 4u);
        int16_t d4 = (int16_t)rd16(m, 0x00096E8Cu + (uint32_t)d6 * 4u);
        uint32_t d3 = ((uint32_t)d6 << 9);
        uint16_t px, py, flip;
        d3 = ((d3 >> 16) | (d3 << 16));                        /* 0x096E5C swap d3 */
        flip = (uint16_t)((d3 & 0xFFFFu) ^ 1u);                /* 0x096E5E eori.w #$1, d3 */
        px = (uint16_t)(d0 + d4);
        py = (uint16_t)(d1 + d5);
        r->d[3] = (d3 & 0xFFFF0000u) | flip;
        r->d[4] = (r->d[4] & 0xFFFF0000u) | px;
        r->d[5] = (r->d[5] & 0xFFFF0000u) | py;
        r->d[6] = (r->d[6] & 0xFFFF0000u) | d6;
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
        push_word(m, r, py);
        push_word(m, r, d2);
        push_word(m, r, flip);
        push_word(m, r, 0u);
        push_word(m, r, py);
        push_word(m, r, px);
        push_long(m, r, a0);
        push_long(m, r, 0x00096E7Au);
        sub_097A1A(m, r);
        r->a[7] += 16u;
        d6 = (uint16_t)((d6 & 0xFF00u) | (uint8_t)(d6 + 0x20u));
        d7--;
        if (d7 == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                           /* 0x096E86 movem.l (a7)+, d0-d7 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[5] = rd32(m, save_sp + 20u);
    r->d[6] = rd32(m, save_sp + 24u);
    r->d[7] = rd32(m, save_sp + 28u);
    r->a[7] = save_sp + 36u;                                   /* 0x096E8A rts */
    return 0;
}

/* ROM 0x096B74: draw map nodes, paths, cursor and rotating node emblems for stage select. */
static int sub_096B74(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d7;

    /* 0x096B74 bsr.w $96da0 */
    push_long(m, r, 0x00096B78u);
    {
        uint32_t a1, table_a0;
        uint32_t d6 = 0u;
        push_long(m, r, 0x00096DA4u);
        sub_0973C4(m, r);
        table_a0 = r->a[0];
        a1 = a5 + 0x3074u;
        for (;;) {
            int16_t node = (int16_t)rd16(m, a1);
            a1 += 2u;
            if (node < 0) {
                break;
            }
            r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)node;
            push_long(m, r, 0x00096DB4u);
            sub_09743E(m, r);
            {
                uint16_t py = (uint16_t)(r->d[1] - 0x18u);
                uint32_t spr;
                d6 = (d6 & 0xFFFFFF00u) | rd8(m, table_a0 + (uint32_t)node);
                spr = rd32(m, 0x00096DE0u + (uint32_t)(int16_t)(uint16_t)d6 * 4u);
                r->d[1] = (r->d[1] & 0xFFFF0000u) | py;
                r->d[6] = d6;
                r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)node;
                r->a[1] = a1;
                push_word(m, r, 0x01A2u);
                push_word(m, r, 0u);
                push_word(m, r, 0u);
                push_word(m, r, py);
                push_word(m, r, (uint16_t)r->d[0]);
                push_long(m, r, spr);
                push_long(m, r, 0x00096DD8u);
                sub_0979A2(m, r);
                r->a[7] += 14u;
            }
        }
        r->d[7] = (r->d[7] & 0xFFFF0000u) | 0xFFFFu;
        r->a[1] = a1;
    }
    r->a[7] += 4u;

    /* 0x096B78 bsr.w $96cae */
    push_long(m, r, 0x00096B7Cu);
    {
        uint32_t a0 = 0x00096D10u;
        int16_t idx = (int16_t)((rd16(m, a5 + 0x3070u) << 1) + rd16(m, a5 + 0x3086u));
        uint32_t d6 = rd8(m, a0 + (uint32_t)idx);
        uint32_t a1;
        uint32_t d2 = 0u;
        uint16_t d3;
        wr16(m, a5 + 0x3072u, (uint16_t)d6);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)d6;
        r->d[2] = 0u;
        r->d[6] = d6;
        r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)idx;
        push_long(m, r, 0x00096CCCu);
        sub_0973C4(m, r);
        a1 = r->a[0];
        r->a[1] = a1;
        d2 = rd8(m, a1 + d6);
        d3 = rd16(m, 0x00096D9Au + d2 * 2u);
        r->d[2] = d2;
        r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
        r->a[2] = 0x00096D9Au;
        if (rd8(m, a5 + 0x308Bu) == 0u) {                      /* 0x096CDC..0x096CE2 */
            push_long(m, r, 0x00096CE6u);
            push_long(m, r, 0x00096D50u);
            sub_09743E(m, r);
            {
                uint16_t py = (uint16_t)(r->d[1] - 0x18u);
                uint16_t px = (uint16_t)r->d[0];
                r->d[1] = (r->d[1] & 0xFFFF0000u) | py;
                r->a[0] = 0x00096D8Eu;
                push_word(m, r, 0x01A2u);
                push_word(m, r, 0u);
                push_word(m, r, 0u);
                push_word(m, r, py);
                push_word(m, r, px);
                push_long(m, r, 0x00015FE4u);
                push_long(m, r, 0x00096D6Eu);
                sub_0979A2(m, r);
                r->a[7] += 14u;
                push_word(m, r, d3);
                push_word(m, r, 0u);
                push_word(m, r, 0u);
                push_word(m, r, py);
                push_word(m, r, px);
                push_long(m, r, rd32(m, 0x00096D8Eu + d2 * 4u));
                push_long(m, r, 0x00096D88u);
                sub_0979A2(m, r);
                r->a[7] += 14u;
            }
            r->a[7] += 4u;
        } else {                                               /* 0x096CE8..0x096D0E */
            push_long(m, r, 0x00096CECu);
            sub_09743E(m, r);
            {
                uint16_t py = (uint16_t)(r->d[1] - 0x18u);
                r->d[1] = (r->d[1] & 0xFFFF0000u) | py;
                push_word(m, r, 0x01A2u);
                push_word(m, r, 0u);
                push_word(m, r, 0u);
                push_word(m, r, py);
                push_word(m, r, (uint16_t)r->d[0]);
                push_long(m, r, 0x00016060u);
                push_long(m, r, 0x00096D0Au);
                sub_0979A2(m, r);
                r->a[7] += 14u;
            }
        }
    }
    r->a[7] += 4u;

    /* 0x096B7C bsr.w $96c62 */
    push_long(m, r, 0x00096B80u);
    {
        uint16_t py;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 + 0x3070u);
        push_long(m, r, 0x00096C6Au);
        sub_09743E(m, r);
        py = (uint16_t)(r->d[1] - 0x20u);
        r->d[1] = (r->d[1] & 0xFFFF0000u) | py;
        push_word(m, r, 0x01A2u);
        push_word(m, r, rd16(m, a5 + 0x3086u));
        push_word(m, r, 0u);
        push_word(m, r, py);
        push_word(m, r, (uint16_t)r->d[0]);
        push_long(m, r, 0x00016272u);
        push_long(m, r, 0x00096C88u);
        sub_0979A2(m, r);
        r->a[7] += 14u;
        r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x01A3u;
        push_word(m, r, 0x01A3u);
        push_word(m, r, rd16(m, a5 + 0x3086u));
        push_word(m, r, 0u);
        push_word(m, r, py);
        push_word(m, r, (uint16_t)r->d[0]);
        push_long(m, r, 0x00015EF2u);
        push_long(m, r, 0x00096CA8u);
        sub_0979A2(m, r);
        r->a[7] += 14u;
    }
    r->a[7] += 4u;

    /* 0x096B80 bsr.w $96dec */
    push_long(m, r, 0x00096B84u);
    {
        uint32_t a1 = 0x00097308u;
        uint32_t a2 = 0x000972B8u;
        uint32_t a3 = 0x000972E0u;
        uint32_t a4;
        int16_t node = 0;
        push_long(m, r, 0x00096DFCu);
        sub_0973AC(m, r);
        a4 = r->a[0];
        r->a[1] = a1;
        r->a[2] = a2;
        r->a[3] = a3;
        r->a[4] = a4;
        for (;;) {                                             /* 0x096E02..0x096E2E */
            int8_t d6b = (int8_t)rd8(m, a4);
            a4 += 1u;
            if (d6b >= 0) {
                uint8_t idx6 = (uint8_t)d6b;
                uint32_t tbl_a0 = rd32(m, a3 + (uint32_t)idx6 * 4u);
                uint32_t fn = rd32(m, a2 + (uint32_t)idx6 * 4u);
                uint16_t d0 = (uint16_t)(rd16(m, a5 - 0x0622u) >> 2);
                uint32_t res;
                r->a[0] = tbl_a0;
                r->d[0] = d0;
                r->d[6] = idx6;
                r->d[7] = (uint16_t)node;
                push_long(m, r, 0x00096E18u);
                if (fn == 0x0009728Cu) {
                    res = rd32(m, tbl_a0 + (uint32_t)(d0 & 1u) * 4u);
                } else if (fn == 0x00097296u) {
                    res = rd32(m, tbl_a0 + (uint32_t)(d0 & 3u) * 4u);
                } else if (fn == 0x000972A0u) {
                    uint16_t rem = (uint16_t)((uint32_t)d0 % 5u);
                    res = rd32(m, tbl_a0 + (uint32_t)rem * 4u);
                } else if (fn == 0x000972ACu) {
                    uint16_t rem = (uint16_t)((uint32_t)d0 % 7u);
                    res = rd32(m, tbl_a0 + (uint32_t)rem * 4u);
                } else {
                    return -1;
                }
                r->a[7] += 4u;
                r->a[0] = res;
                r->d[0] = (res & 0xFFFF0000u) | (uint16_t)node;
                push_long(m, r, 0x00096E20u);
                sub_09743E(m, r);
                r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, a1 + (uint32_t)idx6 * 2u);
                push_long(m, r, 0x00096E28u);
                sub_096E32(m, r);
            } else {
                r->d[6] = (uint8_t)d6b;
            }
            node++;
            if (node > 0x1B) {
                break;
            }
        }
        r->a[4] = a4;
        r->d[7] = (uint16_t)node;
    }
    r->a[7] += 4u;

    /* 0x096B84 bsr.w $96b92 */
    push_long(m, r, 0x00096B88u);
    d7 = 0x1Au;
    for (;;) {                                                 /* 0x096B94..0x096BBE */
        uint16_t d0 = (uint16_t)(d7 + 1u);
        uint16_t d1;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
        push_long(m, r, 0x00096B9Cu);
        sub_09743E(m, r);
        d1 = (uint16_t)r->d[1];
        d0 = (uint16_t)r->d[0];
        push_word(m, r, d1);
        push_word(m, r, 0x01A1u);
        push_word(m, r, 0u);
        push_word(m, r, 0u);
        push_word(m, r, d1);
        push_word(m, r, d0);
        push_long(m, r, rd32(m, 0x00096BC4u + (uint32_t)d7 * 4u));
        push_long(m, r, 0x00096BBAu);
        sub_097A1A(m, r);
        r->a[7] += 16u;
        d7--;
        if (d7 == 0xFFFFu) {
            break;
        }
    }
    r->d[7] = (r->d[7] & 0xFFFF0000u) | 0xFFFFu;
    r->a[7] += 4u;

    /* 0x096B88 bsr.w $96c30 */
    push_long(m, r, 0x00096B8Cu);
    if (rd16(m, a5 + 0x3070u) == 0u) {
        uint16_t py;
        r->d[0] = 0u;
        push_long(m, r, 0x00096C3Cu);
        sub_09743E(m, r);
        py = (uint16_t)(r->d[1] - 0x20u);
        r->d[1] = (r->d[1] & 0xFFFF0000u) | py;
        push_word(m, r, py);
        push_word(m, r, 0x01A1u);
        push_word(m, r, 0u);
        push_word(m, r, 0u);
        push_word(m, r, py);
        push_word(m, r, (uint16_t)r->d[0]);
        push_long(m, r, 0x00015F6Cu);
        push_long(m, r, 0x00096C5Cu);
        sub_097A1A(m, r);
        r->a[7] += 16u;
    }
    r->a[7] += 4u;

    /* 0x096B8C bsr.w $96aa2 */
    push_long(m, r, 0x00096B90u);
    {
        uint32_t d0 = rd8(m, rd32(m, 0x00096AFCu + (uint32_t)rd8(m, a5 + 0x308Au) * 4u));
        uint16_t d1 = (uint16_t)(rd16(m, a5 + 0x3090u) - 1u);
        uint16_t d2 = (uint16_t)(rd16(m, a5 + 0x3086u) ^ rd16(m, 0x00097CA4u + d0 * 2u));
        uint16_t d3 = (uint16_t)(rd16(m, a5 + 0x308Eu) + rd16(m, 0x00097CB4u + d0 * 4u + (uint32_t)d2 * 2u));
        r->d[0] = d0;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
        r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
        r->a[0] = 0x00097C84u;
        r->a[1] = 0x00097C74u;
        r->a[2] = 0x00097CA4u;
        r->a[3] = 0x00097CB4u + d0 * 4u;
        push_word(m, r, d1);
        push_word(m, r, rd16(m, 0x00097C74u + d0 * 2u));
        push_word(m, r, d2);
        push_word(m, r, 0u);
        push_word(m, r, d1);
        push_word(m, r, d3);
        push_long(m, r, rd32(m, 0x00097C84u + d0 * 4u));
        push_long(m, r, 0x00096AF6u);
        sub_097A1A(m, r);
        r->a[7] += 16u;
    }
    r->a[7] += 4u;

    r->a[7] += 4u;                                             /* 0x096B90 rts */
    return 0;
}

/* ROM 0x0977CC: scroll cloud/sky layer at A5+0x30BC/0x30C0 and upload new tilemap strip via Pb_0053A0. */
static int sub_0977CC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int32_t v;

    wr32(m, a5 + 0x30BCu, rd32(m, a5 + 0x30BCu) - 0x4000u);   /* 0x0977CC */
    v = (int32_t)(rd32(m, a5 + 0x30C0u) - 0x4000u);            /* 0x0977D4 */
    wr32(m, a5 + 0x30C0u, (uint32_t)v);
    if (v < 0) {                                               /* 0x0977DC bpl.w $9783c */
        uint16_t d1, d2;
        uint32_t save_d01;
        wr32(m, a5 + 0x30C0u, (uint32_t)(v + 0x00200000));     /* 0x0977E0 */
        wr16(m, a5 + 0x30C4u, (uint16_t)(rd16(m, a5 + 0x30C4u) - 2u)); /* 0x0977E8 */
        d1 = rd16(m, a5 + 0x30C4u) & 0x1Fu;                    /* 0x0977EE..0x0977F2 */
        d2 = rd16(m, a5 + 0x30C6u);                            /* 0x0977F6 */
        save_d01 = r->a[7] - 8u;                               /* 0x0977FA movem.l d0-d1, -(a7) */
        r->a[7] = save_d01;
        wr32(m, save_d01 + 0u, 0u);
        wr32(m, save_d01 + 4u, (r->d[1] & 0xFFFF0000u) | d1);
        push_word(m, r, 0u);
        push_word(m, r, 0u);
        push_word(m, r, 0u);
        push_word(m, r, 0x20u);
        push_long(m, r, 0x00613000u + (uint32_t)(int32_t)(int16_t)(d1 << 7));
        push_long(m, r, rd32(m, 0x00097844u + (uint32_t)(int16_t)d2 * 4u));
        r->d[0] = 0x00613000u + (uint32_t)(int32_t)(int16_t)(d1 << 7);
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
        push_long(m, r, 0x00097826u);
        Pb_0053A0(m, r);
        r->a[7] += 16u;
        r->d[0] = rd32(m, save_d01 + 0u);
        r->d[1] = rd32(m, save_d01 + 4u);
        r->a[7] = save_d01 + 8u;
        d2++;
        if ((int16_t)d2 >= 0x15) {
            d2 = 0u;
        }
        wr16(m, a5 + 0x30C6u, d2);
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    }
    wr32(m, a5 - 0x0638u, rd32(m, a5 + 0x30BCu));              /* 0x09783C */
    r->a[7] += 4u;                                             /* 0x097842 rts */
    return 0;
}

/* ROM 0x097B06: draw player character portrait/frame on map select via Pb_002A70. */
static int sub_097B06(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d7 = rd8(m, a5 + 0x308Au);
    uint32_t d0 = rd8(m, rd32(m, 0x00096AFCu + d7 * 4u));
    uint32_t d1 = rd32(m, 0x00097B7Eu + d0 * 4u);
    uint16_t d5 = rd16(m, 0x00097B76u + d7 * 4u);
    uint16_t d6 = rd16(m, 0x00097B78u + d7 * 4u);

    push_word(m, r, 0u);                                       /* 0x097B30..0x097B40 */
    push_word(m, r, 0x01B1u);
    push_word(m, r, (uint16_t)(d6 - 8u));
    push_word(m, r, (uint16_t)(d5 - 8u));
    push_word(m, r, 0u);
    push_long(m, r, 0x0001F06Au);
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(d5 - 8u);
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)(d6 - 8u);
    r->d[7] = d7;
    r->a[0] = 0x00097B76u;
    push_long(m, r, 0x00097B4Cu);
    Pb_002A70(m, r);
    r->a[7] += 14u;

    r->d[5] = (r->d[5] & 0xFFFF0000u) | d5;
    r->d[6] = (r->d[6] & 0xFFFF0000u) | d6;
    r->a[0] = 0x00097B9Eu;
    push_word(m, r, 0u);
    push_word(m, r, rd16(m, 0x00097B9Eu + d0 * 2u));
    push_word(m, r, d6);
    push_word(m, r, d5);
    push_word(m, r, 0u);
    push_long(m, r, d1);
    push_long(m, r, 0x00097B70u);
    Pb_002A70(m, r);
    r->a[7] += 14u;
    r->a[7] += 4u;                                             /* 0x097B74 rts */
    return 0;
}

/* ROM 0x097BAE: draw "TIME" label and 2-digit countdown timer in seconds from D0.w ticks. */
static int sub_097BAE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d2 = rd8(m, a5 + 0x308Au);
    uint16_t x = rd16(m, 0x00097B76u + d2 * 4u);
    uint16_t y = (uint16_t)(rd16(m, 0x00097B78u + d2 * 4u) - 0x28u);
    uint32_t save_d02 = r->a[7] - 12u;
    uint32_t div1, div2;
    uint16_t tens, ones;

    r->a[7] = save_d02;                                        /* 0x097BC4 movem.l d0-d2, -(a7) */
    wr32(m, save_d02 + 0u, r->d[0]);
    wr32(m, save_d02 + 4u, (r->d[1] & 0xFFFF0000u) | x);
    wr32(m, save_d02 + 8u, (r->d[2] & 0xFFFF0000u) | y);

    r->a[0] = 0x00097C6Cu;                                     /* 0x097BC8 lea.l $97c6c.l, a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | x;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | y;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x01A0u;
    push_long(m, r, 0x00097BDCu);                              /* 0x097BD6 jsr $8a8a8.l */
    Pb_08A8A8(m, r);

    r->d[0] = rd32(m, save_d02 + 0u);                          /* 0x097BDC movem.l (a7)+, d0-d2 */
    x = (uint16_t)rd32(m, save_d02 + 4u);
    y = (uint16_t)rd32(m, save_d02 + 8u);
    r->a[7] = save_d02 + 12u;

    x = (uint16_t)(x + 0x10u - 4u);
    y = (uint16_t)(y + 0x10u);
    {
        int32_t ticks = (int16_t)r->d[0];
        uint16_t secs = (uint16_t)((uint32_t)ticks / 0x3Cu);
        uint16_t rem60 = (uint16_t)((uint32_t)ticks % 0x3Cu);
        div1 = ((uint32_t)rem60 << 16) | secs;
        (void)div1;
        tens = (uint16_t)((uint32_t)(int32_t)(int16_t)secs / 10u);
        ones = (uint16_t)((uint32_t)(int32_t)(int16_t)secs % 10u);
        div2 = ((uint32_t)ones << 16) | tens;
    }

    r->a[0] = 0x00097C44u;
    if (tens != 0u) {
        x = (uint16_t)(x - 4u);
        r->d[0] = div2;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | x;
        r->d[2] = (r->d[2] & 0xFFFF0000u) | y;
        push_word(m, r, 0u);
        push_word(m, r, 0x01A0u);
        push_word(m, r, y);
        push_word(m, r, x);
        push_word(m, r, 0u);
        push_long(m, r, rd32(m, 0x00097C44u + (uint32_t)tens * 4u));
        push_long(m, r, 0x00097C1Cu);
        Pb_002A70(m, r);
        r->a[7] += 14u;
        x = (uint16_t)(x + 8u);
    }

    r->d[0] = ((uint32_t)tens << 16) | ones;                   /* 0x097C22 swap d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | x;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | y;
    push_word(m, r, 0u);
    push_word(m, r, 0x01A0u);
    push_word(m, r, y);
    push_word(m, r, x);
    push_word(m, r, 0u);
    push_long(m, r, rd32(m, 0x00097C44u + (uint32_t)ones * 4u));
    push_long(m, r, 0x00097C3Eu);
    Pb_002A70(m, r);
    r->a[7] += 14u;
    r->a[7] += 4u;                                             /* 0x097C42 rts */
    return 0;
}

/* ROM 0x096756: dispatch current stage-select state via jump table 0x00096770[A5+0x3084]. */
static int sub_096756(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int16_t state = (int16_t)rd16(m, a5 + 0x3084u);
    uint32_t slot = 0x00096770u + (uint32_t)(state * 4);
    uint32_t fn = rd32(m, slot);

    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)state;
    r->a[0] = slot;
    if (fn == 0u) {                                            /* 0x096762..0x096764 */
        r->a[7] += 4u;
        return 0;
    }

    push_long(m, r, 0x0009676Au);                              /* 0x096766 jsr ([a0]) */
    switch (fn) {
    case 0x000967A8u: {
        push_long(m, r, 0x000967AEu);                          /* 0x0967A8 jsr $593c.l */
        sub_00593C(m, r);
        wr16(m, a5 + 0x3084u, (uint16_t)(rd16(m, a5 + 0x3084u) + 1u));
        r->a[7] += 4u;
        break;
    }
    case 0x000967B4u: {
        push_long(m, r, 0x000967BAu);                          /* 0x0967B4 jsr $8bcb4.l */
        sub_08BCB4(m, r);
        wr16(m, a5 - 0x0640u, 0u);
        wr16(m, a5 - 0x0638u, 0u);
        wr16(m, a5 + 0x3084u, (uint16_t)(rd16(m, a5 + 0x3084u) + 1u));
        r->a[7] += 4u;
        break;
    }
    case 0x000967C8u: {
        uint16_t d7;
        uint32_t d6;
        wr16(m, a5 + 0x0A0Cu, 0u);                             /* 0x0967C8 jsr $8a516.l */
        wr32(m, a5 - 0x0638u, 0u);                             /* 0x0967CE clr.l -$638(a5) */
        wr32(m, a5 + 0x30BCu, 0u);                             /* 0x0967D2 bsr.w $976b8 */
        wr32(m, a5 + 0x30C0u, 0u);
        wr16(m, a5 + 0x30C6u, 0u);
        wr16(m, a5 + 0x30C4u, 0u);
        push_long(m, r, 0x000967DAu);                          /* 0x0967D6 bsr.w $973dc */
        sub_0973DC(m, r);
        {                                                      /* 0x0967DA bsr.w $97898 */
            uint32_t dst = a5 + 0x3092u;
            uint32_t src = 0x000978B6u;
            int k;
            for (k = 0; k < 3; k++) {
                wr16(m, dst + 0u, rd16(m, src + 0u));
                wr16(m, dst + 2u, 0u);
                wr16(m, dst + 4u, rd16(m, src + 2u));
                wr16(m, dst + 6u, 0u);
                wr16(m, dst + 8u, rd16(m, src + 4u));
                wr32(m, dst + 10u, rd32(m, src + 6u));
                src += 10u;
                dst += 14u;
            }
            r->a[0] = dst;
            r->a[1] = src;
            r->d[7] = (r->d[7] & 0xFFFF0000u) | 0xFFFFu;
        }
        wr8(m, a5 + 0x308Bu, 0u);                              /* 0x0967DE clr.b $308b(a5) */
        wr16(m, a5 + 0x3086u, 0u);                             /* 0x0967E2 clr.w $3086(a5) */
        d7 = (uint16_t)(rd16(m, a5 + 0x3070u) << 1);
        d7 = (uint16_t)(d7 + rd16(m, a5 + 0x3086u));
        d6 = rd8(m, 0x00096D10u + (uint32_t)(int16_t)d7);
        wr16(m, a5 + 0x3072u, (uint16_t)d6);                   /* 0x0967FA */
        r->a[0] = 0x00096D10u;
        r->d[6] = d6;
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 + 0x3070u);
        push_long(m, r, 0x000967FEu + 4u);                     /* 0x0967FE bsr.w $96a90 */
        push_long(m, r, 0x00096A98u);
        sub_09743E(m, r);
        wr16(m, a5 + 0x308Eu, (uint16_t)r->d[0]);
        wr16(m, a5 + 0x3090u, (uint16_t)r->d[1]);
        r->a[7] += 4u;
        push_word(m, r, 0x00B5u);                              /* 0x096802 move.w #$b5, -(a7) */
        push_long(m, r, 0x0009680Cu);                          /* 0x096806 jsr $8cae8.l */
        if (sub_08CAE8(m, r) < 0) {
            return -1;
        }
        r->a[7] += 2u;                                         /* 0x09680C lea.l $2(a7), a7 */
        wr16(m, a5 + 0x3084u, (uint16_t)(rd16(m, a5 + 0x3084u) + 1u));
        r->a[7] += 4u;
        break;
    }
    case 0x00096816u: {
        wr16(m, a5 + 0x3084u, (uint16_t)(rd16(m, a5 + 0x3084u) + 1u));
        r->a[7] += 4u;
        break;
    }
    case 0x0009681Cu: {
        uint16_t d7;
        uint32_t a4_ptr;
        r->a[0] = 0x00098624u;                                 /* 0x09681C lea.l $98624(pc), a0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | 5u;
        push_long(m, r, 0x0009682Au);                          /* 0x096824 jsr $8abb4.l */
        sub_08ABB4(m, r);
        /* 0x09682E bsr.w $97926 */
        push_long(m, r, 0x00096832u);
        {
            uint32_t save926 = r->a[7] - 20u;
            r->a[7] = save926;
            wr32(m, save926 + 0u, r->d[0]);
            wr32(m, save926 + 4u, r->d[1]);
            wr32(m, save926 + 8u, r->d[7]);
            wr32(m, save926 + 12u, r->a[0]);
            wr32(m, save926 + 16u, r->a[4]);
            a4_ptr = a5 + 0x3092u;
            for (d7 = 2u; ; d7--) {
                uint16_t idx0 = rd16(m, a4_ptr + 6u);
                uint32_t ptr = rd32(m, rd32(m, a4_ptr + 10u) + (uint32_t)(int16_t)idx0 * 4u);
                push_word(m, r, 0x10u);
                push_word(m, r, 5u);
                push_word(m, r, rd16(m, a4_ptr + 8u));
                push_long(m, r, ptr);
                r->d[0] = (r->d[0] & 0xFFFF0000u) | idx0;
                r->d[1] = (r->d[1] & 0xFFFF0000u) | 5u;
                r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
                r->a[0] = ptr;
                r->a[4] = a4_ptr;
                push_long(m, r, 0x00097952u);
                sub_002FF4(m, r);
                r->a[7] += 10u;
                a4_ptr += 14u;
                if (d7 == 0u) {
                    break;
                }
            }
            r->d[0] = rd32(m, save926 + 0u);
            r->d[1] = rd32(m, save926 + 4u);
            r->d[7] = rd32(m, save926 + 8u);
            r->a[0] = rd32(m, save926 + 12u);
            r->a[4] = rd32(m, save926 + 16u);
            r->a[7] = save926 + 24u;
        }
        r->d[0] = rd8(m, a5 + 0x308Au);
        r->a[0] = rd32(m, 0x0009861Cu + r->d[0] * 4u);
        r->d[0] = 5u;
        push_long(m, r, 0x0009684Cu);                          /* 0x096846 jsr $8abb4.l */
        sub_08ABB4(m, r);
        wr16(m, a5 + 0x3088u, 0x001Fu);                        /* 0x09684C */
        wr16(m, a5 + 0x3084u, (uint16_t)(rd16(m, a5 + 0x3084u) + 1u));
        r->a[7] += 4u;
        break;
    }
    case 0x00096858u: {
        static const uint32_t bg_addrs[7] = {
            0x00613000u, 0x00613100u, 0x00613200u, 0x00613300u,
            0x00613400u, 0x00613500u, 0x00613600u
        };
        static const uint32_t bg_srcs[7] = {
            0x00026F4Cu, 0x00026F8Au, 0x00026FBCu, 0x00026FEEu,
            0x0002701Au, 0x00027034u, 0x00027060u
        };
        int k;
        /* 0x096858 bsr.w $976ca */
        push_long(m, r, 0x0009685Cu);
        for (k = 0; k < 7; k++) {
            push_word(m, r, 0u);
            push_word(m, r, 0u);
            push_word(m, r, 0u);
            push_word(m, r, 0x20u);
            push_long(m, r, bg_addrs[k]);
            push_long(m, r, bg_srcs[k]);
            push_long(m, r, 0x000976E6u + (uint32_t)k * 0x20u);
            Pb_0053A0(m, r);
            r->a[7] += 16u;
        }
        push_word(m, r, 0u);
        push_word(m, r, 0u);
        push_word(m, r, 0u);
        push_word(m, r, 0x20u);
        push_long(m, r, 0x00613700u);
        push_long(m, r, 0x00027092u);
        push_long(m, r, 0x000977C6u);
        Pb_0053A0(m, r);
        r->a[7] += 16u;
        r->a[7] += 4u;

        /* 0x09685C bsr.w $97404 */
        push_long(m, r, 0x00096860u);
        push_long(m, r, 0x00097408u);
        wr32(m, a5 + 0x3064u, 0u);
        wr32(m, a5 + 0x3068u, 0u);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 + 0x3070u);
        push_long(m, r, 0x00097422u);
        sub_09743E(m, r);
        {
            uint16_t x0 = (uint16_t)r->d[0];
            uint16_t y0 = (uint16_t)r->d[1];
            wr16(m, a5 + 0x3064u, x0);
            wr16(m, a5 + 0x3068u, y0);
            wr16(m, a5 + 0x306Cu, (uint16_t)(x0 - 0x60u));
            wr16(m, a5 + 0x306Eu, (uint16_t)(x0 + 0x60u));
            r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(x0 - 0x60u);
            r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(x0 + 0x60u);
        }
        r->a[7] += 4u;
        push_long(m, r, 0x0009740Cu);
        sub_0974C0(m, r);
        push_long(m, r, 0x00097410u);
        sub_09751E(m, r);
        r->a[7] += 4u;

        wr16(m, a5 + 0x3084u, (uint16_t)(rd16(m, a5 + 0x3084u) + 1u));
        r->a[7] += 4u;
        break;
    }
    case 0x00096866u: {
        uint16_t timer;
        push_long(m, r, 0x0009686Au); sub_0974DC(m, r);
        push_long(m, r, 0x0009686Eu); sub_0974C0(m, r);
        push_long(m, r, 0x00096872u); sub_096B74(m, r);
        push_long(m, r, 0x00096876u); sub_0977CC(m, r);
        push_long(m, r, 0x0009687Cu); Pb_08A51C(m, r);
        push_long(m, r, 0x00096880u); sub_097B06(m, r);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0293u;
        push_long(m, r, 0x00096888u); sub_097BAE(m, r);
        timer = (uint16_t)(rd16(m, a5 + 0x3088u) - 1u);
        wr16(m, a5 + 0x3088u, timer);
        if ((int16_t)timer < 0) {
            wr16(m, a5 + 0x3088u, 0x0293u);
            wr16(m, a5 + 0x3084u, (uint16_t)(rd16(m, a5 + 0x3084u) + 1u));
        }
        r->a[7] += 4u;
        break;
    }
    default:
        return -1;
    }

    r->d[0] = 1u;                                              /* 0x09676A moveq #$1, d0 */
    r->a[7] += 4u;                                             /* 0x09676C rts */
    return 0;
}

/* ROM 0x096154: draw mode/stage banner text when HUD/mode flags at A5-0x696/-0x2420/-0x691 are active. */
static int sub_096154(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t save_sp = sp - 16u;

    r->a[7] = save_sp;                                         /* 0x096154 movem.l d0-d2/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[0]);

    if (rd8(m, a5 - 0x0696u) != 0u && rd16(m, a5 - 0x2420u) != 0u && rd8(m, a5 - 0x0691u) != 0u) {
        uint32_t mode = rd8(m, 0x0041F85Eu);
        if (mode != 3u) {
            wr16(m, a5 + 0x3062u, (uint16_t)(rd16(m, a5 + 0x3062u) + 1u));
            if ((rd8(m, a5 + 0x3063u) & 0x20u) == 0u) {
                uint16_t idx = (uint16_t)(mode - 1u);
                uint16_t x = rd16(m, 0x000961A4u + (uint32_t)(int16_t)idx * 2u);
                r->d[0] = (r->d[0] & 0xFFFF0000u) | x;
                r->d[1] = 0u;
                r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0127u;
                r->a[0] = 0x000961A8u;
                push_long(m, r, 0x0009619Eu);
                Pb_08A8A8(m, r);
            }
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                           /* 0x09619E movem.l (a7)+, d0-d2/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[7] = sp + 4u;                                         /* 0x0961A2 rts */
    return 0;
}

int Pb_0A0E60(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000A0E66u);                              /* 0x0A0E60 jsr $9674a.l */
    push_long(m, r, 0x0009674Eu);                              /* 0x09674A bsr.w $96756 */
    if (sub_096756(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x00096754u);                              /* 0x09674E jsr $96154.l */
    sub_096154(m, r);
    r->a[7] += 4u;                                             /* 0x096754 rts */

    if (rd8(m, 0x0040B08Du) != 0u) {                           /* 0x0A0E66..0x0A0E6C */
        wr16(m, 0x0041F780u, 0u);                              /* 0x0A0E6E clr.w $41f780.l */
        push_long(m, r, 0x000A0E78u);                          /* 0x0A0E74 bsr.w $a3122 */
        if (sub_0A3122(m, r) < 0) {
            return -1;
        }
        wr16(m, 0x0041F772u, 0u);                              /* 0x0A0E78 move.w #$0, $41f772.l */
    }

    r->a[7] += 4u;                                             /* 0x0A0E80 rts */
    return 0;
}
