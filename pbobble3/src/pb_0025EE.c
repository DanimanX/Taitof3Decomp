/* ROM 0x0025EE: per-frame coin/service/tilt handler; ticks coin SFX, checks
 * coin chutes 1 & 2 and service switch, drives coin meter pulse outputs, and
 * updates coin lockout bits in A5-0x69C. */
#include "pb_auto.h"

/* ROM 0x002488: append byte arg (SP+4) to 128-byte ring buffer at A5-0x24B0. */
static void helper_002488(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0 = a5 - 0x24B0u;
    uint16_t d0 = rd16(m, a5 - 0x2430u);

    r->a[0] = a0;                               /* 0x002488 */
    wr8(m, a0 + (uint32_t)(int32_t)(int16_t)d0, rd8(m, sp + 4u)); /* 0x002490 */
    d0 = (uint16_t)(d0 + 1u);                   /* 0x002496 */
    if (d0 == 0x0080u) {                        /* 0x002498 */
        d0 = 0u;                                /* 0x00249E */
        r->d[0] = 0u;
    } else {
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    }
    if (d0 == rd16(m, a5 - 0x242Eu)) {          /* 0x0024A0 */
        r->d[0] = 0u;                           /* 0x0024A6 */
    } else {
        wr16(m, a5 - 0x2430u, d0);              /* 0x0024AA */
        r->d[0] = 1u;                           /* 0x0024AE */
    }
    r->a[7] = sp + 4u;                          /* 0x0024B0 rts */
}

/* ROM 0x002374: send 0xE4, 0xFF coin-chute event bytes to ring buffer 0x002488. */
static void helper_002374(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 2u; wr8(m, r->a[7], 0xE4u);      /* 0x002374 */
    push_long(m, r, 0x0000237Cu);               /* 0x002378 */
    helper_002488(m, r);
    r->a[7] += 2u;                              /* 0x00237C */

    r->a[7] -= 2u; wr8(m, r->a[7], 0xFFu);      /* 0x00237E */
    push_long(m, r, 0x00002386u);               /* 0x002382 */
    helper_002488(m, r);
    r->a[7] += 2u;                              /* 0x002386 */
    r->a[7] += 4u;                              /* 0x002388 rts */
}

/* ROM 0x00238A: send 0xE5, 0xFF service-coin event bytes to ring buffer 0x002488. */
static void helper_00238A(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 2u; wr8(m, r->a[7], 0xE5u);      /* 0x00238A */
    push_long(m, r, 0x00002392u);               /* 0x00238E */
    helper_002488(m, r);
    r->a[7] += 2u;                              /* 0x002392 */

    r->a[7] -= 2u; wr8(m, r->a[7], 0xFFu);      /* 0x002394 */
    push_long(m, r, 0x0000239Cu);               /* 0x002398 */
    helper_002488(m, r);
    r->a[7] += 2u;                              /* 0x00239C */
    r->a[7] += 4u;                              /* 0x00239E rts */
}

/* ROM 0x003C32: copy counted sound packet from A5-0x1AD4 to DPRAM at A1+D1. */
static void helper_003C32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = r->a[1];
    uint32_t a2 = a5 - 0x1AD4u;
    uint16_t d1 = (uint16_t)r->d[1];
    uint8_t len = rd8(m, a2++);
    uint16_t cnt = (uint16_t)len;

    wr8(m, a1 + (uint32_t)(int32_t)(int16_t)d1, len);
    cnt = (uint16_t)(cnt - 1u);
    for (;;) {
        d1 = (uint16_t)((d1 + 1u) & 0x03FFu);
        if (cnt == 0u) {
            break;
        }
        cnt = (uint16_t)(cnt - 1u);
        wr8(m, a1 + (uint32_t)(int32_t)(int16_t)d1, rd8(m, a2++));
    }
    r->d[0] = 0x0000FFFFu;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->a[2] = a2;
    r->a[7] += 4u;
}

