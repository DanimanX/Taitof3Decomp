/* ROM 0x09EC02: Update four turret segments, resolve hits, and advance their firing timers. */
#include "gl_auto.h"

static uint32_t divu_w(uint32_t d0, uint16_t d2)
{
    uint32_t q, r;

    if (d2 == 0u)
        return d0;
    q = d0 / d2;
    r = d0 % d2;
    if (q > 0xFFFFu)
        return d0;
    return ((r & 0xFFFFu) << 16) | (q & 0xFFFFu);
}

static uint32_t divs_w(uint32_t d0, uint16_t d2)
{
    int32_t q, r;

    if (d2 == 0u)
        return d0;
    q = (int32_t)d0 / (int32_t)(int16_t)d2;
    r = (int32_t)d0 % (int32_t)(int16_t)d2;
    if (q < -32768 || q > 32767)
        return d0;
    return ((uint32_t)(uint16_t)r << 16) | (uint16_t)q;
}

static int queue_sound(const f3mem_t *m, f3regs_t *r);
static int allocate_effect(const f3mem_t *m, f3regs_t *r);
static int spawn_shot(const f3mem_t *m, f3regs_t *r);

int Gl_09EC02(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[4], globals = r->a[5];
    r->d[7] = 3u;                                      /* 0x09EC02 */
    r->a[3] = object + 0xA0u;                          /* 0x09EC04 */
    do {
        uint32_t segment = r->a[3];
        if ((int16_t)rd16(m, segment) < 0)             /* 0x09EC08–0x09EC0A */
            goto next;

        r->a[0] = segment + 0x18u;                     /* 0x09EC0E */
        push_long(m, r, 0x09EC18u);                    /* 0x09EC12 */
        if (Gl_03079C(m, r) < 0)
            return -1;

        uint16_t palette = 0x28u;                      /* 0x09EC90 */
        if ((r->sr & 4u) == 0u) {                     /* 0x09EC18 */
            uint16_t health = rd16(m, segment + 0x16u) - r->d[1];
            wr16(m, segment + 0x16u, health);          /* 0x09EC1A */
            if ((int16_t)health < 0) {                /* 0x09EC1E */
                r->d[0] = 0x200u;                     /* 0x09EC20 */
                r->a[0] = segment + 0x18u;             /* 0x09EC26 */
                push_long(m, r, r->d[7]);             /* 0x09EC2A */
                push_long(m, r, 0x09EC32u);            /* 0x09EC2C */
                if (Gl_0308BC(m, r) < 0)
                    return -1;
                r->d[7] = rd32(m, r->a[7]);            /* 0x09EC32 */
                r->a[7] += 4u;
                wr16(m, segment, 0xFFFFu);             /* 0x09EC34 */
                wr16(m, globals - 0x4732u, rd16(m, globals - 0x4732u) + 1u); /* 0x09EC38 */
                push_word(m, r, 0x58u);               /* 0x09EC3C */
                push_long(m, r, 0x09EC46u);            /* 0x09EC40 */
                if (queue_sound(m, r) < 0)
                    return -1;
                r->a[7] += 2u;                        /* 0x09EC46 */
                r->d[0] = rd32(m, segment + 8u);       /* 0x09EC48 */
                r->d[1] = rd32(m, segment + 12u);
                r->d[0] += rd32(m, object + 8u);       /* 0x09EC4E */
                r->d[1] += rd32(m, object + 12u);      /* 0x09EC52 */
                r->d[2] = rd32(m, object + 0x60u);     /* 0x09EC56 */
                r->d[2] -= 0x100u;                     /* 0x09EC5A */
                r->d[4] = 0u;                        /* 0x09EC60 */
                r->d[3] = 0x4Du;                     /* 0x09EC62 */
                push_long(m, r, 0x09EC6Au);           /* 0x09EC64 */
                if (allocate_effect(m, r) < 0)
                    return -1;
                if (r->a[1] != 0u) {                 /* 0x09EC6A */
                    wr32(m, r->a[1] + 0x18u, 0u);     /* 0x09EC6E */
                    wr32(m, r->a[1] + 0x20u, 0xFFFFFFE0u); /* 0x09EC72 */
                    wr32(m, r->a[1] + 0x1Cu, rd32(m, globals - 0x294Cu)); /* 0x09EC7A */
                }
                goto next;                           /* 0x09EC80 */
            }
            if (rd16(m, globals - 0x7F62u) != 0u)    /* 0x09EC84–0x09EC88 */
                palette = 2u;                        /* 0x09EC8A–0x09EC8E */
        }
        r->d[3] = set_word(r->d[3], palette);
        r->d[5] = 0u;                                 /* 0x09EC94 */
        r->d[5] = rd8(m, segment + 0x14u);             /* 0x09EC96 */
        r->d[5] = (uint8_t)(r->d[5] + 8u);             /* 0x09EC9A */
        r->d[5] >>= 4;                                /* 0x09EC9C */
        r->d[4] = set_word(r->d[4], rd16(m, object + 0x44u)); /* 0x09EC9E */
        r->d[0] = (int16_t)rd16(m, segment + 2u);      /* 0x09ECA2 */
        r->d[1] = (int16_t)rd16(m, segment + 4u);
        push_long(m, r, 0x09ECAEu);                   /* 0x09ECA8 */
        if (Gl_02EA64(m, r) < 0)
            return -1;
        r->d[0] = set_word(r->d[0], r->d[0] + rd16(m, object + 0x24u)); /* 0x09ECAE */
        r->d[1] = set_word(r->d[1], r->d[1] + rd16(m, object + 0x26u)); /* 0x09ECB2 */
        r->d[2] = set_word(r->d[2], rd16(m, object + 0x61u)); /* 0x09ECB6 */
        r->d[2] = set_word(r->d[2], r->d[2] + 0x100u); /* 0x09ECBA */
        r->d[2] = set_word(r->d[2], r->d[2] - 1u);     /* 0x09ECBE */
        r->a[0] = 0x0C1138u;                          /* 0x09ECC0 */
        push_long(m, r, 0x09ECCCu);                   /* 0x09ECC6 */
        if (Gl_02EDCC(m, r) < 0)
            return -1;
        wr16(m, segment + 0x1Cu, r->d[0]);             /* 0x09ECCC */
        wr16(m, segment + 0x1Eu, r->d[1]);
        r->d[2] = rd32(m, segment + 0x16u);            /* 0x09ECD2 */
        r->d[2] = set_word(r->d[2], 3u);              /* 0x09ECD6 */
        r->d[3] = set_word(r->d[3], r->d[2]);         /* 0x09ECDA */
        r->d[4] = 0u;                                 /* 0x09ECDC */
        push_long(m, r, r->d[7]);                     /* 0x09ECDE */
        r->d[5] = rd32(m, segment + 8u);               /* 0x09ECE0 */
        r->d[6] = rd32(m, segment + 12u);
        r->d[5] += rd32(m, object + 8u);               /* 0x09ECE6 */
        r->d[6] += rd32(m, object + 12u);              /* 0x09ECEA */
        r->d[7] = rd32(m, object + 0x60u);             /* 0x09ECEE */
        r->a[0] = segment + 0x18u;                     /* 0x09ECF2 */
        push_long(m, r, 0x09ECFCu);                   /* 0x09ECF6 */
        if (Gl_030446(m, r) < 0)
            return -1;
        r->d[7] = rd32(m, r->a[7]);                    /* 0x09ECFC */
        r->a[7] += 4u;
        if (rd16(m, object + 0x80u) != 0u)            /* 0x09ECFE–0x09ED02 */
            goto next;

        r->d[0] = set_word(r->d[0], rd16(m, globals - 0x5CF0u)); /* 0x09ED06 */
        r->d[0] = set_word(r->d[0], r->d[0] << 4);    /* 0x09ED0A */
        r->d[0] = set_word(r->d[0], r->d[0] + 0x140u); /* 0x09ED0C */
        r->d[3] = set_word(r->d[3], rd16(m, segment + 0x12u)); /* 0x09ED10 */
        r->d[4] = set_word(r->d[4], r->d[3]);         /* 0x09ED14 */
        r->d[3] = set_word(r->d[3], r->d[3] - r->d[0]); /* 0x09ED16 */
        wr16(m, segment + 0x12u, r->d[3]);             /* 0x09ED18 */
        if ((int16_t)r->d[3] >= 0)                    /* 0x09ED1C */
            goto next;

        uint8_t direction = rd8(m, segment + 6u);     /* 0x09ED24, 0x09ED6E */
        if ((int16_t)r->d[4] >= 0) {                  /* 0x09ED20–0x09ED22 */
            uint8_t target = rd8(m, segment + (direction == 0u ? 0x10u : 0x11u)); /* 0x09ED28–0x09ED34 */
            r->d[2] = (r->d[2] & 0xFFFFFF00u) | target;
            r->d[5] = (r->d[5] & 0xFFFFFF00u) | target;
            r->d[0] = set_word(r->d[0], rd16(m, segment + 0x14u)); /* 0x09ED36 */
            r->d[1] = set_word(r->d[1], 0x1000u);     /* 0x09ED3A */
            push_long(m, r, 0x09ED44u);               /* 0x09ED3E */
            if (Gl_03A982(m, r) < 0)
                return -1;
            wr16(m, segment + 0x14u, r->d[0]);         /* 0x09ED44 */
            target -= rd8(m, segment + 0x14u);         /* 0x09ED48 */
            target += 8u;                            /* 0x09ED4C */
            r->d[5] = (r->d[5] & 0xFFFFFF00u) | target;
            if (target <= 0x10u)                     /* 0x09ED4E–0x09ED52 */
                wr8(m, segment + 6u, ~direction);     /* 0x09ED56 */
            goto next;                               /* 0x09ED5A */
        }

        if ((int16_t)rd16(m, segment + 0x12u) >= -0xA00) /* 0x09ED5E–0x09ED64 */
            goto next;
        wr16(m, segment + 0x12u, 0xA00u);             /* 0x09ED68 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | direction; /* 0x09ED6E */
        uint8_t previous = rd8(m, segment + 7u);
        if (direction != previous)                   /* 0x09ED72–0x09ED76 */
            wr16(m, segment + 0x12u, 0x2800u);        /* 0x09ED78 */
        wr8(m, segment + 7u, direction);              /* 0x09ED84, 0x09ED8E */
        if (previous != 0u                           /* 0x09ED7E–0x09ED82 */
            || (int16_t)rd16(m, segment + 0x1Eu) >= 0x98 /* 0x09ED94–0x09ED9A */
            || (int16_t)rd16(m, object + 0x26u) <= -16) /* 0x09ED9E–0x09EDA4 */
            goto next;
        r->d[0] = (int16_t)rd16(m, segment + 0x1Cu);   /* 0x09EDA8 */
        r->d[1] = (int16_t)rd16(m, segment + 0x1Eu);
        push_long(m, r, 0x09EDB4u);                   /* 0x09EDAE */
        if (Gl_03A93C(m, r) < 0)
            return -1;
        r->d[0] = (int16_t)rd16(m, segment + 0x1Cu);   /* 0x09EDB4 */
        r->d[1] = (int16_t)rd16(m, segment + 0x1Eu);
        r->d[2] = (int16_t)rd16(m, r->a[1] + 0x24u);  /* 0x09EDBA */
        r->d[3] = (int16_t)rd16(m, r->a[1] + 0x26u);
        push_long(m, r, 0x09EDC6u);                   /* 0x09EDC0 */
        if (Gl_00B7D2(m, r) < 0)
            return -1;
        if ((uint16_t)r->d[1] < 0x40u)               /* 0x09EDC6–0x09EDCA */
            goto next;
        uint8_t angle = rd8(m, segment + 0x14u);      /* 0x09EDCC */
        angle += 8u;                                 /* 0x09EDD0 */
        angle &= 0xF0u;                               /* 0x09EDD2 */
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | angle;
        push_long(m, r, r->d[7]);                     /* 0x09EDD6 */
        for (unsigned shot = 0; shot < 2; ++shot) {
            r->d[0] = (int16_t)rd16(m, segment + 0x1Cu); /* 0x09EDD8, 0x09EDFA */
            r->d[1] = (int16_t)rd16(m, segment + 0x1Eu);
            r->d[2] = rd32(m, object + 0x60u);         /* 0x09EDDE, 0x09EE00 */
            r->d[4] = 0x10000u;                       /* 0x09EDE2, 0x09EE04 */
            r->d[6] = set_word(r->d[6], 0x12u);      /* 0x09EDE8, 0x09EE0A */
            r->d[7] = set_word(r->d[7], shot == 0 ? 0xFFFCu : 4u); /* 0x09EDEC, 0x09EE0E */
            r->a[0] = segment + 0x1Cu;                 /* 0x09EDF0, 0x09EE12 */
            push_long(m, r, shot == 0 ? 0x09EDFAu : 0x09EE1Cu); /* 0x09EDF4, 0x09EE16 */
            if (spawn_shot(m, r) < 0)
                return -1;
        }
        r->d[7] = rd32(m, r->a[7]);                    /* 0x09EE1C */
        r->a[7] += 4u;
next:
        r->a[3] += 0x20u;                             /* 0x09EE1E */
        r->d[7] = set_word(r->d[7], r->d[7] - 1u);    /* 0x09EE22 */
    } while ((uint16_t)r->d[7] != 0xFFFFu);
    r->a[7] += 4u;                                    /* 0x09EE26 */
    return 0;
}

