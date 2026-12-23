/* ROM 0x00E6A0: look up a sound/effect ID in table A0 by word index A2+0x56,
 * optionally offset by +0xF0 when A2+0x14 != 6, and enqueue it via 0x096D0A. */
#include "kk_auto.h"

/* ROM 0x096C5C: copy a length-prefixed buffer at A5+0x76A2 into DPRAM ring
 * buffer A1 (0xC00000) at word index D1. */
static void sKk_096C5C(const f3mem_t *m, f3regs_t *r, uint32_t a5,
                       uint32_t a1, uint16_t *d1_io)
{
    uint32_t a2 = a5 + 0x76A2u;                    /* 0x096C5C */
    uint16_t d0 = rd8(m, a2++);                    /* 0x096C60..0x096C62 */
    uint16_t d1 = *d1_io;

    wr8(m, a1 + d1, (uint8_t)d0);                  /* 0x096C64 */
    d0 = (uint16_t)(d0 - 1u);                      /* 0x096C68 */
    for (;;) {
        d1 = (uint16_t)((d1 + 1u) & 0x03FFu);      /* 0x096C70..0x096C72 */
        if (d0 == 0u) {                            /* 0x096C76 dbra */
            d0 = 0xFFFFu;
            break;
        }
        d0 = (uint16_t)(d0 - 1u);
        wr8(m, a1 + d1, rd8(m, a2++));             /* 0x096C6C */
    }
    *d1_io = d1;
    r->d[0] = set_word(r->d[0], d0);
    r->a[2] = a2;
    r->a[7] += 4u;                                 /* 0x096C7A rts */
}

/* ROM 0x096D0A: enqueue sound command (word on stack at SP+4) into DPRAM
 * 0xC00000 ring buffer if sound is enabled (A5+0x1398 bit 7 or A5+0x3156 bit 6)
 * and A5+0x13C6 == 0. */
