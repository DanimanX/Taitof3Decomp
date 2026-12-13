/* ROM 0x0A5ABC: ending sequence task; checks player counts 0x402302/0x402304, initializes 0x413008 objects and yields via 0x0014F2 or exits via 0x0016D0. */
#include "gl_auto.h"

/* ROM 0x0016D0: release the current task and resume the scheduler. */
static int finish_task(const f3mem_t *m, f3regs_t *r)
{
    r->a[6] = rd32(m, 0x413000u);                          /* 0x0016D0 movea.l $413000.l, a6 */
    wr16(m, r->a[6] - 2u, 0u);                            /* 0x0016D6 clr.w -$2(a6) */
    for (;;) {                                             /* 0x0016DA bra.w $1512 */
        r->a[6] += 0x1FEu;                                 /* 0x001512 lea.l $1fe(a6), a6 */
        if (r->a[6] >= 0x413000u) {                        /* 0x001516..0x00151C */
            r->a[7] = rd32(m, 0x413004u);                  /* 0x001520 movea.l $413004.l, a7 */
            break;
        }
        /* 0x0014B6..0x0014F0 (no capture reaches it yet, not counted) */
        if ((rd16(m, r->a[6]) & 0x8000u) == 0u) {
            r->a[6] += 2u;
            continue;
        }
        return -1;
    }
    r->sr &= 0xF0FFu;                                      /* 0x001526 andi.w #$f0ff, sr */
    r->pc = rd32(m, r->a[7]) & 0xFFFFFFu;                  /* 0x00152A rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0B563E: sound/command helper (early exit when A5+0x70A0 != 0). */
static int sub_0B563E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((int8_t)rd8(m, a5 - 0x7F5Cu) < 0) {                /* 0x0B563E..0x0B5642 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }
    r->a[7] -= 24u;                                        /* 0x0B5644 movem.l d0-d2/a0-a2, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);
    wr32(m, r->a[7] + 20u, r->a[2]);

    if (rd8(m, a5 + 0x70A0u) == 0u)                        /* 0x0B5648..0x0B564C (no capture reaches it yet, not counted) */
        return -1;

    r->d[0] = rd32(m, r->a[7] + 0u);                       /* 0x0B5688 movem.l (a7)+, d0-d2/a0-a2 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[7] += 24u;
    r->a[7] += 4u;                                         /* 0x0B568C rts */
    return 0;
}

/* ROM 0x0016A0: kill tasks with ID stack arg1 and allocate a new TCB slot. */
static int spawn_task(const f3mem_t *m, f3regs_t *r)
{
    uint16_t id = rd16(m, r->a[7] + 4u);                   /* 0x0016A0 */
    uint32_t slot;

    push_word(m, r, id);
    push_long(m, r, 0x000016A8u);                          /* 0x0016A4 jsr $152c(pc) */
    if (Gl_00152C(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                         /* 0x0016A8 */
    r->sr |= 0x0700u;                                      /* 0x0016AA */
    push_long(m, r, r->a[6]);                              /* 0x0016AE */

    for (slot = 0x00412E00u; slot >= 0x00410000u; slot -= 0x200u) {
        if (rd16(m, slot) == 0u) {
            uint32_t a6 = slot;
            uint32_t a0;
            uint16_t d0w;

            push_word(m, r, (uint16_t)r->d[0]);            /* 0x00165E */
            d0w = rd16(m, r->a[7] + 0x0Au);                /* 0x001660 */
            push_long(m, r, r->a[0]);                      /* 0x001664 */
            wr16(m, a6, 0xFF01u);                          /* 0x001666 */
            a6 += 2u;
            a0 = a6 + 0x1BAu;                              /* 0x00166A */
            wr32(m, a6, a0);                               /* 0x00166E */
            a6 += 4u;
            wr16(m, a6, d0w);                              /* 0x001670 */
            wr32(m, a6 + 0x0Cu, 0xABCDABCDu);              /* 0x001672 */
            a0 += 0x3Cu;                                   /* 0x00167A */
            wr32(m, a0 - 8u, 0x00408000u);                 /* 0x00167E */
            d0w = (uint16_t)(d0w << 2);                    /* 0x001686 */
            wr32(m, a0, rd32(m, 0x00001746u + (int32_t)(int16_t)d0w)); /* 0x001688..0x00168C */
            a0 += 4u;
            wr32(m, a0, rd32(m, r->a[7] + 0x10u));         /* 0x001690 */

            r->a[0] = rd32(m, r->a[7]);                    /* 0x001694 */
            r->a[7] += 4u;
            r->d[0] = set_word(r->d[0], rd16(m, r->a[7])); /* 0x001696 */
            r->a[7] += 2u;
            r->a[6] = rd32(m, r->a[7]);                    /* 0x001698 */
            r->a[7] += 4u;
            r->sr &= 0xF0FFu;                              /* 0x00169A */
            r->a[7] += 4u;                                 /* 0x00169E */
            return 0;
        }
    }
    return -1;
}

/* ROM 0x0028AE: clear scroll/layer control bits at A5-0x7F1E..0x7F22. */
static void sub_0028AE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = 0xDFFFu;                                /* 0x0028AE */

    wr16(m, a5 - 0x7F1Eu, rd16(m, a5 - 0x7F1Eu) & d0w);    /* 0x0028B2 */
    wr16(m, a5 - 0x7F1Cu, rd16(m, a5 - 0x7F1Cu) & d0w);    /* 0x0028B6 */
    wr16(m, a5 - 0x7F1Au, rd16(m, a5 - 0x7F1Au) & d0w);    /* 0x0028BA */
    wr16(m, a5 - 0x7F18u, rd16(m, a5 - 0x7F18u) & d0w);    /* 0x0028BE */
    wr16(m, a5 - 0x7F24u, rd16(m, a5 - 0x7F24u) & d0w);    /* 0x0028C2 */
    d0w = 0xFDFFu;                                         /* 0x0028C6 */
    wr16(m, a5 - 0x7F22u, rd16(m, a5 - 0x7F22u) & d0w);    /* 0x0028CA */
    r->d[0] = set_word(r->d[0], d0w);
    r->a[7] += 4u;                                         /* 0x0028CE rts */
}

/* ROM 0x00276A: reset display layers and yield via 0x0014F2. */
static int sub_00276A(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0000276Eu);                          /* 0x00276A jsr $28ae(pc) */
    sub_0028AE(m, r);
    push_word(m, r, 1u);                                   /* 0x00276E move.w #$1, -(a7) */
    push_long(m, r, 0x00002778u);                          /* 0x002772 jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x00002778u)                              /* yielded to scheduler */
        return 0;
    /* 0x002778..0x0027DC (no capture resumes past the first yield yet, not counted) */
    return -1;
}



/* ROM 0x005A5A: look up default byte at offset +2 of sound descriptor D0.w. */
static void s005A5A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0;
    uint32_t ptr;
    uint8_t val;

    push_long(m, r, r->a[0]);                               /* 0x005A5A move.l a0, -(a7) */
    a0 = rd32(m, r->a[5] + 0x709Cu);                        /* 0x005A5C movea.l $709c(a5), a0 */
    ptr = rd32(m, a0 + (int32_t)(int16_t)r->d[0] * 4);
    val = rd8(m, ptr + 2u);                                 /* 0x005A60 move.b ([a0,d0.w*4],$2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)val);             /* 0x005A66 andi.w #$ff, d0 */
    r->a[0] = rd32(m, r->a[7]);                             /* 0x005A6A movea.l (a7)+, a0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                          /* 0x005A6C rts */
}

