/* ROM 0x013C96: stage scroll, layer callbacks and the tasks that coordinate
 * the tile, sound and palette transitions. Dispatch by entry or saved PC. */
#include "gl_auto.h"

/* Each segment ends at the first task switch. The saved JSR PC belongs to
 * this task, while r->pc is the PC selected by the scheduler. */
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

/* ROM 0x013D7A: separate task started by 0x013D08. Its nested return PC
 * distinguishes the two tilemaps when resuming inside 0x013414. */
static int tile_worker(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x013D7Au:
        r->a[0] = 0x612000u;                              /* 0x013D7A */
        push_long(m, r, 0x013D86u);                       /* 0x013D80 */
        return clear_tiles(m, r, 0);
    case 0x013D86u:
        r->a[0] = 0x616000u;                              /* 0x013D86 */
        push_long(m, r, 0x013D92u);                       /* 0x013D8C */
        return clear_tiles(m, r, 0);
    case 0x013D92u:
        wr16(m, r->a[5] - 0x5CE4u, 0xFFFEu);             /* 0x013D92 */
        push_long(m, r, 0x013D9Eu);                       /* 0x013D98 */
        return finish_task(m, r);
    default:
        return 0;                                         /* 0x013432 returned to another caller */
    }
}

static int scroll_task(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t progress = a5 - 0x2964u;
    uint32_t phase = a5 - 0x5CE4u;

    switch (r->pc) {
    case 0x013C96u:
        /* Direct entry inherits N and V from 0x013C8E. */
        if (((r->sr >> 3) ^ (r->sr >> 1)) & 1u)          /* 0x013C96 blt.w */
            goto scroll;
        goto unlink_frame;
    case 0x013C1Au: goto after_scroll;
    case 0x013CC6u: goto after_cruise;
    case 0x013CF6u: goto after_music;
    case 0x013D44u: goto after_deceleration;
    default: return -1;
    }

scroll:
    push_long(m, r, r->d[7]);                             /* 0x013BBC */
    push_long(m, r, 0x013BC6u);                           /* 0x013BC0 */
    if (Gl_028C7C(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[6] - 0x10u);                  /* 0x013BC6 */
    wr32(m, progress, rd32(m, progress) + r->d[0]);       /* 0x013BCA */
    if (r->d[0] != 0xC0u) {                              /* 0x013BCE, 0x013BD4 */
        wr32(m, a5 - 0x3D20u, 0u);                       /* 0x013BD6 */
        r->d[0] = rd32(m, a5 - 0x3D1Cu) - 0x40u;         /* 0x013BDE, 0x013BE2 */
        if ((int32_t)r->d[0] < 0x9700)                   /* 0x013BE8, 0x013BEE */
            r->d[0] = 0x9700u;                           /* 0x013BF0 */
        wr32(m, a5 - 0x3D1Cu, r->d[0]);                  /* 0x013BF6 */
        push_long(m, r, 0x013BFEu);                       /* 0x013BFA */
        if (Gl_01327A(m, r) < 0) return -1;
    }
    push_long(m, r, 0x013C02u);                           /* 0x013BFE */
    if (Gl_0132B6(m, r) < 0) return -1;
    push_long(m, r, 0x013C08u);                           /* 0x013C02 */
    if (Gl_028CA8(m, r) < 0) return -1;
    push_long(m, r, 0x013C0Cu);                           /* 0x013C08 */
    if (Gl_01320E(m, r) < 0) return -1;
    r->d[7] = rd32(m, r->a[7]);                          /* 0x013C0C */
    r->a[7] += 4u;
    return yield_frame(m, r, 0x013C1Au);                   /* 0x013C10, 0x013C14 */

after_scroll:
    r->a[7] += 2u;                                        /* 0x013C1A */
    if ((int32_t)rd32(m, progress) >= 0x102E00) {         /* 0x013C1C, 0x013C24 */
        r->d[0] = rd32(m, r->a[6] - 0x10u) + 3u;         /* 0x013C26, 0x013C2A */
        if ((int32_t)r->d[0] >= 0x400)                    /* 0x013C2C, 0x013C32 */
            r->d[0] = 0x400u;                            /* 0x013C34 */
        wr32(m, r->a[6] - 0x10u, r->d[0]);               /* 0x013C3A */
    }
    if ((int32_t)rd32(m, progress) >= 0xF9000 &&          /* 0x013C3E, 0x013C46 */
        !(r->d[7] & 2u)) {                               /* 0x013C48, 0x013C4C */
        r->d[7] |= 2u;                                    /* 0x013C4E */
        push_long(m, r, 0x013C58u);                       /* 0x013C52 */
        if (Gl_005AB2(m, r) < 0) return -1;
        wr8(m, a5 - 0x473Eu, 0xFFu);                     /* 0x013C58 */
    }
    if ((int32_t)rd32(m, progress) >= 0xFEA00 &&          /* 0x013C5C, 0x013C64 */
        !(r->d[7] & 1u)) {                               /* 0x013C66, 0x013C6A */
        r->d[7] |= 1u;                                    /* 0x013C6C */
        push_long(m, r, 0x013D9Eu);                       /* 0x013C70 */
        push_word(m, r, 1u);                              /* 0x013C76 */
        push_long(m, r, 0x013C80u);                       /* 0x013C7A */
        if (Gl_0016AA(m, r) < 0) return -1;
        r->a[7] += 6u;                                    /* 0x013C80 */
    }
    if (rd32(m, r->a[6] - 0x10u) != 0x400u ||            /* 0x013C82, 0x013C8A */
        (int32_t)rd32(m, progress) < 0x118000)            /* 0x013C8E, 0x013C96 */
        goto scroll;

unlink_frame:
    r->a[7] = r->a[6];                                    /* 0x013C9A unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
cruise:
    wr32(m, a5 - 0x2954u, 0x400u);                       /* 0x013C9C */
    push_long(m, r, 0x013CAAu);                           /* 0x013CA4 */
    if (Gl_028C7C(m, r) < 0) return -1;
    wr32(m, progress, 0u);                                /* 0x013CAA */
    push_long(m, r, 0x013CB2u);                           /* 0x013CAE */
    if (Gl_0132B6(m, r) < 0) return -1;
    push_long(m, r, 0x013CB8u);                           /* 0x013CB2 */
    if (Gl_028D14(m, r) < 0) return -1;
    push_long(m, r, 0x013CBCu);                           /* 0x013CB8 */
    if (Gl_01320E(m, r) < 0) return -1;
    return yield_frame(m, r, 0x013CC6u);                   /* 0x013CBC, 0x013CC0 */

after_cruise:
    r->a[7] += 2u;                                        /* 0x013CC6 */
    if (rd16(m, phase) == 0u)                             /* 0x013CC8, 0x013CCC */
        goto cruise;
    push_long(m, r, 0x013CD4u);                           /* 0x013CCE */
    if (Gl_005A90(m, r) < 0) return -1;

wait_for_clear:
    push_long(m, r, 0x013CDAu);                           /* 0x013CD4 */
    if (Gl_028C7C(m, r) < 0) return -1;
    wr32(m, progress, 0u);                                /* 0x013CDA */
    push_long(m, r, 0x013CE2u);                           /* 0x013CDE */
    if (Gl_0132B6(m, r) < 0) return -1;
    push_long(m, r, 0x013CE8u);                           /* 0x013CE2 */
    if (Gl_028D14(m, r) < 0) return -1;
    push_long(m, r, 0x013CECu);                           /* 0x013CE8 */
    if (Gl_01320E(m, r) < 0) return -1;
    return yield_frame(m, r, 0x013CF6u);                   /* 0x013CEC, 0x013CF0 */

after_music:
    r->a[7] += 2u;                                        /* 0x013CF6 */
    if (!(rd16(m, phase) & 0x8000u))                      /* 0x013CF8, 0x013CFC */
        goto wait_for_clear;
    push_long(m, r, 0x013D7Au);                           /* 0x013CFE */
    push_word(m, r, 1u);                                  /* 0x013D04 */
    push_long(m, r, 0x013D0Eu);                           /* 0x013D08 */
    if (Gl_0016AA(m, r) < 0) return -1;
    r->a[7] += 6u;                                        /* 0x013D0E */
    r->d[7] = 0x400u;                                     /* 0x013D10 */

decelerate:
    push_long(m, r, r->d[7]);                             /* 0x013D16 */
    push_long(m, r, 0x013D20u);                           /* 0x013D1A */
    if (Gl_028C7C(m, r) < 0) return -1;
    wr32(m, progress, 0u);                                /* 0x013D20 */
    wr32(m, a5 - 0x2954u, r->d[7]);                      /* 0x013D24 */
    push_long(m, r, 0x013D2Cu);                           /* 0x013D28 */
    if (Gl_0132B6(m, r) < 0) return -1;
    push_long(m, r, 0x013D32u);                           /* 0x013D2C */
    if (Gl_028D14(m, r) < 0) return -1;
    push_long(m, r, 0x013D36u);                           /* 0x013D32 */
    if (Gl_01320E(m, r) < 0) return -1;
    r->d[7] = rd32(m, r->a[7]);                          /* 0x013D36 */
    r->a[7] += 4u;
    return yield_frame(m, r, 0x013D44u);                   /* 0x013D3A, 0x013D3E */

after_deceleration:
    r->a[7] += 2u;                                        /* 0x013D44 */
    r->d[7] -= 4u;                                        /* 0x013D46 */
    if ((int32_t)r->d[7] < 0xC0)                          /* 0x013D48, 0x013D4E */
        r->d[7] = 0xC0u;                                  /* 0x013D50 */
    if (rd16(m, phase) != 0xFFFEu ||                      /* 0x013D56, 0x013D5C */
        rd32(m, a5 - 0x4324u) != 0u ||                   /* 0x013D5E, 0x013D62 */
        r->d[7] != 0xC0u ||                               /* 0x013D64, 0x013D6A */
        !(rd8(m, a5 - 0x5D1Cu) & 0x80u))                 /* 0x013D6C, 0x013D70 */
        goto decelerate;
    wr8(m, a5 - 0x473Eu, 0u);                            /* 0x013D72 */
    r->pc = 0x01517Eu;                                    /* 0x013D76 bra.w */
    return 0;
}

/* Ordinary layer callbacks return to their caller, unlike the task switches. */
static int layer_rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]) & 0xFFFFFFu;
    r->a[7] += 4u;
    return 0;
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