/* ROM 0x003D7C: sound table handler 2 (note/SFX voice packet builder). */
static void helper_003D7C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t a2;
    uint16_t d0 = (uint16_t)rd8(m, a0);
    uint32_t note_addr;
    uint8_t prev_note;

    d0 = (uint16_t)(d0 - 1u);
    d0 = (uint16_t)((int16_t)d0 << 3);
    d0 = (uint16_t)((d0 & 0xFF00u) | (uint8_t)(d0 + rd8(m, a0 + 2u)));
    note_addr = a5 + (uint32_t)(int32_t)(int16_t)0xFB5Fu + (uint32_t)(int32_t)(int16_t)d0;
    push_long(m, r, note_addr);
    prev_note = rd8(m, note_addr);
    r->d[0] = (uint32_t)prev_note;
    if (prev_note != 0u) {
        a2 = a5 - 0x1AD4u;
        wr16(m, a2, 0x058Fu);
        wr8(m, a2 + 2u, rd8(m, a0));
        wr8(m, a2 + 3u, rd8(m, a0 + 2u));
        wr8(m, a2 + 4u, prev_note);
        push_long(m, r, 0x00003DACu);
        helper_003C32(m, r);
    }
    a2 = a5 - 0x1AD4u;
    wr16(m, a2, 0x068Du);
    wr8(m, a2 + 2u, rd8(m, a0));
    wr8(m, a2 + 3u, rd8(m, a0 + 2u));
    wr8(m, a2 + 4u, rd8(m, a0 + 3u));
    wr8(m, a2 + 5u, rd8(m, a0 + 4u));
    push_long(m, r, 0x00003DC6u);
    helper_003C32(m, r);

    a2 = a5 - 0x1AD4u;
    wr16(m, a2, 0x068Eu);
    wr8(m, a2 + 2u, rd8(m, a0));
    wr8(m, a2 + 3u, rd8(m, a0 + 2u));
    wr8(m, a2 + 4u, rd8(m, a0 + 5u));
    wr8(m, a2 + 5u, rd8(m, a0 + 1u));
    push_long(m, r, 0x00003DE0u);
    helper_003C32(m, r);

    a2 = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[2] = a2;
    wr8(m, a2, rd8(m, a0 + 5u));
    r->a[7] += 4u;
}

/* ROM 0x003C72: dispatch sound command ID (SP+4) via table at A5-0x1B5C. */
static int helper_003C72(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_d2 = r->d[2], sv_d3 = r->d[3];
    uint32_t sv_a0 = r->a[0], sv_a1 = r->a[1], sv_a2 = r->a[2];
    uint32_t sp;
    int16_t cmd;

    r->a[7] -= 28u;
    sp = r->a[7];
    wr32(m, sp + 0u, sv_d0);
    wr32(m, sp + 4u, sv_d1);
    wr32(m, sp + 8u, sv_d2);
    wr32(m, sp + 12u, sv_d3);
    wr32(m, sp + 16u, sv_a0);
    wr32(m, sp + 20u, sv_a1);
    wr32(m, sp + 24u, sv_a2);

    if (rd8(m, a5 - 0x1B58u) == 0u) {
        cmd = (int16_t)rd16(m, sp + 0x20u);
        if (cmd >= 0 && cmd <= (int16_t)rd16(m, 0x00032372u)) {
            uint32_t a1 = 0x00C00000u;
            uint16_t d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);
            uint32_t tbl = rd32(m, a5 - 0x1B5Cu);
            uint32_t a0 = rd32(m, tbl + (uint32_t)(int32_t)cmd * 4u);
            uint8_t op = rd8(m, a0++);
            r->a[0] = a0;
            r->a[1] = a1;
            r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
            if (op != 2u) {
                return -1;
            }
            push_long(m, r, 0x00003CB0u);
            helper_003D7C(m, r);
            d1 = (uint16_t)r->d[1];
            d1 = (uint16_t)(d1 + d1);
            wr16(m, a1 + 0x480u, d1);
        }
    }

    r->d[0] = sv_d0; r->d[1] = sv_d1; r->d[2] = sv_d2; r->d[3] = sv_d3;
    r->a[0] = sv_a0; r->a[1] = sv_a1; r->a[2] = sv_a2;
    r->a[7] = sp + 28u + 4u;
    return 0;
}

/* ROM 0x0027A4: tick coin SFX cooldown and play sound 0x18 if ready. */
static int helper_0027A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 - 0x2402u) != 0u) {
        if (rd8(m, a5 - 0x2401u) != 0u) {
            wr8(m, a5 - 0x2401u, (uint8_t)(rd8(m, a5 - 0x2401u) - 1u));
        } else {
            wr8(m, a5 - 0x2401u, 1u);
            wr8(m, a5 - 0x2402u, (uint8_t)(rd8(m, a5 - 0x2402u) - 1u));
            if (rd8(m, a5 - 0x0697u) != 0u) {
                uint8_t sv_mute = rd8(m, a5 - 0x1B58u);
                r->d[0] = (r->d[0] & 0xFFFFFF00u) | sv_mute;
                wr8(m, a5 - 0x1B58u, 0u);
                push_word(m, r, 0x0018u);
                push_long(m, r, 0x000027D2u);
                if (helper_003C72(m, r) < 0) {
                    return -1;
                }
                r->a[7] += 2u;
                wr8(m, a5 - 0x1B58u, (uint8_t)r->d[0]);
            }
        }
    }
    r->a[7] += 4u;                              /* rts */
    return 0;
}