/* 0x0B55EA (no capture reaches it yet, not counted): copy (A5+0x7122)[0] bytes from A5+0x7122 into sound DPRAM ring buffer A1+D1 (mod 0x400) */
static int sGl_0B55EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[5] + 0x7122u;
    uint32_t a1 = r->a[1];
    uint16_t d1 = (uint16_t)r->d[1];
    uint8_t cnt = rd8(m, a2++);
    uint16_t d0 = (uint16_t)(cnt - 1u);

    wr8(m, a1 + (uint32_t)(int16_t)d1, cnt);
    goto step;
    for (;;) {
        wr8(m, a1 + (uint32_t)(int16_t)d1, rd8(m, a2++));
step:
        d1 = (uint16_t)((d1 + 1u) & 0x03FFu);
        if (d0-- == 0u) {
            break;
        }
    }

    r->d[0] = set_word(0u, 0xFFFFu);
    r->d[1] = set_word(r->d[1], d1);
    r->a[2] = a2;
    r->a[7] += 4u;
    return 0;
}

/* 0x0B574E (no capture reaches it yet, not counted): queue op-2 sound packet into DPRAM via 0x0B55EA */
static int sGl_0B574E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint8_t ch = rd8(m, a0);
    uint16_t idx = (uint16_t)((uint16_t)(ch - 1u) << 3);
    uint8_t low = (uint8_t)((uint8_t)idx + rd8(m, a0 + 2u));
    uint16_t off = (uint16_t)((idx & 0xFF00u) | low);
    uint32_t ptr = a5 + 0x7075u + (uint32_t)(int16_t)off;
    uint8_t cur;
    uint32_t a2;

    push_long(m, r, ptr);
    cur = rd8(m, ptr);
    r->d[0] = (uint32_t)cur;
    if (cur != 0u) {
        a2 = a5 + 0x7122u;
        wr16(m, a2, 0x058Fu); a2 += 2u;
        wr8(m, a2++, rd8(m, a0));
        wr8(m, a2++, rd8(m, a0 + 2u));
        wr8(m, a2++, cur);
        r->a[2] = a2;
        push_long(m, r, 0x000B577Eu);
        sGl_0B55EA(m, r);
    }

    a2 = a5 + 0x7122u;
    wr16(m, a2, 0x068Du); a2 += 2u;
    wr8(m, a2++, rd8(m, a0));
    wr8(m, a2++, rd8(m, a0 + 2u));
    wr8(m, a2++, rd8(m, a0 + 3u));
    wr8(m, a2++, rd8(m, a0 + 4u));
    r->a[2] = a2;
    push_long(m, r, 0x000B5798u);
    sGl_0B55EA(m, r);

    a2 = a5 + 0x7122u;
    wr16(m, a2, 0x068Eu); a2 += 2u;
    wr8(m, a2++, rd8(m, a0));
    wr8(m, a2++, rd8(m, a0 + 2u));
    wr8(m, a2++, rd8(m, a0 + 5u));
    wr8(m, a2++, rd8(m, a0 + 1u));
    r->a[2] = a2;
    push_long(m, r, 0x000B57B2u);
    sGl_0B55EA(m, r);

    a2 = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[2] = a2;
    wr8(m, a2, rd8(m, a0 + 5u));
    r->a[7] += 4u;
    return 0;
}

