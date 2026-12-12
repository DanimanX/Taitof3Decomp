/* ROM 0x00514A: game-over task. Captures end on transfer to the scheduler. */
#include "gl_auto.h"
/* ROM 0x001D58: print inline NUL-terminated string after jsr into tile RAM at A0 (stride 0x80) and advance return PC. */
static void sGl_001D58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, r->a[7]);                  /* 0x001D58 movea.l (a7), a1 */

    for (;;) {
        uint8_t ch = rd8(m, a1++);                  /* 0x001D5A move.b (a1)+, d1 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | ch;
        if (ch == 0u)                               /* 0x001D5C beq.b $1d66 */
            break;
        wr16(m, r->a[0], (uint16_t)r->d[1]);        /* 0x001D5E move.w d1, (a0) */
        r->a[0] += 0x80u;                           /* 0x001D60..0x001D64 */
    }
    r->d[0] = (a1 + 1u) & ~1u;                      /* 0x001D66..0x001D6A */
    r->a[1] = a1;
    wr32(m, r->a[7], r->d[0]);                      /* 0x001D6E move.l d0, (a7) */
    r->a[7] += 4u;                                  /* 0x001D70 rts */
}

/* ROM 0x001E50: print 2-hex-digit byte D0.b into tile RAM at A0 (stride 0x80). */
static void sGl_001E50(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t svd2 = (uint16_t)r->d[2];
    uint32_t d0 = r->d[0];
    int16_t cnt = 1;

    push_word(m, r, svd2);                          /* 0x001E50 move.w d2, -(a7) */
    push_word(m, r, (uint16_t)cnt);                 /* 0x001E52 move.w #$1, -(a7) */
    d0 = (d0 >> 8) | (d0 << 24);                    /* 0x001E56 ror.l #$8, d0 */
    do {
        d0 = (d0 << 4) | (d0 >> 28);                /* 0x001E74 rol.l #$4, d0 */
        r->d[2] = set_word(r->d[2], (uint16_t)(d0 & 0xFu)); /* 0x001E76..0x001E78 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, 0x00001E90u + (r->d[2] & 0xFFFFu)); /* 0x001E7C */
        wr16(m, r->a[0], (uint16_t)r->d[1]);        /* 0x001E80 move.w d1, (a0) */
        r->a[0] += 0x80u;                           /* 0x001E82 lea.l $80(a0), a0 */
        cnt--;                                      /* 0x001E86 subq.w #$1, (a7) */
        wr16(m, r->a[7], (uint16_t)cnt);
    } while (cnt >= 0);                             /* 0x001E88 bpl.b $1e74 */

    r->d[0] = d0;
    r->d[2] = set_word(r->d[2], svd2);              /* 0x001E8C move.w (a7)+, d2 */
    r->a[7] = sp + 4u;                              /* 0x001E8A..0x001E8E */
}

/* ROM 0x00559C: display diagnostic label + byte -(A5+0x5D9B) and yield D0 frames via 0x0014F2. */
static int sGl_00559C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    for (;;) {
        uint32_t sp = r->a[7];
        uint16_t w;

        r->a[7] = sp - 16u;                         /* 0x00559C movem.l d0-d1/a0-a1, -(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);
        wr32(m, r->a[7] + 8u, r->a[0]);
        wr32(m, r->a[7] + 12u, r->a[1]);

        r->d[1] = set_word(r->d[1], 0x4400u);       /* 0x0055A0 move.w #$4400, d1 */
        r->a[0] = 0x0061C602u;                      /* 0x0055A4 lea.l $61c602.l, a0 */
        push_long(m, r, 0x000055B0u);               /* 0x0055AA jsr $1d58.l */
        sGl_001D58(m, r);

        r->d[1] = set_word(r->d[1], 0x4600u);       /* 0x0055B6 move.w #$4600, d1 */
        r->a[0] = 0x0061C680u;                      /* 0x0055BA lea.l $61c680.l, a0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a5 - 0x5D9Bu); /* 0x0055C0 */
        push_long(m, r, 0x000055CAu);               /* 0x0055C4 jsr $1e50.l */
        sGl_001E50(m, r);

        r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x0055CA movem.l (a7)+, d0-d1/a0-a1 */
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->a[0] = rd32(m, r->a[7] + 8u);
        r->a[1] = rd32(m, r->a[7] + 12u);
        r->a[7] = sp;

        w = (uint16_t)(r->d[0] - 1u);               /* 0x0055CE subq.w #$1, d0 */
        r->d[0] = set_word(r->d[0], w);
        if ((int16_t)w < 0) {                       /* 0x0055D0 bmi.b $55e0 */
            /* 0x0055E0 rts (no capture reaches it yet, not counted) */
            r->a[7] += 4u;
            return 0;
        }
        push_word(m, r, 1u);                        /* 0x0055D2 move.w #$1, -(a7) */
        push_long(m, r, 0x000055DCu);               /* 0x0055D6 jsr $14f2.l */
        if (Gl_0014F2(m, r) < 0)
            return -1;
        if (r->pc != 0x000055DCu)
            return 0;
        /* 0x0055DC..0x0055DE (no capture reaches it yet, not counted) */
        return -1;
    }
}