/* ROM 0x0B55EA: send a length-prefixed packet to the sound ring. */
static void send_packet(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    push_long(m, r, ret);
    uint32_t p = r->a[5] + 0x7122u;                        /* 0x0B55EA */
    unsigned n = rd8(m, p);                                /* 0x0B55EE, 0x0B55F0 */
    for (unsigned i = 0; i < n; ++i) {                     /* 0x0B55F6, 0x0B55F8, 0x0B5604 */
        wr8(m, r->a[1] + (int16_t)r->d[1], rd8(m, p++));   /* 0x0B55F2, 0x0B55FA */
        r->d[1] = set_word(r->d[1], (r->d[1] + 1u) & 0x3FFu); /* 0x0B55FE, 0x0B5600 */
    }
    r->a[7] += 4u;                                         /* 0x0B5608 */
}

/* ROM 0x0B574E: replace the effect on the selected channel. D0/A2 are
 * scratch until the enclosing dispatcher's MOVEM restores them. */
static void queue_effect(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a = r->a[0], p = r->a[5] + 0x7122u;
    uint8_t bank = rd8(m, a), channel = rd8(m, a + 2u);
    uint16_t index = (bank - 1u) << 3;                     /* 0x0B574E, 0x0B5750, 0x0B5752, 0x0B5756 */
    index = (index & 0xFF00u) | (uint8_t)(index + channel); /* 0x0B5758 */
    uint32_t slot = r->a[5] + 0x7075u + (int16_t)index;
    push_long(m, r, slot);                                 /* 0x0B575C */
    uint8_t old = rd8(m, slot);                            /* 0x0B5762 */
    if (old) {                                             /* 0x0B5768 */
        wr16(m, p, 0x058Fu);                               /* 0x0B576A, 0x0B576E */
        wr8(m, p + 2u, bank);                              /* 0x0B5772 */
        wr8(m, p + 3u, channel);                           /* 0x0B5774 */
        wr8(m, p + 4u, old);                               /* 0x0B5778 */
        send_packet(m, r, 0x0B577Eu);                      /* 0x0B577A */
    }
    wr16(m, p, 0x068Du);                                   /* 0x0B577E, 0x0B5782 */
    wr8(m, p + 2u, bank);                                  /* 0x0B5786 */
    wr8(m, p + 3u, channel);                               /* 0x0B5788 */
    wr8(m, p + 4u, rd8(m, a + 3u));                        /* 0x0B578C */
    wr8(m, p + 5u, rd8(m, a + 4u));                        /* 0x0B5790 */
    send_packet(m, r, 0x0B5798u);                          /* 0x0B5794 */
    wr16(m, p, 0x068Eu);                                   /* 0x0B5798, 0x0B579C */
    wr8(m, p + 2u, bank);                                  /* 0x0B57A0 */
    wr8(m, p + 3u, channel);                               /* 0x0B57A2 */
    wr8(m, p + 4u, rd8(m, a + 5u));                        /* 0x0B57A6 */
    wr8(m, p + 5u, rd8(m, a + 1u));                        /* 0x0B57AA */
    send_packet(m, r, 0x0B57B2u);                          /* 0x0B57AE */
    slot = rd32(m, r->a[7]);                               /* 0x0B57B2 */
    wr8(m, slot, rd8(m, a + 5u));                          /* 0x0B57B4 */
    r->a[7] += 8u;                                         /* 0x0B57B8 */
}

/* ROM 0x0B5698: bit 7 selects a second packet. Only the slot index and
 * the second packet mask it off, the slot itself holds the full byte. */
static void queue_track(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a = r->a[0], p = r->a[5] + 0x7122u;
    uint8_t id = rd8(m, a);                               /* 0x0B5698, 0x0B569A */
    int dual = id & 0x80u;                               /* 0x0B569C */
    wr8(m, r->a[5] + 0x70A2u + (id & 0x7Fu), id);        /* 0x0B569E, 0x0B56A2, 0x0B56C8..0x0B56D4 */
    wr16(m, p, 0x0381u);                                 /* 0x0B56A6, 0x0B56AA, 0x0B56D6, 0x0B56DA */
    wr8(m, p + 2u, id);                                  /* 0x0B56AE, 0x0B56DE */
    send_packet(m, r, dual ? 0x0B56E4u : 0x0B56B4u);     /* 0x0B56B0, 0x0B56E0 */
    wr16(m, p, 0x0486u);                                 /* 0x0B56B4..0x0B56C2, 0x0B56E4..0x0B56F2 */
    wr8(m, p + 2u, id);
    wr8(m, p + 3u, rd8(m, a + 1u));
    send_packet(m, r, dual ? 0x0B56F6u : 0x0B56C6u);
    if (dual) {                                          /* 0x0B56F6..0x0B5704 */
        wr16(m, p, 0x0486u);
        wr8(m, p + 2u, id & 0x7Fu);
        wr8(m, p + 3u, rd8(m, a + 1u));
        send_packet(m, r, 0x0B5708u);
    }
    r->a[7] += 4u;                                       /* 0x0B56C6, 0x0B5708 */
}

