/* ROM 0x0436B6, 0x04373E: ending/attract screen task body (runs inside task 0x03F906): sets up palette
 * and layers, spawns tasks 0x0437D2/0x04389E/0x043742 (id 3), fades the line RAM out (0x00A8FE),
 * waits until $139F|$13A1(a5) is set, fades back in (0x00A974), kills the id-3 tasks (jsr $b56)
 * and returns to 0x03F9BE in 0x03F906. Verified by segments (resume PCs 0x0436B6, 0x0436EA,
 * 0x043714, 0x043724, 0x00A9E2 when the fade was called from 0x043730).
 * ROM 0x04373E: Ghidra's separate entry for the addq.l #2,a7 ; rts after the jsr $b56 (task 3)
 * inside this routine (covered by this translation).
 */
#include "kk_auto.h"

static int wait_frame(const f3mem_t *m, f3regs_t *r, uint32_t next)
{
    push_word(m, r, 1u);
    push_long(m, r, next);
    r->pc = 0x000A86u;
    return 0;
}

/* ROM 0x040E46: retry Kk_0027FA until it succeeds (yields on failure). */
static int sKk_040E46(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00040E4Au);                                  /* 0x040E46 jsr $27fa.w */
    if (Kk_0027FA(m, r) < 0) {
        return -1;
    }
    if (r->d[1] == 0u) {                                           /* 0x040E4A beq.b $40e58 */
        r->a[7] += 4u;                                             /* 0x040E58 rts */
        return 0;
    }
    push_word(m, r, 1u);                                           /* 0x040E4C move.w #$1,-(a7) */
    push_long(m, r, 0x00040E54u);                                  /* 0x040E50 jsr $a86.w */
    r->pc = 0x000A86u;
    return 1;
}

/* ROM 0x00A8FE / 0x00A974: one pass of the line-RAM fade (darken / brighten) at 0x626200 + (A5-0x7EF8).
 * resume != 0: continue after its jsr $A86 (0x00A964 / 0x00A9E2); returns 1 after its rts. */
static int fade(const f3mem_t *m, f3regs_t *r, int brighten, int resume)
{
    if (!resume) {
        r->d[3] = 0u;                                              /* 0x00A8FE / 0x00A974 moveq #0,d3 */
        r->d[4] = 0xFu;                                            /* 0x00A900 / 0x00A976 moveq #$f,d4 */
        r->d[5] = set_word(r->d[5], 0x1Fu);                        /* 0x00A902 / 0x00A978 move.w #$1f,d5 */
    } else {
        r->a[7] += 2u;                                             /* 0x00A964 / 0x00A9E2 addq.l #2,a7 */
        if ((uint16_t)r->d[4] != 0u) {                             /* 0x00A966 / 0x00A9E4 tst.w d4 ; beq */
            r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] + 1u)); /* 0x00A96A / 0x00A9E8 addq.w #1,d3 */
            r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] - 1u)); /* 0x00A96C / 0x00A9EA subq.w #1,d4 */
        }
        r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - 1u));     /* 0x00A96E / 0x00A9EC dbra d5 */
        if ((uint16_t)r->d[5] == 0xFFFFu) {
            r->a[7] += 4u;                                         /* 0x00A972 / 0x00A9F0 rts */
            return 1;
        }
    }

    uint32_t address = 0x626200u + (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u); /* 0x00A906..0x00A90C / 0x00A97C..0x00A982 */
    for (int row = 6; row >= 0; row--) {                           /* 0x00A910 / 0x00A986 moveq #6,d6 ; 0x00A958 / 0x00A9D6 dbra d6 */
        for (int column = 15; column >= 0; column--) {             /* 0x00A912..0x00A93E / 0x00A988..0x00A9B8 */
            if (column <= (int16_t)r->d[3]) {                      /* cmp.w d3,d7 ; bgt */
                uint16_t value = rd16(m, address);                 /* move.w (a0),d1 */
                if (value != (brighten ? 0xFFFFu : 0u)) {
                    const int first_half = row == 6 && column > 7;
                    if (!first_half || value != (brighten ? 0x0FFFu : 0x00F0u)) {
                        const uint16_t step = first_half ? 0x0101u : 0x1111u;
                        value = (uint16_t)(brighten ? value + step : value - step);
                        wr16(m, address, value);                   /* move.w d1,(a0) */
                    }
                }
                r->d[1] = set_word(r->d[1], value);
            }
            address += 2u;                                         /* addq.w #2,a0 */
        }
        for (int column = 15; column >= 0; column--) {             /* 0x00A942..0x00A954 / 0x00A9BC..0x00A9D2 */
            if (column >= (int16_t)r->d[4]) {                      /* cmp.w d4,d7 ; blt */
                uint16_t value = rd16(m, address);
                if (value != (brighten ? 0xFFFFu : 0u)) {
                    value = (uint16_t)(brighten ? value + 0x1111u : value - 0x1111u);
                    wr16(m, address, value);
                }
                r->d[1] = set_word(r->d[1], value);
            }
            address += 2u;
        }
    }
    r->a[0] = address;
    r->d[6] = 0xFFFFu;
    r->d[7] = 0xFFFFu;
    return wait_frame(m, r, brighten ? 0x00A9E2u : 0x00A964u);     /* 0x00A95C..0x00A960 / 0x00A9DA..0x00A9DE */
}

