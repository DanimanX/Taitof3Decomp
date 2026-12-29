/* ROM 0x0027A4: tick coin SFX cooldown timer (A5-0x2401) and pending pulse count
 * (A5-0x2402); when cooldown reaches 0 and coins enabled (A5-0x697), trigger
 * sound command 0x18 via 0x003C72. */
#include "pb_auto.h"

/* ROM 0x003C32: copy counted sound command packet from A5-0x1AD4 to sound DPRAM
 * at A1+D1 (1024-byte ring), updating D1 and A2. */
static void helper_003C32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = r->a[1];
    uint32_t a2 = a5 - 0x1AD4u;                 /* 0x003C32 lea -$1ad4(a5),a2 */
    uint16_t d1 = (uint16_t)r->d[1];
    uint8_t len = rd8(m, a2++);                 /* 0x003C36..0x003C38 */
    uint16_t cnt = (uint16_t)len;

    wr8(m, a1 + (uint32_t)(int32_t)(int16_t)d1, len); /* 0x003C3A move.b d0,(a1,d1.w) */
    cnt = (uint16_t)(cnt - 1u);                 /* 0x003C3E subq.w #1,d0 */
    for (;;) {
        d1 = (uint16_t)((d1 + 1u) & 0x03FFu);   /* 0x003C46..0x003C48 */
        if (cnt == 0u) {                        /* 0x003C4C dbra d0,$3c42 */
            break;
        }
        cnt = (uint16_t)(cnt - 1u);
        wr8(m, a1 + (uint32_t)(int32_t)(int16_t)d1, rd8(m, a2++)); /* 0x003C42 */
    }
    r->d[0] = 0x0000FFFFu;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->a[2] = a2;
    r->a[7] += 4u;                              /* 0x003C50 rts */
}

/* ROM 0x003D7C: sound table handler 2 (note/SFX voice packet builder). */
static void helper_003D7C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t a2;
    uint16_t d0 = (uint16_t)rd8(m, a0);         /* 0x003D7C..0x003D7E */
    uint32_t note_addr;
    uint8_t prev_note;

    d0 = (uint16_t)(d0 - 1u);                   /* 0x003D80 subi.w #1,d0 */
    d0 = (uint16_t)((int16_t)d0 << 3);          /* 0x003D84 asl.w #3,d0 */
    d0 = (uint16_t)((d0 & 0xFF00u) | (uint8_t)(d0 + rd8(m, a0 + 2u))); /* 0x003D86 add.b 2(a0),d0 */
    note_addr = a5 + (uint32_t)(int32_t)(int16_t)0xFB5Fu + (uint32_t)(int32_t)(int16_t)d0;
    push_long(m, r, note_addr);                 /* 0x003D8A pea $fb5f(a5,d0.w) */
    prev_note = rd8(m, note_addr);              /* 0x003D90 move.b $fb5f(a5,d0.w),d0 */
    r->d[0] = (uint32_t)prev_note;
    if (prev_note != 0u) {                      /* 0x003D96 beq $3dac */
        a2 = a5 - 0x1AD4u;                      /* 0x003D98 */
        wr16(m, a2, 0x058Fu);                   /* 0x003D9C */
        wr8(m, a2 + 2u, rd8(m, a0));            /* 0x003DA0 */
        wr8(m, a2 + 3u, rd8(m, a0 + 2u));       /* 0x003DA2 */
        wr8(m, a2 + 4u, prev_note);             /* 0x003DA6 */
        push_long(m, r, 0x00003DACu);           /* 0x003DA8 bsr.w $3c32 */
        helper_003C32(m, r);
    }
    a2 = a5 - 0x1AD4u;                          /* 0x003DAC */
    wr16(m, a2, 0x068Du);                       /* 0x003DB0 */
    wr8(m, a2 + 2u, rd8(m, a0));                /* 0x003DB4 */
    wr8(m, a2 + 3u, rd8(m, a0 + 2u));           /* 0x003DB6 */
    wr8(m, a2 + 4u, rd8(m, a0 + 3u));           /* 0x003DBA */
    wr8(m, a2 + 5u, rd8(m, a0 + 4u));           /* 0x003DBE */
    push_long(m, r, 0x00003DC6u);               /* 0x003DC2 bsr.w $3c32 */
    helper_003C32(m, r);

    a2 = a5 - 0x1AD4u;                          /* 0x003DC6 */
    wr16(m, a2, 0x068Eu);                       /* 0x003DCA */
    wr8(m, a2 + 2u, rd8(m, a0));                /* 0x003DCE */
    wr8(m, a2 + 3u, rd8(m, a0 + 2u));           /* 0x003DD0 */
    wr8(m, a2 + 4u, rd8(m, a0 + 5u));           /* 0x003DD4 */
    wr8(m, a2 + 5u, rd8(m, a0 + 1u));           /* 0x003DD8 */
    push_long(m, r, 0x00003DE0u);               /* 0x003DDC bsr.w $3c32 */
    helper_003C32(m, r);

    a2 = rd32(m, r->a[7]);                      /* 0x003DE0 movea.l (a7)+,a2 */
    r->a[7] += 4u;
    r->a[2] = a2;
    wr8(m, a2, rd8(m, a0 + 5u));                /* 0x003DE2 move.b 5(a0),(a2) */
    r->a[7] += 4u;                              /* 0x003DE6 rts */
}