/* 0x0B562A (no capture reaches it yet, not counted): queue sound effect ID (word at SP+4) into sound DPRAM */
static int queue_sound(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp, svd0, svd1, svd2, sva0, sva1, sva2;
    int16_t cmd, max_cmd;
    uint32_t a0, a1;
    uint16_t d1;
    uint8_t op;
    int16_t off;

    if ((rd8(m, a5 - 0x5D1Cu) & 0x80u) == 0u) {
        if (rd8(m, a5 - 0x5D50u) == 0u || rd8(m, a5 - 0x5CF7u) == 0u) {
            r->a[7] += 4u;
            return 0;
        }
    }
    if ((rd8(m, a5 - 0x7F5Cu) & 0x80u) != 0u) {
        r->a[7] += 4u;
        return 0;
    }

    sp = r->a[7];
    svd0 = r->d[0]; svd1 = r->d[1]; svd2 = r->d[2];
    sva0 = r->a[0]; sva1 = r->a[1]; sva2 = r->a[2];
    wr32(m, sp - 24u, svd0); wr32(m, sp - 20u, svd1); wr32(m, sp - 16u, svd2);
    wr32(m, sp - 12u, sva0); wr32(m, sp - 8u, sva1); wr32(m, sp - 4u, sva2);
    r->a[7] = sp - 24u;

    if (rd8(m, a5 + 0x70A0u) != 0u) {
        goto out;
    }
    cmd = (int16_t)rd16(m, sp + 4u);
    if (cmd < 0) {
        goto out;
    }
    max_cmd = (int16_t)rd16(m, 0x000B5EB4u);
    if (cmd > max_cmd) {
        goto out;
    }

    a1 = 0x00C00000u;
    d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);
    a0 = rd32(m, a5 + 0x709Cu);
    a0 = rd32(m, a0 + (uint32_t)((int32_t)cmd * 4));
    op = rd8(m, a0++);
    off = (int16_t)rd16(m, 0x000B568Eu + (uint32_t)op * 2u);

    r->d[0] = (uint32_t)(uint16_t)off;
    r->d[1] = set_word(r->d[1], d1);
    r->d[2] = set_word(r->d[2], (uint16_t)max_cmd);
    r->a[0] = a0;
    r->a[1] = a1;

    push_long(m, r, 0x000B5682u);
    if ((uint32_t)(0x000B568Eu + (int32_t)off) == 0x000B574Eu) {
        sGl_0B574E(m, r);
    } else {
        return -1;
    }

    d1 = (uint16_t)r->d[1];
    d1 = (uint16_t)(d1 + d1);
    wr16(m, a1 + 0x480u, d1);