/* ROM 0x0B594C: queue sound command packet 0x0789 into DPRAM ring buffer. */
static int s0B594C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t saved_sp;
    uint16_t d0w;
    uint32_t a0, a1;

    push_movem(m, r, 0x0703u);                              /* 0x0B594C movem.l d0-d1/a0-a2, -(a7) */
    saved_sp = r->a[7];

    d0w = rd16(m, saved_sp + 0x18u);                        /* 0x0B5950 move.w $18(a7), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    a0 = rd32(m, a5 + 0x709Cu);                             /* 0x0B5954 movea.l $709c(a5), a0 */
    a0 = rd32(m, a0 + (int32_t)(int16_t)d0w * 4);           /* 0x0B5958 movea.l (a0,d0.w*4), a0 */
    a0 += 1u;                                               /* 0x0B595C adda.w #$1, a0 */
    r->a[0] = a0;

    d0w = (uint16_t)(rd8(m, a0) & 0x7Fu);                   /* 0x0B5960..0x0B5964 */
    r->d[0] = (uint32_t)d0w;
    a1 = a5 + 0x70A2u;                                      /* 0x0B5968 lea.l $70a2(a5), a1 */
    r->a[1] = a1;
    if (rd8(m, a1 + (int32_t)(int16_t)d0w) != 0u) {         /* 0x0B596C..0x0B5970 */
        /* 0x0B5972..0x0B5990: negative arguments select the default level. */
        uint16_t index = rd16(m, 0xC00480u) >> 1;
        for (unsigned i = 0x1D; i <= 0x1F; i += 2)
            if (rd8(m, saved_sp+i) & 0x80) wr8(m, saved_sp+i, rd8(m, a0+1));
        uint32_t packet = a5 + 0x7122;
        wr16(m, packet, 0x0789);                         /* 0x0B5996..0x0B59AC */
        wr8(m, packet+2, rd8(m, a0));
        wr8(m, packet+3, rd8(m, saved_sp+0x1D));
        wr8(m, packet+4, rd8(m, saved_sp+0x1F));
        wr8(m, packet+5, rd8(m, saved_sp+0x1B));
        wr8(m, packet+6, 0);
        push_long(m, r, 0x0B59B4);                      /* 0x0B59B0 */
        for (unsigned j = 0; j < 7; ++j) {              /* 0x0B55EA..0x0B5608 */
            wr8(m, 0xC00000u + index, rd8(m, packet+j));
            index = (index + 1) & 0x3FF;
        }
        r->a[7] += 4;
        wr16(m, 0xC00480u, index * 2);                  /* 0x0B59B4..0x0B59B6 */
    }

    r->d[0] = rd32(m, saved_sp + 0u);                       /* 0x0B59BA movem.l (a7)+, d0-d1/a0-a2 */
    r->d[1] = rd32(m, saved_sp + 4u);
    r->a[0] = rd32(m, saved_sp + 8u);
    r->a[1] = rd32(m, saved_sp + 12u);
    r->a[2] = rd32(m, saved_sp + 16u);
    r->a[7] = sp + 4u;                                      /* 0x0B59BE rts */
    return 0;
}

/* ROM 0x0A60E2: advance step counter at A2-0x12, latch start/end coords, and commit active coords to A2-0x32/-0x36. */


static int advance_step(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0w = (uint16_t)(rd16(m, a2 - 0x12u) + 1u); /* 0x0A60E2..0x0A60E6 */
    uint16_t w14 = rd16(m, a2 - 0x14u);
    uint16_t w16 = rd16(m, a2 - 0x16u);

    wr16(m, a2 - 0x12u, d0w);
    r->d[0] = set_word(r->d[0], d0w);

    if (d0w == w14) {                                      /* 0x0A60EA..0x0A60EE */
        wr16(m, a2 - 0x18u, rd16(m, a2 - 0x2Cu));          /* 0x0A60F0 */
        wr16(m, a2 - 0x1Au, rd16(m, a2 - 0x2Eu));          /* 0x0A60F6 */
    }
    if (d0w == w16) {                                      /* 0x0A60FC..0x0A6100 */
        wr16(m, a2 - 0x1Cu, rd16(m, a2 - 0x2Cu));          /* 0x0A6102 */
        wr16(m, a2 - 0x1Eu, rd16(m, a2 - 0x2Eu));          /* 0x0A6108 */
    }

    if (d0w >= w14 && d0w >= w16) {                        /* 0x0A610E..0x0A6118 */
        uint16_t src_x, src_y;
        uint32_t x32, y32;

        wr16(m, a2 - 0x12u, 0xFFFFu);                      /* 0x0A611A */
        r->d[0] = set_word(r->d[0], w14);                  /* 0x0A6120 */
        if (w14 < w16) {                                   /* 0x0A6124..0x0A6128 */
            src_x = rd16(m, a2 - 0x1Cu);                   /* 0x0A612A */
            src_y = rd16(m, a2 - 0x1Eu);                   /* 0x0A6136 */
        } else {
            src_x = rd16(m, a2 - 0x18u);                   /* 0x0A6144 */
            src_y = rd16(m, a2 - 0x1Au);                   /* 0x0A6150 */
        }
        x32 = (uint32_t)((uint32_t)(int16_t)src_x << 8);    /* 0x0A612E..0x0A6130 / 0x0A6148..0x0A614A */
        wr32(m, a2 - 0x32u, x32);                          /* 0x0A6132 / 0x0A614C */
        y32 = (uint32_t)((uint32_t)(int16_t)src_y << 8);    /* 0x0A613A..0x0A613C / 0x0A6154..0x0A6156 */
        wr32(m, a2 - 0x36u, y32);                          /* 0x0A613E..0x0A6142 / 0x0A6158 */
        r->d[0] = y32;
    }

    r->a[7] += 4u;                                         /* 0x0A615C rts */
    return 0;
}

/* ROM 0x0A615E: draw the two marker labels. MOVE.W preserves the high
   half of the coordinate pair just read by MOVE.L, including across
   the optional second draw and the following scheduler switch. */
