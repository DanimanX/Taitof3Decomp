/* ROM 0x04078C: "ascending" movement state -- bump the frame counter at
 * A4+0x6A, ease A4+0x10/A4+0x0C from a sine of the counter, then run the
 * shared 0x040A8C tick (0x030798 damage, frame pick, 0x029BD8 projection,
 * the 0x040ADC animation/sprite block) and the 0x040812 height limiter when
 * the counter overflows. */
#include "gl_auto.h"

int Gl_04078C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t w;
    uint8_t b;

    wr32(m, a4 + 0x04u, 0x00040798u);                              /* 0x04078C */
    wr8(m, a4 + 0xD4u, 0xFFu);                                     /* 0x040794 st.b */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) |
              (uint8_t)((rd8(m, a4 + 0x6Au) + 1u) & 0xFFu);        /* 0x040798/0x04079C */
    if ((int8_t)(r->d[0] & 0xFFu) >= 0) {
        /* ---- 0x0407C2: still rising ---- */
        wr8(m, a4 + 0x6Au, (uint8_t)r->d[0]);                      /* 0x0407C2 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | (r->d[0] & 0xFFu);     /* 0x0407C6 move.b d0,d1 */
        r->d[2] = rd32(m, a4 + 0x20u);                             /* 0x0407C8 */
        if ((int32_t)r->d[2] < 0) {                                /* 0x0407CC bpl */
            wr32(m, a4 + 0x20u, rd32(m, a4 + 0x20u) + 0x80u);      /* 0x0407CE */
            r->d[2] = rd32(m, a4 + 0x20u);                         /* 0x0407D6 */
            wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + r->d[2]);    /* 0x0407DA */
        }
        /* 0x0407DE */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[1] & 0xFFu);     /* 0x0407DE move.b d1,d0 */
        push_long(m, r, 0x0407E6u);                                /* 0x0407E0 jsr 0x009E5E */
        r->a[0] = 0x009F76u;
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x009F76u + 2u * (r->d[0] & 0xFFu));
        r->a[7] += 4u;
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);                /* 0x0407E6 asr.l #8 */
        r->d[3] = rd32(m, a4 + 0x64u);                              /* 0x0407E8 */
        r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu) *
                             (int32_t)(int16_t)(r->d[3] & 0xFFFFu)); /* 0x0407EC muls.w */
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);                /* 0x0407EE asr.l #6 */
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]);         /* 0x0407F0 */
        wr32(m, a4 + 0x1Cu, r->d[0]);                               /* 0x0407F4 */
        /* 0x0407F8 jmp 0x040A8C */
    } else {
        /* ---- 0x0407A0: counter wrapped -- drop to the falling state ---- */
        wr32(m, a4 + 0x04u, 0x00040812u);                           /* 0x0407A0 */
        wr16(m, a4 + 0x38u, 0xC000u);                               /* 0x0407A8 */
        wr16(m, a4 + 0x60u, 0xC000u);                               /* 0x0407AE */
        r->d[0] = rd32(m, a4 + 0x64u);                              /* 0x0407B4 */
        r->d[0] = 0u - r->d[0];                                     /* 0x0407B8 neg.l */
        wr32(m, a4 + 0x1Cu, r->d[0]);                               /* 0x0407BA */
        /* 0x0407BE jmp 0x040812 */
        if (rd32(m, a4 + 0x10u) >= 0x6000u) goto l_040830;          /* 0x040812/0x04081A bpl */
        if (rd32(m, a4 + 0x20u) >= 0x200u) goto l_04083E;           /* 0x04081C/0x040824 bpl */
        wr32(m, a4 + 0x20u, rd32(m, a4 + 0x20u) + 0x40u);           /* 0x040826 */
        goto l_04083E;
    l_040830:
        if ((int32_t)rd32(m, a4 + 0x20u) <= 0) goto l_040846;       /* 0x040830/0x040834 */
        wr32(m, a4 + 0x20u, rd32(m, a4 + 0x20u) - 0x40u);           /* 0x040836 */
    l_04083E:
        r->d[0] = rd32(m, a4 + 0x20u);                              /* 0x04083E */
        wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + r->d[0]);         /* 0x040842 */
    l_040846:
        r->d[0] = rd32(m, a4 + 0x1Cu);                              /* 0x040846 */
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]);         /* 0x04084A */
        /* 0x04084E jmp 0x0409BA (no capture reaches it yet, not counted) */
        return -1;
    }

    /* ---- shared tail: ROM 0x040A8C ---- */
    push_long(m, r, 0x040A92u);                                    /* 0x040A8C jsr 0x030798 */
    if (Gl_030798(m, r) < 0) return -1;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu);       /* 0x040A92 */
    if ((r->d[1] & 0xFFFFu) != 0u) {                               /* 0x040A94 beq */
        w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[0]);    /* 0x040A96 */
        wr16(m, a4 + 0x36u, w);
        if ((int16_t)w < 0) return -1;                              /* 0x040A9A -> 0x040D74 */
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0) {                     /* 0x040A9E/0x040AA2 */
            wr16(m, a4 + 0x3Au, 1u);                                /* 0x040AA4 */
        }
    }
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);        /* 0x040AAA */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x3Au);        /* 0x040AAE */
    if ((int16_t)(r->d[0] & 0xFFFFu) >= 0) {                        /* 0x040AB2 bmi */
        r->d[0] = (r->d[0] & 0xFFFF0000u) |
                  (uint16_t)((r->d[0] & 0xFFFFu) - 1u);             /* 0x040AB4 subq.w */
        wr16(m, a4 + 0x3Au, (uint16_t)r->d[0]);                     /* 0x040AB6 */
        if ((int16_t)(r->d[0] & 0xFFFFu) >= 0) {                    /* 0x040ABA bmi */
            r->d[3] = 2u;                                           /* 0x040ABC moveq #2 */
        }
    }
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x6Au);         /* 0x040ABE move.b */
    r->d[5] = (r->d[5] & 0xFFFF0000u) |
              (uint16_t)(((r->d[5] & 0xFFu) + 8u) & 0xFFu);         /* 0x040AC2 addq.b */
    r->d[5] = (r->d[5] & 0xFFFF0000u) |
              (uint16_t)((int16_t)(r->d[5] & 0xFFu) >> 4);          /* 0x040AC4 asr.w #4 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | ((r->d[5] & 0xFFFFu) & 0x000Fu); /* 0x040AC6 */
    r->d[0] = rd32(m, a4 + 0x08u);                                  /* 0x040ACA */
    r->d[1] = rd32(m, a4 + 0x0Cu);                                  /* 0x040ACE */
    r->d[2] = rd32(m, a4 + 0x10u);                                  /* 0x040AD2 */
    r->a[0] = 0x000C0EA4u;                                          /* 0x040AD6 lea */

    /* ---- ROM 0x040ADC (inlined: it is not translated yet) ---- */
    push_long(m, r, 0x040AE2u);                                     /* 0x040ADC jsr 0x029BD8 */
    if (Gl_029BD8(m, r) < 0) return -1;
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);                         /* 0x040AE2 */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);                         /* 0x040AE6 */
    push_long(m, r, r->a[0]);                                       /* 0x040AEA movem.l d3-d6/a0 */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, 0x040AF2u);                                     /* 0x040AEE jsr 0x040DBC */
    b = (uint8_t)(rd8(m, a4 + 0x6Au) + 8u);                         /* 0x040DBC/0x040DC0 */
    b = (uint8_t)((int8_t)b >> 4);                                  /* 0x040DC2 asr.b #4 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ((r->d[0] & 0xFFFFu) & 0x000Fu); /* 0x040DC4 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) |
              rd16(m, 0x040DE4u + 2u * (r->d[0] & 0xFFFFu));        /* 0x040DC8 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) |
              rd16(m, 0x040E04u + 2u * (r->d[0] & 0xFFFFu));        /* 0x040DCE */
    r->d[1] = (uint32_t)(int32_t)(int16_t)(r->d[1] & 0xFFFFu);      /* 0x040DD4 ext.l */
    r->d[0] = 0u;                                                   /* 0x040DD6 moveq #0 */
    r->a[3] = a4 + 0xE0u;                                           /* 0x040DD8 lea */
    push_long(m, r, 0x040DE2u);                                     /* 0x040DDC jsr 0x047E10 */
    r->d[0] = r->d[0] + rd32(m, a4 + 0x08u);                        /* 0x047E10 */
    r->d[1] = r->d[1] + rd32(m, a4 + 0x0Cu);                        /* 0x047E14 */
    r->d[2] = rd32(m, a4 + 0x10u);                                  /* 0x047E18 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);        /* 0x047E1C */
    if (Gl_047E32(m, r) < 0) return -1;
    r->a[7] += 4u;                                                  /* 0x040DE2 rts */
    r->d[3] = rd32(m, r->a[7] + 0u);                                /* 0x040AF2 movem.l (a7)+ */
    r->d[4] = rd32(m, r->a[7] + 4u);
    r->d[5] = rd32(m, r->a[7] + 8u);
    r->d[6] = rd32(m, r->a[7] + 12u);
    r->a[0] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | (r->d[4] & 0xFFu);          /* 0x040AF6 move.b d4,d7 */
    r->d[0] = rd32(m, a4 + 0x08u);                                  /* 0x040AF8 */
    r->d[1] = rd32(m, a4 + 0x0Cu);                                  /* 0x040AFC */
    r->d[2] = rd32(m, a4 + 0x10u);                                  /* 0x040B00 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);        /* 0x040B04 */
    push_long(m, r, 0x040B0Eu);                                     /* 0x040B08 jsr 0x02B310 */
    if (Gl_02B310(m, r) < 0) return -1;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x24u);        /* 0x040B0E */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x26u);        /* 0x040B12 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (r->d[7] & 0xFFu);          /* 0x040B16 move.b d7,d4 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 6u;                         /* 0x040B18 move.w #6,d2 */
    push_long(m, r, 0x040B22u);                                     /* 0x040B1C jsr 0x03058A */
    if (Gl_03058A(m, r) < 0) return -1;
    r->d[0] = rd32(m, a4 + 0x3Cu);                                  /* 0x040B22 */
    r->d[0] = r->d[0] & 0xFF00FF00u;                                /* 0x040B26 andi.l */
    wr8(m, a4 + 0xD0u, (r->d[0] == 0u) ? 0x00u : 0xFFu);            /* 0x040B2C sne.b */
    r->a[7] += 4u;                                                  /* 0x040B30 rts */
    (void)a5;
    return 0;
}
