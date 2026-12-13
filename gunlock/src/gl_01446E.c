/* ROM 0x01446E: stream the transition map, blend the palette and clear the layer. */
#include "gl_auto.h"

/* Each segment ends at the first task switch. The saved JSR PC belongs to
 * this task, while r->pc is the PC selected by the scheduler. The first
 * yield saves SP = entry SP - 0x46 (including the 0x01447C return PC).
 * Capturing from the last task slot avoids restoring another task. */
static int yield_frame(const f3mem_t *m, f3regs_t *r, uint32_t resume)
{
    push_word(m, r, 1u);
    push_long(m, r, resume);
    return Gl_0014F2(m, r);
}

/* ROM 0x0016D0: release the current slot and dispatch the next task. */
static int finish_task(const f3mem_t *m, f3regs_t *r)
{
    r->a[6] = rd32(m, 0x413000u);                         /* 0x0016D0 */
    wr16(m, r->a[6] - 2u, 0u);                           /* 0x0016D6 */
    for (;;) {                                            /* 0x0016DA bra.w $1512 */
        r->a[6] += 0x1FEu;                                /* 0x001512 */
        if (r->a[6] >= 0x413000u) {                       /* 0x001516, 0x00151C */
            r->a[7] = rd32(m, 0x413004u);                 /* 0x001520 */
            break;
        }
        uint16_t status = rd16(m, r->a[6]);               /* 0x0014B6 */
        r->a[6] += 2u;
        r->d[1] = set_word(r->d[1], status);
        if ((status & 0x8000u) == 0u)                     /* 0x0014B8 */
            continue;
        r->a[7] = rd32(m, r->a[6]);                       /* 0x0014BC */
        r->d[1] = set_word(r->d[1], (uint16_t)(status + 1u)); /* 0x0014BE */
        if (status == 0xFFFFu) {                          /* 0x0014C0 */
            uint32_t timer = r->a[7] + 0x40u;
            uint16_t left = (uint16_t)(rd16(m, timer) - 1u);
            wr16(m, timer, left);                         /* 0x0014C2 */
            if (left != 0u)                               /* 0x0014C6 */
                continue;
            wr32(m, 0x413000u, r->a[6]);                  /* 0x0014CA */
        } else {
            wr32(m, 0x413000u, r->a[6]);                  /* 0x0014DA */
            wr16(m, r->a[6] + 6u, 0u);                    /* 0x0014E0 */
            r->a[6] -= 2u;
            wr16(m, r->a[6], 0xFFFFu);                    /* 0x0014E4 */
        }
        for (unsigned i = 0; i < 8u; ++i) {               /* 0x0014D0, 0x0014E8 */
            r->d[i] = rd32(m, r->a[7]);
            r->a[7] += 4u;
        }
        for (unsigned i = 0; i < 7u; ++i) {
            r->a[i] = rd32(m, r->a[7]);
            r->a[7] += 4u;
        }
        break;
    }
    r->sr &= 0xF0FFu;                                     /* 0x0014D4, 0x0014EC, 0x001526 */
    r->pc = rd32(m, r->a[7]) & 0xFFFFFFu;                 /* 0x0014D8, 0x0014F0, 0x00152A */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x013414: clear one 1 KiB chunk per frame, returning after eight yields. */
static int clear_tiles(const f3mem_t *m, f3regs_t *r, int resume)
{
    if (resume) {
        r->a[7] += 2u;                                    /* 0x01342C */
        r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - 1u)); /* 0x01342E dbra */
        if ((uint16_t)r->d[2] == 0xFFFFu) {
            r->pc = rd32(m, r->a[7]) & 0xFFFFFFu;         /* 0x013432 rts */
            r->a[7] += 4u;
            return 1;
        }
    } else {
        r->d[0] = 0u;                                     /* 0x013414 */
        r->d[2] = 7u;                                     /* 0x013416 */
    }
    r->d[1] = set_word(r->d[1], 0xFFu);                   /* 0x013418 */
    do {
        wr32(m, r->a[0], r->d[0]);                        /* 0x01341C */
        r->a[0] += 4u;
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u)); /* 0x01341E */
    } while ((uint16_t)r->d[1] != 0xFFFFu);
    return yield_frame(m, r, 0x01342Cu);                   /* 0x013422, 0x013426 */
}