static int draw_labels(const f3mem_t *m, f3regs_t *r)
{
    uint32_t frame = r->a[2];
    for (unsigned player = 0; player < 2; ++player) {
        uint32_t y = frame - 0x1Au - 4*player;
        r->d[0] = rd32(m, y);                           /* 0x0A615E, 0x0A61A2 */
        if (!r->d[0]) continue;                          /* 0x0A6162, 0x0A61A6 */
        r->d[0] = set_word(r->d[0], rd16(m, frame - 0x14u - 2*player));
        if (!(uint16_t)r->d[0]) continue;                /* 0x0A6164..0x0A6168, 0x0A61A8..0x0A61AC */
        r->a[0] = player ? 0x0C6FC2 : 0x0C6FB6;         /* 0x0A616A, 0x0A61AE */
        /* 0x0A6170..0x0A6188, 0x0A61B4..0x0A61CC */
        r->d[0] = set_word(r->d[0], rd16(m, y+2) + rd16(m, frame-4));
        r->d[1] = set_word(r->d[1], rd16(m, y) + rd16(m, frame-8));
        r->d[2] = set_word(r->d[2], 0x110);
        r->d[3] = set_word(r->d[3], 0x120);
        r->d[5] = 0;
        push_long(m, r, player ? 0x0A61D4 : 0x0A6190);  /* 0x0A618A, 0x0A61CE */
        if (Gl_02ED76(m, r) < 0) return -1;
        if (((rd8(m, frame-9) >> 3) & 1u) != player) {
            /* 0x0A6190..0x0A619C, 0x0A61D4..0x0A61E0 */
            r->d[1] = set_word(r->d[1], r->d[1]+4);
            r->d[5] = 1;
            push_long(m, r, player ? 0x0A61E6 : 0x0A61A2);
            if (Gl_02ED76(m, r) < 0) return -1;
        }
    }
    r->a[7] += 4;                                        /* 0x0A61E6 */
    return 0;
}

/* On resumption A2 points to the task frame. Calls to 0A68C0 and 0014F2
   save this frame and transfer control back to the scheduler. */
static int ending_frame(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0A5C04u: goto L_0A5C04;
    case 0x0A5C3Cu: goto L_0A5C3C;
    case 0x0A5C86u: goto L_0A5C86;
    case 0x0A5CE6u: goto L_0A5CE6;
    case 0x0A5D16u: goto L_0A5D16;
    case 0x0A5D48u: goto L_0A5D48;
    case 0x0A5DAEu: goto L_0A5DAE;
    case 0x0A5DC6u: goto L_0A5DC6;
    case 0x0A5E00u: goto L_0A5E00;
    case 0x0A5E4Cu: goto L_0A5E4C;
    case 0x0A5EA0u: goto L_0A5EA0;
    case 0x0A5ECAu: goto L_0A5ECA;
    case 0x0A5F0Cu: goto L_0A5F0C;
    case 0x0A5F64u: goto L_0A5F64;
    case 0x0A5F8Cu: goto L_0A5F8C;
    case 0x0A5FBAu: goto L_0A5FBA;
    case 0x0A5FE8u: goto L_0A5FE8;
    case 0x0A602Eu: goto L_0A602E;
    case 0x0A608Au: goto L_0A608A;
    case 0x0A60B6u: goto L_0A60B6;
    case 0x0A60C8u: goto L_0A60C8;
    }

    /* Restore the saved task frame after loading the tile map. */
L_0A5C04:
    push_long(m, r, 0x0A5C08u);                                          /* 0x0A5C04 */
    if (Gl_0A6792(m, r) < 0) return -1;
    push_long(m, r, 0x0A5C0Eu);                                          /* 0x0A5C08 */
    if (Gl_013454(m, r) < 0) return -1;
    r->a[2] = 0xA6CACu;                                                  /* 0x0A5C0E */
    r->a[3] = 0x612000u;                                                 /* 0x0A5C14 */
    push_long(m, r, 0x0A5C20u);                                          /* 0x0A5C1A */
    if (Gl_013090(m, r) < 0) return -1;
    wr32(m, 0x4000B4u, 0x600000u);                                       /* 0x0A5C20 */
    wr32(m, 0x4000B0u, 0x0u);                                            /* 0x0A5C2A */
    r->a[2] = rd32(m, r->a[7]);                                          /* 0x0A5C34 */
    r->a[7] += 4u;
    push_long(m, r, 0x0A5C3Cu);                                          /* 0x0A5C38 */
    return Gl_0A68C0(m, r);
L_0A5C3C:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] - 0x64u));               /* 0x0A5C3C */
    if ((int16_t)r->d[0] < 0) goto L_0A60BC;                             /* 0x0A5C40 */

    /* Scroll to the next marker and latch the player coordinates. */
L_0A5C44:
    r->a[0] = 0xA6CBEu;                                                  /* 0x0A5C44 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] - 0x12u));               /* 0x0A5C4A */
    r->d[7] = set_word(r->d[7], rd16(m, r->a[0] + 2 * (int16_t)r->d[0])); /* 0x0A5C4E */
L_0A5C52:
    push_long(m, r, 0x0A5C56u);                                          /* 0x0A5C52 */
    if (Gl_0A65B2(m, r) < 0) return -1;
    push_long(m, r, 0x0A5C5Au);                                          /* 0x0A5C56 */
    if (Gl_0A65E4(m, r) < 0) return -1;
    push_long(m, r, 0x0A5C5Eu);                                          /* 0x0A5C5A */
    if (draw_labels(m, r) < 0) return -1;
    wr32(m, 0x4000B4u, rd32(m, 0x4000B4u) + 0xFFFF8000u);                /* 0x0A5C5E */
    wr32(m, 0x4000B0u, rd32(m, 0x4000B0u) + 0x4000u);                    /* 0x0A5C68 */
    wr32(m, r->a[2] - 0x4u, rd32(m, r->a[2] - 0x4u) + 0xFFFFC000u);      /* 0x0A5C72 */
    wr32(m, r->a[2] - 0x8u, rd32(m, r->a[2] - 0x8u) + 0x8000u);          /* 0x0A5C7A */
    push_long(m, r, 0x0A5C86u);                                          /* 0x0A5C82 */
    return Gl_0A68C0(m, r);
L_0A5C86:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] - 0x64u));               /* 0x0A5C86 */
    if ((int16_t)r->d[0] < 0) goto L_0A60BC;                             /* 0x0A5C8A */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);                           /* 0x0A5C8E */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_0A5C52;
    push_long(m, r, 0x0A5C96u);                                          /* 0x0A5C92 */
    if (advance_step(m, r) < 0) return -1;
    if (rd16(m, r->a[2] - 0x12u) == 0xFFFFu) goto L_0A5E68;              /* 0x0A5C96..0x0A5C9C */
    if (rd16(m, r->a[2] - 0x12u) < 0x2u) goto L_0A5C44;                  /* 0x0A5CA0..0x0A5CA6 */
    if (rd16(m, r->a[2] - 0x14u) == 0x1u) goto L_0A5CCC;                 /* 0x0A5CAA..0x0A5CB0 */
    if (rd16(m, r->a[2] - 0x14u) == 0x2u) goto L_0A5CCC;                 /* 0x0A5CB2..0x0A5CB8 */
    if (rd16(m, r->a[2] - 0x16u) == 0x1u) goto L_0A5CCC;                 /* 0x0A5CBA..0x0A5CC0 */
    if (rd16(m, r->a[2] - 0x16u) == 0x2u) goto L_0A5CCC;                 /* 0x0A5CC2..0x0A5CC8 */
    goto L_0A5CF2;                                                       /* 0x0A5CCA */
L_0A5CCC:
    r->d[7] = 0x3Bu;                                                     /* 0x0A5CCC */
L_0A5CCE:
    push_long(m, r, 0x0A5CD2u);                                          /* 0x0A5CCE */
    if (Gl_0A65B2(m, r) < 0) return -1;
    push_long(m, r, 0x0A5CD6u);                                          /* 0x0A5CD2 */
    if (Gl_0A65E4(m, r) < 0) return -1;
    push_long(m, r, 0x0A5CDAu);                                          /* 0x0A5CD6 */
    if (draw_labels(m, r) < 0) return -1;
    wr32(m, r->a[2] - 0xCu, rd32(m, r->a[2] - 0xCu) + 0xFFFFE000u);      /* 0x0A5CDA */
    push_long(m, r, 0x0A5CE6u);                                          /* 0x0A5CE2 */
    return Gl_0A68C0(m, r);
