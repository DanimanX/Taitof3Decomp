/* ROM 0x0C98EC: spawn a helper/clone in the first free of 4 slots at A5-0x43B8
 * (A5+0x6EB0 handler table -> 0x0BFD14) using descriptor A2, D5, and player A1;
 * initializes palette via 0x0BF870 (Line-A 0xA01F -> 0x0ED85C) and updates BGM/timers.
 * Stack: the movem.l saves use the helper's bit order (D0 = bit 0), 0x0BF870's d0/a0
 * save is written A0-first, and the Line-A/handler frames are reproduced. */
#include "bb_auto.h"

static int line_a_a01f(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t frame_a6;
    uint32_t sv_a0 = r->a[0], sv_a6 = r->a[6];

    r->a[7] -= 8u;                                     /* 68020 format-0 exception frame */
    wr16(m, r->a[7] + 0u, 0x2700u);                    /* SR at the trap (supervisor, IPL 7) */
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                            /* 0x0EA2BC link.w a6,#0 */
    frame_a6 = r->a[7];
    r->a[6] = frame_a6;
    r->a[7] -= 8u;                                     /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, sv_a0);
    r->d[0] = 0x0000001Fu;                             /* 0x0EA2C8-0x0EA2D0 */
    push_long(m, r, 0x000EA2DAu);                      /* 0x0EA2D4 jsr 0x0ED85C */
    if (Bb_0ED85C(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, frame_a6 - 8u);                  /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = sv_a0;
    r->a[6] = rd32(m, frame_a6);                       /* 0x0EA2E0 unlk a6 */
    r->a[7] = frame_a6 + 12u;                          /* 0x0EA2E2 rte */
    return 0;
}

/* ROM 0x0BF870: initialize spawned helper object A6 fields and queue palette
 * DMA jobs via Line-A 0xA01F. */
static int h_0BF870(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5], a6 = r->a[6];
    uint32_t sv_d0 = r->d[0], sv_a0 = r->a[0];
    uint32_t src;

    push_long(m, r, sv_a0);                            /* 0x0BF870 movem.l d0/a0,-(a7) */
    push_long(m, r, sv_d0);
    wr8(m, a6 + 0x22u, 0u);                            /* 0x0BF874 */
    wr8(m, a6 + 0x23u, 0u);                            /* 0x0BF878 */
    wr32(m, a6 + 0x24u, 0u);                           /* 0x0BF87C */
    wr32(m, a6 + 0x28u, 0u);                           /* 0x0BF880 */
    wr16(m, a6 + 0x2Cu, 0u);                           /* 0x0BF884 */
    wr16(m, a6 + 0x2Eu, 0u);                           /* 0x0BF888 */
    wr8(m, a6 + 0x30u, 0u);                            /* 0x0BF88C */
    wr8(m, a6 + 0x31u, 0u);                            /* 0x0BF890 */
    wr8(m, a6 + 0x32u, 0u);                            /* 0x0BF894 */
    wr8(m, a6 + 0x33u, 0u);                            /* 0x0BF898 */
    wr8(m, a6 + 0x34u, 0u);                            /* 0x0BF89C */
    wr8(m, a6 + 0x35u, 0u);                            /* 0x0BF8A0 */
    wr16(m, a6 + 4u, 0x0014u);                         /* 0x0BF8A4 */
    wr16(m, a6 + 0x10u, 0u);                           /* 0x0BF8AA */
    wr16(m, a6 + 0x12u, 0x0100u);                      /* 0x0BF8B0 */
    wr8(m, a6 + 0x0Eu, 0x76u);                         /* 0x0BF8B6 */
    wr16(m, a6 + 0x18u, 0x3939u);                      /* 0x0BF8BC */
    wr16(m, a6 + 0x12u, 0xFE00u);                      /* 0x0BF8C2 */
    wr8(m, a6 + 0x22u, 0u);                            /* 0x0BF8C8 */
    wr8(m, a6 + 0x23u, 0u);                            /* 0x0BF8CC */
    wr8(m, a6 + 0x32u, 0u);                            /* 0x0BF8D0 */
    wr32(m, a6 + 0x28u, 0x00008000u);                  /* 0x0BF8D4 */
    wr16(m, a6 + 0x2Cu, 0x0060u);                      /* 0x0BF8DC */
    wr16(m, a6 + 0x2Eu, 0x0060u);                      /* 0x0BF8E2 */
    wr8(m, a6 + 0x30u, 0u);                            /* 0x0BF8E8 */
    wr8(m, a6 + 0x31u, 0u);                            /* 0x0BF8EC */
    wr8(m, a6 + 0x34u, 0u);                            /* 0x0BF8F0 */
    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x80u)); /* 0x0BF8F4 */

    if (rd8(m, a5 - 0x326Eu) == 0u) {                  /* 0x0BF8FA */
        push_long(m, r, 0x000BF994u);                  /* 0x0BF900 */
        push_long(m, r, 0x00446D80u);                  /* 0x0BF906 */
        push_word(m, r, 0x0020u);                      /* 0x0BF90C */
        push_word(m, r, 4u);                           /* 0x0BF910 */
        push_word(m, r, 4u);                           /* 0x0BF914 */
        push_word(m, r, 4u);                           /* 0x0BF918 */
        if (line_a_a01f(m, r, 0x000BF920u) < 0)        /* 0x0BF91C dc.w $a01f */
            return -1;
        r->a[7] += 0x10u;                              /* 0x0BF920 */
    } else {
        /* 0x0BF926 (no capture reaches it yet, not counted) */
        uint16_t d0 = rd16(m, a5 + 0x0104u);
        r->d[0] = set_word(r->d[0], d0);
        src = rd32(m, 0x000BF978u + (uint32_t)((int32_t)(int16_t)d0 * 4));
        r->a[0] = src;
        push_long(m, r, src);
        push_long(m, r, 0x00446D80u);
        push_word(m, r, 0x0020u);
        push_word(m, r, 4u);
        push_word(m, r, 4u);
        push_word(m, r, 4u);
        if (line_a_a01f(m, r, 0x000BF94Eu) < 0)
            return -1;
        r->a[7] += 0x10u;
        push_long(m, r, src);
        push_long(m, r, 0x00447580u);
        push_word(m, r, 0x0020u);
        push_word(m, r, 4u);
        push_word(m, r, 4u);
        push_word(m, r, 4u);
        if (line_a_a01f(m, r, 0x000BF96Eu) < 0)
            return -1;
        r->a[7] += 0x10u;
    }
    r->d[0] = sv_d0;                                   /* 0x0BF972 movem.l (a7)+,d0/a0 */
    r->a[0] = sv_a0;
    r->a[7] = sp + 4u;                                 /* 0x0BF976 rts */
    return 0;
}