/* ROM 0x005834: fade palette brightness at A5-0x7F16 (with D7 bit 31 set so 0x00559C is called on resume). */
static int sGl_005834(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d5w = rd16(m, a5 - 0x7F2Au);
    uint16_t d6w = 3u;
    uint16_t d4w;

    push_long(m, r, r->d[7]);                            /* 0x005834 movem.l d1/d4-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[1]);

    r->d[7] = 0x80000000u;                               /* 0x005838 move.l #$80000000, d7 */
    wr8(m, a5 - 0x7F14u, 0xFFu);                         /* 0x005846 st.b -$7f14(a5) */
    r->d[7] = set_word(r->d[7], 1u);                     /* 0x00584A move.w #$1, d7 */
    r->d[1] = set_word(r->d[1], d0w);                    /* 0x00584E move.w d0, d1 */

    r->d[6] = 3u;                                        /* 0x005854 moveq #$3, d6 */
    do {
        d5w = (uint16_t)((d5w << 4) | (d5w >> 12));      /* 0x005856 rol.w #$4, d5 */
        d4w = d5w & 0x000Fu;                             /* 0x005858..0x00585A */
        if (d4w < 7u)                                    /* 0x00585E..0x005862 */
            r->d[4] = d4w = 7u;                                    /* 0x005864 */
        d4w = (uint16_t)(d4w + 1u);                      /* 0x005866 add.w d7, d4 */
        if (d4w > 0x000Fu)                               /* 0x005868..0x00586C */
            r->d[4] = d4w = 0x000Fu;                               /* 0x00586E */
        d5w = (uint16_t)((d5w & 0xFFF0u) + d4w);         /* 0x005870..0x005874 */
        d6w = (uint16_t)(d6w - 1u);                      /* 0x005876 dbra d6, $5856 */
    } while (d6w != 0xFFFFu);

    r->d[4] = set_word(r->d[4], d4w);
    r->d[5] = set_word(r->d[5], d5w);
    r->d[6] = set_word(r->d[6], d6w);
    wr16(m, a5 - 0x7F16u, d5w);                          /* 0x00587A move.w d5, -$7f16(a5) */

    push_word(m, r, 1u);                                 /* 0x00587E move.w #$1, -(a7) */
    push_long(m, r, 0x00005888u);                        /* 0x005882 jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x00005888u)                            /* yielded to scheduler after Gl_0016DE cleared tasks */
        return 0;

    /* 0x005888..0x0058AC (no capture resumes past second yield yet, not counted) */
    return -1;
}

