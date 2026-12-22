/* ROM 0x009E50: palette viewer of the test menu: show the selected colour in hex and its three bars. */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

/* 0x009EFE: write the 4 tiles of one colour bar from A1 upwards from A0 */
static int sub_009EFE(const f3mem_t *m, f3regs_t *r)
{
    r->d[2] = set_byte(r->d[2], (uint8_t)(rd8(m, r->a[1])));         /* 0x009EFE move.b (a1)+, d2 */
    r->a[1] += 1u;
    wr16(m, r->a[0] + 0x180u, (uint16_t)r->d[2]);                    /* 0x009F00 move.w d2, $180(a0) */
    r->d[2] = set_byte(r->d[2], (uint8_t)(rd8(m, r->a[1])));         /* 0x009F04 move.b (a1)+, d2 */
    r->a[1] += 1u;
    wr16(m, r->a[0] + 0x100u, (uint16_t)r->d[2]);                    /* 0x009F06 move.w d2, $100(a0) */
    r->d[2] = set_byte(r->d[2], (uint8_t)(rd8(m, r->a[1])));         /* 0x009F0A move.b (a1)+, d2 */
    r->a[1] += 1u;
    wr16(m, r->a[0] + 0x80u, (uint16_t)r->d[2]);                     /* 0x009F0C move.w d2, $80(a0) */
    r->d[2] = set_byte(r->d[2], (uint8_t)(rd8(m, r->a[1])));         /* 0x009F10 move.b (a1)+, d2 */
    r->a[1] += 1u;
    wr16(m, r->a[0], (uint16_t)r->d[2]);                             /* 0x009F12 move.w d2, (a0) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x009F14 rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_009E50(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x27F8u));         /* 0x009E50 move.w $27f8(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));      /* 0x009E54 add.w d0, d0 */
    r->a[0] = r->a[5] + 0x2802u;                                     /* 0x009E56 lea.l $2802(a5), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x009E5A move.w (a0, d0.w), d0 */
    r->d[6] = set_word(r->d[6], 0x8300u);                            /* 0x009E5E move.w #$8300, d6 */
    r->a[0] = 0x61C50Au;                                             /* 0x009E62 lea.l $61c50a.l, a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0]);                  /* 0x009E68 move.w d0, d0 */
    CALL(Kk_002370, 0x002370u, 0x009E70u);                           /* 0x009E6A jsr $2370.l */
    r->a[0] = 0x009F9Au;                                             /* 0x009E70 lea.l $9f9a(pc), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x27F8u));         /* 0x009E74 move.w $27f8(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));      /* 0x009E78 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x009E7A move.w (a0, d0.w), d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                  /* 0x009E7E move.w d0, d1 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[0]);                  /* 0x009E80 move.w d0, d2 */
    r->a[0] = 0x61C504u;                                             /* 0x009E82 lea.l $61c504.l, a0 */
    wr16(m, r->a[0] + 0x80u, (uint16_t)r->d[0]);                     /* 0x009E88 movem.w d0-d2, $80(a0) */
    wr16(m, r->a[0] + 0x80u + 2u, (uint16_t)r->d[1]);
    wr16(m, r->a[0] + 0x80u + 4u, (uint16_t)r->d[2]);
    wr16(m, r->a[0] + 0x100u, (uint16_t)r->d[0]);                    /* 0x009E8E movem.w d0-d2, $100(a0) */
    wr16(m, r->a[0] + 0x100u + 2u, (uint16_t)r->d[1]);
    wr16(m, r->a[0] + 0x100u + 4u, (uint16_t)r->d[2]);
    wr16(m, r->a[0] + 0x180u, (uint16_t)r->d[0]);                    /* 0x009E94 movem.w d0-d2, $180(a0) */
    wr16(m, r->a[0] + 0x180u + 2u, (uint16_t)r->d[1]);
    wr16(m, r->a[0] + 0x180u + 4u, (uint16_t)r->d[2]);
    r->a[0] = 0x61C288u;                                             /* 0x009E9A lea.l $61c288.l, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x27ECu));         /* 0x009EA0 move.w $27ec(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));      /* 0x009EA4 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));      /* 0x009EA6 add.w d0, d0 */
    r->a[1] = 0x009F16u;                                             /* 0x009EA8 lea.l $9f16.l, a1 */
    r->a[1] = r->a[1] + (uint32_t)(int32_t)(int16_t)r->d[0];         /* 0x009EAE lea.l (a1, d0.w), a1 */
    r->d[2] = set_word(r->d[2], 0x1C00u);                            /* 0x009EB2 move.w #$1c00, d2 */
    CALL(sub_009EFE, 0x009EFEu, 0x009EBCu);                           /* 0x009EB6 jsr $9efe.l */
    r->a[0] -= 2u;                                                   /* 0x009EBC adda.w #$fffe, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x27EEu));         /* 0x009EC0 move.w $27ee(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));      /* 0x009EC4 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));      /* 0x009EC6 add.w d0, d0 */
    r->a[1] = 0x009F16u;                                             /* 0x009EC8 lea.l $9f16.l, a1 */
    r->a[1] = r->a[1] + (uint32_t)(int32_t)(int16_t)r->d[0];         /* 0x009ECE lea.l (a1, d0.w), a1 */
    r->d[2] = set_word(r->d[2], 0x1C00u);                            /* 0x009ED2 move.w #$1c00, d2 */
    CALL(sub_009EFE, 0x009EFEu, 0x009EDCu);                           /* 0x009ED6 jsr $9efe.l */
    r->a[0] -= 2u;                                                   /* 0x009EDC adda.w #$fffe, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x27F0u));         /* 0x009EE0 move.w $27f0(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));      /* 0x009EE4 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));      /* 0x009EE6 add.w d0, d0 */
    r->a[1] = 0x009F16u;                                             /* 0x009EE8 lea.l $9f16.l, a1 */
    r->a[1] = r->a[1] + (uint32_t)(int32_t)(int16_t)r->d[0];         /* 0x009EEE lea.l (a1, d0.w), a1 */
    r->d[2] = set_word(r->d[2], 0x1C00u);                            /* 0x009EF2 move.w #$1c00, d2 */
    CALL(sub_009EFE, 0x009EFEu, 0x009EFCu);                           /* 0x009EF6 jsr $9efe.l */
    r->pc = rd32(m, r->a[7]);                                        /* 0x009EFC rts */
    r->a[7] += 4u;
    return 0;
}