int Bb_0C98EC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_d2 = r->d[2], sv_d3 = r->d[3];
    uint32_t sv_a0 = r->a[0], sv_a1 = r->a[1], sv_a2 = r->a[2], sv_a3 = r->a[3];
    uint32_t sv_a6 = r->a[6];
    uint32_t a0 = a5 - 0x43B8u;                        /* 0x0C98F0 */
    uint32_t a3 = a5 + 0x6EB0u;                        /* 0x0C98F4 */
    uint16_t d0 = 3u;                                  /* 0x0C98F8 */

    push_movem(m, r, 0x4F0Fu);                         /* 0x0C98EC movem.l d0-d3/a0-a3/a6,-(a7) */
    for (;;) {
        if (!(rd8(m, a0) & 0x80u)) {                   /* 0x0C98FA */
            uint16_t d1;
            wr32(m, a0, 0u);                           /* 0x0C9902 */
            wr8(m, a0, 0x8Cu);                         /* 0x0C9904 */
            d1 = (uint16_t)rd8(m, sv_a2) << 3;         /* 0x0C9908-0x0C990C */
            wr16(m, a0 + 6u, d1);                      /* 0x0C990E */
            d1 = (uint16_t)rd8(m, sv_a2 + 1u) << 3;    /* 0x0C9912-0x0C9918 */
            wr16(m, a0 + 0x0Au, d1);                   /* 0x0C991A */
            d1 = rd8(m, sv_a2 + 2u);                   /* 0x0C991E-0x0C9920 */
            if ((uint8_t)d1 != 0u)                     /* 0x0C9924 */
                wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x02u)); /* 0x0C9928 */
            wr16(m, a0 + 4u, 0x000Au);                 /* 0x0C992C */
            wr8(m, a0 + 0x0Eu, 0u);                    /* 0x0C9932 */

            r->a[0] = a0;
            r->a[3] = a3;
            r->a[6] = a0;                              /* 0x0C9938 */
            r->d[0] = (sv_d0 & 0xFFFF0000u) | d0;
            r->d[1] = d1;                              /* moveq #0,d1 cleared the whole long */
            push_movem(m, r, 0x0FFFu);                 /* 0x0C993A movem.l d0-d7/a0-a3,-(a7) */
            push_long(m, r, 0x000C9944u);              /* 0x0C993E jsr $bf870 */
            if (h_0BF870(m, r) < 0)
                return -1;
            r->a[7] += 48u;                            /* 0x0C9944 movem.l (a7)+,d0-d7/a0-a3 */

            wr8(m, a0 + 0x36u, (uint8_t)r->d[5]);      /* 0x0C9948 */
            wr32(m, a0 + 0x3Cu, sv_a1);                /* 0x0C994C */
            wr32(m, a3, 0x000BFD14u);                  /* 0x0C9950 */
            if (!(rd8(m, a5 + 0x6EC5u) & 0x01u)) {     /* 0x0C9956 */
                wr16(m, a5 + 0x6ED6u, rd16(m, a5 + 0x20C4u)); /* 0x0C995E */
                d1 = rd16(m, a5 + 0x00F8u);            /* 0x0C9964 */
                r->d[1] = set_word(r->d[1], d1);
                if (d1 == rd16(m, a5 + 0x01E2u)) {     /* 0x0C9968 */
                    if (rd8(m, a5 + 0x6ED8u) != 0u) {  /* 0x0C996E */
                        /* 0x0C9974 (no capture reaches it yet, not counted) */
                        if (rd8(m, a5 + 0x021Cu) == 0u || rd8(m, a5 - 0x326Bu) == 2u) {
                            wr16(m, a5 + 0x20C8u, 0xFFFFu);
                            push_long(m, r, 0x000C998Eu);
                            if (Bb_045B5C(m, r) < 0)
                                return -1;
                        }
                    } else {
                        d1 = rd16(m, 0x000C9A0Eu + (uint32_t)((int32_t)(int16_t)rd16(m, a5 + 0x00F6u) * 2)); /* 0x0C9990-0x0C9994 */
                        r->d[1] = set_word(r->d[1], d1);
                        if (rd8(m, a5 - 0x7E62u) != 0u || rd8(m, a5 + 0x021Cu) == 0u ||
                            rd8(m, a5 - 0x326Bu) == 2u || d1 == 0x008Bu) { /* 0x0C999C-0x0C99BA */
                            wr16(m, a5 - 0x32B4u, d1); /* 0x0C99BC */
                            push_word(m, r, d1);       /* 0x0C99C0 */
                            push_long(m, r, 0x000C99C8u); /* 0x0C99C2 jsr $f42e6 */
                            if (Bb_0F42E6(m, r) < 0)
                                return -1;
                            r->a[7] += 2u;             /* 0x0C99C8 */
                        }
                        wr16(m, a5 + 0x21D8u, rd16(m, a5 + 0x20C4u)); /* 0x0C99CA */
                        wr16(m, a5 + 0x20C4u, 0xFFFFu); /* 0x0C99D0 */
                    }
                }
            }
            if (rd8(m, a5 + 0x021Cu) == 0u || rd8(m, a5 - 0x326Bu) == 2u) { /* 0x0C99D6-0x0C99E2 */
                wr16(m, a5 + 0x20C8u, 0x0096u);        /* 0x0C99E4 */
                push_long(m, r, 0x000C99F0u);          /* 0x0C99EA jsr $45b5c */
                if (Bb_045B5C(m, r) < 0)
                    return -1;
            }
            wr8(m, a5 + 0x6EC5u, (uint8_t)(rd8(m, a5 + 0x6EC5u) | 0x01u)); /* 0x0C99F0 */
            wr16(m, a5 + 0x6EC6u, 0x00F0u);            /* 0x0C99F6 */
            break;
        }
        a0 += 0x40u;                                   /* 0x0C99FE */
        a3 += 4u;                                      /* 0x0C9A02 */
        d0 = (uint16_t)(d0 - 1u);                      /* 0x0C9A04 */
        if (d0 == 0xFFFFu)
            break;
    }

    r->d[0] = sv_d0;                                   /* 0x0C9A08 movem.l (a7)+,d0-d3/a0-a3/a6 */
    r->d[1] = sv_d1;
    r->d[2] = sv_d2;
    r->d[3] = sv_d3;
    r->a[0] = sv_a0;
    r->a[1] = sv_a1;
    r->a[2] = sv_a2;
    r->a[3] = sv_a3;
    r->a[6] = sv_a6;
    r->a[7] = sp + 4u;                                 /* 0x0C9A0C rts */
    return 0;
}