/* ROM 0x002922: clear a rectangle of diagnostic tiles. */
static void clear_tiles(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, (uint16_t)r->d[7]);                 /* 0x002922 */
    r->d[7] &= 0xFFFF0000u;                             /* 0x002924 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(r->d[1] - 1u); /* 0x002926 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] - 1u); /* 0x002928 */
    r->a[0] += 2u;                                      /* 0x00292A */
    do {
        push_long(m, r, r->a[0]);                       /* 0x00292C */
        push_word(m, r, (uint16_t)r->d[1]);             /* 0x00292E */
        do {
            r->a[0] -= 2u;
            wr16(m, r->a[0], 0u);                      /* 0x002930 */
            r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(r->d[1] - 1u); /* 0x002932 */
        } while ((uint16_t)r->d[1] != 0xFFFFu);
        r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, r->a[7]); /* 0x002936 */
        r->a[0] = rd32(m, r->a[7] + 2u);                /* 0x002938 */
        r->a[7] += 6u;
        r->a[0] += 0x80u;                               /* 0x00293A */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] - 1u); /* 0x00293E */
    } while ((uint16_t)r->d[0] != 0xFFFFu);
    r->d[7] |= rd16(m, r->a[7]);                         /* 0x002942 */
    r->a[7] += 6u;                                      /* 0x002942, 0x002944 */
}

int Gl_00514A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    if (!rd8(m, a5 - 0x5D52)) { /* 0x00514A..0x00514E */
        r->a[0] = 0x61C9C8; /* 0x005150 */
        push_long(m, r, 0x515C); /* 0x005156 */
        sGl_001D58(m, r);
        /* DATA 0x00515C-0x005165: inline GAME OVER string and terminator */
    }
    wr16(m, a5 - 0x7F38, 0); /* 0x005166 */
    wr16(m, a5 - 0x5CF2, 0); /* 0x00516A */
    wr8(m, a5 - 0x7FF4, 0); /* 0x00516E */
    wr8(m, a5 - 0x5CCD, 0); /* 0x005172 */
    wr16(m, a5 - 0x5CF4, 0); /* 0x005176 */
    push_long(m, r, 0x517E); /* 0x00517A */
    if (Gl_00442C(m, r)) return -1;
    push_long(m, r, 0x5184); /* 0x00517E */
    if (Gl_0A447C(m, r)) return -1;
    int low = (int16_t)r->d[0] < 0; /* 0x005184..0x005186 */
    r->a[0] = 0x61C03A; /* 0x00518A, 0x00523E */
    r->d[0] = 28; /* 0x005190, 0x005244 */
    r->d[1] = 20; /* 0x005192, 0x005246 */
    push_long(m, r, low ? 0x524C : 0x5198); /* 0x005194, 0x005248 */
    clear_tiles(m, r);
    push_long(m, r, low ? 0x5250 : 0x519C); /* 0x005198, 0x00524C */
    if (Gl_005AE4(m, r)) return -1;
    if (!low) {
        r->d[0] = set_word(r->d[0], 52); /* 0x00519C */
        push_long(m, r, 0x51A6); /* 0x0051A0 */
        if (sGl_00559C(m, r)) return -1;
        if (r->pc != 0x51A6) return 0;
    } else {
        r->d[0] = 2; /* 0x005250 */
        push_long(m, r, 0x5256); /* 0x005252 */
        if (sGl_005834(m, r)) return -1;
        if (r->pc != 0x5256) return 0;
    }
    /* Resumed task paths (no capture reaches them yet, not counted). */
    if (low) goto resume_low;
    /* 0x0051A6 */ push_long(m, r, 0x51AC);
    if (Gl_005A90(m, r)) return -1;
    /* 0x0051AC */ push_long(m, r, 0x51B2);
    if (Gl_0B5890(m, r)) return -1;
    /* 0x0051B2 */ r->d[0] = set_word(r->d[0], 0x8);
    /* 0x0051B6 */ push_long(m, r, 0x51BC);
    if (sGl_00559C(m, r)) return -1;
    if (r->pc != 0x51BC) return 0;
    /* 0x0051BC */ push_word(m, r, 0x6C);
    /* 0x0051C0 */ push_long(m, r, 0x51C6);
    return -1; /* unavailable Gl_0B563E */
    /* 0x0051C6 */ r->a[7] += 2u;
    /* 0x0051C8 */ push_word(m, r, 0xF);
    /* 0x0051CC */ push_long(m, r, 0x51D2);
    return -1; /* unavailable Gl_00162E */
    /* 0x0051D2 */ r->a[7] += 2u;