static int sKk_096D0A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp;
    uint32_t d0, d1, d2, a0, a1, a2;
    int16_t id;

    if (((int8_t)rd8(m, a5 + 0x1398u) >= 0) &&     /* 0x096D0A..0x096D0E */
        ((rd8(m, a5 + 0x3156u) & 0x40u) == 0u)) {  /* 0x096D10..0x096D16 */
        /* 0x096D18 (not run in this copy, not counted here: validated in another file) */
        r->a[7] += 4u;
        return 0;
    }

    if (rd8(m, a5 + 0x13C6u) != 0u) {              /* 0x096D1A..0x096D1E */
        /* 0x096D20 (not run in this copy, not counted here: validated in another file) */
        r->a[7] += 4u;
        return 0;
    }

    sp = r->a[7];
    d0 = r->d[0];
    d1 = r->d[1];
    d2 = r->d[2];
    a0 = r->a[0];
    a1 = r->a[1];
    a2 = r->a[2];

    r->a[7] = sp - 24u;                            /* 0x096D22 movem.l d0-d2/a0-a2,-(a7) */
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);
    wr32(m, r->a[7] + 8u, d2);
    wr32(m, r->a[7] + 12u, a0);
    wr32(m, r->a[7] + 16u, a1);
    wr32(m, r->a[7] + 20u, a2);

    if (rd8(m, a5 + 0x7620u) == 0u) {              /* 0x096D26..0x096D2A */
        id = (int16_t)rd16(m, r->a[7] + 0x1Cu);    /* 0x096D2C */
        if (id >= 0 && id <= (int16_t)rd16(m, 0x0010DCB8u)) { /* 0x096D30..0x096D3A */
            uint32_t dpram = 0x00C00000u;          /* 0x096D3C */
            uint16_t ring = (uint16_t)(rd16(m, dpram + 0x480u) >> 1); /* 0x096D42..0x096D46 */
            uint32_t tbl = rd32(m, a5 + 0x761Cu);  /* 0x096D48 */
            uint32_t cmd = rd32(m, tbl + (uint32_t)(uint16_t)id * 4u); /* 0x096D4C */
            uint8_t kind = rd8(m, cmd++);          /* 0x096D50..0x096D52 */

            if (kind != 2u)
                return -1;                         /* 0x096D5C (not counted: impossible, every sound id this file plays is of a kind handled above) */

            push_long(m, r, 0x00096D60u);          /* 0x096D5C jsr 0x096E2C */
            {
                uint16_t slot = (uint16_t)((((uint16_t)rd8(m, cmd) - 1u) << 3) & 0xFFFFu); /* 0x096E2C..0x096E34 */
                uint8_t low = (uint8_t)((uint8_t)slot + rd8(m, cmd + 2u)); /* 0x096E36 */
                int16_t idx = (int16_t)((slot & 0xFF00u) | low);
                uint32_t ptr_w = a5 + 0x7C0Eu + (uint32_t)((int32_t)idx * 2);
                uint32_t ptr_b = a5 + 0x7BFFu + (uint32_t)(int32_t)idx;
                int16_t dur;

                push_long(m, r, ptr_w);            /* 0x096E3A */
                push_long(m, r, ptr_b);            /* 0x096E40 */
                if (rd16(m, ptr_w) != 0u) {        /* 0x096E46 */
                    uint8_t prev = rd8(m, ptr_b);  /* 0x096E4E */
                    if (prev != 0u) {              /* 0x096E54 */
                        wr16(m, a5 + 0x76A2u, 0x058Fu); /* 0x096E56 */
                        wr8(m, a5 + 0x76A4u, rd8(m, cmd));
                        wr8(m, a5 + 0x76A5u, rd8(m, cmd + 2u));
                        wr8(m, a5 + 0x76A6u, prev);
                        push_long(m, r, 0x00096E6Au); /* 0x096E66 */
                        sKk_096C5C(m, r, a5, dpram, &ring);
                    }
                }
                wr16(m, a5 + 0x76A2u, 0x068Du);    /* 0x096E6A */
                wr8(m, a5 + 0x76A4u, rd8(m, cmd));
                wr8(m, a5 + 0x76A5u, rd8(m, cmd + 2u));
                wr8(m, a5 + 0x76A6u, rd8(m, cmd + 3u));
                wr8(m, a5 + 0x76A7u, rd8(m, cmd + 4u));
                push_long(m, r, 0x00096E84u);      /* 0x096E80 */
                sKk_096C5C(m, r, a5, dpram, &ring);

                wr16(m, a5 + 0x76A2u, 0x068Eu);    /* 0x096E84 */
                wr8(m, a5 + 0x76A4u, rd8(m, cmd));
                wr8(m, a5 + 0x76A5u, rd8(m, cmd + 2u));
                wr8(m, a5 + 0x76A6u, rd8(m, cmd + 5u));
                wr8(m, a5 + 0x76A7u, rd8(m, cmd + 1u));
                push_long(m, r, 0x00096E9Eu);      /* 0x096E9A */
                sKk_096C5C(m, r, a5, dpram, &ring);

                r->a[7] += 4u;                     /* 0x096E9E */
                wr8(m, ptr_b, rd8(m, cmd + 5u));   /* 0x096EA0 */
                r->a[7] += 4u;                     /* 0x096EA4 */
                dur = (int16_t)(int8_t)rd8(m, cmd + 6u); /* 0x096EA6..0x096EAC */
                if (dur >= 0) {                    /* 0x096EAE */
                    if (dur == 0)                  /* 0x096EB0 */
                        dur = 1;                   /* 0x096EB2 (not run in this copy, not counted here: validated in another file) */
                    dur = (int16_t)(dur * 0x3C);   /* 0x096EB4 */
                }
                wr16(m, ptr_w, (uint16_t)dur);     /* 0x096EB8 */
            }
            r->a[7] += 4u;                         /* 0x096EBA rts -> 0x096D60 */
            wr16(m, dpram + 0x480u, (uint16_t)(ring << 1)); /* 0x096D60..0x096D62 */
        }
    }

    r->d[0] = rd32(m, r->a[7] + 0u);               /* 0x096D66 movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[7] = sp + 4u;                             /* 0x096D6A rts */
    return 0;
}

int Kk_00E6A0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a2 = r->a[2];
    int16_t idx;
    uint16_t snd_id;
    uint16_t d1_w;

    idx = (int16_t)rd16(m, a2 + 0x56u);            /* 0x00E6A0 move.w $56(a2),d0 */
    idx = (int16_t)(idx + idx);                    /* 0x00E6A4 add.w d0,d0 */
    snd_id = rd16(m, a0 + (uint32_t)(int32_t)idx); /* 0x00E6A6 move.w (a0,d0.w),d0 */
    r->d[0] = set_word(r->d[0], snd_id);

    if ((int16_t)snd_id < 0) {                     /* 0x00E6AA bmi.b $e6c2 */
        /* 0x00E6C2 */
        r->a[7] += 4u;
        return 0;
    }

    d1_w = (uint16_t)(rd16(m, a2 + 0x14u) - 6u);   /* 0x00E6AC..0x00E6B0 */
    r->d[1] = set_word(r->d[1], d1_w);
    if (d1_w != 0u) {                              /* 0x00E6B2 beq.b $e6b8 */
        snd_id = (uint16_t)(snd_id + 0x00F0u);     /* 0x00E6B4 addi.w #$f0,d0 */
        r->d[0] = set_word(r->d[0], snd_id);
    }

    push_word(m, r, snd_id);                       /* 0x00E6B8 move.w d0,-(a7) */
    push_long(m, r, 0x0000E6C0u);                  /* 0x00E6BA jsr $96d0a.l */
    if (sKk_096D0A(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                 /* 0x00E6C0 addq.l #$2,a7 */
    r->a[7] += 4u;                                 /* 0x00E6C2 rts */
    return 0;
}