/* ROM 0x0026FE: debounce coin switch bit D2 of D1 at (A0). */
static int helper_0026FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t bit = r->d[2] & 31u;

    if (((r->d[1] >> bit) & 1u) != 0u && rd8(m, a5 - 0x0697u) != 0u) {
        uint8_t cnt = (uint8_t)(rd8(m, a0) + 1u);
        wr8(m, a0, cnt);
        if (cnt > 0x1Du) {
            return -1;
        }
    } else {
        wr8(m, a0, 0u);
    }
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0026C2: process one coin chute. */
static int helper_0026C2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t a2 = r->a[2];
    uint32_t a4 = r->a[4];
    uint32_t bit = r->d[2] & 31u;

    push_long(m, r, 0x000026C6u);
    if (helper_0026FE(m, r) < 0) {
        return -1;
    }
    if (((r->d[3] >> bit) & 1u) != 0u) {        /* 0x0026C6 btst.l d2,d3 ; 0x0026C8 beq.b $26fc */
        wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) + 1u));
        push_long(m, r, 0x000026D4u);
        helper_002374(m, r);
        uint16_t cnt = (uint16_t)(rd16(m, a4) + 1u);
        wr16(m, a4, cnt);
        uint16_t req = rd16(m, a2);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | req;
        if (req == cnt) {
            wr16(m, a4, 0u);
            wr8(m, a5 - 0x2401u, 1u);
            wr8(m, a5 - 0x2402u, (uint8_t)(rd8(m, a5 - 0x2402u) + 1u));
            uint16_t cr = (uint16_t)(rd16(m, a5 - 0x2420u) + rd16(m, a2 + 2u));
            if ((int16_t)cr > 9) {
                r->d[0] = 9u;
                cr = 9u;
            } else {
                r->d[0] = (r->d[0] & 0xFFFF0000u) | cr;
            }
            wr16(m, a5 - 0x2420u, cr);
        }
    }
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x002716: drive 10-frame coin meter pulse on bit D1 of (A4) while 1(A0) > 0. */
static void helper_002716(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint8_t bit = (uint8_t)(r->d[1] & 7u);
    uint8_t cnt = (uint8_t)(rd8(m, a0 + 2u) + 1u); /* 0x002716 addq.b #1,2(a0) */
    uint8_t d0;

    wr8(m, a0 + 2u, cnt);
    d0 = (uint8_t)(cnt - 5u);                   /* 0x00271A..0x00271E move.b 2(a0),d0; subq.b #5,d0 */
    if ((int8_t)cnt < 5 && (int8_t)cnt >= (int8_t)-123) { /* 0x002720 bge.b $2726 (68k N^V == 0) */
        wr8(m, a4, (uint8_t)(rd8(m, a4) | (1u << bit))); /* 0x002722 bset.b d1,(a4) ; 0x002724 bra.b $2736 */
    } else {
        uint8_t d0b = (uint8_t)(d0 - 5u);       /* 0x002726 subq.b #5,d0 */
        d0 = d0b;
        if ((int8_t)cnt >= 5 && (int8_t)cnt < 10) { /* 0x002728 bge.b $272e */
            wr8(m, a4, (uint8_t)(rd8(m, a4) & ~(1u << bit))); /* 0x00272A bclr.b d1,(a4) ; 0x00272C bra.b $2736 */
        } else {
            wr8(m, a0 + 2u, 0u);                /* 0x00272E clr.b 2(a0) */
            wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) - 1u)); /* 0x002732 subq.b #1,1(a0) */
        }
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
    r->a[7] += 4u;                              /* 0x002736 rts */
}