/* ROM 0x0B562A: the stage uses command type 0 (music) and 2 (effects). */
static int play_sound(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    if ((!(rd8(m, a5 - 0x5D1Cu) & 0x80u) &&                /* 0x0B562A, 0x0B562E */
         (!rd8(m, a5 - 0x5D50u) || !rd8(m, a5 - 0x5CF7u))) || /* 0x0B5630..0x0B563A */
        (rd8(m, a5 - 0x7F5Cu) & 0x80u)) {                  /* 0x0B563E, 0x0B5642 */
        r->a[7] += 4u;                                     /* 0x0B563C */
        return 0;
    }
    for (int i = 2; i >= 0; --i) push_long(m, r, r->a[i]); /* 0x0B5644 */
    for (int i = 2; i >= 0; --i) push_long(m, r, r->d[i]);
    uint16_t id = rd16(m, r->a[7] + 0x1Cu);                /* 0x0B564E */
    if (!rd8(m, a5 + 0x70A0u) && !(id & 0x8000u) &&        /* 0x0B5648, 0x0B564C, 0x0B5652 */
        id <= rd16(m, 0x0B5EB4u)) {                        /* 0x0B5654, 0x0B565A, 0x0B565C */
        r->a[1] = 0xC00000u;                               /* 0x0B565E */
        r->d[1] = set_word(r->d[1], rd16(m, 0xC00480u) >> 1); /* 0x0B5664, 0x0B5668 */
        r->a[0] = rd32(m, rd32(m, a5 + 0x709Cu) + 4u * id); /* 0x0B566A, 0x0B566E */
        uint8_t type = rd8(m, r->a[0]++);                  /* 0x0B5672, 0x0B5674 */
        r->d[0] = rd16(m, 0x0B568Eu + 2u * type);          /* 0x0B5676, 0x0B567A, 0x0B567C */
        push_long(m, r, 0x0B5682u);                        /* 0x0B567E */
        if (r->d[0] == 0xAu) {
            queue_track(m, r);
        } else if (r->d[0] == 0xC0u) {
            queue_effect(m, r);
        } else {
            return -1;
        }
        wr16(m, 0xC00480u, r->d[1] * 2u);                  /* 0x0B5682, 0x0B5684 */
    }
    for (unsigned i = 0; i < 3; ++i) {                     /* 0x0B5688 */
        r->d[i] = rd32(m, r->a[7] + i * 4u);
        r->a[i] = rd32(m, r->a[7] + 12u + i * 4u);
    }
    r->a[7] += 28u;                                        /* 0x0B568C */
    return 0;
}

/* ROM 0x013D9E: stop music, wait 48 frames, then start track two. */
static int music_task(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x013D9Eu) {
        push_long(m, r, 0x013DA4u);                        /* 0x013D9E */
        if (Gl_005A90(m, r) < 0) return -1;
        return sleep_frames(m, r, 0x30u, 0x013DAEu);       /* 0x013DA4, 0x013DA8 */
    }
    r->a[7] += 2u;                                         /* 0x013DAE */
    r->d[0] = 2u;                                          /* 0x013DB0 */
    push_long(m, r, 0x013DB8u);                            /* 0x013DB2 */
    /* ROM 0x005A6E: D0 = 2 always passes the track bounds check. */
    wr16(m, r->a[5] - 0x5CEAu, 2u);                        /* 0x005A78 */
    wr16(m, r->a[5] - 0x5CE8u, 2u);                        /* 0x005A7C */
    r->a[0] = 0x005A40u;                                   /* 0x005A80 */
    push_word(m, r, rd16(m, r->a[0]));                     /* 0x005A84 */
    push_long(m, r, 0x005A8Cu);                            /* 0x005A86 */
    if (play_sound(m, r) < 0) return -1;
    r->a[7] += 6u;                                         /* 0x005A8C, 0x005A8E */
    push_long(m, r, 0x013DBEu);                            /* 0x013DB8 */
    return finish_task(m, r);
}

/* ROM 0x013DBE: four timed effects. Each JSR leaves its own return PC. */
static int effect_task(const f3mem_t *m, f3regs_t *r)
{
    static const struct { uint32_t resume; uint16_t delay, sound; } cues[] = {
        {0x013DC8u, 0x159u, 0x3Cu},                        /* 0x013DBE..0x013DD4 */
        {0x013DE0u, 0x055u, 0x3Du},                        /* 0x013DD6..0x013DEC */
        {0x013DF8u, 0x064u, 0x3Bu},                        /* 0x013DEE..0x013E04 */
        {0x013E10u, 0x028u, 0x3Fu},                        /* 0x013E06..0x013E1C */
    };
    unsigned i = 0;
    if (r->pc != 0x013DBEu) {
        while (i < 4u && cues[i].resume != r->pc) ++i;
        if (i == 4u) return -1;
        r->a[7] += 2u;
        push_word(m, r, cues[i].sound);
        push_long(m, r, cues[i].resume + 12u);
        if (play_sound(m, r) < 0) return -1;
        r->a[7] += 2u;
        ++i;
    }
    if (i < 4u) return sleep_frames(m, r, cues[i].delay, cues[i].resume);
    push_long(m, r, 0x013E24u);                            /* 0x013E1E */
    return finish_task(m, r);
}