out:
    r->d[0] = svd0; r->d[1] = svd1; r->d[2] = svd2;
    r->a[0] = sva0; r->a[1] = sva1; r->a[2] = sva2;
    r->a[7] = sp + 4u;
    return 0;
}

/* 0x03A606 (no capture reaches it yet, not counted): allocate a 0x80-byte effect slot (0x41C608 up / 0x41DE08 down). */
static int allocate_effect(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d3 = (uint16_t)r->d[3];
    uint32_t a1 = 0u;
    uint16_t d7;
    uint8_t nb;
    int found = 0;

    r->a[7] -= 4u;                              /* 0x03A606 move.l d7,-(a7) */
    wr32(m, r->a[7], r->d[7]);
    nb = (uint8_t)~rd8(m, a5 + 0x620Du);        /* 0x03A608 not.b $620d(a5) */
    wr8(m, a5 + 0x620Du, nb);

    if ((nb & 0x80u) != 0u) {                   /* 0x03A60C bmi.b $3a62c */
        a1 = 0x0041DE08u;                       /* 0x03A62C lea.l $41de08.l, a1 */
        d7 = 0x002Fu;                           /* 0x03A632 move.w #$2f, d7 */
        do {
            a1 -= 0x80u;                        /* 0x03A636 */
            if (rd16(m, a1) == 0u) {            /* 0x03A63A tst.w (a1) */
                found = 1;                      /* 0x03A63C beq.b $3a64a */
                break;
            }
        } while (--d7 != 0xFFFFu);              /* 0x03A63E dbra d7 */
    } else {
        a1 = 0x0041C608u;                       /* 0x03A60E lea.l $41c608.l, a1 */
        d7 = 0x002Fu;                           /* 0x03A614 */
        do {
            if (rd16(m, a1) == 0u) {            /* 0x03A618 tst.w (a1) */
                found = 1;                      /* 0x03A61A beq.b $3a64a */
                break;
            }
            a1 += 0x80u;                        /* 0x03A61C */
        } while (--d7 != 0xFFFFu);              /* 0x03A620 dbra d7 */
    }

    if (found) {                                /* 0x03A64A */
        wr16(m, a1, d3);                        /* 0x03A64A move.w d3, (a1) */
        /* 0x03A64C move.l $ee66(pc, d3.w*4), 4(a1): table 0x394B4 + d3*4 */
        wr32(m, a1 + 0x04u, rd32(m, 0x000394B4u + (uint32_t)(int32_t)(int16_t)d3 * 4u));
        wr32(m, a1 + 0x08u, r->d[0]);           /* 0x03A654 movem.l d0-d2, 8(a1) */
        wr32(m, a1 + 0x0Cu, r->d[1]);
        wr32(m, a1 + 0x10u, r->d[2]);
        wr32(m, a1 + 0x40u, r->d[4]);           /* 0x03A65A move.l d4, $40(a1) */
        wr32(m, a1 + 0x3Cu, 0u);                /* 0x03A65E */
        wr16(m, a1 + 0x34u, 0u);                /* 0x03A662 */
        wr16(m, a1 + 0x3Au, 0u);                /* 0x03A666 */
        wr16(m, a1 + 0x24u, 0x07FFu);           /* 0x03A66A */
        wr16(m, a1 + 0x26u, 0x07FFu);           /* 0x03A670 */
    } else {
        a1 = 0u;                                /* 0x03A628 / 0x03A644 */
    }

    r->d[7] = rd32(m, r->a[7]);                 /* 0x03A676 move.l (a7)+, d7 */
    r->a[7] += 8u;
    r->a[1] = a1;
    return 0;
}