int Pb_0025EE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 - 0x0697u) != 0u) {           /* 0x0025EE tst.b -$697(a5) ; 0x0025F2 beq.b $2608 */
        if ((rd8(m, a5 - 0x06B0u) & 1u) != 0u) { /* 0x0025F4 btst #0,-$6b0(a5) ; 0x0025FA bne.w $274e */
            r->pc = 0x0000274Eu;
            return 0;
        }
        if (rd16(m, a5 - 0x2420u) > 9u) {       /* 0x0025FE cmpi.w #9,-$2420(a5) ; 0x002604 bhi.w $2738 */
            r->pc = 0x00002738u;
            return 0;
        }
    }

    push_long(m, r, 0x0000260Cu);               /* 0x002608 bsr.w $27a4 */
    if (helper_0027A4(m, r) < 0) {
        return -1;
    }

    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a5 - 0x06B0u); /* 0x00260C */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | rd8(m, a5 - 0x06ADu); /* 0x002610 */
    r->d[2] = 4u;                               /* 0x002614 moveq #4,d2 */
    r->a[0] = a5 - 0x241Au;                     /* 0x002616 lea -$241a(a5),a0 */
    r->a[2] = a5 - 0x240Cu;                     /* 0x00261A lea -$240c(a5),a2 */
    r->a[4] = a5 - 0x241Eu;                     /* 0x00261E lea -$241e(a5),a4 */
    push_long(m, r, 0x00002626u);               /* 0x002622 bsr.w $26c2 */
    if (helper_0026C2(m, r) < 0) {
        return -1;
    }

    r->d[2] = 5u;                               /* 0x002626 moveq #5,d2 */
    r->a[0] = a5 - 0x2416u;                     /* 0x002628 lea -$2416(a5),a0 */
    r->a[2] = a5 - 0x2408u;                     /* 0x00262C lea -$2408(a5),a2 */
    r->a[4] = rd32(m, a5 - 0x2412u);            /* 0x002630 movea.l -$2412(a5),a4 */
    push_long(m, r, 0x00002638u);               /* 0x002634 bsr.w $26c2 */
    if (helper_0026C2(m, r) < 0) {
        return -1;
    }

    uint8_t d3 = rd8(m, a5 - 0x06ADu);          /* 0x002638 move.b -$6ad(a5),d3 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3;
    if ((d3 & 2u) != 0u && rd16(m, a5 - 0x2420u) < 9u) { /* 0x00263C..0x002648 */
        wr16(m, a5 - 0x2420u, (uint16_t)(rd16(m, a5 - 0x2420u) + 1u)); /* 0x00264A */
        wr16(m, a5 - 0x2404u, (uint16_t)(rd16(m, a5 - 0x2404u) + 1u)); /* 0x00264E */
        wr8(m, a5 - 0x2401u, 1u);               /* 0x002652 */
        wr8(m, a5 - 0x2402u, (uint8_t)(rd8(m, a5 - 0x2402u) + 1u)); /* 0x002658 */
        push_long(m, r, 0x00002662u);           /* 0x00265C jsr $238a.l */
        helper_00238A(m, r);
    }

    if (rd8(m, a5 - 0x0697u) != 0u) {           /* 0x002662 tst.b -$697(a5) ; 0x002666 beq.w $2696 */
        r->a[0] = a5 - 0x241Au;                 /* 0x00266A lea -$241a(a5),a0 */
        if (rd8(m, r->a[0] + 1u) != 0u) {       /* 0x00266E tst.b 1(a0) ; 0x002672 beq.b $267e */
            r->a[4] = a5 - 0x069Cu;             /* 0x002674 lea -$69c(a5),a4 */
            r->d[1] = 2u;                       /* 0x002678 moveq #2,d1 */
            push_long(m, r, 0x0000267Eu);       /* 0x00267A bsr.w $2716 */
            helper_002716(m, r);
        }
        r->a[0] = a5 - 0x2416u;                 /* 0x00267E lea -$2416(a5),a0 */
        if (rd8(m, r->a[0] + 1u) != 0u) {       /* 0x002682 tst.b 1(a0) ; 0x002686 beq.b $2696 */
            r->a[0] = a5 - 0x2416u;             /* 0x002688 lea -$2416(a5),a0 */
            r->a[4] = a5 - 0x069Cu;             /* 0x00268C lea -$69c(a5),a4 */
            r->d[1] = 3u;                       /* 0x002690 moveq #3,d1 */
            push_long(m, r, 0x00002696u);       /* 0x002692 bsr.w $2716 */
            helper_002716(m, r);
        }
    }

    if (rd8(m, a5 - 0x0697u) != 0u) {           /* 0x002696 tst.b -$697(a5) ; 0x00269A beq.w $26c0 */
        uint8_t lockout = rd8(m, a5 - 0x069Cu);
        if (rd16(m, a5 - 0x2420u) >= 9u) {      /* 0x00269E..0x0026A4 bcs $26b4 */
            lockout &= (uint8_t)~3u;            /* 0x0026A6 bclr #0,-$69c(a5) ; 0x0026AC bclr #1,-$69c(a5) */
            wr8(m, a5 - 0x069Cu, lockout);      /* 0x0026B2 bra.b $26c0 */
        } else {
            lockout |= 3u;                      /* 0x0026B4..0x0026BA bset #0/#1 */
            wr8(m, a5 - 0x069Cu, lockout);
        }
    }

    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;                              /* 0x0026C0 rts */
    return 0;
}