L_0A5CE6:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] - 0x64u));               /* 0x0A5CE6 */
    if ((int16_t)r->d[0] < 0) goto L_0A60BC;                             /* 0x0A5CEA */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);                           /* 0x0A5CEE */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_0A5CCE;

    /* Fade to the second scene. */
L_0A5CF2:
    wr16(m, r->a[5] - 0x7F1Cu, 0xB005u);                                 /* 0x0A5CF2 */
    r->d[7] = 0xFu;                                                      /* 0x0A5CF8 */
L_0A5CFA:
    push_long(m, r, 0x0A5CFEu);                                          /* 0x0A5CFA */
    if (Gl_0A65B2(m, r) < 0) return -1;
    push_long(m, r, 0x0A5D02u);                                          /* 0x0A5CFE */
    if (Gl_0A65E4(m, r) < 0) return -1;
    push_long(m, r, 0x0A5D06u);                                          /* 0x0A5D02 */
    if (draw_labels(m, r) < 0) return -1;
    wr32(m, r->a[2] - 0xCu, rd32(m, r->a[2] - 0xCu) + 0xFFFFE000u);      /* 0x0A5D06 */
    push_long(m, r, 0x0A5D12u);                                          /* 0x0A5D0E */
    if (Gl_0A67EE(m, r) < 0) return -1;
    push_long(m, r, 0x0A5D16u);                                          /* 0x0A5D12 */
    return Gl_0A68C0(m, r);
L_0A5D16:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] - 0x64u));               /* 0x0A5D16 */
    if ((int16_t)r->d[0] < 0) goto L_0A60BC;                             /* 0x0A5D1A */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);                           /* 0x0A5D1E */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_0A5CFA;
    wr8(m, 0x4000CEu, 0x0u);                                             /* 0x0A5D22 */
    wr8(m, 0x4000D3u, 0x80u);                                            /* 0x0A5D2A */
    wr8(m, 0x4000D2u, 0x0u);                                             /* 0x0A5D32 */
    wr8(m, 0x4000CFu, 0x80u);                                            /* 0x0A5D3A */
    r->d[7] = 0x1Fu;                                                     /* 0x0A5D42 */
L_0A5D44:
    push_long(m, r, 0x0A5D48u);                                          /* 0x0A5D44 */
    return Gl_0A68C0(m, r);
L_0A5D48:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] - 0x64u));               /* 0x0A5D48 */
    if ((int16_t)r->d[0] < 0) goto L_0A60BC;                             /* 0x0A5D4C */
    wr8(m, 0x4000CEu, rd8(m, 0x4000CEu) + 0x4u);                         /* 0x0A5D50 */
    r->d[0] = set_word(r->d[0], 0x80u);                                  /* 0x0A5D56 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)(rd8(m, 0x4000CEu));    /* 0x0A5D5A */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] >> 0x1u); /* 0x0A5D60 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] - r->d[1]);    /* 0x0A5D62 */
    wr8(m, 0x4000D3u, r->d[0]);                                          /* 0x0A5D64 */
    push_long(m, r, 0x0A5D6Eu);                                          /* 0x0A5D6A */
    if (Gl_0A656E(m, r) < 0) return -1;
    r->d[0] = r->d[0] + 0x200000u;                                       /* 0x0A5D6E */
    r->d[1] = r->d[1] + 0x200000u;                                       /* 0x0A5D74 */
    wr32(m, 0x4000B4u, r->d[0]);                                         /* 0x0A5D7A */
    wr32(m, 0x4000B0u, r->d[1]);                                         /* 0x0A5D80 */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);                           /* 0x0A5D86 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_0A5D44;
    push_long(m, r, 0x0A5D8Eu);                                          /* 0x0A5D8A */
    if (Gl_0A6808(m, r) < 0) return -1;
    push_long(m, r, r->a[2]);                                            /* 0x0A5D8E */
    r->a[2] = 0xA6CA2u;                                                  /* 0x0A5D92 */
    r->a[3] = 0x616000u;                                                 /* 0x0A5D98 */
    push_long(m, r, 0x0A5DA4u);                                          /* 0x0A5D9E */
    if (Gl_013090(m, r) < 0) return -1;
    r->a[2] = rd32(m, r->a[7]);                                          /* 0x0A5DA4 */
    r->a[7] += 4u;
    r->d[7] = 0x3Fu;                                                     /* 0x0A5DA8 */
L_0A5DAA:
    push_long(m, r, 0x0A5DAEu);                                          /* 0x0A5DAA */
    return Gl_0A68C0(m, r);
L_0A5DAE:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] - 0x64u));               /* 0x0A5DAE */
    if ((int16_t)r->d[0] < 0) goto L_0A60BC;                             /* 0x0A5DB2 */
    push_long(m, r, 0x0A5DBAu);                                          /* 0x0A5DB6 */
    if (Gl_0A681C(m, r) < 0) return -1;
    push_long(m, r, 0x0A5DBEu);                                          /* 0x0A5DBA */
    if (Gl_0A66A0(m, r) < 0) return -1;
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);                           /* 0x0A5DBE */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_0A5DAA;
    push_long(m, r, 0x0A5DC6u);                                          /* 0x0A5DC2 */
    return Gl_0A68C0(m, r);
L_0A5DC6:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] - 0x64u));               /* 0x0A5DC6 */
    if ((int16_t)r->d[0] < 0) goto L_0A60BC;                             /* 0x0A5DCA */
    wr32(m, r->a[2] - 0xCu, 0x0u);                                       /* 0x0A5DCE */
    wr32(m, r->a[2] - 0x1Au, 0x0u);                                      /* 0x0A5DD6 */
    wr32(m, r->a[2] - 0x1Eu, 0x0u);                                      /* 0x0A5DDE */
    r->a[0] = 0xA6CBEu;                                                  /* 0x0A5DE6 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] - 0x12u));               /* 0x0A5DEC */
    r->d[7] = set_word(r->d[7], rd16(m, r->a[0] + 2 * (int16_t)r->d[0])); /* 0x0A5DF0 */

    /* Hold each marker for its table duration. */
L_0A5DF4:
    push_long(m, r, 0x0A5DF8u);                                          /* 0x0A5DF4 */
    if (Gl_0A6642(m, r) < 0) return -1;
    push_long(m, r, 0x0A5DFCu);                                          /* 0x0A5DF8 */
    if (Gl_0A66A0(m, r) < 0) return -1;
    push_long(m, r, 0x0A5E00u);                                          /* 0x0A5DFC */
    return Gl_0A68C0(m, r);
L_0A5E00:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] - 0x64u));               /* 0x0A5E00 */
    if ((int16_t)r->d[0] < 0) goto L_0A60BC;                             /* 0x0A5E04 */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);                           /* 0x0A5E08 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_0A5DF4;
    push_long(m, r, 0x0A5E10u);                                          /* 0x0A5E0C */
    if (advance_step(m, r) < 0) return -1;
    if (rd16(m, r->a[2] - 0x12u) == 0xFFFFu) goto L_0A5F96;              /* 0x0A5E10..0x0A5E16 */