/* 0x03A51A (no capture reaches it yet, not counted): allocate a 0x80-byte child slot (0x418A08 upwards, or 0x419A08
 * downwards when A5+0x620A toggles negative) for type D3 from table 0x39434. */
static int sGl_03A51A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d3 = (uint16_t)r->d[3];
    uint32_t a1 = 0u;
    uint16_t d7;
    uint8_t nb;
    int found = 0;

    r->a[7] -= 4u;                              /* 0x03A51A move.l d7,-(a7) */
    wr32(m, r->a[7], r->d[7]);
    nb = (uint8_t)~rd8(m, a5 + 0x620Au);        /* 0x03A51C not.b $620a(a5) */
    wr8(m, a5 + 0x620Au, nb);

    if ((nb & 0x80u) != 0u) {                   /* 0x03A520 bmi.b $3a540 */
        a1 = 0x00419A08u;                       /* 0x03A540 lea.l $419a08.l, a1 */
        d7 = 0x001Fu;                           /* 0x03A546 move.w #$1f, d7 */
        do {
            a1 -= 0x80u;                        /* 0x03A54A lea.l -$80(a1), a1 */
            if (rd16(m, a1) == 0u) {            /* 0x03A54E tst.w (a1) */
                found = 1;                      /* 0x03A550 beq.b $3a55e */
                break;
            }
        } while (--d7 != 0xFFFFu);              /* 0x03A552 dbra d7, $3a54a */
    } else {
        a1 = 0x00418A08u;                       /* 0x03A522 lea.l $418a08.l, a1 */
        d7 = 0x001Fu;                           /* 0x03A528 move.w #$1f, d7 */
        do {
            if (rd16(m, a1) == 0u) {            /* 0x03A52C tst.w (a1) */
                found = 1;                      /* 0x03A52E beq.b $3a55e */
                break;
            }
            a1 += 0x80u;                        /* 0x03A530 lea.l $80(a1), a1 */
        } while (--d7 != 0xFFFFu);              /* 0x03A534 dbra d7, $3a52c */
    }

    if (found) {                                /* 0x03A55E */
        wr16(m, a1, d3);                        /* 0x03A55E move.w d3, (a1) */
        /* 0x03A560 move.l $eed2(pc, d3.w*4), 4(a1): table 0x39434 + d3*4 */
        wr32(m, a1 + 0x04u, rd32(m, 0x00039434u + (uint32_t)(int32_t)(int16_t)d3 * 4u));
        wr32(m, a1 + 0x08u, r->d[0]);           /* 0x03A568 movem.l d0-d2, 8(a1) */
        wr32(m, a1 + 0x0Cu, r->d[1]);
        wr32(m, a1 + 0x10u, r->d[2]);
        wr32(m, a1 + 0x40u, r->d[4]);           /* 0x03A56E move.l d4, $40(a1) */
        wr32(m, a1 + 0x3Cu, 0u);                /* 0x03A572 clr.l $3c(a1) */
        wr16(m, a1 + 0x34u, 0u);                /* 0x03A576 clr.w $34(a1) */
        wr16(m, a1 + 0x3Au, 0u);                /* 0x03A57A clr.w $3a(a1) */
        wr16(m, a1 + 0x24u, 0x07FFu);           /* 0x03A57E move.w #$7ff, $24(a1) */
        wr16(m, a1 + 0x26u, 0x07FFu);           /* 0x03A584 move.w #$7ff, $26(a1) */
    } else {
        a1 = 0u;                                /* 0x03A53A / 0x03A558 suba.l a1, a1 */
    }

    r->d[7] = rd32(m, r->a[7]);                 /* 0x03A58A move.l (a7)+, d7 */
    r->a[7] += 8u;
    r->a[1] = a1;
    return 0;
}