static int sleep_frames(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t resume)
{
    push_word(m, r, frames);
    push_long(m, r, resume);
    return Gl_0014F2(m, r);
}

static int dbra(uint32_t *counter)
{
    *counter = set_word(*counter, *counter - 1u);
    return (uint16_t)*counter != 0xFFFFu;
}

/* DATA 0x0130D4-0x0130F3: eight long draw targets selected by 0x0130CC. */
static int draw_block(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    static int (*const draw[])(const f3mem_t *, f3regs_t *) = {
        Gl_001F7C, Gl_0021A8, Gl_00208C, Gl_002320,
        Gl_002000, Gl_002260, Gl_002116, Gl_0023DE
    };
    uint32_t desc = rd32(m, r->a[2]);                      /* 0x0130BA */
    r->a[2] += 4u;
    r->d[2] = desc & 0x0FFFFFFFu;                          /* 0x0130BC, 0x0130BE */
    r->a[1] = r->d[2];                                     /* 0x0130C4 */
    r->d[1] = ((desc << 3) & 0xFFFF0000u) | (desc >> 29);  /* 0x0130C6, 0x0130C8 */
    push_long(m, r, ret);                                  /* 0x0130CC */
    return draw[desc >> 29](m, r);
}

/* ROM 0x0024A4: clear the rectangle specified by the two DBRA counters. */
static void clear_rect(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, r->d[2]);                              /* 0x0024A4 */
    r->d[2] = 0u;                                          /* 0x0024A6 */
    for (unsigned y = 0; y <= (uint16_t)r->d[1]; ++y) {    /* 0x0024A8, 0x0024B8, 0x0024BA */
        r->a[1] = r->a[0];                                 /* 0x0024AC */
        for (unsigned x = 0; x <= (uint16_t)r->d[0]; ++x) { /* 0x0024AA, 0x0024B0 */
            wr32(m, r->a[1], 0u);                          /* 0x0024AE */
            r->a[1] += 4u;
        }
        r->a[0] += 0x100u;                                 /* 0x0024B4 */
    }
    r->d[1] = 0xFFFFFFFFu;
    r->d[2] = rd16(m, r->a[7]);                            /* 0x0024BE */
    r->a[7] += 6u;                                         /* 0x0024C0 */
}

/* ROM 0x013090: a negative block header suspends this loader before its
 * operands. D0 still holds the header when the scheduler resumes it. */
static int load_transition(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x0130A6u) {
        r->a[7] += 2u;                                     /* 0x0130A6 */
        goto operands;
    }
    for (;;) {
        uint16_t cmd = rd16(m, r->a[2]);                   /* 0x013090 */
        r->a[2] += 2u;
        r->d[0] = set_word(r->d[0], cmd);
        if (cmd & 0x8000u) {                               /* 0x013092 */
            if (cmd != 0xFFFFu)                            /* 0x013094, 0x013098 */
                return yield_frame(m, r, 0x0130A6u);       /* 0x01309C, 0x0130A0 */
            r->pc = rd32(m, r->a[7]) & 0xFFFFFFu;         /* 0x01309A */
            r->a[7] += 4u;
            return 1;
        }
operands:
        if (r->d[0] & 0x4000u) {                           /* 0x0130A8, 0x0130AC */
            r->d[1] = set_word(r->d[1], r->d[0] & 0x3FFFu); /* 0x0130F4, 0x0130F8 */
            r->d[0] = set_word(r->d[0], rd16(m, r->a[2])); /* 0x0130FA */
            r->d[2] = set_word(r->d[2], rd16(m, r->a[2] + 2u)); /* 0x0130FC */
            r->a[2] += 4u;
            r->a[0] = r->a[3] + (int16_t)r->d[2];          /* 0x0130FE */
            push_long(m, r, 0x013108u);                    /* 0x013102 */
            clear_rect(m, r);
            continue;                                      /* 0x013108 */
        }
        r->d[0] = ((r->d[0] & 0x1FFu) << 16) | (r->d[0] >> 16); /* 0x0130AE, 0x0130B2 */
        r->d[2] = set_word(r->d[2], rd16(m, r->a[2]));     /* 0x0130B4 */
        r->a[2] += 2u;
        r->a[0] = r->a[3] + (int16_t)r->d[2];              /* 0x0130B6 */
        int rc = draw_block(m, r, 0x0130D2u);
        if (rc < 0) return rc;
    }                                                      /* 0x0130D2 */
}