L_0A5E1A:
    r->a[0] = 0xA6CBEu;                                                  /* 0x0A5E1A */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] - 0x12u));               /* 0x0A5E20 */
    r->d[7] = set_word(r->d[7], rd16(m, r->a[0] + 2 * (int16_t)r->d[0])); /* 0x0A5E24 */
L_0A5E28:
    push_long(m, r, 0x0A5E2Cu);                                          /* 0x0A5E28 */
    if (Gl_0A6642(m, r) < 0) return -1;
    push_long(m, r, 0x0A5E30u);                                          /* 0x0A5E2C */
    if (Gl_0A61E8(m, r) < 0) return -1;
    push_long(m, r, 0x0A5E34u);                                          /* 0x0A5E30 */
    if (Gl_0A670A(m, r) < 0) return -1;
    push_long(m, r, 0x0A5E38u);                                          /* 0x0A5E34 */
    if (Gl_0A66A0(m, r) < 0) return -1;
    if (rd16(m, r->a[2] - 0x10u) >= 0xB4u) goto L_0A5E48;                /* 0x0A5E38..0x0A5E3E */
    wr32(m, r->a[2] - 0x10u, rd32(m, r->a[2] - 0x10u) + 0x12820u);       /* 0x0A5E40 */
L_0A5E48:
    push_long(m, r, 0x0A5E4Cu);                                          /* 0x0A5E48 */
    return Gl_0A68C0(m, r);
L_0A5E4C:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] - 0x64u));               /* 0x0A5E4C */
    if ((int16_t)r->d[0] < 0) goto L_0A60BC;                             /* 0x0A5E50 */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);                           /* 0x0A5E54 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_0A5E28;
    push_long(m, r, 0x0A5E5Cu);                                          /* 0x0A5E58 */
    if (advance_step(m, r) < 0) return -1;
    if (rd16(m, r->a[2] - 0x12u) == 0xFFFFu) goto L_0A5F96;              /* 0x0A5E5C..0x0A5E62 */
    goto L_0A5E1A;                                                       /* 0x0A5E66 */

    /* Early completion before switching backgrounds. */
L_0A5E68:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] - 0x4u));                /* 0x0A5E68 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                       /* 0x0A5E6C */
    r->d[0] = (uint32_t)r->d[0] << 0x8u;                                 /* 0x0A5E6E */
    wr32(m, r->a[2] - 0x32u, rd32(m, r->a[2] - 0x32u) + r->d[0]);        /* 0x0A5E70 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] - 0x8u));                /* 0x0A5E74 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                       /* 0x0A5E78 */
    r->d[0] = (uint32_t)r->d[0] << 0x8u;                                 /* 0x0A5E7A */
    wr32(m, r->a[2] - 0x36u, rd32(m, r->a[2] - 0x36u) + r->d[0]);        /* 0x0A5E7C */
    push_long(m, r, 0x0A5E84u);                                          /* 0x0A5E80 */
    if (Gl_0A6310(m, r) < 0) return -1;
    push_long(m, r, 0x0A5E88u);                                          /* 0x0A5E84 */
    if (Gl_0A65B2(m, r) < 0) return -1;
    push_long(m, r, 0x0A5E8Cu);                                          /* 0x0A5E88 */
    if (Gl_0A65E4(m, r) < 0) return -1;
    push_long(m, r, 0x0A5E90u);                                          /* 0x0A5E8C */
    if (draw_labels(m, r) < 0) return -1;
    wr32(m, r->a[2] - 0xCu, rd32(m, r->a[2] - 0xCu) + 0xFFFFE000u);      /* 0x0A5E90 */
    push_long(m, r, 0x0A5E9Cu);                                          /* 0x0A5E98 */
    if (Gl_0A6866(m, r) < 0) return -1;
    push_long(m, r, 0x0A5EA0u);                                          /* 0x0A5E9C */
    return Gl_0A68C0(m, r);
L_0A5EA0:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] - 0x64u));               /* 0x0A5EA0 */
    if ((int16_t)r->d[0] < 0) goto L_0A60BC;                             /* 0x0A5EA4 */
L_0A5EA8:
    r->d[7] = 0x17u;                                                     /* 0x0A5EA8 */
L_0A5EAA:
    push_long(m, r, 0x0A5EAEu);                                          /* 0x0A5EAA */
    if (Gl_0A65B2(m, r) < 0) return -1;
    push_long(m, r, 0x0A5EB2u);                                          /* 0x0A5EAE */
    if (Gl_0A65E4(m, r) < 0) return -1;
    push_long(m, r, 0x0A5EB6u);                                          /* 0x0A5EB2 */
    if (draw_labels(m, r) < 0) return -1;
    push_long(m, r, 0x0A5EBAu);                                          /* 0x0A5EB6 */
    if (Gl_0A6400(m, r) < 0) return -1;
    push_long(m, r, 0x0A5EBEu);                                          /* 0x0A5EBA */
    if (Gl_0A6866(m, r) < 0) return -1;
    wr32(m, r->a[2] - 0xCu, rd32(m, r->a[2] - 0xCu) + 0xFFFFE000u);      /* 0x0A5EBE */
    push_long(m, r, 0x0A5ECAu);                                          /* 0x0A5EC6 */
    return Gl_0A68C0(m, r);
L_0A5ECA:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] - 0x64u));               /* 0x0A5ECA */
    if ((int16_t)r->d[0] < 0) goto L_0A60BC;                             /* 0x0A5ECE */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);                           /* 0x0A5ED2 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_0A5EAA;
    wr32(m, r->a[2] - 0x26u, rd32(m, r->a[2] - 0x26u) + 0xFFFFF3FEu);    /* 0x0A5ED6 */
    wr16(m, r->a[2] - 0x28u, rd16(m, r->a[2] - 0x28u) + 0x1u);           /* 0x0A5EDE */
    if (rd16(m, r->a[2] - 0x28u) < 0x4u) goto L_0A5EA8;                  /* 0x0A5EE2..0x0A5EE8 */
    push_long(m, r, 0x0A5EEEu);                                          /* 0x0A5EEA */
    if (Gl_0A6288(m, r) < 0) return -1;
    r->d[7] = 0x3Bu;                                                     /* 0x0A5EEE */
L_0A5EF0:
    push_long(m, r, 0x0A5EF4u);                                          /* 0x0A5EF0 */
    if (Gl_0A65B2(m, r) < 0) return -1;
    push_long(m, r, 0x0A5EF8u);                                          /* 0x0A5EF4 */
    if (Gl_0A65E4(m, r) < 0) return -1;
    push_long(m, r, 0x0A5EFCu);                                          /* 0x0A5EF8 */
    if (draw_labels(m, r) < 0) return -1;
    push_long(m, r, 0x0A5F00u);                                          /* 0x0A5EFC */
    if (Gl_0A6400(m, r) < 0) return -1;
    wr32(m, r->a[2] - 0xCu, rd32(m, r->a[2] - 0xCu) + 0xFFFFE000u);      /* 0x0A5F00 */
    push_long(m, r, 0x0A5F0Cu);                                          /* 0x0A5F08 */
    return Gl_0A68C0(m, r);