wait_score:
    /* 0x0051D4 */ r->d[0] = set_word(r->d[0], 0x1);
    /* 0x0051D8 */ push_long(m, r, 0x51DE);
    if (sGl_00559C(m, r)) return -1;
    if (r->pc != 0x51DE) return 0;
    /* 0x0051DE */ /* test task status */
    /* 0x0051E2 */ if (!rd16(m, a5 - 0x5CF4)) goto wait_score;
    /* 0x0051E4 */ r->d[0] = set_word(r->d[0], 0x3C);
    /* 0x0051E8 */ push_long(m, r, 0x51EE);
    if (sGl_00559C(m, r)) return -1;
    if (r->pc != 0x51EE) return 0;
    /* 0x0051EE */ r->d[0] = set_word(r->d[0], 0x6C);
    /* 0x0051F2 */ push_long(m, r, 0x51F6);
    return -1; /* unavailable Gl_005A5A */
    /* 0x0051F6 */ push_word(m, r, 0x0);
    /* 0x0051FA */ push_word(m, r, r->d[0]);
    /* 0x0051FC */ push_word(m, r, 0x37);
    /* 0x005200 */ push_word(m, r, 0x6C);
    /* 0x005204 */ push_long(m, r, 0x520A);
    return -1; /* unavailable Gl_0B594C */
    /* 0x00520A */ r->a[7] += 8u;
    /* 0x00520C */ r->d[0] = set_word(r->d[0], 0x4B);
    /* 0x005210 */ push_long(m, r, 0x5216);
    if (sGl_00559C(m, r)) return -1;
    if (r->pc != 0x5216) return 0;
    /* 0x005216 */ r->d[0] = 0x2;
    /* 0x005218 */ push_long(m, r, 0x521C);
    if (sGl_005834(m, r)) return -1;
    if (r->pc != 0x521C) return 0;
    /* 0x00521C */ r->d[0] = set_word(r->d[0], 0x12);
    /* 0x005220 */ push_long(m, r, 0x5226);
    if (sGl_00559C(m, r)) return -1;
    if (r->pc != 0x5226) return 0;
    /* 0x005226 */ push_word(m, r, 0x6C);
    /* 0x00522A */ push_long(m, r, 0x5230);
    if (Gl_0B57D2(m, r)) return -1;
    /* 0x005230 */ r->a[7] += 2u;
    /* 0x005232 */ r->d[0] = set_word(r->d[0], 0x8);
    /* 0x005236 */ push_long(m, r, 0x523C);
    if (sGl_00559C(m, r)) return -1;
    if (r->pc != 0x523C) return 0;
    /* 0x00523C */ goto cleanup;
resume_low:
    /* 0x005256 */ r->d[0] = set_word(r->d[0], 0x12);
    /* 0x00525A */ push_long(m, r, 0x5260);
    if (sGl_00559C(m, r)) return -1;
    if (r->pc != 0x5260) return 0;
    /* 0x005260 */ push_long(m, r, 0x5266);
    if (Gl_005A90(m, r)) return -1;
    /* 0x005266 */ push_long(m, r, 0x526C);
    if (Gl_0B5890(m, r)) return -1;
    /* 0x00526C */ r->d[0] = set_word(r->d[0], 0x8);
    /* 0x005270 */ push_long(m, r, 0x5276);
    if (sGl_00559C(m, r)) return -1;
    if (r->pc != 0x5276) return 0;