/* Both tile interpreters use the orientation table at 0x0130D4. */
static int draw_block(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    static int (*const draw[])(const f3mem_t *, f3regs_t *) = {
        Gl_001F7C, Gl_0021A8, Gl_00208C, Gl_002320,
        Gl_002000, Gl_002260, Gl_002116, Gl_0023DE
    };
    uint32_t desc = rd32(m, r->a[2]);                      /* 0x0130BA, 0x013162 */
    r->a[2] += 4u;
    r->d[2] = desc & 0x0FFFFFFFu;                          /* 0x0130BC, 0x0130BE, 0x013164, 0x013166 */
    r->a[1] = r->d[2];                                     /* 0x0130C4, 0x01316C */
    r->d[1] = ((desc << 3) & 0xFFFF0000u) | (desc >> 29);  /* 0x0130C6, 0x0130C8, 0x01316E, 0x013170 */
    push_long(m, r, ret);                                  /* 0x0130CC, 0x013174 */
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

/* ROM 0x01310A: advance one column group. The next bit-14 marker belongs
 * to the next update. $8001 redirects the stream and $8002 stops it. */
static int update_columns(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t col = rd16(m, a4 + 0x1Au);
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x18u) - col); /* 0x01310A, 0x01310E */
    if ((int16_t)r->d[0] < 0x40) {                         /* 0x013112, 0x013116 */
        r->a[7] += 4u;                                     /* 0x013118 */
        return 0;
    }
    int layer = (int16_t)rd16(m, a4 + 4u);                 /* 0x01311A */
    r->a[3] = rd32(m, 0x0131D8u + layer * 4) + 0x1000u;    /* 0x01311E, 0x013124 */
    col += 0x40u;                                          /* 0x013128, 0x01312C */
    wr16(m, a4 + 0x1Au, col);                              /* 0x013130 */
    r->a[3] += ((col + 0x140u) & 0x3F0u) >> 2;             /* 0x013134..0x01313E */
    r->a[2] = rd32(m, a4 + 0x1Cu);                         /* 0x013140 */
    do {
        uint16_t cmd = rd16(m, r->a[2]);                   /* 0x013144 */
        r->a[2] += 2u;
        if (cmd & 0x8000u) {                               /* 0x013146 */
            r->d[0] = set_word(r->d[0], cmd & 0xFFu);      /* 0x013186 */
            if ((uint8_t)cmd != 0u) {                      /* 0x01318A */
                if ((uint8_t)cmd != 1u) {                  /* 0x01318C, 0x013190 */
                    r->a[2] -= 2u;                         /* 0x013192 */
                    break;
                }
                r->a[2] = rd32(m, r->a[2]);                /* 0x01319A */
                continue;
            }
        }
        int y = (int8_t)rd8(m, r->a[2]++);                 /* 0x013150..0x013154, 0x0131AA..0x0131AE */
        int x = (int8_t)rd8(m, r->a[2]++);                 /* 0x013158..0x01315E, 0x0131B2..0x0131B8 */
        r->a[0] = r->a[3] + y * 256 + x * 4;               /* 0x01314E, 0x013156, 0x013160, 0x0131A8, 0x0131B0, 0x0131BA */
        if (cmd & 0x8000u) {
            r->d[1] = rd8(m, r->a[2]++);                   /* 0x0131BC, 0x0131BE */
            r->d[0] = rd8(m, r->a[2]++);                   /* 0x0131C0, 0x0131C2 */
            push_long(m, r, 0x0131CAu);                    /* 0x0131C4 */
            clear_rect(m, r);
        } else {
            r->d[0] = ((cmd & 0x1FFu) << 16) | (r->d[0] >> 16); /* 0x013148, 0x01314C */
            if (draw_block(m, r, 0x01317Au) < 0) return -1;
        }
    } while (!(rd8(m, r->a[2]) & 0x40u));                  /* 0x01317A, 0x01317E, 0x01319C, 0x0131A0, 0x0131CA, 0x0131CE */
    wr32(m, a4 + 0x1Cu, r->a[2]);                          /* 0x013180, 0x013194, 0x0131A2, 0x0131D2 */
    r->a[7] += 4u;                                         /* 0x013184, 0x013198, 0x0131A6, 0x0131D6 */
    return 0;
}

/* ROM 0x013E46: scroll the rear layer and load newly visible columns. */
static int rear_tick(const f3mem_t *m, f3regs_t *r)
{
    uint32_t y = r->a[5] - 0x7F3Cu, offset = r->a[4] + 0x34u;
    push_long(m, r, 0x013E4Au);                            /* 0x013E46 */
    if (Gl_012D4C(m, r) < 0) return -1;
    wr16(m, y, rd16(m, y) - 0x20u);                        /* 0x013E4A */
    wr16(m, offset, rd16(m, offset) - 0x20u);              /* 0x013E50 */
    push_long(m, r, 0x013E5Au);                            /* 0x013E56 */
    if (update_columns(m, r) < 0) return -1;
    return layer_rts(m, r);                                /* 0x013E5A */
}

/* ROM 0x013E24: initialize the rear layer. */
static int rear_init(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[4] + 0x16u, 0x203u);                      /* 0x013E24 */
    r->d[0] = 0x8000u;                                     /* 0x013E2A */
    r->d[1] = set_word(r->d[1], 0x5556u);                  /* 0x013E30 */
    r->a[0] = 0x013E5Cu;                                   /* 0x013E34 */
    push_long(m, r, 0x013E3Cu);                            /* 0x013E38 */
    if (Gl_013250(m, r) < 0) return -1;
    wr8(m, r->a[4] + 0x30u, 0xFFu);                        /* 0x013E3C */
    wr32(m, r->a[4], 0x013E46u);                           /* 0x013E40 */
    return rear_tick(m, r);
}

/* DATA 0x013E5C-0x014037: rear layer column commands, ending in $8001 and a pointer back to $01402C. */
/* DATA 0x014070-0x0141E3: second column stream selected by LEA at $014048, ending in $8002. */

/* ROM 0x014228: delay before installing the scanline effect. */
static int transition_timer(const f3mem_t *m, f3regs_t *r)
{
    uint32_t timer = r->a[4] + 0x40u;
    uint16_t left = rd16(m, timer) - 1u;                   /* 0x014228 */
    wr16(m, timer, left);
    if (!(left & 0x8000u)) return layer_rts(m, r);         /* 0x01422C, 0x01422E */
    push_long(m, r, 0x014236u);                            /* 0x014230 */
    if (Gl_009DFC(m, r) < 0) return -1;
    wr32(m, r->a[4], 0x01423Eu);                           /* 0x014236 */
    return layer_rts(m, r);                                /* 0x01423C */
}

/* ROM 0x014056: switch from scrolling to the transition on the end marker. */
static int middle_tick(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    if (r->pc == 0x014208u) goto spawn;
    if (r->pc != 0x0141E4u &&
        rd16(m, rd32(m, r->a[4] + 0x1Cu)) != 0x8002u) {    /* 0x014056, 0x01405E */
        push_long(m, r, 0x014066u);                        /* 0x014062 */
        if (Gl_012B24(m, r) < 0) return -1;
        wr16(m, a5 - 0x7F48u, rd16(m, a5 - 0x7F48u) + 8u); /* 0x014066 */
        push_long(m, r, 0x01406Eu);                        /* 0x01406A */
        if (update_columns(m, r) < 0) return -1;
        return layer_rts(m, r);                            /* 0x01406E */
    }
    push_long(m, r, 0x0141EAu);                            /* 0x0141E4 */
    if (Gl_013434(m, r) < 0) return -1;
    r->d[1] = 30u;                                         /* 0x0141EA */
    r->d[0] = set_word(r->d[0], 0x2484u);                  /* 0x0141EC */
    r->d[2] = set_word(r->d[2], 0xFFu);                    /* 0x0141F0 */
    push_long(m, r, 0x0141F8u);                            /* 0x0141F4 */
    if (Gl_002D74(m, r) < 0) return -1;
    wr16(m, a5 - 0x7F1Au, 0x9005u);                        /* 0x0141F8 */
    return yield_frame(m, r, 0x014208u);                   /* 0x0141FE, 0x014202 */
spawn:
    r->a[7] += 2u;                                         /* 0x014208 */
    push_long(m, r, 0x01446Eu);                            /* 0x01420A */
    push_word(m, r, 1u);                                   /* 0x014210 */
    push_long(m, r, 0x01421Au);                            /* 0x014214 */
    if (Gl_0016AA(m, r) < 0) return -1;
    r->a[7] += 6u;                                         /* 0x01421A */
    wr16(m, r->a[4] + 0x40u, 16u);                         /* 0x01421C */
    wr32(m, r->a[4], 0x014228u);                           /* 0x014222 */
    return transition_timer(m, r);
}

/* ROM 0x014038: initialize the middle layer. */
static int middle_init(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[4] + 0x16u, 0x103u);                      /* 0x014038 */
    r->d[0] = 0x20000u;                                    /* 0x01403E */
    r->d[1] = set_word(r->d[1], 0xAAABu);                  /* 0x014044 */
    r->a[0] = 0x014070u;                                   /* 0x014048 */
    push_long(m, r, 0x014050u);                            /* 0x01404C */
    if (Gl_013250(m, r) < 0) return -1;
    wr32(m, r->a[4], 0x014056u);                           /* 0x014050 */
    return middle_tick(m, r);
}