/* 0x048FA0 (no capture reaches it yet, not counted): D0/D1 = the two 32-bit (X,Y) offsets at 0x49078 + D0.b + 40*D1.w,
 * sign-flipped by the 45-degree octant of (D0.b+4)&0xF8. */
static int sGl_048FA0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint16_t d2;
    uint32_t a0;

    d2 = (uint16_t)d1;                              /* 0x048FA0 move.w d1, d2 */
    d1 = (uint16_t)((uint16_t)d1 << 2);             /* 0x048FA2 lsl.w #$2, d1 */
    d1 = (uint16_t)((uint16_t)d1 + d2);             /* 0x048FA4 add.w d2, d1 */
    d1 = (uint16_t)((uint16_t)d1 << 3);             /* 0x048FA6 lsl.w #$3, d1 */
    d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d0 + 0x04u); /* 0x048FA8 addq.b #$4, d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 & 0x00F8u); /* 0x048FAA andi.w #$f8, d0 */
    d2 = (uint16_t)((uint16_t)d0 >> 5);             /* 0x048FAE move.w d0,d2 ; 0x048FB0 lsr.w #$5,d2 */
    switch (d2) {                                   /* 0x048FB2 jmp ([$48fb8,pc,d2.w*4]) */
    case 0:                                         /* 0x048FD8 */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + (uint16_t)d1);
        a0 = 0x00049078u + (uint32_t)(uint16_t)d0;
        d0 = rd32(m, a0);
        d1 = rd32(m, a0 + 4u);
        break;
    case 1:                                         /* 0x048FE6 */
        d0 = (d0 & 0xFFFFFF00u) | (uint8_t)(0u - (uint8_t)d0);
        d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d0 + 0x40u);
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + (uint16_t)d1);
        a0 = 0x00049078u + (uint32_t)(uint16_t)d0;
        d1 = rd32(m, a0);
        d0 = rd32(m, a0 + 4u);
        break;
    case 2:                                         /* 0x048FFA */
        d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d0 - 0x40u);
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + (uint16_t)d1);
        a0 = 0x00049078u + (uint32_t)(uint16_t)d0;
        d1 = rd32(m, a0);
        d0 = 0u - rd32(m, a0 + 4u);
        break;
    case 3:                                         /* 0x04900E */
        d0 = (d0 & 0xFFFFFF00u) | (uint8_t)(0u - (uint8_t)d0);
        d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d0 + 0x80u);
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + (uint16_t)d1);
        a0 = 0x00049078u + (uint32_t)(uint16_t)d0;
        d0 = 0u - rd32(m, a0);
        d1 = rd32(m, a0 + 4u);
        break;
    case 4:                                         /* 0x049024 */
        d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d0 - 0x80u);
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + (uint16_t)d1);
        a0 = 0x00049078u + (uint32_t)(uint16_t)d0;
        d0 = 0u - rd32(m, a0);
        d1 = 0u - rd32(m, a0 + 4u);
        break;
    case 5:                                         /* 0x04903A */
        d0 = (d0 & 0xFFFFFF00u) | (uint8_t)(0u - (uint8_t)d0);
        d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d0 + 0xC0u);
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + (uint16_t)d1);
        a0 = 0x00049078u + (uint32_t)(uint16_t)d0;
        d1 = rd32(m, a0);
        d0 = 0u - rd32(m, a0 + 4u);
        d1 = 0u - d1;
        break;
    case 6:                                         /* 0x049052 */
        d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d0 - 0xC0u);
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + (uint16_t)d1);
        a0 = 0x00049078u + (uint32_t)(uint16_t)d0;
        d1 = rd32(m, a0);
        d0 = rd32(m, a0 + 4u);
        d1 = 0u - d1;
        break;
    default:                                        /* 0x049066 */
        d0 = (d0 & 0xFFFFFF00u) | (uint8_t)(0u - (uint8_t)d0);
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + (uint16_t)d1);
        a0 = 0x00049078u + (uint32_t)(uint16_t)d0;
        d0 = rd32(m, a0);
        d1 = 0u - rd32(m, a0 + 4u);
        break;
    }
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x049076 rts */
    return 0;
}