L_0A5F0C:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] - 0x64u));               /* 0x0A5F0C */
    if ((int16_t)r->d[0] < 0) goto L_0A60BC;                             /* 0x0A5F10 */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);                           /* 0x0A5F14 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_0A5EF0;
    push_long(m, r, 0x0A5F1Cu);                                          /* 0x0A5F18 */
    if (Gl_0A6266(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0x6Bu);                                  /* 0x0A5F1C */
    push_long(m, r, 0x0A5F26u);                                          /* 0x0A5F20 */
    s005A5A(m, r);
    push_word(m, r, 0x0u);                                               /* 0x0A5F26 */
    push_word(m, r, r->d[0]);                                            /* 0x0A5F2A */
    push_word(m, r, 0x2Du);                                              /* 0x0A5F2C */
    push_word(m, r, 0x6Bu);                                              /* 0x0A5F30 */
    push_long(m, r, 0x0A5F3Au);                                          /* 0x0A5F34 */
    if (s0B594C(m, r) < 0) return -1;
    r->a[7] = r->a[7] + 0x8u;                                            /* 0x0A5F3A */
    r->d[7] = 0x1Fu;                                                     /* 0x0A5F3C */
L_0A5F3E:
    push_long(m, r, 0x0A5F42u);                                          /* 0x0A5F3E */
    if (Gl_0A62B0(m, r) < 0) return -1;
    push_long(m, r, 0x0A5F46u);                                          /* 0x0A5F42 */
    if (Gl_0A65B2(m, r) < 0) return -1;
    push_long(m, r, 0x0A5F4Au);                                          /* 0x0A5F46 */
    if (Gl_0A65E4(m, r) < 0) return -1;
    push_long(m, r, 0x0A5F4Eu);                                          /* 0x0A5F4A */
    if (draw_labels(m, r) < 0) return -1;
    push_long(m, r, 0x0A5F52u);                                          /* 0x0A5F4E */
    if (Gl_0A6400(m, r) < 0) return -1;
    wr32(m, r->a[2] - 0xCu, rd32(m, r->a[2] - 0xCu) + 0xFFFFE000u);      /* 0x0A5F52 */
    push_word(m, r, 0x1u);                                               /* 0x0A5F5A */
    push_long(m, r, 0x0A5F64u);                                          /* 0x0A5F5E */
    return Gl_0014F2(m, r);
L_0A5F64:
    r->a[7] = r->a[7] + 0x2u;                                            /* 0x0A5F64 */
    push_long(m, r, 0x0A5F6Au);                                          /* 0x0A5F66 */
    if (Gl_0A62E0(m, r) < 0) return -1;
    push_long(m, r, 0x0A5F6Eu);                                          /* 0x0A5F6A */
    if (Gl_0A65B2(m, r) < 0) return -1;
    push_long(m, r, 0x0A5F72u);                                          /* 0x0A5F6E */
    if (Gl_0A65E4(m, r) < 0) return -1;
    push_long(m, r, 0x0A5F76u);                                          /* 0x0A5F72 */
    if (draw_labels(m, r) < 0) return -1;
    push_long(m, r, 0x0A5F7Au);                                          /* 0x0A5F76 */
    if (Gl_0A6400(m, r) < 0) return -1;
    wr32(m, r->a[2] - 0xCu, rd32(m, r->a[2] - 0xCu) + 0xFFFFE000u);      /* 0x0A5F7A */
    push_word(m, r, 0x1u);                                               /* 0x0A5F82 */
    push_long(m, r, 0x0A5F8Cu);                                          /* 0x0A5F86 */
    return Gl_0014F2(m, r);
L_0A5F8C:
    r->a[7] = r->a[7] + 0x2u;                                            /* 0x0A5F8C */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);                           /* 0x0A5F8E */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_0A5F3E;
    goto L_0A60BC;                                                       /* 0x0A5F92 */

    /* Second background and overlay sequence. */
L_0A5F96:
    push_long(m, r, 0x0A5F9Au);                                          /* 0x0A5F96 */
    if (Gl_0A6310(m, r) < 0) return -1;
    push_long(m, r, 0x0A5F9Eu);                                          /* 0x0A5F9A */
    if (Gl_0A6642(m, r) < 0) return -1;
    push_long(m, r, 0x0A5FA2u);                                          /* 0x0A5F9E */
    if (Gl_0A61E8(m, r) < 0) return -1;
    push_long(m, r, 0x0A5FA6u);                                          /* 0x0A5FA2 */
    if (Gl_0A670A(m, r) < 0) return -1;
    push_long(m, r, 0x0A5FAAu);                                          /* 0x0A5FA6 */
    if (Gl_0A66A0(m, r) < 0) return -1;
    wr32(m, r->a[2] - 0xCu, rd32(m, r->a[2] - 0xCu) + 0xFFFFE000u);      /* 0x0A5FAA */
    push_long(m, r, 0x0A5FB6u);                                          /* 0x0A5FB2 */
    if (Gl_0A6866(m, r) < 0) return -1;
    push_long(m, r, 0x0A5FBAu);                                          /* 0x0A5FB6 */
    return Gl_0A68C0(m, r);
L_0A5FBA:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] - 0x64u));               /* 0x0A5FBA */
    if ((int16_t)r->d[0] < 0) goto L_0A60BC;                             /* 0x0A5FBE */
L_0A5FC2:
    r->d[7] = 0x17u;                                                     /* 0x0A5FC2 */
L_0A5FC4:
    push_long(m, r, 0x0A5FC8u);                                          /* 0x0A5FC4 */
    if (Gl_0A6642(m, r) < 0) return -1;
    push_long(m, r, 0x0A5FCCu);                                          /* 0x0A5FC8 */
    if (Gl_0A61E8(m, r) < 0) return -1;
    push_long(m, r, 0x0A5FD0u);                                          /* 0x0A5FCC */
    if (Gl_0A670A(m, r) < 0) return -1;
    push_long(m, r, 0x0A5FD4u);                                          /* 0x0A5FD0 */
    if (Gl_0A66A0(m, r) < 0) return -1;
    push_long(m, r, 0x0A5FD8u);                                          /* 0x0A5FD4 */
    if (Gl_0A6400(m, r) < 0) return -1;
    push_long(m, r, 0x0A5FDCu);                                          /* 0x0A5FD8 */
    if (Gl_0A6866(m, r) < 0) return -1;
    wr32(m, r->a[2] - 0xCu, rd32(m, r->a[2] - 0xCu) + 0xFFFFE000u);      /* 0x0A5FDC */
    push_long(m, r, 0x0A5FE8u);                                          /* 0x0A5FE4 */
    return Gl_0A68C0(m, r);
L_0A5FE8:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] - 0x64u));               /* 0x0A5FE8 */
    if ((int16_t)r->d[0] < 0) goto L_0A60BC;                             /* 0x0A5FEC */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);                           /* 0x0A5FF0 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_0A5FC4;
    wr32(m, r->a[2] - 0x26u, rd32(m, r->a[2] - 0x26u) + 0xFFFFF3FEu);    /* 0x0A5FF4 */
    wr16(m, r->a[2] - 0x28u, rd16(m, r->a[2] - 0x28u) + 0x1u);           /* 0x0A5FFC */
    if (rd16(m, r->a[2] - 0x28u) < 0x4u) goto L_0A5FC2;                  /* 0x0A6000..0x0A6006 */
    push_long(m, r, 0x0A600Cu);                                          /* 0x0A6008 */
    if (Gl_0A6288(m, r) < 0) return -1;
    r->d[7] = 0x3Bu;                                                     /* 0x0A600C */
