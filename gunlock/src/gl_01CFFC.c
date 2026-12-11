/* ROM 0x01CFFC: clear layer 0 tile RAM and schedule its new scroll callback. */
#include "gl_auto.h"

/* ROM 0x013414: clear eight chunks of tile RAM, yielding after each chunk. */
static int clear_tile_ram(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0u;                                       /* 0x013414 moveq */
    r->d[2] = 7u;                                       /* 0x013416 moveq */
    do {
        r->d[1] = set_word(r->d[1], 0xFFu);             /* 0x013418 move.w */
        do {
            wr32(m, r->a[0], r->d[0]);                   /* 0x01341C move.l */
            r->a[0] += 4u;
            r->d[1] = set_word(r->d[1], r->d[1] - 1u);  /* 0x01341E dbra */
        } while ((uint16_t)r->d[1] != 0xFFFFu);
        push_word(m, r, 1u);                            /* 0x013422 move.w */
        push_long(m, r, 0x01342Cu);                     /* 0x013426 jsr */
        if (Gl_0014F2(m, r) < 0 || r->pc != 0x01342Cu)
            return -1;
        r->a[7] += 2u;                                   /* 0x01342C addq.l */
        r->d[2] = set_word(r->d[2], r->d[2] - 1u);      /* 0x01342E dbra */
    } while ((uint16_t)r->d[2] != 0xFFFFu);
    r->a[7] += 4u;                                       /* 0x013432 rts */
    return 0;
}

/* ROM 0x0016D0: release the current task and resume the scheduler. */
static int finish_task(const f3mem_t *m, f3regs_t *r)
{
    r->a[6] = rd32(m, 0x413000u);                        /* 0x0016D0 movea.l */
    wr16(m, r->a[6] - 2u, 0u);                          /* 0x0016D6 clr.w */
    for (;;) {                                           /* 0x0016DA bra.w */
        r->a[6] += 0x1FEu;                               /* 0x001512 lea */
        if (r->a[6] >= 0x413000u) {                      /* 0x001516, 0x00151C */
            r->a[7] = rd32(m, 0x413004u);                /* 0x001520 movea.l */
            break;
        }

        /* 0x0014B6..0x0014F0 (no capture reaches it yet, not counted) */
        uint16_t status = rd16(m, r->a[6]);
        r->a[6] += 2u;
        r->d[1] = set_word(r->d[1], status);
        if ((status & 0x8000u) == 0u)
            continue;
        r->a[7] = rd32(m, r->a[6]);
        r->d[1] = set_word(r->d[1], status + 1u);
        if (status == 0xFFFFu) {
            uint32_t timer = r->a[7] + 0x40u;
            uint16_t remaining = rd16(m, timer) - 1u;
            wr16(m, timer, remaining);
            if (remaining != 0u)
                continue;
            wr32(m, 0x413000u, r->a[6]);
        } else {
            wr32(m, 0x413000u, r->a[6]);
            wr16(m, r->a[6] + 6u, 0u);
            r->a[6] -= 2u;
            wr16(m, r->a[6], 0xFFFFu);
        }
        for (unsigned i = 0; i < 8; ++i) {
            r->d[i] = rd32(m, r->a[7]);
            r->a[7] += 4u;
        }
        for (unsigned i = 0; i < 7; ++i) {
            r->a[i] = rd32(m, r->a[7]);
            r->a[7] += 4u;
        }
        break;
    }

    r->sr &= 0xF0FFu;                                    /* 0x001526 andi.w */
    r->pc = rd32(m, r->a[7]) & 0xFFFFFFu;                /* 0x00152A rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x00285C: disable layer 0 before clearing its tile RAM. */
static void disable_layer(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x7F1Eu;
    wr16(m, addr, rd16(m, addr) & 0xDFFFu);              /* 0x00285C andi.w */
    r->a[7] += 4u;                                       /* 0x002862 rts */
}

/* ROM 0x00282C: enable layer 0 after clearing its tile RAM. */
static void enable_layer(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x7F1Eu;
    wr16(m, addr, rd16(m, addr) | 0x2000u);              /* 0x00282C ori.w */
    r->a[7] += 4u;                                       /* 0x002832 rts */
}

int Gl_01CFFC(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x01D002u);                          /* 0x01CFFC jsr */
    if (Gl_013000(m, r) < 0)
        return -1;
    push_long(m, r, 0x01D006u);                          /* 0x01D002 jsr */
    disable_layer(m, r);
    r->a[0] = 0x610000u;                                 /* 0x01D006 lea */
    push_long(m, r, 0x01D012u);                          /* 0x01D00C jsr */
    if (clear_tile_ram(m, r) < 0)
        return -1;
    push_long(m, r, 0x01D016u);                          /* 0x01D012 jsr */
    enable_layer(m, r);
    wr32(m, r->a[5] - 0x4724u, 0x01DDA6u);             /* 0x01D016 move.l */
    push_long(m, r, 0x01D024u);                          /* 0x01D01E jsr */
    return finish_task(m, r);
}