/* ROM 0x01423E: change all three line control bytes. */
static int transition_controls(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[5] - 0x5CCCu, 11u);                        /* 0x01423E */
    wr8(m, r->a[5] - 0x5CCAu, 11u);                        /* 0x014244 */
    wr8(m, r->a[5] - 0x5CC8u, 11u);                        /* 0x01424A */
    wr32(m, r->a[4], 0x014258u);                           /* 0x014250 */
    return layer_rts(m, r);                                /* 0x014256 */
}

/* ROM 0x014258: enable the effect and reset the three line buffers. */
static int transition_enable(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[5] - 0x5CD0u, 0xFFu);                      /* 0x014258 */
    push_long(m, r, 0x014262u);                            /* 0x01425C */
    if (Gl_009DFC(m, r) < 0) return -1;
    wr32(m, r->a[4], 0x01426Au);                           /* 0x014262 */
    return layer_rts(m, r);                                /* 0x014268 */
}

/* Two matching lists start at (0,112) and end on opposite sides of X=0.
 * Gl_00DCC6 overwrites A4, so the animated pair reloads it between calls. */
static int line_list(const f3mem_t *m, f3regs_t *r, int right, int animated, uint32_t ret)
{
    /* 0x01426C..0x014290, 0x014296..0x0142BA: initial pair.
     * 0x0143FA..0x014420, 0x014428..0x01444C: moving endpoints. */
    r->d[0] = 0u;
    r->d[1] = 0x07000000u;
    uint32_t width = animated ? rd32(m, r->a[4] + 0x44u) : 0xA00000u;
    r->d[2] = right ? width : 0u - width;
    r->d[3] = animated ? rd32(m, r->a[4] + 0x48u) : 0u;
    r->d[4] = 0u;
    r->d[5] = set_word(r->d[5], 0u);
    r->d[6] = 3u;
    r->d[7] = 0x80u;
    r->a[1] = right ? 0x4030C0u : 0x4028C0u;
    push_long(m, r, ret);
    return Gl_00DCC6(m, r);
}

/* ROM 0x01426A: prepare the two scanline lists. */
static int init_lines(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[4]);                              /* 0x01426A */
    if (line_list(m, r, 0, 0, 0x014296u) < 0) return -1;
    if (line_list(m, r, 1, 0, 0x0142C0u) < 0) return -1;
    r->a[4] = rd32(m, r->a[7]);                            /* 0x0142C0 */
    r->a[7] += 4u;
    wr32(m, r->a[5] - 0x7F44u, 0x4000u);                   /* 0x0142C2 */
    wr32(m, r->a[5] - 0x7F48u, 0u);                        /* 0x0142CA */
    wr16(m, r->a[5] - 0x7F1Au, 0xB005u);                   /* 0x0142CE */
    wr32(m, r->a[4], 0x0142DCu);                           /* 0x0142D4 */
    return layer_rts(m, r);                                /* 0x0142DA */
}

static int render_lines(const f3mem_t *m, f3regs_t *r, uint32_t left, uint32_t right)
{
    r->a[4] = 0x4028C0u;                                   /* 0x014306, 0x014452 */
    push_long(m, r, left);                                 /* 0x01430C, 0x014458 */
    if (Gl_00E2A8(m, r) < 0) return -1;
    r->a[4] = 0x4030C0u;                                   /* 0x014312, 0x01445E */
    push_long(m, r, right);                                /* 0x014318, 0x014464 */
    if (Gl_00DE2E(m, r) < 0) return -1;
    r->a[4] = rd32(m, r->a[7]);                            /* 0x01431E, 0x01446A */
    r->a[7] += 4u;
    return layer_rts(m, r);                                /* 0x014320, 0x01446C */
}

/* ROM 0x01436A: narrow the two lists, accelerate the layer and write
 * one wrapped scroll word per visible scanline. */
static int animate_lines(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    r->d[0] = rd32(m, a4 + 0x4Cu) + 0x1000u;               /* 0x01436A, 0x01436E */
    wr32(m, a4 + 0x4Cu, r->d[0]);                          /* 0x014374 */
    wr32(m, a5 - 0x7F44u, rd32(m, a5 - 0x7F44u) + r->d[0]); /* 0x014378 */
    wr32(m, a5 - 0x7F48u, rd32(m, a5 - 0x7F48u) - 0x20000u); /* 0x01437C */
    wr16(m, a4 + 0x40u, rd16(m, a4 + 0x40u) + 2u);         /* 0x014384 */
    uint32_t width = rd32(m, a4 + 0x44u) - 0x14000u;       /* 0x014388 */
    wr32(m, a4 + 0x44u, width);
    if ((int32_t)width < 0x80000)                          /* 0x014390, 0x014398 */
        wr32(m, a4 + 0x44u, 0x80000u);                     /* 0x01439A */
    r->d[0] = rd32(m, a4 + 0x48u) + 0xE0000u;              /* 0x0143A2, 0x0143A6 */
    if ((int32_t)r->d[0] > 0x6F80000)                      /* 0x0143AC, 0x0143B2 */
        wr32(m, a4 + 0x48u, 0x6F80000u);                   /* 0x0143B4 */
    /* The unconditional store overwrites the preceding limit in the ROM. */
    wr32(m, a4 + 0x48u, r->d[0]);                          /* 0x0143BC */
    r->d[3] = set_word(r->d[3], 0x1FFu);                   /* 0x0143C0 */
    r->d[2] = set_word(r->d[2], rd16(m, a4 + 0x40u));      /* 0x0143C4 */
    r->d[1] = 0u;                                          /* 0x0143C8 */
    r->d[7] = set_word(r->d[7], 0xDFu);                    /* 0x0143CA */
    r->a[0] = rd32(m, a5 - 0x5CC4u);                       /* 0x0143CE */
    int reverse = rd8(m, a5 - 0x5D51u) != 0;               /* 0x0143D2, 0x0143D6 */
    if (reverse) r->d[2] = set_word(r->d[2], 0u - r->d[2]); /* 0x0143E8 */
    do {                                                   /* 0x0143D8..0x0143E6, 0x0143EA..0x0143F4 */
        r->d[0] = set_word(r->d[0], (r->d[2] - r->d[1]) & r->d[3]);
        wr16(m, r->a[0], r->d[0]);
        r->a[0] += 2u;
        r->d[1] = set_word(r->d[1], r->d[1] + (reverse ? -1 : 1));
    } while (dbra(&r->d[7]));
    push_long(m, r, r->a[4]);                              /* 0x0143F8 */
    if (line_list(m, r, 0, 1, 0x014426u) < 0) return -1;
    r->a[4] = rd32(m, r->a[7]);                            /* 0x014426 */
    if (line_list(m, r, 1, 1, 0x014452u) < 0) return -1;
    return render_lines(m, r, 0x01445Eu, 0x01446Au);
}

/* ROM 0x014322: clear the incoming row and begin the moving effect. */
static int begin_motion(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    wr16(m, a4 + 0x40u, 0x90u);                            /* 0x014322 */
    wr32(m, a4 + 0x44u, 0xA00000u);                        /* 0x014328 */
    wr32(m, a4 + 0x48u, 0u);                               /* 0x014330 */
    wr32(m, a4 + 0x4Cu, 0x15000u);                         /* 0x014338 */
    unsigned row = rd16(m, r->a[5] - 0x7F48u) + rd16(m, a4 + 0x40u); /* 0x014340, 0x014344 */
    row = (row & 0x1FFu) >> 4;                             /* 0x014348, 0x01434C */
    r->a[0] = 0x614000u + (row << 8);                      /* 0x01434E, 0x014350, 0x014356 */
    r->d[0] = 0u;                                          /* 0x014358 */
    r->d[1] = set_word(r->d[1], 63u);                      /* 0x01435A */
    do {
        wr32(m, r->a[0], r->d[0]);                         /* 0x01435E */
        r->a[0] += 4u;
    } while (dbra(&r->d[1]));                              /* 0x014360 */
    wr32(m, a4, 0x01436Au);                                /* 0x014364 */
    return animate_lines(m, r);
}

