/* ROM 0x013C96: advance the stage scroll, wait for the tile clear and hand off to 0x01517E. */
#include "gl_auto.h"

/* Each segment ends at the first task switch. The saved JSR PC belongs to
 * this task, while r->pc is the PC selected by the scheduler. */
static int yield_frame(const f3mem_t *m, f3regs_t *r, uint32_t resume)
{
    push_word(m, r, 1u);
    push_long(m, r, resume);
    return Gl_0014F2(m, r);
}

/* ROM 0x0016D0: release the tile worker's slot and dispatch the next task. */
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
    if (r->pc == 0x01342Cu) {
        int rc = clear_tiles(m, r, 1);
        if (rc <= 0)
            return rc;
    }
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

int Gl_013C96(const f3mem_t *m, f3regs_t *r)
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
    case 0x013D7Au:
    case 0x01342Cu: return tile_worker(m, r);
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