L_0A600E:
    push_long(m, r, 0x0A6012u);                                          /* 0x0A600E */
    if (Gl_0A6642(m, r) < 0) return -1;
    push_long(m, r, 0x0A6016u);                                          /* 0x0A6012 */
    if (Gl_0A61E8(m, r) < 0) return -1;
    push_long(m, r, 0x0A601Au);                                          /* 0x0A6016 */
    if (Gl_0A670A(m, r) < 0) return -1;
    push_long(m, r, 0x0A601Eu);                                          /* 0x0A601A */
    if (Gl_0A66A0(m, r) < 0) return -1;
    push_long(m, r, 0x0A6022u);                                          /* 0x0A601E */
    if (Gl_0A6400(m, r) < 0) return -1;
    wr32(m, r->a[2] - 0xCu, rd32(m, r->a[2] - 0xCu) + 0xFFFFE000u);      /* 0x0A6022 */
    push_long(m, r, 0x0A602Eu);                                          /* 0x0A602A */
    return Gl_0A68C0(m, r);
L_0A602E:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] - 0x64u));               /* 0x0A602E */
    if ((int16_t)r->d[0] < 0) goto L_0A60BC;                             /* 0x0A6032 */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);                           /* 0x0A6036 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_0A600E;
    push_long(m, r, 0x0A603Eu);                                          /* 0x0A603A */
    if (Gl_0A6266(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0x6Bu);                                  /* 0x0A603E */
    push_long(m, r, 0x0A6048u);                                          /* 0x0A6042 */
    s005A5A(m, r);
    push_word(m, r, 0x0u);                                               /* 0x0A6048 */
    push_word(m, r, r->d[0]);                                            /* 0x0A604C */
    push_word(m, r, 0x2Du);                                              /* 0x0A604E */
    push_word(m, r, 0x6Bu);                                              /* 0x0A6052 */
    push_long(m, r, 0x0A605Cu);                                          /* 0x0A6056 */
    if (s0B594C(m, r) < 0) return -1;
    r->a[7] = r->a[7] + 0x8u;                                            /* 0x0A605C */
    r->d[7] = 0x1Fu;                                                     /* 0x0A605E */
L_0A6060:
    push_long(m, r, 0x0A6064u);                                          /* 0x0A6060 */
    if (Gl_0A62B0(m, r) < 0) return -1;
    push_long(m, r, 0x0A6068u);                                          /* 0x0A6064 */
    if (Gl_0A6642(m, r) < 0) return -1;
    push_long(m, r, 0x0A606Cu);                                          /* 0x0A6068 */
    if (Gl_0A61E8(m, r) < 0) return -1;
    push_long(m, r, 0x0A6070u);                                          /* 0x0A606C */
    if (Gl_0A670A(m, r) < 0) return -1;
    push_long(m, r, 0x0A6074u);                                          /* 0x0A6070 */
    if (Gl_0A66A0(m, r) < 0) return -1;
    push_long(m, r, 0x0A6078u);                                          /* 0x0A6074 */
    if (Gl_0A6400(m, r) < 0) return -1;
    wr32(m, r->a[2] - 0xCu, rd32(m, r->a[2] - 0xCu) + 0xFFFFE000u);      /* 0x0A6078 */
    push_word(m, r, 0x1u);                                               /* 0x0A6080 */
    push_long(m, r, 0x0A608Au);                                          /* 0x0A6084 */
    return Gl_0014F2(m, r);
L_0A608A:
    r->a[7] = r->a[7] + 0x2u;                                            /* 0x0A608A */
    push_long(m, r, 0x0A6090u);                                          /* 0x0A608C */
    if (Gl_0A62E0(m, r) < 0) return -1;
    push_long(m, r, 0x0A6094u);                                          /* 0x0A6090 */
    if (Gl_0A6642(m, r) < 0) return -1;
    push_long(m, r, 0x0A6098u);                                          /* 0x0A6094 */
    if (Gl_0A61E8(m, r) < 0) return -1;
    push_long(m, r, 0x0A609Cu);                                          /* 0x0A6098 */
    if (Gl_0A670A(m, r) < 0) return -1;
    push_long(m, r, 0x0A60A0u);                                          /* 0x0A609C */
    if (Gl_0A66A0(m, r) < 0) return -1;
    push_long(m, r, 0x0A60A4u);                                          /* 0x0A60A0 */
    if (Gl_0A6400(m, r) < 0) return -1;
    wr32(m, r->a[2] - 0xCu, rd32(m, r->a[2] - 0xCu) + 0xFFFFE000u);      /* 0x0A60A4 */
    push_word(m, r, 0x1u);                                               /* 0x0A60AC */
    push_long(m, r, 0x0A60B6u);                                          /* 0x0A60B0 */
    return Gl_0014F2(m, r);
L_0A60B6:
    r->a[7] = r->a[7] + 0x2u;                                            /* 0x0A60B6 */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);                           /* 0x0A60B8 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_0A6060;

    /* Unlink the frame, yield once, then stop the sound and exit. */
L_0A60BC:
    r->a[7] = r->a[2];                                                   /* 0x0A60BC */
    r->a[2] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    push_word(m, r, 0x1u);                                               /* 0x0A60BE */
    push_long(m, r, 0x0A60C8u);                                          /* 0x0A60C2 */
    return Gl_0014F2(m, r);
L_0A60C8:
    r->a[7] = r->a[7] + 0x2u;                                            /* 0x0A60C8 */
    push_word(m, r, 0x6Bu);                                              /* 0x0A60CA */
    push_long(m, r, 0x0A60D4u);                                          /* 0x0A60CE */
    if (Gl_0B57D2(m, r) < 0) return -1;
    r->a[7] = r->a[7] + 0x2u;                                            /* 0x0A60D4 */
    wr16(m, r->a[5] - 0x5CF4u, 0xFFFFu);                                 /* 0x0A60D6 */
    push_long(m, r, 0x0A60E2u);                                          /* 0x0A60DC */
    return finish_task(m, r);
}