/* 0x04B624 (no capture reaches it yet, not counted): D0 = D0/2 / (D1.w + D2.w) unsigned, D1 = the signed remainder
 * spread of (D1.w - D2.w) / that quotient; Z set when the quotient is 0. */
static int sGl_04B624(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d3 = (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[2]); /* 0x04B624 move.w d1,d3 ; 0x04B626 add.w d2,d3 */
    uint32_t tmp;

    (void)m;
    r->d[0] = r->d[0] << 1;                         /* 0x04B628 add.l d0, d0 */
    tmp = divu_w(r->d[0], d3);                      /* 0x04B62A divu.w d3, d0 */
    if ((uint16_t)tmp == 0u && (tmp & 0xFFFFu) == 0u) { /* 0x04B62C beq.b $4b636 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)tmp;
        r->a[7] += 4u;
        return 0;
    }
    r->d[0] = tmp;
    {
        uint32_t t = r->d[1];                       /* 0x04B62E exg.l d1, d2 */
        r->d[1] = r->d[2];
        r->d[2] = t;
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] - (uint16_t)r->d[2]); /* 0x04B630 sub.w d2, d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)(r->d[1] & 0xFFFFu); /* 0x04B632 ext.l d1 */
    r->d[1] = divs_w(r->d[1], (uint16_t)r->d[0]);   /* 0x04B634 divs.w d0, d1 */
    r->a[7] += 4u;                                  /* 0x04B636 rts */
    return 0;
}

/* 0x048B8A (no capture reaches it yet, not counted): spawn/refresh one child sprite object for the effect: allocate a
 * slot (0x3A51A), store the parent pointer, place it at (D0,D1) scaled by 0x100,
 * add two rotated offsets from 0x048FA0 and fix the zoom/depth fields. */
