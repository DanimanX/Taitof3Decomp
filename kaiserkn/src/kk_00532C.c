/* ROM 0x00532C: task segment; "ANOTHER CHALLENGER APPEARS!" screen setup (0x00532C entry, 0x005358 and 0x0053C2 resumes). */
#include "kk_auto.h"

/* 0x0022B2: copy inline null-terminated string after jsr return address as words to -(A0). */
static void sKk_0022B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, r->a[7]);                                /* 0x0022B2 movea.l (a7),a1 */
    uint32_t a0 = r->a[0];
    uint32_t d6 = r->d[6];

    for (;;) {
        uint8_t b = rd8(m, a1);                                    /* 0x0022B4 move.b (a1)+,d6 */
        a1 += 1u;
        d6 = (d6 & 0xFFFFFF00u) | b;
        if (b == 0u) {                                             /* 0x0022B6 beq.b $22bc */
            break;
        }
        a0 -= 2u;                                                  /* 0x0022B8 move.w d6,-(a0) */
        wr16(m, a0, (uint16_t)(d6 & 0xFFFFu));
    }
    a1 = (a1 + 1u) & ~1u;                                          /* 0x0022BC..0x0022C6 align return address */
    wr32(m, r->a[7], a1);
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[6] = d6;
    r->a[7] += 4u;                                                 /* 0x0022C8 rts */
}

/* 0x096C5C: copy length-prefixed packet from A5+0x76A2 into DPRAM ring A1+D1.w. */
static void sKk_096C5C_5(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc,
                         uint32_t a1, uint16_t *d1_w)
{
    uint32_t a5 = r->a[5];
    uint32_t a2 = a5 + 0x76A2u;
    uint16_t cnt;

    push_long(m, r, ret_pc);
    cnt = (uint16_t)rd8(m, a2);
    a2 += 1u;
    wr8(m, a1 + (uint32_t)(int32_t)(int16_t)(*d1_w), (uint8_t)cnt);
    cnt = (uint16_t)(cnt - 1u);
    for (;;) {
        *d1_w = (uint16_t)((*d1_w + 1u) & 0x03FFu);
        if (cnt == 0u) {
            break;
        }
        cnt -= 1u;
        wr8(m, a1 + (uint32_t)(int32_t)(int16_t)(*d1_w), rd8(m, a2));
        a2 += 1u;
    }
    r->a[7] += 4u;
}