/* ROM 0x003C72: dispatch sound command ID (SP+4) via table at A5-0x1B5C. */
static int helper_003C72(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_d2 = r->d[2], sv_d3 = r->d[3];
    uint32_t sv_a0 = r->a[0], sv_a1 = r->a[1], sv_a2 = r->a[2];
    uint32_t sp;
    int16_t cmd;

    r->a[7] -= 28u;                             /* 0x003C72 movem.l d0-d3/a0-a2,-(a7) */
    sp = r->a[7];
    wr32(m, sp + 0u, sv_d0);
    wr32(m, sp + 4u, sv_d1);
    wr32(m, sp + 8u, sv_d2);
    wr32(m, sp + 12u, sv_d3);
    wr32(m, sp + 16u, sv_a0);
    wr32(m, sp + 20u, sv_a1);
    wr32(m, sp + 24u, sv_a2);

    if (rd8(m, a5 - 0x1B58u) == 0u) {           /* 0x003C76 tst.b -$1b58(a5) */
        cmd = (int16_t)rd16(m, sp + 0x20u);     /* 0x003C7C move.w $20(a7),d0 */
        if (cmd >= 0 && cmd <= (int16_t)rd16(m, 0x00032372u)) { /* 0x003C80..0x003C8A */
            uint32_t a1 = 0x00C00000u;          /* 0x003C8C lea $c00000,a1 */
            uint16_t d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1); /* 0x003C92..0x003C96 */
            uint32_t tbl = rd32(m, a5 - 0x1B5Cu); /* 0x003C98 movea.l -$1b5c(a5),a0 */
            uint32_t a0 = rd32(m, tbl + (uint32_t)(int32_t)cmd * 4u); /* 0x003C9C */
            uint8_t op = rd8(m, a0++);          /* 0x003CA2 move.b (a0)+,d0 */
            r->a[0] = a0;
            r->a[1] = a1;
            r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
            if (op != 2u) {
                return -1;                      /* other 0x3CBC handlers (no capture reaches them yet, not counted) */
            }
            push_long(m, r, 0x00003CB0u);       /* 0x003CAC jsr $3cbc(pc,d0.w) */
            helper_003D7C(m, r);
            d1 = (uint16_t)r->d[1];
            d1 = (uint16_t)(d1 + d1);           /* 0x003CB0 add.w d1,d1 */
            wr16(m, a1 + 0x480u, d1);           /* 0x003CB2 move.w d1,$480(a1) */
        }
    }

    r->d[0] = sv_d0; r->d[1] = sv_d1; r->d[2] = sv_d2; r->d[3] = sv_d3;
    r->a[0] = sv_a0; r->a[1] = sv_a1; r->a[2] = sv_a2;
    r->a[7] = sp + 28u + 4u;                    /* 0x003CB6..0x003CBA movem.l (a7)+; rts */
    return 0;
}

int Pb_0027A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];

    if (rd8(m, a5 - 0x2402u) == 0u) {           /* 0x0027A4 tst.b -$2402(a5) */
        r->a[7] = sp + 4u;                      /* 0x0027E0 rts */
        return 0;
    }
    if (rd8(m, a5 - 0x2401u) != 0u) {           /* 0x0027AA tst.b -$2401(a5) */
        wr8(m, a5 - 0x2401u, (uint8_t)(rd8(m, a5 - 0x2401u) - 1u)); /* 0x0027DC subq.b #1,-$2401(a5) */
        r->a[7] = sp + 4u;                      /* 0x0027E0 rts */
        return 0;
    }
    wr8(m, a5 - 0x2401u, 1u);                   /* 0x0027B0 move.b #1,-$2401(a5) */
    wr8(m, a5 - 0x2402u, (uint8_t)(rd8(m, a5 - 0x2402u) - 1u)); /* 0x0027B6 subq.b #1,-$2402(a5) */
    if (rd8(m, a5 - 0x0697u) != 0u) {           /* 0x0027BA tst.b -$697(a5) */
        uint8_t sv_mute = rd8(m, a5 - 0x1B58u); /* 0x0027C0 move.b -$1b58(a5),d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | sv_mute;
        wr8(m, a5 - 0x1B58u, 0u);               /* 0x0027C4 sf.b -$1b58(a5) */
        push_word(m, r, 0x0018u);               /* 0x0027C8 move.w #$18,-(a7) */
        push_long(m, r, 0x000027D2u);           /* 0x0027CC jsr $3c72.l */
        if (helper_003C72(m, r) < 0) {
            return -1;
        }
        r->a[7] += 2u;                          /* 0x0027D2 lea 2(a7),a7 */
        wr8(m, a5 - 0x1B58u, (uint8_t)r->d[0]); /* 0x0027D6 move.b d0,-$1b58(a5) */
    }
    r->a[7] = sp + 4u;                          /* 0x0027DA rts */
    return 0;
}
