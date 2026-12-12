/* ROM 0x000AAC: Level-2 interrupt. Stop at RTE, leaving the hardware frame intact. */
#include "gl_auto.h"

static void save_context(const f3mem_t *m, f3regs_t *r)
{
    for (int i = 6; i >= 0; --i) push_long(m, r, r->a[i]);
    for (int i = 7; i >= 0; --i) push_long(m, r, r->d[i]);
    r->a[5] = 0x408000u;
}

static void restore_context(const f3mem_t *m, f3regs_t *r)
{
    for (unsigned i = 0; i < 8; ++i) {
        r->d[i] = rd32(m, r->a[7]);
        r->a[7] += 4u;
    }
    for (unsigned i = 0; i < 7; ++i) {
        r->a[i] = rd32(m, r->a[7]);
        r->a[7] += 4u;
    }
}

/* IRQ3 vector at 0x00006C points to ST $400012 / RTE. Model delivery
 * after the TST of the wait loop. The device can interrupt on either
 * instruction, which changes the saved PC on the interrupted stack. */
static void irq3(const f3mem_t *m, f3regs_t *r, uint32_t pc)
{
    r->sr = (r->sr & 0xF000u) | 4u;
    push_word(m, r, 0x6Cu);
    push_long(m, r, pc);
    push_word(m, r, r->sr);
    wr8(m, 0x400012u, 0xFFu);                           /* 0x000A9C */
    r->a[7] += 8u;                                      /* 0x000AA2 */
    r->sr = (r->sr & 0xF000u) | 8u;
}

int Gl_000AAC(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t base = 0x408000u;
    /* The watchdog write at 0x000C3C shares the input port address. */
    uint8_t switches = rd8(m, 0x4A0000u);
    r->sr |= 0x0700u;                                   /* 0x000AAC */
    wr8(m, 0x400012u, 0);                               /* 0x000AB0 */
    if (r->a[7] < 0x400000u || r->a[7] >= 0x420000u || /* 0x000AB6..0x000AC4 */
        rd32(m, r->a[7] + 2) >= 0x100000u) {            /* 0x000AC6..0x000AD8 unsigned lower bound is zero */
        return Gl_000AA4(m, r);                         /* 0x000AA4 reset */
    }
    if (rd8(m, 0x400010u)) {                            /* 0x000ADA, 0x000AE0 */
        wr32(m, 0x400014u, r->a[7]);                    /* 0x000BB2 */
        r->a[7] = 0x400098u;                            /* 0x000BB8 */
        save_context(m, r);                             /* 0x000BBE, 0x000BC2 */
        wr8(m, base - 0x7FEFu, 255);                    /* 0x000BC8 */
        push_long(m, r, 0x000BD0u);                      /* 0x000BCC */
        if (Gl_000C14(m, r) < 0) return -1;
        wr8(m, 0x4A0000u, switches);
        restore_context(m, r);                          /* 0x000BD0 */
        r->a[7] = rd32(m, 0x400014u);                    /* 0x000BD4 */
        r->sr &= 0xF0FFu;                               /* 0x000BDA */
        irq3(m, r, 0x000BE4u);                          /* 0x000BDE, 0x000BE4 */
        r->sr |= 0x700u;                                /* 0x000BE6 */
        wr32(m, 0x400014u, r->a[7]);                    /* 0x000BEA */
        r->a[7] = 0x400098u;                            /* 0x000BF0 */
        save_context(m, r);                             /* 0x000BF6, 0x000BFA */
        push_long(m, r, 0x000C04u);                      /* 0x000C00 */
        if (Gl_000C44(m, r) < 0) return -1;
        wr8(m, base - 0x7F5Eu, 0);                      /* 0x000C04 */
        restore_context(m, r);                          /* 0x000C08 */
        r->a[7] = rd32(m, 0x400014u);                    /* 0x000C0C */
        r->sr = (r->sr & 0xFF00u) | 4u;
        r->pc = 0x000C12u;                              /* 0x000C12 */
        return 0;
    }

    save_context(m, r);                                 /* 0x000AE4, 0x000AE8 */
    wr8(m, base - 0x7FF0u, 255);                        /* 0x000AEE */
    push_long(m, r, 0x000AF6u);                          /* 0x000AF2 */
    if (Gl_000C14(m, r) < 0) return -1;
    wr8(m, 0x4A0000u, switches);
    r->sr &= 0xF0FFu;                                   /* 0x000AF6 */
    irq3(m, r, 0x000B00u);                              /* 0x000AFA, 0x000B00 */
    push_long(m, r, 0x000B06u);                          /* 0x000B02 */
    if (Gl_000C44(m, r) < 0) return -1;
    wr8(m, base - 0x7F5Eu, 0);                          /* 0x000B06 */
    push_long(m, r, 0x000B0Eu);                          /* 0x000B0A */
    if (Gl_000C50(m, r) < 0) return -1;
    push_long(m, r, 0x000B12u);                          /* 0x000B0E */
    if (Gl_000FE0(m, r) < 0) return -1;
    push_long(m, r, 0x000B16u);                          /* 0x000B12 */
    if (Gl_002946(m, r) < 0) return -1;
    wr16(m, base - 0x7F62u, (rd16(m, base - 0x7F62u) + 1u) & 1u); /* 0x000B16, 0x000B1A */
    uint16_t phase = rd16(m, base - 0x7F60u) + 1u;      /* 0x000B20 */
    wr16(m, base - 0x7F60u, phase < 3 ? phase : 0);     /* 0x000B24..0x000B2C */
    push_long(m, r, 0x000B34u);                          /* 0x000B30 */
    if (Gl_0014A6(m, r) < 0) return -1;
    if (r->pc != 0x000B34u) return 0;                   /* dispatch to a runnable task */
    r->a[5] = base;                                     /* 0x000B34 */
    push_long(m, r, 0x000B3Eu);                          /* 0x000B3A */
    if (Gl_000C54(m, r) < 0) return -1;
    push_long(m, r, 0x000B44u);                          /* 0x000B3E */
    if (Gl_009A6C(m, r) < 0) return -1;
    if (!rd8(m, base - 0x7FF4u)) {                      /* 0x000B44, 0x000B48 */
        int page = rd8(m, base - 0x7FF3u) != 0;         /* 0x000B4C, 0x000B50 */
        uint16_t flags = rd16(m, 0x60000Au);             /* 0x000B52, 0x000B76 */
        flags = page ? flags | 1u : flags & ~1u;        /* 0x000B58, 0x000B7C */
        r->d[0] = set_word(r->d[0], flags);
        wr16(m, 0x60000Au, flags);                      /* 0x000B5C, 0x000B80 */
        wr16(m, 0x60800Au, flags);                      /* 0x000B62, 0x000B86 */
        wr8(m, base - 0x7FF3u, !page);                  /* 0x000B68, 0x000B8C */
        wr32(m, base - 0x7FF8u, page ? 0x600000u : 0x608000u); /* 0x000B6C, 0x000B74, 0x000B92 */
    }
    wr8(m, base - 0x7F5Eu, 255);                        /* 0x000B9A */
    r->a[0] = base - 0x7FEFu;                           /* 0x000B9E */
    if (rd8(m, r->a[0])) wr8(m, r->a[0], 0);           /* 0x000BA2..0x000BA6 */
    wr16(m, base - 0x7FF0u, 0);                         /* 0x000BA8 */
    r->sr = (r->sr & 0xFF00u) | 4u;
    restore_context(m, r);                              /* 0x000BAC */
    r->pc = 0x000BB0u;                                  /* 0x000BB0 */
    return 0;
}
