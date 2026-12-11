/* ROM 0x046852: detach/retract the wing shadow part, arm 0x046876 countdown, and run 0x046514..0x0466BC. */
#include "gl_auto.h"

/* ROM 0x04652C: integrate shadow motion, test collisions and draw the object. */
static int shadow_frame(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    for (unsigned i = 0; i < 3u; ++i) {                                /* 0x04652C movem.l $154(a4), d0-d2 ; add.l d_i, $148+4i(a4) */
        r->d[i] = rd32(m, a4 + 0x154u + 4u * i);
        wr32(m, a4 + 0x148u + 4u * i, rd32(m, a4 + 0x148u + 4u * i) + r->d[i]);
    }

    if ((int16_t)rd16(m, a4 + 0x13Au) < 0)                              /* 0x04653E tst.w $13a(a4) ; 0x046542 bmi.w $46636 */
        goto draw;
    if (rd32(m, a4 + 0x150u) != 0u)                                     /* 0x046546 tst.l $150(a4) ; 0x04654A bne.w $4660a */
        goto check_collision;
    if (rd8(m, a4 + 0x142u) != 0u)                                      /* 0x04654E tst.b $142(a4) ; 0x046552 bne.b $465ac */
        goto second_hitbox;

    r->d[2] = rd32(m, a4 + 0x148u);                                     /* 0x046554 */
    r->d[4] = rd32(m, a4 + 0x14Cu);                                     /* 0x046558 */
    r->d[3] = r->d[2];                                                  /* 0x04655C */
    r->d[5] = r->d[4];                                                  /* 0x04655E */
    r->d[2] -= 0x1200u;                                                 /* 0x046560 */
    r->d[3] += 0x0800u;                                                 /* 0x046566 */
    r->d[4] -= 0x2800u;                                                 /* 0x04656C */
    r->d[5] -= 0x1000u;                                                 /* 0x046572 */
    push_long(m, r, 0x0004657Eu);                                       /* 0x046578 jsr $25676.l */
    push_long(m, r, 0x0002567Au);                                       /* 0x025676 jsr $256aa(pc) */
    if (Gl_0256AA(m, r) < 0 || Gl_025930(m, r) < 0)                     /* 0x02567A bra.w $25930 */
        return -1;

    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);                     /* 0x04657E */
    if ((uint16_t)r->d[1] != 0u) {                                      /* 0x046580 */
        if (rd8(m, a4 + 0x6Fu) == 0u) {                                 /* 0x046582 */
            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x3FFFu)); /* 0x046588 */
            w = (uint16_t)(rd16(m, a4 + 0x13Au) - (uint16_t)r->d[0]);
            wr16(m, a4 + 0x13Au, w);                                    /* 0x04658C */
            if ((int16_t)w < 0)                                         /* 0x046590 */
                return -1;                                              /* 0x0466E6 (no capture reaches it yet, not counted) */
            if ((int16_t)w <= 0x27)                                     /* 0x046594 */
                return -1;                                              /* 0x0466BE (no capture reaches it yet, not counted) */
        }
        if ((int16_t)rd16(m, a4 + 0x140u) < 0)                          /* 0x0465A0 */
            wr16(m, a4 + 0x140u, 1u);                                   /* 0x0465A6 */
    }

second_hitbox:
    r->d[2] = rd32(m, a4 + 0x148u);                                     /* 0x0465AC */
    r->d[4] = rd32(m, a4 + 0x14Cu);                                     /* 0x0465B0 */
    r->d[3] = r->d[2];                                                  /* 0x0465B4 */
    r->d[5] = r->d[4];                                                  /* 0x0465B6 */
    r->d[2] -= 0x1000u;                                                 /* 0x0465B8 */
    r->d[3] += 0x1000u;                                                 /* 0x0465BE */
    r->d[4] -= 0x1000u;                                                 /* 0x0465C4 */
    r->d[5] += 0x2600u;                                                 /* 0x0465CA */
    push_long(m, r, 0x000465D6u);                                       /* 0x0465D0 jsr $25676.l */
    push_long(m, r, 0x0002567Au);
    if (Gl_0256AA(m, r) < 0 || Gl_025930(m, r) < 0)
        return -1;

    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);                     /* 0x0465D6 */
    if ((uint16_t)r->d[1] != 0u) {                                      /* 0x0465D8 */
        if (rd8(m, a4 + 0x6Fu) == 0u) {                                 /* 0x0465DA */
            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x3FFFu)); /* 0x0465E0 */
            w = (uint16_t)(rd16(m, a4 + 0x13Au) - (uint16_t)r->d[0]);
            wr16(m, a4 + 0x13Au, w);                                    /* 0x0465E4 */
            if ((int16_t)w < 0)                                         /* 0x0465E8 */
                return -1;                                              /* 0x0466E6 (no capture reaches it yet, not counted) */
            if (rd8(m, a4 + 0x142u) == 0u && (int16_t)w <= 0x27)
                return -1;                                              /* 0x0466BE (no capture reaches it yet, not counted) */
        }
        if ((int16_t)rd16(m, a4 + 0x140u) < 0)                          /* 0x0465FE */
            wr16(m, a4 + 0x140u, 1u);                                   /* 0x046604 */
    }