cleanup:
    /* 0x005276 */ push_long(m, r, 0x527C);
    if (Gl_0016DE(m, r)) return -1;
    /* 0x00527C */ push_long(m, r, 0x5282);
    if (Gl_0B5890(m, r)) return -1;
    /* 0x005282 */ wr16(m, a5 - 0x7F38, 0);
    /* 0x005286 */ wr16(m, a5 - 0x5CF2, 0);
    /* 0x00528A */ push_long(m, r, 0x528E);
    if (Gl_0028AE(m, r)) return -1;
    /* 0x00528E */ push_word(m, r, 0x1);
    /* 0x005292 */ push_long(m, r, 0x5298);
    if (Gl_0014F2(m, r)) return -1;
    if (r->pc != 0x5298) return 0;
    /* 0x005298 */ r->a[7] += 2u;
    /* 0x00529A */ push_long(m, r, 0x529E);
    return -1; /* unavailable Gl_00275C */
    /* 0x00529E */ push_long(m, r, 0x52A2);
    return -1; /* unavailable Gl_002678 */
    /* 0x0052A2 */ push_long(m, r, 0x52A6);
    if (Gl_0008D6(m, r)) return -1;
    /* 0x0052A6 */ push_long(m, r, 0x52AA);
    if (Gl_00288C(m, r)) return -1;
    /* 0x0052AA */ wr16(m, a5 - 0x5CF4, 0);
    /* 0x0052AE */ push_word(m, r, 0x14);
    /* 0x0052B2 */ push_long(m, r, 0x52B8);
    return -1; /* unavailable Gl_00162E */
    /* 0x0052B8 */ r->a[7] += 2u;
    /* 0x0052BA */ push_long(m, r, 0x5344);
    /* 0x0052C0 */ push_word(m, r, 0x1);
    /* 0x0052C4 */ push_long(m, r, 0x52CA);
    return -1; /* unavailable Gl_00162E */
    /* 0x0052CA */ r->a[7] += 6u;
wait_task:
    /* 0x0052CC */ push_word(m, r, 0x1);
    /* 0x0052D0 */ push_long(m, r, 0x52D6);
    if (Gl_0014F2(m, r)) return -1;
    if (r->pc != 0x52D6) return 0;
    /* 0x0052D6 */ r->a[7] += 2u;
    /* 0x0052D8 */ /* test task status */
    /* 0x0052DC */ if ((int16_t)rd16(m, a5 - 0x5CF4) >= 0) goto wait_task;
    /* 0x0052DE */ push_long(m, r, 0x52E4);
    if (Gl_0016DE(m, r)) return -1;
    /* 0x0052E4 */ push_word(m, r, 0x1);
    /* 0x0052E8 */ push_long(m, r, 0x52EE);
    if (Gl_0014F2(m, r)) return -1;
    if (r->pc != 0x52EE) return 0;
    /* 0x0052EE */ r->a[7] += 2u;
    /* 0x0052F0 */ push_long(m, r, 0x52F6);
    if (Gl_00141C(m, r)) return -1;
    /* 0x0052F6 */ push_long(m, r, 0x5344);
    /* 0x0052FC */ push_word(m, r, 0x1);
    /* 0x005300 */ push_long(m, r, 0x5306);
    return -1; /* unavailable Gl_00162E */
    /* 0x005306 */ r->a[7] += 6u;
    /* 0x005308 */ push_word(m, r, 0x99);
    /* 0x00530C */ push_long(m, r, 0x5312);
    if (Gl_0014F2(m, r)) return -1;
    if (r->pc != 0x5312) return 0;
    /* 0x005312 */ r->a[7] += 2u;
    /* 0x005314 */ r->d[0] = 0x2;
    /* 0x005316 */ push_long(m, r, 0x531A);
    if (Gl_005840(m, r)) return -1;
    if (r->pc != 0x531A) return 0;
    /* 0x00531A */ push_long(m, r, 0x5320);
    if (Gl_0016DE(m, r)) return -1;
    /* 0x005320 */ push_long(m, r, 0x5324);
    if (Gl_0028AE(m, r)) return -1;
    /* 0x005324 */ push_word(m, r, 0x1);
    /* 0x005328 */ push_long(m, r, 0x532E);
    if (Gl_0014F2(m, r)) return -1;
    if (r->pc != 0x532E) return 0;
    /* 0x00532E */ r->a[7] += 2u;
    /* 0x005330 */ push_long(m, r, 0x5334);
    return -1; /* unavailable Gl_00275C */
    /* 0x005334 */ push_long(m, r, 0x5338);
    return -1; /* unavailable Gl_002678 */
    /* 0x005338 */ push_long(m, r, 0x533C);
    if (Gl_0008D6(m, r)) return -1;
    /* 0x00533C */ push_long(m, r, 0x5340);
    if (Gl_00288C(m, r)) return -1;
    /* 0x005340 */ r->pc = 0x4524; return -1;
}