int Gl_0A5ABC(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc >= 0x0A5C04u && r->pc < 0x0A60E2u)
        return ending_frame(m, r);
    uint32_t a5 = r->a[5];
    uint16_t p1 = rd16(m, 0x00402302u);                    /* 0x0A5ABC */
    uint16_t p2 = rd16(m, 0x00402304u);                    /* 0x0A5AC8 */
    uint16_t sum;
    uint32_t a2, a3, a0;
    uint16_t d0w, d3w, d7w;

    if (p1 >= 8u || p2 >= 8u) {                            /* 0x0A5AC4, 0x0A5AD0 -> 0x0A694C */
        r->d[0] = set_word(r->d[0], 0x0404u);              /* 0x0A694C */
        r->d[1] = 0x0000000Eu;                             /* 0x0A6950 */
        r->a[0] = 0x000A6C2Au;                             /* 0x0A6952 */
        push_long(m, r, 0x000A695Eu);                      /* 0x0A6958 jsr $2c50.l */
        if (Gl_002C50(m, r) < 0)
            return -1;
        push_word(m, r, 1u);                               /* 0x0A695E */
        push_long(m, r, 0x000A6968u);                      /* 0x0A6962 jsr $14f2.l */
        if (Gl_0014F2(m, r) < 0)
            return -1;
        if (r->pc != 0x000A6968u)                          /* yielded to scheduler */
            return 0;
        /* 0x0A6968.. (no capture resumes past the first yield yet, not counted) */
        return -1;
    }

    sum = (uint16_t)(p1 + p2);                             /* 0x0A5AD4..0x0A5ADA */
    r->d[0] = set_word(r->d[0], sum);
    if (sum == 0u) {                                       /* 0x0A5AE0 beq.w $a60d6 */
        wr16(m, a5 - 0x5CF4u, 0xFFFFu);                    /* 0x0A60D6 */
        push_long(m, r, 0x000A60E2u);                      /* 0x0A60DC jsr $16d0.l */
        return finish_task(m, r);
    }

    push_word(m, r, 0x006Bu);                              /* 0x0A5AE4 */
    push_long(m, r, 0x000A5AF0u);                          /* 0x0A5AE8 jsr $b563e.l */
    if (sub_0B563E(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                         /* 0x0A5AEE */

    push_word(m, r, 4u);                                   /* 0x0A5AF0 */
    push_long(m, r, 0x000A5AFAu);                          /* 0x0A5AF4 jsr $16a0.l */
    if (spawn_task(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                         /* 0x0A5AFA */

    push_long(m, r, r->a[2]);                              /* 0x0A5AFC link.w a2, #$ff98 */
    a2 = r->a[7];
    r->a[2] = a2;
    r->a[7] -= 0x68u;

    wr32(m, a2 - 0x04u, 0u);                               /* 0x0A5B00..0x0A5B5A */
    wr32(m, a2 - 0x08u, 0u);
    wr32(m, a2 - 0x0Cu, 0u);
    wr32(m, a2 - 0x10u, 0u);
    wr16(m, a2 - 0x12u, 0u);
    wr16(m, a2 - 0x14u, 0u);
    wr16(m, a2 - 0x16u, 0u);
    wr16(m, a2 - 0x18u, 0u);
    wr16(m, a2 - 0x1Au, 0u);
    wr16(m, a2 - 0x1Cu, 0u);
    wr16(m, a2 - 0x1Eu, 0u);
    wr32(m, a2 - 0x22u, 0u);
    wr32(m, a2 - 0x26u, 0u);
    wr16(m, a2 - 0x28u, 0u);
    wr16(m, a2 - 0x2Au, 0u);
    wr16(m, a2 - 0x2Cu, 0u);
    wr16(m, a2 - 0x2Eu, 0u);
    wr32(m, a2 - 0x32u, 0u);
    wr32(m, a2 - 0x36u, 0u);
    wr32(m, a2 - 0x58u, 0u);
    wr32(m, a2 - 0x5Cu, 0u);
    wr32(m, a2 - 0x60u, 0u);
    wr16(m, a2 - 0x64u, 0u);
    wr16(m, a2 - 0x66u, 0x003Fu);                          /* 0x0A5B5E */

    wr16(m, a2 - 0x14u, rd16(m, 0x00402302u));             /* 0x0A5B64 */
    wr16(m, a2 - 0x16u, rd16(m, 0x00402304u));             /* 0x0A5B6C */

    a3 = 0x00413008u;                                      /* 0x0A5B74 */
    a0 = 0x000A6E16u;                                      /* 0x0A5B7A */
    d0w = 0u;                                              /* 0x0A5B80 */
    r->d[2] = 9u;                                          /* 0x0A5B82 */
    d3w = 0u;                                              /* 0x0A5B84 */
    d7w = 0x00B3u;                                         /* 0x0A5B86 */

    for (;;) {
        int32_t d1s;

        d1s = (int16_t)rd16(m, a0) * 256;          /* 0x0A5B8A..0x0A5B90 */
        a0 += 2u;
        wr32(m, a3 + (int32_t)(int16_t)d0w, (uint32_t)d1s); /* 0x0A5B92 */
        d1s = (int32_t)((uint32_t)d1s - 0xFFFFDA00u) >> 9; /* 0x0A5B96..0x0A5B9C */
        d3w = (uint16_t)(d3w + 1u);                        /* 0x0A5B9E */
        if (((rd8(m, a5 - 0x7F0Au) >> (d3w & 7u)) & 1u) != 0u) /* 0x0A5BA0..0x0A5BAA */
            d1s += 1;
        else
            d1s -= 1;
        wr32(m, a3 + (int32_t)(int16_t)d0w + 0x18, (uint32_t)d1s); /* 0x0A5BAC */

        d1s = (int16_t)rd16(m, a0) * 256;          /* 0x0A5BB0..0x0A5BB6 */
        a0 += 2u;
        wr32(m, a3 + (int32_t)(int16_t)d0w + 4, (uint32_t)d1s); /* 0x0A5BB8 */
        d1s = (int32_t)((uint32_t)d1s - 0xFFFFD400u) >> 9; /* 0x0A5BBC..0x0A5BC2 */
        d3w = (uint16_t)(d3w + 1u);                        /* 0x0A5BC4 */
        if (((rd8(m, a5 - 0x7F0Au) >> (d3w & 7u)) & 1u) != 0u) /* 0x0A5BC6..0x0A5BD0 */
            d1s += 1;
        else
            d1s -= 1;
        wr32(m, a3 + (int32_t)(int16_t)d0w + 0x1C, (uint32_t)d1s); /* 0x0A5BD2 */
        r->d[1] = (uint32_t)d1s;

        wr16(m, a3 + (int32_t)(int16_t)d0w + 0x10, 0u);    /* 0x0A5BD6 */
        wr16(m, a3 + (int32_t)(int16_t)d0w + 0x12, rd16(m, a0)); /* 0x0A5BDC */
        a0 += 2u;
        wr32(m, a3 + (int32_t)(int16_t)d0w + 0x14, rd32(m, a0)); /* 0x0A5BE0 */
        a0 += 4u;
        wr32(m, a3 + (int32_t)(int16_t)d0w + 8, 0u);       /* 0x0A5BE4 */
        wr32(m, a3 + (int32_t)(int16_t)d0w + 0x0C, 0u);    /* 0x0A5BEC */

        d0w = (uint16_t)(d0w + 0x20u);                     /* 0x0A5BF4 */
        if (d7w-- == 0u) {                                 /* 0x0A5BF8 dbra d7 */
            d7w = 0xFFFFu;
            break;
        }
    }

    r->a[3] = a3;
    r->a[0] = a0;
    r->d[0] = d0w;
    r->d[3] = d3w;
    r->d[7] = set_word(r->d[7], d7w);

    push_long(m, r, a2);                                   /* 0x0A5BFC movem.l a2, -(a7) */
    push_long(m, r, 0x000A5C04u);                          /* 0x0A5C00 jsr $276a.w */
    if (sub_00276A(m, r) < 0)
        return -1;
    if (r->pc != 0x000A5C04u)                              /* yielded to scheduler */
        return 0;

    return ending_frame(m, r);
}