/* ROM 0x0142E8: keep scrolling until the negative phase has lasted 18 ticks. */
static int scroll_lines(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], timer = r->a[4] + 0x40u;
    if (rd16(m, a5 - 0x5CE4u) & 0x8000u) {                 /* 0x0142E8, 0x0142EC */
        uint16_t left = rd16(m, timer) - 1u;               /* 0x0142EE */
        wr16(m, timer, left);
        if (left & 0x8000u) return begin_motion(m, r);     /* 0x0142F2 */
    }
    wr32(m, a5 - 0x7F44u, rd32(m, a5 - 0x7F44u) + 0x15000u); /* 0x0142F4 */
    wr32(m, a5 - 0x7F48u, rd32(m, a5 - 0x7F48u) - 0x10000u); /* 0x0142FC */
    push_long(m, r, r->a[4]);                              /* 0x014304 */
    return render_lines(m, r, 0x014312u, 0x01431Eu);
}

/* ROM 0x0142DC: arm the transition timer. */
static int arm_lines(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[4] + 0x40u, 17u);                         /* 0x0142DC */
    wr32(m, r->a[4], 0x0142E8u);                           /* 0x0142E2 */
    return scroll_lines(m, r);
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
            layer_rts(m, r);                               /* 0x01309A */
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
        if (draw_block(m, r, 0x0130D2u) < 0) return -1;
    }                                                      /* 0x0130D2 */
}

/* ROM 0x01446E: load the transition map, fade it, then clear it in chunks. */
static int transition_task(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    switch (r->pc) {
    case 0x01446Eu:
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
    default: return -1;
    }
}

/* DATA 0x0145C2-0x0145FF: 31 RGB555 entries ($7C00), target of the 0x002CCA blends. */

/* ROM 0x014630: add the signed, scaled scroll speed to the layer offset. */
static int speed_tick(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x014634u);                            /* 0x014630 */
    if (Gl_012C04(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[5] - 0x2954u);                  /* 0x014634 */
    r->d[0] <<= 16;                                        /* 0x014638, 0x01463A swap then clr.w */
    r->d[0] = (int32_t)r->d[0] / 0xA00;                    /* 0x01463C */
    uint32_t offset = r->a[4] + 0x38u;
    wr32(m, offset, rd32(m, offset) + r->d[0]);            /* 0x014644 */
    return layer_rts(m, r);                                /* 0x014648 */
}

/* ROM 0x014618: reset the layer registers and install the speed callback. */
static int speed_reset(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[4] + 0x16u, 0x10Au);                      /* 0x014618 */
    push_long(m, r, 0x014624u);                            /* 0x01461E */
    if (Gl_013000(m, r) < 0) return -1;
    wr16(m, r->a[4] + 0x38u, 0x20u);                       /* 0x014624 */
    wr32(m, r->a[4], 0x014630u);                           /* 0x01462A */
    return speed_tick(m, r);
}

/* ROM 0x014600: initialize the speed-dependent layer. */
static int speed_init(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0u;                                          /* 0x014600 */
    wr32(m, r->a[4] + 8u, 0u);                             /* 0x014602 */
    wr32(m, r->a[4] + 12u, 0u);                            /* 0x014606 */
    wr32(m, r->a[4] + 0x10u, 0x90000u);                    /* 0x01460A */
    wr16(m, r->a[4] + 0x14u, 0xE667u);                     /* 0x014612 */
    return speed_reset(m, r);
}

/* ROM 0x01464A: fade two palettes in with steps of three and one. */
static int palette_task(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x01464Au:
        r->d[1] = 30u;                                     /* 0x01464A */
        r->d[2] = set_word(r->d[2], 0xC0u);                /* 0x01464C */
        goto first;
    case 0x014666u:
        r->a[7] += 2u;                                     /* 0x014666 */
        r->d[2] = set_word(r->d[2], r->d[2] - 3u);         /* 0x014668 */
        if (!(r->d[2] & 0x8000u)) {                        /* 0x01466A */
first:
            r->d[0] = set_word(r->d[0], 0x2004u);          /* 0x014650 */
            r->a[0] = 0x0134DEu;                           /* 0x014654 */
            push_long(m, r, 0x01465Cu);                    /* 0x014658 */
            if (Gl_002D74(m, r) < 0) return -1;
            return yield_frame(m, r, 0x014666u);           /* 0x01465C, 0x014660 */
        }
        r->d[1] = 30u;                                     /* 0x01466C */
        r->d[0] = set_word(r->d[0], 0x2004u);              /* 0x01466E */
        r->a[0] = 0x0134DEu;                               /* 0x014672 */
        push_long(m, r, 0x01467Au);                        /* 0x014676 */
        if (Gl_002C50(m, r) < 0) return -1;
        return yield_frame(m, r, 0x014684u);               /* 0x01467A, 0x01467E */
    case 0x014684u:
        r->a[7] += 2u;                                     /* 0x014684 */
        r->d[1] = 30u;                                     /* 0x014686 */
        r->d[2] = set_word(r->d[2], 0xC0u);                /* 0x014688 */
        goto second;
    case 0x0146A2u:
        r->a[7] += 2u;                                     /* 0x0146A2 */
        r->d[2] = set_word(r->d[2], r->d[2] - 1u);         /* 0x0146A4 */
        if (!(r->d[2] & 0x8000u)) {                        /* 0x0146A6 */
second:
            r->d[0] = set_word(r->d[0], 0x2104u);          /* 0x01468C */
            r->a[0] = 0x01351Cu;                           /* 0x014690 */
            push_long(m, r, 0x014698u);                    /* 0x014694 */
            if (Gl_002D74(m, r) < 0) return -1;
            return yield_frame(m, r, 0x0146A2u);           /* 0x014698, 0x01469C */
        }
        push_long(m, r, 0x0146AEu);                        /* 0x0146A8 */
        return finish_task(m, r);
    default: return -1;
    }
}