/* A saved PC resumes after the scheduler call, including the two nested
 * workers. A fresh call enters at the start of the transition. */
int Gl_01446E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    switch (r->pc) {
    default:
    case 0x01446Eu:
        r->pc = 0x01446Eu;
        r->a[3] = 0x614000u;                               /* 0x01446E */
        r->a[2] = 0x014C30u;                               /* 0x014474 */
        push_long(m, r, 0x01447Cu);                        /* 0x014478 */
        /* fall through */
    case 0x0130A6u: {
        int rc = load_transition(m, r);
        if (rc <= 0) return rc;
        if (r->pc != 0x01447Cu) return 0;
    }
        /* fall through */
    case 0x01447Cu:
        return sleep_frames(m, r, 8u, 0x014486u);          /* 0x01447C, 0x014480 */
    case 0x014486u:
        r->a[7] += 2u;                                     /* 0x014486 */
        r->d[0] = set_word(r->d[0], 0x2484u);              /* 0x014488 */
        r->d[1] = 30u;                                     /* 0x01448C */
        r->a[0] = 0x013690u;                               /* 0x01448E */
        r->d[2] = set_word(r->d[2], 0xFFu);                /* 0x014492 */
        goto brighten;
    case 0x0144AAu:
        r->a[7] += 2u;                                     /* 0x0144AA */
        if (!dbra(&r->d[2])) goto wait_phase;              /* 0x0144AC */
brighten:
        if (rd16(m, a5 - 0x5CE4u) & 0x8000u) goto change_mode; /* 0x014496, 0x01449A */
        push_long(m, r, 0x0144A0u);                        /* 0x01449C */
        if (Gl_002D74(m, r) < 0) return -1;
        return yield_frame(m, r, 0x0144AAu);               /* 0x0144A0, 0x0144A4 */
    case 0x0144C0u:
        r->a[7] += 2u;                                     /* 0x0144C0, 0x0144C2 */
wait_phase:
        if (!(rd16(m, a5 - 0x5CE4u) & 0x8000u))            /* 0x0144B0, 0x0144B4 */
            return yield_frame(m, r, 0x0144C0u);           /* 0x0144B6, 0x0144BA */
change_mode:
        push_long(m, r, 0x0144CAu);                        /* 0x0144C4 */
        if (Gl_013454(m, r) < 0) return -1;
        return sleep_frames(m, r, 2u, 0x0144D4u);          /* 0x0144CA, 0x0144CE */
    case 0x0144D4u:
        r->a[7] += 2u;                                     /* 0x0144D4 */
        r->d[2] = set_word(r->d[2], 0xFFu);                /* 0x0144D6 */
        r->d[7] = 15u;                                     /* 0x0144DA */
        goto blend;
    case 0x014500u:
        r->a[7] += 2u;                                     /* 0x014500 */
        r->d[2] = set_word(r->d[2], r->d[2] - 12u);        /* 0x014502 */
        if (dbra(&r->d[7])) {                              /* 0x014506 */
blend:
            r->d[0] = set_word(r->d[0], 0x2484u);          /* 0x0144DC */
            r->d[1] = 30u;                                 /* 0x0144E0 */
            r->a[0] = 0x013690u;                           /* 0x0144E2 */
            push_long(m, r, 0x0144ECu);                    /* 0x0144E6 */
            if (Gl_002C50(m, r) < 0) return -1;
            r->a[0] = 0x0145C2u;                           /* 0x0144EC */
            push_long(m, r, 0x0144F6u);                    /* 0x0144F0 */
            if (Gl_002CCA(m, r) < 0) return -1;
            return yield_frame(m, r, 0x014500u);           /* 0x0144F6, 0x0144FA */
        }
        r->d[0] = set_word(r->d[0], 0x2484u);              /* 0x01450A */
        r->d[1] = 30u;                                     /* 0x01450E */
        r->a[0] = 0x013690u;                               /* 0x014510 */
        push_long(m, r, 0x01451Au);                        /* 0x014514 */
        if (Gl_002C50(m, r) < 0) return -1;
        r->d[0] = set_word(r->d[0], 0x2484u);              /* 0x01451A */
        r->d[1] = 30u;                                     /* 0x01451E */
        r->a[0] = 0x0145C2u;                               /* 0x014520 */
        r->d[2] = 64u;                                     /* 0x014524 */
        push_long(m, r, 0x01452Cu);                        /* 0x014526 */
        if (Gl_002CCA(m, r) < 0) return -1;
        return yield_frame(m, r, 0x014536u);               /* 0x01452C, 0x014530 */
    case 0x014536u:
        r->a[7] += 2u;                                     /* 0x014536 */
        r->d[0] = set_word(r->d[0], 0x2484u);              /* 0x014538 */
        r->d[1] = 30u;                                     /* 0x01453C */
        r->a[0] = 0x0145C2u;                               /* 0x01453E */
        r->d[2] = 3u;                                      /* 0x014542 */
        r->d[7] = 63u;                                     /* 0x014544 */
        goto fade_red;
    case 0x014550u:
        r->a[7] += 2u;                                     /* 0x014550 */
        push_long(m, r, 0x014558u);                        /* 0x014552 */
        if (Gl_002CCA(m, r) < 0) return -1;
        if (dbra(&r->d[7]))                                /* 0x014558 */
fade_red:
            return yield_frame(m, r, 0x014550u);           /* 0x014546, 0x01454A */
        r->d[2] = 4u;                                      /* 0x01455C */
        r->d[7] = 63u;                                     /* 0x01455E */
        goto darken;
    case 0x01456Au:
        r->a[7] += 2u;                                     /* 0x01456A */
        push_long(m, r, 0x014572u);                        /* 0x01456C */
        if (Gl_002D44(m, r) < 0) return -1;
        if (dbra(&r->d[7]))                                /* 0x014572 */
darken:
            return yield_frame(m, r, 0x01456Au);           /* 0x014560, 0x014564 */
        r->d[0] = set_word(r->d[0], 0x2484u);              /* 0x014576 */
        r->d[1] = 30u;                                     /* 0x01457A */
        r->a[0] = 0x0136CEu;                               /* 0x01457C */
        push_long(m, r, 0x014584u);                        /* 0x014580 */
        if (Gl_002C50(m, r) < 0) return -1;
        return yield_frame(m, r, 0x01458Eu);               /* 0x014584, 0x014588 */
    case 0x01458Eu:
        r->a[7] += 2u;                                     /* 0x01458E */
        r->a[0] = 0x614000u;                               /* 0x014590 */
        push_long(m, r, 0x01459Cu);                        /* 0x014596 */
        return clear_tiles(m, r, 0);
    case 0x01342Cu: {
        int rc = clear_tiles(m, r, 1);
        if (rc <= 0) return rc;
        if (r->pc != 0x01459Cu) return 0;
    }
        /* fall through */
    case 0x01459Cu:
        wr8(m, a5 - 0x5CCCu, 15u);                         /* 0x01459C */
        wr8(m, a5 - 0x5CCAu, 15u);                         /* 0x0145A2 */
        wr8(m, a5 - 0x5CC8u, 15u);                         /* 0x0145A8 */
        wr8(m, a5 - 0x5CD0u, 0u);                          /* 0x0145AE */
        push_long(m, r, 0x0145B8u);                        /* 0x0145B2 */
        if (Gl_013048(m, r) < 0) return -1;
        wr32(m, a5 - 0x4324u, 0u);                         /* 0x0145B8 */
        push_long(m, r, 0x0145C2u);                        /* 0x0145BC */
        return finish_task(m, r);
    }
}