int Kk_0436B6(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint8_t d0b;
    uint32_t ra;

    switch (r->pc) {
    case 0x043736u: goto L_043736;
    case 0x04371Cu: goto wait_input;
    case 0x0436CEu: goto L_0436CE;
    case 0x0436B6u: goto L_0436B6;
    case 0x0436EAu: goto L_0436EA;
    case 0x043714u: goto L_043714;
    case 0x043724u: goto L_043724;
    case 0x00A964u:
        goto L_00A964;
    case 0x00A9E2u:
        goto L_00A9E2;
    case 0x040E54u:
        r->a[7] += 2u;                                             /* 0x040E54 addq.l #$2,a7 ; 0x040E56 bra.b $40e46 */
        goto L_040E46;
    default: return -1;
    }

L_0436B6:
    r->d[4] = 0x00004060u;                                         /* 0x0436B6 move.l #$4060,d4 */
    push_long(m, r, 0x000436C0u);                                  /* 0x0436BC jsr $43940(pc) */
    if (Kk_043940(m, r) < 0)
        return -1;
    r->d[0] = 0x0C60001Fu;                                         /* 0x0436C0 move.l #$c60001f,d0 */
    r->a[0] = 0x0003EF6Cu;                                         /* 0x0436C6 lea.l $3ef6c(pc),a0 */
    push_long(m, r, 0x000436CEu);                                  /* 0x0436CA jsr $40e46(pc) */
L_040E46:
    ra = rd32(m, r->a[7]);
    switch (sKk_040E46(m, r)) {
    case 0: break;
    case 1: return 0;                                              /* the queue is full: yielded, the task resumes at 0x040E54 */
    default: return -1;
    }
    if (ra != 0x000436CEu) { r->pc = ra; return 0; }               /* called from elsewhere */
L_0436CE:
    push_long(m, r, 0x000436D2u);                                  /* 0x0436CE jsr $4395e(pc) */
    if (Kk_04395E(m, r) < 0)
        return -1;
    push_long(m, r, 0x000437D2u);                                  /* 0x0436D2 move.l #$437d2,-(a7) */
    push_word(m, r, 3u);                                           /* 0x0436D8 move.w #$3,-(a7) */
    push_long(m, r, 0x000436E0u);                                  /* 0x0436DC jsr $c56.w */
    if (Kk_000C56(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                 /* 0x0436E0 addq.l #$6,a7 */
    return wait_frame(m, r, 0x000436EAu);                          /* 0x0436E2..0x0436E6 jsr $a86.w */

L_0436EA:
    r->a[7] += 2u;                                                 /* 0x0436EA addq.l #$2,a7 */
    push_long(m, r, 0x0004389Eu);                                  /* 0x0436EC move.l #$4389e,-(a7) */
    push_word(m, r, 3u);                                           /* 0x0436F2 move.w #$3,-(a7) */
    push_long(m, r, 0x000436FAu);                                  /* 0x0436F6 jsr $c56.w */
    if (Kk_000C56(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                 /* 0x0436FA addq.l #$6,a7 */
    push_long(m, r, 0x00043742u);                                  /* 0x0436FC move.l #$43742,-(a7) */
    push_word(m, r, 3u);                                           /* 0x043702 move.w #$3,-(a7) */
    push_long(m, r, 0x0004370Au);                                  /* 0x043706 jsr $c56.w */
    if (Kk_000C56(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                 /* 0x04370A addq.l #$6,a7 */
    return wait_frame(m, r, 0x00043714u);                          /* 0x04370C..0x043710 jsr $a86.w */

L_043714:
    r->a[7] += 2u;                                                 /* 0x043714 addq.l #$2,a7 */
    push_long(m, r, 0x0004371Cu);                                  /* 0x043716 jsr $a8fe.l */
    return fade(m, r, 0, 0);

L_00A964:
    ra = rd32(m, r->a[7] + 2u);
    if (fade(m, r, 0, 1) == 0)
        return 0;
    if (ra != 0x0004371Cu) { r->pc = ra; return 0; }               /* fade called from elsewhere */
wait_input:
    return wait_frame(m, r, 0x00043724u);                          /* 0x04371C..0x043720 jsr $a86.w */

L_043724:
    r->a[7] += 2u;                                                 /* 0x043724 addq.l #$2,a7 */
    d0b = (uint8_t)(rd8(m, a5 + 0x139Fu) | rd8(m, a5 + 0x13A1u));  /* 0x043726..0x04372A move.b/or.b */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    if (d0b == 0u)                                                 /* 0x04372E beq.b $4371c */
        goto wait_input;
    push_long(m, r, 0x00043736u);                                  /* 0x043730 jsr $a974.l */
    return fade(m, r, 1, 0);

L_00A9E2:
    ra = rd32(m, r->a[7] + 2u);
    if (fade(m, r, 1, 1) == 0)
        return 0;
    if (ra != 0x00043736u) { r->pc = ra; return 0; }               /* fade called from elsewhere */
L_043736:
    push_word(m, r, 3u);                                           /* 0x043736 move.w #$3,-(a7) */
    push_long(m, r, 0x0004373Eu);                                  /* 0x04373A jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0)
        return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                 /* 0x04373E addq.l #$2,a7 */
    r->pc = rd32(m, r->a[7]);                                      /* 0x043740 rts, into task 0x03F906 (0x03F9BE) */
    r->a[7] += 4u;
    return 0;
}