check_collision:
    r->a[0] = a4 + 0x16Cu;                                              /* 0x04660A */
    push_long(m, r, 0x00046614u);                                       /* 0x04660E jsr $307f8.l */
    if (Gl_0307F8(m, r) < 0)
        return -1;
    if ((uint16_t)r->d[1] != 0u) {                                      /* 0x046614 */
        if (rd8(m, a4 + 0x6Fu) == 0u) {                                 /* 0x046616 */
            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[1] & 0x3FFFu)); /* 0x04661C */
            w = (uint16_t)(rd16(m, a4 + 0x13Au) - (uint16_t)r->d[0]);
            wr16(m, a4 + 0x13Au, w);                                    /* 0x046622 */
            if ((int16_t)w < 0)                                         /* 0x046626 */
                return -1;                                              /* 0x0466E6 (no capture reaches it yet, not counted) */
        }
        if ((int16_t)rd16(m, a4 + 0x140u) < 0)                          /* 0x04662A */
            wr16(m, a4 + 0x140u, 1u);                                   /* 0x046630 */
    }

draw:
    r->a[0] = 0x000C144Au;                                              /* 0x046636 */
    r->d[3] = 0x2Au;                                                    /* 0x04663C */
    if (rd32(m, a4 + 0x150u) != 0u)                                     /* 0x04663E */
        r->d[3] = 0x30u;                                                /* 0x046644 */
    w = rd16(m, a4 + 0x140u);                                           /* 0x046646 */
    if ((int16_t)w >= 0) {                                              /* 0x04664A */
        w = (uint16_t)(w - 1u);                                         /* 0x04664C */
        wr16(m, a4 + 0x140u, w);
        if ((int16_t)w >= 0)                                            /* 0x046650 */
            r->d[3] = 2u;                                               /* 0x046652 */
    }
    r->d[5] = rd8(m, a4 + 0x142u) != 0u ? 1u : 0u;                      /* 0x046654..0x04665C */
    r->d[2] = rd32(m, a4 + 0x150u);                                     /* 0x04665E */
    if (r->d[2] == 0u) {                                                /* 0x046662 */
        r->d[0] = rd32(m, a4 + 0x148u);                                 /* 0x046664 */
        r->d[1] = rd32(m, a4 + 0x14Cu);
        push_long(m, r, 0x00046670u);                                   /* 0x04666A jsr $2db44.l */
        if (Gl_02DB44(m, r) < 0)
            return -1;
    } else {
        r->d[0] = rd32(m, a4 + 0x148u);                                 /* 0x046672 */
        r->d[1] = rd32(m, a4 + 0x14Cu);
        push_long(m, r, 0x0004667Eu);                                   /* 0x046678 jsr $29bd8.l */
        if (Gl_029BD8(m, r) < 0)
            return -1;
    }
    wr16(m, a4 + 0x144u, (uint16_t)r->d[0]);                            /* 0x04667E */
    wr16(m, a4 + 0x146u, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x143u, (uint8_t)r->d[4]);                              /* 0x046684 */
    r->d[2] = set_word(r->d[2], rd16(m, a4 + 0x13Au));                  /* 0x046688 */
    if ((int16_t)r->d[2] < 0) {                                         /* 0x04668C */
        r->a[7] += 4u;                                                  /* 0x0466BC */
        return 0;
    }

    r->a[0] = a4 + 0x16Cu;                                              /* 0x04668E */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x144u);         /* 0x046692 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x146u);
    r->d[5] = rd32(m, a4 + 0x148u);                                     /* 0x046698 */
    r->d[6] = rd32(m, a4 + 0x14Cu);
    r->d[7] = rd32(m, a4 + 0x150u);
    if (r->d[7] == 0u)                                                  /* 0x04669E */
        return Gl_0306E6(m, r);                                         /* 0x0466A2 jmp $306e6.l */
    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);                        /* 0x0466A8 swap d2 */
    r->d[2] = set_word(r->d[2], 2u);                                    /* 0x0466AA */
    r->d[3] = set_word(r->d[3], 6u);                                    /* 0x0466AE */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x143u);            /* 0x0466B2 */
    return Gl_030446(m, r);                                             /* 0x0466B6 jmp $30446.l */
}

int Gl_046852(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr8(m, a4 + 0x174u, 0xFFu);                                         /* 0x046852 st.b $174(a4) */
    r->d[0] = rd32(m, a4 + 0x18u) + 0x180u;                             /* 0x046856 movem.l $18(a4), d0-d2 ; 0x04685C addi.l #$180, d0 */
    r->d[1] = rd32(m, a4 + 0x1Cu);
    r->d[2] = rd32(m, a4 + 0x20u);
    wr32(m, a4 + 0x154u, r->d[0]);                                      /* 0x046862 movem.l d0-d2, $154(a4) */
    wr32(m, a4 + 0x158u, r->d[1]);
    wr32(m, a4 + 0x15Cu, r->d[2]);
    wr32(m, a4 + 0x13Cu, 0x00046876u);                                  /* 0x046868 move.l #$46876, $13c(a4) */
    wr16(m, a4 + 0x170u, 0x0034u);                                      /* 0x046870 move.w #$34, $170(a4) */

    wr16(m, a4 + 0x170u, 0x0033u);                                      /* 0x046876 subq.w #$1, $170(a4) ; 0x04687A bpl.w $46514 */
    for (unsigned i = 0; i < 3u; ++i) {                                 /* 0x046514 movem.l $154(a4), d0-d2 ; asr.l #4 ; sub.l */
        uint32_t v = rd32(m, a4 + 0x154u + 4u * i);
        v -= (uint32_t)((int32_t)v >> 4);
        wr32(m, a4 + 0x154u + 4u * i, v);
    }
    return shadow_frame(m, r);
}