/* 0x096D0A (inline copy of kk_007C16.c helper): play/enqueue sound effect from A5+0x761C table. */
static void sKk_096D0A_5(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp;
    int16_t arg_id;
    uint32_t a1, a0, a2;
    uint16_t d1_w, disp;
    uint8_t kind;

    if ((rd8(m, a5 + 0x1398u) & 0x80u) == 0u) {
        if ((rd8(m, a5 + 0x3156u) & 0x40u) == 0u) {
            r->a[7] += 4u;
            return;
        }
    }
    if (rd8(m, a5 + 0x13C6u) != 0u) {
        r->a[7] += 4u;
        return;
    }

    sp = r->a[7];
    r->a[7] = sp - 24u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);
    wr32(m, r->a[7] + 20u, r->a[2]);

    if (rd8(m, a5 + 0x7620u) != 0u) {
        goto done;
    }
    arg_id = (int16_t)rd16(m, r->a[7] + 0x1Cu);
    if (arg_id < 0 || arg_id > (int16_t)rd16(m, 0x0010DCB8u)) {
        goto done;
    }

    a1 = 0x00C00000u;
    d1_w = (uint16_t)(rd16(m, a1 + 0x0480u) >> 1);
    a0 = rd32(m, a5 + 0x761Cu);
    a0 = rd32(m, a0 + (uint32_t)((int32_t)arg_id * 4));
    kind = rd8(m, a0);
    a0 += 1u;
    disp = rd16(m, 0x00096D6Cu + (uint32_t)kind * 2u);

    push_long(m, r, 0x00096D60u);
    switch ((uint32_t)(0x00096D6Cu + (int32_t)(int16_t)disp)) {
    case 0x00096D76u: {
        uint8_t b0 = rd8(m, a0);
        if ((b0 & 0x80u) == 0u) {
            wr8(m, a5 + 0x7622u + (uint32_t)b0, b0);
            a2 = a5 + 0x76A2u;
            wr16(m, a2, 0x0381u);
            wr8(m, a2 + 2u, b0);
            sKk_096C5C_5(m, r, 0x00096D92u, a1, &d1_w);
            a2 = a5 + 0x76A2u;
            wr16(m, a2, 0x0486u);
            wr8(m, a2 + 2u, b0);
            wr8(m, a2 + 3u, rd8(m, a0 + 1u));
            sKk_096C5C_5(m, r, 0x00096DA4u, a1, &d1_w);
        } else {
            uint8_t ch = (uint8_t)(b0 & 0x7Fu);
            wr8(m, a5 + 0x7622u + (uint32_t)ch, b0);
            a2 = a5 + 0x76A2u;
            wr16(m, a2, 0x0381u);
            wr8(m, a2 + 2u, b0);
            sKk_096C5C_5(m, r, 0x00096DC2u, a1, &d1_w);
            a2 = a5 + 0x76A2u;
            wr16(m, a2, 0x0486u);
            wr8(m, a2 + 2u, b0);
            wr8(m, a2 + 3u, rd8(m, a0 + 1u));
            sKk_096C5C_5(m, r, 0x00096DD4u, a1, &d1_w);
            a2 = a5 + 0x76A2u;
            wr16(m, a2, 0x0486u);
            wr8(m, a2 + 2u, ch);
            wr8(m, a2 + 3u, rd8(m, a0 + 1u));
            sKk_096C5C_5(m, r, 0x00096DE6u, a1, &d1_w);
        }
        break;
    }
    case 0x00096DE8u: {
        uint8_t b0 = rd8(m, a0);
        uint8_t ch = (uint8_t)(b0 & 0x7Fu);
        wr8(m, a5 + 0x7622u + (uint32_t)ch, b0);
        a2 = a5 + 0x76A2u;
        wr16(m, a2, 0x0381u);
        wr8(m, a2 + 2u, b0);
        sKk_096C5C_5(m, r, 0x00096E06u, a1, &d1_w);
        a2 = a5 + 0x76A2u;
        wr16(m, a2, 0x0486u);
        wr8(m, a2 + 2u, b0);
        wr8(m, a2 + 3u, rd8(m, a0 + 1u));
        sKk_096C5C_5(m, r, 0x00096E18u, a1, &d1_w);
        a2 = a5 + 0x76A2u;
        wr16(m, a2, 0x0488u);
        wr8(m, a2 + 2u, b0);
        wr8(m, a2 + 3u, rd8(m, a0 + 2u));
        sKk_096C5C_5(m, r, 0x00096E2Au, a1, &d1_w);
        break;
    }
    case 0x00096E2Cu: {
        uint16_t idx = (uint16_t)((((uint16_t)rd8(m, a0) - 1u) << 3) & 0xFFFFu);
        uint8_t lo = (uint8_t)((idx & 0xFFu) + rd8(m, a0 + 2u));
        int16_t sidx = (int16_t)((idx & 0xFF00u) | lo);
        uint32_t ptr_t = a5 + 0x7C0Eu + (uint32_t)(sidx * 2);
        uint32_t ptr_v = a5 + 0x7BFFu + (uint32_t)sidx;
        int16_t dur;

        push_long(m, r, ptr_t);
        push_long(m, r, ptr_v);
        if (rd16(m, ptr_t) != 0u) {
            uint8_t val = rd8(m, ptr_v);
            if (val != 0u) {
                a2 = a5 + 0x76A2u;
                wr16(m, a2, 0x058Fu);
                wr8(m, a2 + 2u, rd8(m, a0));
                wr8(m, a2 + 3u, rd8(m, a0 + 2u));
                wr8(m, a2 + 4u, val);
                sKk_096C5C_5(m, r, 0x00096E6Au, a1, &d1_w);
            }
        }
        a2 = a5 + 0x76A2u;
        wr16(m, a2, 0x068Du);
        wr8(m, a2 + 2u, rd8(m, a0));
        wr8(m, a2 + 3u, rd8(m, a0 + 2u));
        wr8(m, a2 + 4u, rd8(m, a0 + 3u));
        wr8(m, a2 + 5u, rd8(m, a0 + 4u));
        sKk_096C5C_5(m, r, 0x00096E84u, a1, &d1_w);

        a2 = a5 + 0x76A2u;
        wr16(m, a2, 0x068Eu);
        wr8(m, a2 + 2u, rd8(m, a0));
        wr8(m, a2 + 3u, rd8(m, a0 + 2u));
        wr8(m, a2 + 4u, rd8(m, a0 + 5u));
        wr8(m, a2 + 5u, rd8(m, a0 + 1u));
        sKk_096C5C_5(m, r, 0x00096E9Eu, a1, &d1_w);

        a2 = rd32(m, r->a[7]);
        r->a[7] += 4u;
        wr8(m, a2, rd8(m, a0 + 5u));
        a2 = rd32(m, r->a[7]);
        r->a[7] += 4u;
        dur = (int16_t)(int8_t)rd8(m, a0 + 6u);
        if (dur >= 0) {
            if (dur == 0) {
                dur = 1;
            }
            dur = (int16_t)(dur * 0x3C);
        }
        wr16(m, a2, (uint16_t)dur);
        break;
    }
    case 0x00096EBCu: {
        uint16_t cnt = (uint16_t)rd8(m, a0);
        a0 += 1u;
        for (;;) {
            if (cnt == 0u) {
                break;
            }
            cnt -= 1u;
            wr8(m, a1 + (uint32_t)(int32_t)(int16_t)d1_w, rd8(m, a0));
            a0 += 1u;
            d1_w = (uint16_t)((d1_w + 1u) & 0x03FFu);
        }
        break;
    }
    default:
        break;
    }
    r->a[7] += 4u;

    d1_w = (uint16_t)(d1_w + d1_w);
    wr16(m, a1 + 0x0480u, d1_w);