/* ROM 0x0146AE: cycle two 16-frame palettes, copying to three destinations. */
static int cycle_task(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0146AEu:
        r->a[2] = 0x01472Au;                               /* 0x0146AE */
        r->a[3] = 0x0147AAu;                               /* 0x0146B2 */
        break;
    case 0x0146C0u:
        r->a[7] += 2u;                                     /* 0x0146C0 */
        r->d[1] = 3u;                                      /* 0x0146C2 */
        r->d[0] = set_word(r->d[0], 0x226Cu);              /* 0x0146C4 */
        r->a[0] = r->a[2];                                 /* 0x0146C8 */
        push_long(m, r, 0x0146CEu);                        /* 0x0146CA */
        if (Gl_002C50(m, r) < 0) return -1;
        return yield_frame(m, r, 0x0146D8u);               /* 0x0146CE, 0x0146D2 */
    case 0x0146D8u:
        r->a[7] += 2u;                                     /* 0x0146D8 */
        r->d[1] = 3u;                                      /* 0x0146DA */
        r->d[0] = set_word(r->d[0], 0x236Cu);              /* 0x0146DC */
        r->a[0] = r->a[2];                                 /* 0x0146E0 */
        push_long(m, r, 0x0146E6u);                        /* 0x0146E2 */
        if (Gl_002C50(m, r) < 0) return -1;
        return yield_frame(m, r, 0x0146F0u);               /* 0x0146E6, 0x0146EA */
    case 0x0146F0u:
        r->a[7] += 2u;                                     /* 0x0146F0 */
        r->d[1] = 4u;                                      /* 0x0146F2 */
        r->d[0] = set_word(r->d[0], 0x496Cu);              /* 0x0146F4 */
        r->a[0] = r->a[3];                                 /* 0x0146F8 */
        push_long(m, r, 0x0146FEu);                        /* 0x0146FA */
        if (Gl_002C50(m, r) < 0) return -1;
        return yield_frame(m, r, 0x014708u);               /* 0x0146FE, 0x014702 */
    case 0x014708u:
        r->a[7] += 2u;                                     /* 0x014708 */
        r->a[2] += 8u;                                     /* 0x01470A */
        if (r->a[2] >= 0x0147AAu)                          /* 0x01470C, 0x014712 */
            r->a[2] = 0x01472Au;                           /* 0x014714 */
        r->a[3] += 10u;                                    /* 0x014718 */
        if (r->a[3] >= 0x01484Au)                          /* 0x01471C, 0x014722 */
            r->a[3] = 0x0147AAu;                           /* 0x014724 */
        break;                                             /* 0x014728 */
    default: return -1;
    }
    return yield_frame(m, r, 0x0146C0u);                   /* 0x0146B6, 0x0146BA */
}

/* DATA 0x01472A-0x0147A9: 16 groups of four colors addressed by A2. */
/* DATA 0x0147AA-0x014849: 16 groups of five colors addressed by A3. */

/* ROM 0x0148D0: write line attributes and the corresponding lookup values. */
static int line_pattern(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x7F50u) & 63u); /* 0x0148D0, 0x0148D4 */
    r->a[0] = 0x014916u + (uint16_t)r->d[0];               /* 0x0148D8 */
    r->a[1] = 0x014956u;                                   /* 0x0148DC */
    r->a[2] = rd32(m, a5 - 0x5CA8u);                       /* 0x0148E0 */
    r->a[3] = rd32(m, a5 - 0x5CB8u);                       /* 0x0148E4 */
    r->a[6] = 0x01016Cu;                                   /* 0x0148E8 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a5 - 0x7F31u); /* 0x0148EE */
    r->d[7] = set_word(r->d[7], 0xDFu);                    /* 0x0148F2 */
    do {
        uint8_t index = rd8(m, r->a[0]++);                 /* 0x0148F6 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | index;         /* 0x0148F8 */
        r->d[0] = set_word(r->d[0], (index << 8) | (uint8_t)r->d[2]); /* 0x0148FA, 0x0148FC */
        wr16(m, r->a[2], r->d[0]);                         /* 0x0148FE */
        r->a[2] += 2u;
        r->d[1] = set_word(r->d[1], index);                /* 0x014900 */
        wr16(m, r->a[3], rd16(m, r->a[6] + 2u * index));   /* 0x014904 */
        r->a[3] += 2u;
        if (r->a[0] >= r->a[1])                            /* 0x014908, 0x01490A */
            r->a[0] = 0x014916u;                           /* 0x01490C */
    } while (dbra(&r->d[7]));                              /* 0x014910 */
    return layer_rts(m, r);                                /* 0x014914 */
}

/* DATA 0x014916-0x014955: 64 cyclic byte indices into the word table at $01016C. */

/* ROM 0x014890: fade every other tick until the cleanup task can start. */
static int pattern_fade(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    push_long(m, r, 0x014894u);                            /* 0x014890 */
    if (Gl_012B24(m, r) < 0) return -1;
    wr16(m, r->a[5] - 0x7F4Eu, 0u);                        /* 0x014894 */
    push_long(m, r, 0x01489Cu);                            /* 0x014898 */
    line_pattern(m, r);
    if (rd8(m, a4 + 0x45u) & 1u) {                         /* 0x01489C, 0x0148A2 */
        r->d[0] = set_word(r->d[0], 0x2004u);              /* 0x0148A4 */
        r->d[1] = set_word(r->d[1], 30u);                  /* 0x0148A8 */
        r->d[2] = 1u;                                      /* 0x0148AC */
        push_long(m, r, 0x0148B2u);                        /* 0x0148AE */
        if (Gl_002D44(m, r) < 0) return -1;
    }
    uint16_t left = rd16(m, a4 + 0x44u) - 1u;              /* 0x0148B2 */
    wr16(m, a4 + 0x44u, left);
    if (!(left & 0x8000u)) return layer_rts(m, r);         /* 0x0148B6, 0x0148B8 */
    push_long(m, r, 0x014956u);                            /* 0x0148BA */
    push_word(m, r, 1u);                                   /* 0x0148C0 */
    push_long(m, r, 0x0148CAu);                            /* 0x0148C4 */
    if (Gl_0016AA(m, r) < 0) return -1;
    r->a[7] += 6u;                                         /* 0x0148CA */
    wr32(m, a4, 0u);                                       /* 0x0148CC */
    return layer_rts(m, r);                                /* 0x0148CE */
}

/* ROM 0x014868: begin fading when the rear stream reaches tile $0D2B86. */
static int pattern_tick(const f3mem_t *m, f3regs_t *r)
{
    uint32_t stream = rd32(m, r->a[5] - 0x4108u);
    if (rd32(m, stream + 4u) != 0x0D2B86u) {               /* 0x014868, 0x014874 */
        push_long(m, r, 0x01487Au);                        /* 0x014876 */
        if (Gl_012B24(m, r) < 0) return -1;
        wr16(m, r->a[5] - 0x7F4Eu, 0u);                    /* 0x01487A */
        push_long(m, r, 0x014882u);                        /* 0x01487E */
        line_pattern(m, r);
        return layer_rts(m, r);                            /* 0x014882 */
    }
    wr16(m, r->a[4] + 0x44u, 0x1FFu);                      /* 0x014884 */
    wr32(m, r->a[4], 0x014890u);                           /* 0x01488A */
    return pattern_fade(m, r);
}

/* ROM 0x01484A: start the patterned layer. */
static int pattern_init(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    r->d[0] = 0u;                                          /* 0x01484A */
    wr32(m, a4 + 8u, 0u);                                  /* 0x01484C */
    wr32(m, a4 + 12u, 0u);                                 /* 0x014850 */
    wr32(m, a4 + 0x10u, 0u);                               /* 0x014854 */
    wr16(m, a4 + 0x14u, 0u);                               /* 0x014858 */
    wr16(m, a4 + 0x16u, 0x101u);                           /* 0x01485C */
    wr32(m, a4, 0x014868u);                                /* 0x014862 */
    return pattern_tick(m, r);
}

/* ROM 0x014956: clear the playfield and reset both line buffers twice,
 * with a scheduler switch between writes. */