static int spawn_shot(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t d2w, d3w;
    uint8_t d3;

    if (rd8(m, a5 - 0x34EFu) == 0u)                 /* 0x048B8A tst.b -$34ef(a5) ; beq.b $48c6a */
        goto fail;
    if (rd8(m, a5 - 0x5CE4u) != 0u)                 /* 0x048B92 tst.b -$5ce4(a5) ; bne.b $48c6a */
        goto fail;

    r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu) << 8)
            + rd32(m, a5 - 0x2968u);                /* 0x048B9A ext.l d0 ; 0x048B9C asl.l #$8,d0 ; 0x048B9E add.l -$2968(a5),d0 */
    r->d[1] = (uint32_t)((int32_t)(int16_t)(r->d[1] & 0xFFFFu) << 8); /* 0x048BA2 ext.l d1 ; 0x048BA4 asl.l #$8,d1 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0002u;    /* 0x048BA6 moveq #$2, d3 */
    push_long(m, r, 0x00048BAEu);                   /* 0x048BA8 jsr $3a51a.l */
    sGl_03A51A(m, r);
    if (r->a[1] == 0u)                              /* 0x048BAE beq.b $48c6a */
        goto fail;
    a1 = r->a[1];
    wr32(m, a1 + 0x70u, r->a[0]);                   /* 0x048BB2 move.l a0, $70(a1) */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[5]; /* 0x048BB6 move.b d5, d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)r->d[6]; /* 0x048BB8 move.w d6, d1 */
    if ((r->d[1] & 0x8000u) == 0u) {                /* 0x048BBA bpl.b $48bc2 */
        /* fall through */
    } else {
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(0u - (uint16_t)r->d[1]); /* 0x048BBC neg.w d1 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] + 0x80u); /* 0x048BBE addi.b #$80, d0 */
    }
    d3 = (uint8_t)r->d[0];                          /* 0x048BC2 move.b d0, d3 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3;
    push_long(m, r, 0x00048BC8u);                   /* 0x048BC4 jsr $48fa0(pc) */
    sGl_048FA0(m, r);
    wr32(m, a1 + 0x08u, rd32(m, a1 + 0x08u) + r->d[0]); /* 0x048BC8 add.l d0, $8(a1) */
    wr32(m, a1 + 0x0Cu, rd32(m, a1 + 0x0Cu) + r->d[1]); /* 0x048BCC add.l d1, $c(a1) */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d3;         /* 0x048BD0 move.b d3, d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)r->d[7]; /* 0x048BD2 move.w d7, d1 */
    if ((r->d[1] & 0x8000u) == 0u) {                /* 0x048BD4 bpl.b $48bde */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] + 0x40u); /* 0x048BDE addi.b #$40, d0 */
    } else {
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(0u - (uint16_t)r->d[1]); /* 0x048BD6 neg.w d1 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] - 0x40u); /* 0x048BD8 subi.b #$40, d0 */
    }
    push_long(m, r, 0x00048BE6u);                   /* 0x048BE2 jsr $48fa0(pc) */
    sGl_048FA0(m, r);
    wr32(m, a1 + 0x08u, rd32(m, a1 + 0x08u) + r->d[0]); /* 0x048BE6 add.l d0, $8(a1) */
    wr32(m, a1 + 0x0Cu, rd32(m, a1 + 0x0Cu) + r->d[1]); /* 0x048BEA add.l d1, $c(a1) */
    /* 0x048BEE bra.b $48c16 */

    r->d[0] = 0x00003000u;                          /* 0x048C16 move.l #$3000, d0 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[4] & 0x000Fu); /* 0x048C1C andi.w #$f, d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[4] << 4);      /* 0x048C20 lsl.w #$4, d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[4] + rd16(m, a5 - 0x5CF0u)); /* 0x048C22 add.w -$5cf0(a5), d4 */
    d2w = rd16(m, 0x00048AAAu + (uint32_t)(uint16_t)r->d[4] * 2u); /* 0x048C26 move.w table(pc,d4.w*2), d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;
    wr16(m, a1 + 0x64u, d2w);                       /* 0x048C2C move.w d2, $64(a1) */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d2w;        /* 0x048C30 move.w d2, d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)(r->d[1] & 0xFFFFu); /* 0x048C32 ext.l d1 */
    r->d[1] = r->d[1] << 8;                         /* 0x048C34 lsl.l #$8, d1 */
    d3w = (uint16_t)(rd32(m, a1 + 0x10u) >> 8);     /* 0x048C36 move.l $10(a1),d3 ; 0x048C3A lsr.l #$8,d3 */
    d3w = (uint16_t)(d3w + 0x0100u);                /* 0x048C3C addi.w #$100, d3 */
    r->d[1] = divu_w(r->d[1], d3w);                 /* 0x048C40 divu.w d3, d1 */
    wr16(m, a1 + 0x66u, (uint16_t)r->d[1]);         /* 0x048C42 move.w d1, $66(a1) */

    push_long(m, r, 0x00048C4Cu);                   /* 0x048C46 jsr $4b624.l */
    sGl_04B624(m, r);
    wr16(m, a1 + 0x60u, (uint16_t)r->d[0]);         /* 0x048C4C move.w d0, $60(a1) */
    wr16(m, a1 + 0x68u, (uint16_t)r->d[1]);         /* 0x048C50 move.w d1, $68(a1) */
    r->d[1] = rd32(m, a1 + 0x10u);                  /* 0x048C54 move.l $10(a1), d1 */
    r->d[1] = divu_w(r->d[1], (uint16_t)r->d[0]);   /* 0x048C58 divu.w d0, d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(0u - (uint16_t)r->d[1]); /* 0x048C5A neg.w d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)(r->d[1] & 0xFFFFu); /* 0x048C5C ext.l d1 */
    wr32(m, a1 + 0x20u, r->d[1]);                   /* 0x048C5E move.l d1, $20(a1) */
    wr8(m, a1 + 0x62u, (uint8_t)r->d[5]);           /* 0x048C62 move.b d5, $62(a1) */
    r->d[0] = 0xFFFFFFFFu;                          /* 0x048C66 moveq #$ff, d0 */
    r->a[7] += 4u;                                  /* 0x048C68 rts */
    return 0;

fail:
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0000u;    /* 0x048C6A moveq #$0, d0 */
    r->a[7] += 4u;                                  /* 0x048C6C rts */
    return 0;
}