done:
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[7] = sp + 4u;
}

/* 0x000B56 (inline copy of kk_000B56.c yielding at 0x000A86): deactivate matching task slots. */
static int sKk_000B56_5(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t id = rd16(m, sp + 4u);
    uint32_t a6;

    r->a[7] = sp - 8u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[6]);

    for (a6 = 0x00408162u; a6 < 0x0040E162u; a6 += 0x200u) {
        if (rd16(m, a6) != 0u && rd16(m, a6 + 6u) == id)
            wr16(m, a6, 0u);
    }

    a6 = rd32(m, 0x0040E162u);
    if ((int16_t)rd16(m, a6 - 2u) >= 0) {
        r->d[0] = rd32(m, r->a[7] + 0u);
        r->a[6] = rd32(m, r->a[7] + 4u);
        r->a[7] = sp;
        wr16(m, r->a[7] + 4u, 1u);
        r->pc = 0x000A86u;                                         /* 0x000B94 bra.w $a86 */
        return 1;
    }

    r->d[0] = rd32(m, r->a[7] + 0u);
    r->a[6] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;
    return 0;
}

/* 0x000CD2/0x000C4C wrapper using sKk_000B56_5 so a task yield exits cleanly to 0x000A86. */
static int sKk_000C_task(const f3mem_t *m, f3regs_t *r, uint16_t id, uint32_t ret_b56, int back)
{
    int rc;

    push_word(m, r, id);                                           /* move.w $4(a7),-(a7) */
    push_long(m, r, ret_b56);                                      /* jsr $b56(pc) */
    rc = sKk_000B56_5(m, r);
    if (rc != 0) {
        return rc;
    }
    r->a[7] += 2u;                                                 /* addq.l #$2,a7 */
    return back ? Kk_000CDC(m, r) : Kk_000C56(m, r);
}

int Kk_00532C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t d0w;

    switch (r->pc) {
    case 0x00532Cu:
        goto L_00532C;
    case 0x005358u:
        goto L_005358;
    case 0x0053C2u:
        goto L_0053C2;
    default:
        return -1;
    }