static int cleanup_task(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    switch (r->pc) {
    case 0x014956u:
        wr16(m, a5 - 0x7F1Cu, 0x5005u);                    /* 0x014956 */
        return yield_frame(m, r, 0x014966u);               /* 0x01495C, 0x014960 */
    case 0x014966u:
        r->a[7] += 2u;                                     /* 0x014966 */
        r->a[0] = 0x612000u;                               /* 0x014968 */
        push_long(m, r, 0x014974u);                        /* 0x01496E */
        return clear_tiles(m, r, 0);
    case 0x014974u:
        r->d[0] = set_word(r->d[0], 0x80u);                /* 0x014974 */
        r->a[0] = rd32(m, a5 - 0x5CA8u);                   /* 0x014978 */
        push_long(m, r, 0x014982u);                        /* 0x01497C */
        if (Gl_0133FC(m, r) < 0) return -1;
        return yield_frame(m, r, 0x01498Cu);               /* 0x014982, 0x014986 */
    case 0x01498Cu:
        r->a[7] += 2u;                                     /* 0x01498C */
        push_long(m, r, 0x014994u);                        /* 0x01498E */
        if (Gl_0133FC(m, r) < 0) return -1;
        return yield_frame(m, r, 0x01499Eu);               /* 0x014994, 0x014998 */
    case 0x01499Eu:
        r->a[7] += 2u;                                     /* 0x01499E */
        r->d[0] = set_word(r->d[0], 0x3Fu);                /* 0x0149A0 */
        r->a[0] = rd32(m, a5 - 0x5CB8u);                   /* 0x0149A4 */
        push_long(m, r, 0x0149AEu);                        /* 0x0149A8 */
        if (Gl_0133FC(m, r) < 0) return -1;
        return yield_frame(m, r, 0x0149B8u);               /* 0x0149AE, 0x0149B2 */
    case 0x0149B8u:
        r->a[7] += 2u;                                     /* 0x0149B8 */
        push_long(m, r, 0x0149C0u);                        /* 0x0149BA */
        if (Gl_0133FC(m, r) < 0) return -1;
        return yield_frame(m, r, 0x0149CAu);               /* 0x0149C0, 0x0149C4 */
    case 0x0149CAu:
        r->a[7] += 2u;                                     /* 0x0149CA */
        wr8(m, a5 - 0x5CCAu, 15u);                         /* 0x0149CC */
        wr8(m, a5 - 0x5CC8u, 15u);                         /* 0x0149D2 */
        wr16(m, a5 - 0x7F1Cu, 0x7005u);                    /* 0x0149D8 */
        push_long(m, r, 0x0149E4u);                        /* 0x0149DE */
        if (Gl_013024(m, r) < 0) return -1;
        return yield_frame(m, r, 0x0149EEu);               /* 0x0149E4, 0x0149E8 */
    case 0x0149EEu:
        r->a[7] += 2u;                                     /* 0x0149EE */
        wr32(m, a5 - 0x4524u, 0x014A04u);                  /* 0x0149F0 */
        wr16(m, a5 - 0x7F1Cu, 0x7005u);                    /* 0x0149F8 */
        push_long(m, r, 0x014A04u);                        /* 0x0149FE */
        return finish_task(m, r);
    default: return -1;
    }
}

/* ROM 0x014A2A: drift diagonally until the scroll reaches $300. */
static int drift_tick(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    if ((int16_t)rd16(m, r->a[5] - 0x7F4Cu) >= 0x300) {    /* 0x014A2A, 0x014A30 */
        wr32(m, a4, 0u);                                   /* 0x014A4C */
        return layer_rts(m, r);                            /* 0x014A4E */
    }
    wr32(m, a4 + 8u, rd32(m, a4 + 8u) - 0x68u);            /* 0x014A32 */
    wr32(m, a4 + 12u, rd32(m, a4 + 12u) + 0xB0u);          /* 0x014A3A */
    push_long(m, r, 0x014A46u);                            /* 0x014A42 */
    if (Gl_012B24(m, r) < 0) return -1;
    push_long(m, r, 0x014A4Au);                            /* 0x014A46 */
    if (update_columns(m, r) < 0) return -1;
    return layer_rts(m, r);                                /* 0x014A4A */
}

/* ROM 0x014A04: set up the drifting layer after cleanup. */
static int drift_init(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[4] + 0x16u, 0x108u);                      /* 0x014A04 */
    r->d[0] = 0x70000u;                                    /* 0x014A0A */
    r->d[1] = set_word(r->d[1], 0xE000u);                  /* 0x014A10 */
    r->a[0] = 0x014A50u;                                   /* 0x014A14 */
    push_long(m, r, 0x014A1Cu);                            /* 0x014A18 */
    if (Gl_013250(m, r) < 0) return -1;
    wr32(m, r->a[4] + 8u, 0x4000u);                        /* 0x014A1C */
    wr32(m, r->a[4], 0x014A2Au);                           /* 0x014A24 */
    return drift_tick(m, r);
}

/* DATA 0x014A50-0x014B2D: drifting layer column commands, terminated by $8002. */
/* DATA 0x014B2E-0x014C09: in-span portion of the tile block list loaded at $01376A and $015134, ending with $FFFF at $014C2E. */

int Gl_013C96(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x01342Cu) {
        int rc = clear_tiles(m, r, 1);
        if (rc <= 0) return rc;
        /* RTS from the eighth chunk resumes one of three different tasks. */
        if (r->pc != 0x01459Cu && r->pc != 0x014974u)
            return tile_worker(m, r);
    }
    switch (r->pc) {
    case 0x013D7Au: case 0x013D86u: case 0x013D92u: return tile_worker(m, r);
    case 0x013D9Eu: case 0x013DAEu: return music_task(m, r);
    case 0x013DBEu: case 0x013DC8u: case 0x013DE0u:
    case 0x013DF8u: case 0x013E10u: return effect_task(m, r);
    case 0x013E24u: return rear_init(m, r);
    case 0x013E46u: return rear_tick(m, r);
    case 0x014038u: return middle_init(m, r);
    case 0x014056u: case 0x0141E4u: case 0x014208u: return middle_tick(m, r);
    case 0x014228u: return transition_timer(m, r);
    case 0x01423Eu: return transition_controls(m, r);
    case 0x014258u: return transition_enable(m, r);
    case 0x01426Au: return init_lines(m, r);
    case 0x0142DCu: return arm_lines(m, r);
    case 0x0142E8u: return scroll_lines(m, r);
    case 0x014322u: return begin_motion(m, r);
    case 0x01436Au: return animate_lines(m, r);
    case 0x01446Eu: case 0x0130A6u: case 0x01447Cu: case 0x014486u:
    case 0x0144AAu: case 0x0144C0u: case 0x0144D4u: case 0x014500u:
    case 0x014536u: case 0x014550u: case 0x01456Au: case 0x01458Eu:
    case 0x01459Cu: return transition_task(m, r);
    case 0x014600u: return speed_init(m, r);
    case 0x014618u: return speed_reset(m, r);
    case 0x014630u: return speed_tick(m, r);
    case 0x01464Au: case 0x014666u: case 0x014684u: case 0x0146A2u:
        return palette_task(m, r);
    case 0x0146AEu: case 0x0146C0u: case 0x0146D8u: case 0x0146F0u:
    case 0x014708u: return cycle_task(m, r);
    case 0x01484Au: return pattern_init(m, r);
    case 0x014868u: return pattern_tick(m, r);
    case 0x014890u: return pattern_fade(m, r);
    case 0x0148D0u: return line_pattern(m, r);
    case 0x014956u: case 0x014966u: case 0x014974u: case 0x01498Cu:
    case 0x01499Eu: case 0x0149B8u: case 0x0149CAu: case 0x0149EEu:
        return cleanup_task(m, r);
    case 0x014A04u: return drift_init(m, r);
    case 0x014A2Au: return drift_tick(m, r);
    default: return scroll_task(m, r);
    }
}