L_00532C:
    wr8(m, a5 + 0x13CCu, 0xFFu);                                   /* 0x00532C st.b $13cc(a5) */
    wr8(m, a5 + 0x13CEu, 0xFFu);                                   /* 0x005330 st.b $13ce(a5) */
    wr8(m, a5 + 0x13CFu, 0x00u);                                   /* 0x005334 sf.b $13cf(a5) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x1383u;                   /* 0x005338 move.w #$1383,d0 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x00A0u;                   /* 0x00533C move.w #$a0,d2 */
    r->d[3] = 0x18u;                                               /* 0x005340 moveq #$18,d3 */
    r->d[4] = 0xFFu;                                               /* 0x005342 move.l #$ff,d4 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | 0x034Au;                   /* 0x005348 move.w #$34a,d5 */
    push_long(m, r, 0x00005350u);                                  /* 0x00534C jsr $3e3c.w */
    if (Kk_003E3C(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 1u);                                           /* 0x005350 move.w #$1,-(a7) */
    push_long(m, r, 0x00005358u);                                  /* 0x005354 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_005358:
    r->a[7] += 2u;                                                 /* 0x005358 addq.l #$2,a7 */
    push_long(m, r, 0x00005360u);                                  /* 0x00535A jsr $96f9e.l */
    if (Kk_096F9E(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x00005364u);                                  /* 0x005360 jsr $d0c.w */
    if (Kk_000D0C(m, r) < 0) {
        return -1;
    }
    {
        int rc;
        push_word(m, r, 0x0047u);                                  /* 0x005364 move.w #$47,-(a7) */
        push_long(m, r, 0x0000536Cu);                              /* 0x005368 jsr $cd2.w */
        rc = sKk_000C_task(m, r, 0x0047u, 0x00000CDAu, 1);
        if (rc < 0) return -1;
        if (rc > 0) return 0;
        r->a[7] += 2u;                                             /* 0x00536C addq.l #$2,a7 */
        push_word(m, r, 0x0011u);                                  /* 0x00536E move.w #$11,-(a7) */
        push_long(m, r, 0x00005376u);                              /* 0x005372 jsr $c4c.w */
        rc = sKk_000C_task(m, r, 0x0011u, 0x00000C54u, 0);
        if (rc < 0) return -1;
        if (rc > 0) return 0;
        r->a[7] += 2u;                                             /* 0x005376 addq.l #$2,a7 */
        push_word(m, r, 0x0012u);                                  /* 0x005378 move.w #$12,-(a7) */
        push_long(m, r, 0x00005380u);                              /* 0x00537C jsr $c4c.w */
        rc = sKk_000C_task(m, r, 0x0012u, 0x00000C54u, 0);
        if (rc < 0) return -1;
        if (rc > 0) return 0;
        r->a[7] += 2u;                                             /* 0x005380 addq.l #$2,a7 */
    }
    push_word(m, r, 0x0011u);                                      /* 0x005382 move.w #$11,-(a7) */
    push_long(m, r, 0x0000538Au);                                  /* 0x005386 jsr $b98.w */
    r->pc = 0x000B98u;
    if (Kk_000B98(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                 /* 0x00538A addq.l #$2,a7 */
    push_word(m, r, 0x0012u);                                      /* 0x00538C move.w #$12,-(a7) */
    push_long(m, r, 0x00005394u);                                  /* 0x005390 jsr $b98.w */
    r->pc = 0x000B98u;
    if (Kk_000B98(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                 /* 0x005394 addq.l #$2,a7 */
    push_long(m, r, 0x0000539Cu);                                  /* 0x005396 jsr $276a.l */
    if (Kk_00276A(m, r) < 0) {
        return -1;
    }
    wr8(m, a5 - 0x7EA0u, 0xFFu);                                   /* 0x00539C st.b -$7ea0(a5) */
    push_word(m, r, 0x01EAu);                                      /* 0x0053A0 move.w #$1ea,-(a7) */
    push_long(m, r, 0x000053AAu);                                  /* 0x0053A4 jsr $96d0a.l */
    sKk_096D0A_5(m, r);
    r->a[7] += 2u;                                                 /* 0x0053AA addq.l #$2,a7 */
    a0 = 0x0061CE00u;                                              /* 0x0053AC lea.l $61ce00.l,a0 */
    d0w = 0x003Fu;                                                 /* 0x0053B2 moveq #$3f,d0 */
    for (;;) {
        wr32(m, a0, 0u);                                           /* 0x0053B4 clr.l (a0)+ */
        a0 += 4u;
        d0w = (uint16_t)(d0w - 1u);                                /* 0x0053B6 dbra d0,$53b4 */
        if (d0w == 0xFFFFu) {
            break;
        }
    }
    r->a[0] = a0;
    r->d[0] = d0w;
    push_word(m, r, 1u);                                           /* 0x0053BA move.w #$1,-(a7) */
    push_long(m, r, 0x000053C2u);                                  /* 0x0053BE jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_0053C2:
    r->a[7] += 2u;                                                 /* 0x0053C2 addq.l #$2,a7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | 0x001Eu;                   /* 0x0053C4 move.w #$1e,d7 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | 0x8D00u;                   /* 0x0053C8 move.w #$8d00,d6 */
    r->a[0] = 0x0061C93Au;                                         /* 0x0053CC lea.l $61c93a.l,a0 */
    push_long(m, r, 0x000053D6u);                                  /* 0x0053D2 jsr $22b2.w */
    sKk_0022B2(m, r);
    r->a[0] = 0x0061C83Au;                                         /* 0x0053EA lea.l $61c83a.l,a0 */
    push_long(m, r, 0x000053F4u);                                  /* 0x0053F0 jsr $22b2.w */
    sKk_0022B2(m, r);
    push_word(m, r, 2u);                                           /* 0x005408 move.w #$2,-(a7) */
    push_long(m, r, 0x00005410u);                                  /* 0x00540C jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}
