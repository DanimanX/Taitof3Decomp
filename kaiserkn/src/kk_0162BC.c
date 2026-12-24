/* ROM 0x0162BC: run the paired fighter animation for move 0x5B, ending at the jump state. */
#include "kk_auto.h"

/* jsr $66de.w: 0 = the step is done, 1 = the task waits for the next frame inside it, -1 = failure below it */
static int step_0066DE(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    uint32_t sp = r->a[7];

    push_long(m, r, ret);
    if (Kk_0066DE(m, r) >= 0) return 0;
    if (r->a[7] != sp - 4u) return -1;
    push_word(m, r, 1u);                                           /* 0x006902 move.w #$1, -(a7) */
    push_long(m, r, 0x0000690Au);                                  /* 0x006906 jsr $a86.w */
    r->pc = 0x000A86u;
    return 1;
}

/* ROM 0x000C34: replace the opponent's task by ID, then allocate its slot. */
static int replace_task(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, rd16(m, r->a[7] + 4u));   /* 0x000C34 */
    push_long(m, r, 0x000C3Cu);              /* 0x000C38 */
    if (Kk_000B56(m, r) != 0)
        return -1;
    r->a[7] += 2u;                          /* 0x000C3C */
    return Kk_000C3E(m, r);                  /* 0x000C3E */
}

int Kk_0162BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2], a3 = r->a[3];
    if (r->pc == 0x016494u) goto L_016494;
    if (r->pc == 0x01649Cu) goto L_01649C;                           /* back from the call, which yielded */
    wr16(m, a2 + 0x5Au, 0x5Bu);                        /* 0x0162BC */
    push_long(m, r, 0x0162C6u);                        /* 0x0162C2 */
    if (Kk_0066D0(m, r) != 0)
        return -1;
    push_long(m, r, r->d[0]);                          /* 0x0162C6 */
    r->d[0] = set_word(r->d[0], rd16(m, a3 + 0x14u));    /* 0x0162CA */
    push_long(m, r, 0x0162D4u);                        /* 0x0162CE */
    if (Kk_007C2E(m, r) != 0)
        return -1;
    r->d[0] = rd32(m, r->a[7]);                         /* 0x0162D4 */
    r->a[7] += 4u;
    push_long(m, r, r->d[0]);                          /* 0x0162D8 */
    r->d[0] = set_word(r->d[0], 0x2Cu);                  /* 0x0162DC */
    push_long(m, r, 0x0162E6u);                        /* 0x0162E0 */
    if (Kk_007C16(m, r) != 0)
        return -1;
    r->d[0] = rd32(m, r->a[7]);                         /* 0x0162E6 */
    r->a[7] += 4u;
    wr8(m, a3, rd8(m, a3) | 4u);                        /* 0x0162EA */
    wr8(m, a2 + 2u, rd8(m, a2 + 2u) | 4u);              /* 0x0162F0 */
    wr8(m, a2 + 3u, (rd8(m, a2 + 3u) & ~4u) | 8u);      /* 0x0162F6, 0x0162FC */
    wr32(m, a3 + 4u, rd32(m, a2 + 4u));                 /* 0x016302 */
    wr32(m, a2 + 8u, rd32(m, a2 + 8u) + 0x80000u);     /* 0x016308 */
    wr32(m, a2 + 0x34u, 0u);                           /* 0x016310 */
    wr32(m, a2 + 0x38u, 0u);                           /* 0x016314 */
    wr32(m, a2 + 0x3Cu, 0x30000u);                     /* 0x016318 */
    wr32(m, a2 + 0x40u, 0xFFFFC000u);                   /* 0x016320 */
    wr16(m, a2 + 0x62u, 0u);                           /* 0x016328 */
    wr16(m, a2 + 0x10u, 0xBu);                         /* 0x01632C */
    wr16(m, a3 + 0x10u, 0xAu);                         /* 0x016332 */
    uint16_t facing = rd16(m, a2 + 0xCu);
    wr16(m, a3 + 0xCu, facing);                        /* 0x016338 */
    wr16(m, a3 + 0x84u, facing ^ 0x100u);              /* 0x01633E, 0x016344 */
    wr16(m, a2 + 0x1Eu, 0u);                           /* 0x01634A */
    r->d[7] = 0u;                                      /* 0x01634E */

    while (!rd16(m, a2 + 0x5Eu)) {                     /* 0x016350, 0x016354 */
        int update_position = 1;
        if (rd32(m, a2 + 0x40u)) {                     /* 0x016364, 0x016368 */
            if ((int32_t)rd32(m, a2 + 8u) > 0) {       /* 0x01636A, 0x01636E */
                goto update_pose;
            }
            push_long(m, r, r->d[0]);                  /* 0x016372 */
            r->d[0] = set_word(r->d[0], 0xB4u);         /* 0x016376 */
            push_long(m, r, 0x016380u);                /* 0x01637A */
            if (Kk_007C16(m, r) != 0)
                return -1;
            r->d[0] = rd32(m, r->a[7]);                 /* 0x016380 */
            r->a[7] += 4u;
            wr32(m, a2 + 0x40u, 0u);                   /* 0x016384 */
            r->a[4] += 0x10u;                         /* 0x016388 */
            wr16(m, a2 + 0x5Au, 0x5Cu);               /* 0x01638C */
            push_long(m, r, 0x016396u);                /* 0x016392 */
            if (Kk_0066D0(m, r) != 0)
                return -1;
            wr16(m, a2 + 0x62u, 0u);                   /* 0x016396 */
        }
        update_position = (uint16_t)r->d[7] == 0u;     /* 0x01639A, 0x01639C */
        if (update_position && rd8(m, r->a[4] + 6u) == 1u) { /* 0x0163A0, 0x0163A6 */
            uint16_t x = rd16(m, r->a[1] + 4u);        /* 0x0163A8 */
            if (!(rd8(m, a2 + 0xCu) & 1u))               /* 0x0163AC, 0x0163B2 */
                x = (uint16_t)-x;                      /* 0x0163B4 */
            r->d[0] = set_word(r->d[0], (uint16_t)(x + rd16(m, a2 + 4u))); /* 0x0163B6 */
            wr16(m, a3 + 4u, (uint16_t)r->d[0]);       /* 0x0163BA */
            r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a2 + 8u) + rd16(m, r->a[1] + 6u))); /* 0x0163BE, 0x0163C2 */
            wr16(m, a3 + 8u, (uint16_t)r->d[0]);       /* 0x0163C6 */
            wr16(m, a3 + 0x1Au, 0x23u);               /* 0x0163CA */
            r->d[0] = set_word(r->d[0], 0x32u);         /* 0x0163D0 */
            push_long(m, r, 0x0163D8u);                /* 0x0163D4 */
            wr16(m, a3 + 0xEAu, (uint16_t)(rd16(m, a3 + 0xEAu) + (uint16_t)r->d[0])); /* 0x007C68 */
            r->a[7] += 4u;                             /* 0x007C6C */
            r->d[0] = set_word(r->d[0], 0x3Cu);         /* 0x0163D8 */
            push_long(m, r, 0x0163E0u);                /* 0x0163DC */
            wr16(m, a3 + 0xECu, (uint16_t)(rd16(m, a3 + 0xECu) + (uint16_t)r->d[0])); /* 0x007C6E */
            r->a[7] += 4u;                             /* 0x007C72 */
            push_long(m, r, a3);                       /* 0x0163E0 */
            push_word(m, r, rd16(m, a3 + 0x14u));      /* 0x0163E2 */
            push_long(m, r, 0x0163EAu);                /* 0x0163E6 */
            if (replace_task(m, r) != 0)
                return -1;
            r->a[7] += 6u;                             /* 0x0163EA */
            wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u)); /* 0x0163EC */
            r->d[7] = UINT32_MAX;                      /* 0x0163F2 */
            wr8(m, r->a[5] + 0x3C25u, 0xFFu);         /* 0x0163F4 */
        }

update_pose:
        if (update_position) {
            r->d[0] = set_word(r->d[0], rd16(m, r->a[4])); /* 0x0163F8 */
            if ((uint16_t)r->d[0] == rd16(m, a2 + 0x62u)) { /* 0x0163FC, 0x016400 */
                r->a[1] += 0xCu;                           /* 0x016402 */
                if ((int16_t)rd16(m, r->a[1]) < 0)          /* 0x016406, 0x016408 */
                    r->a[1] = rd32(m, r->a[1] + 2u);        /* 0x01640A */
            }
            wr16(m, a2 + 0x1Cu, rd16(m, r->a[1] + 8u));    /* 0x01640E */
            r->a[0] = rd32(m, a2 + 0xAAu);                 /* 0x016414 */
            push_long(m, r, 0x01641Cu);                    /* 0x016418 */
            if (Kk_0075F8(m, r) != 0)
                return -1;
            if (!(rd8(m, a2 + 3u) & 1u) && rd8(m, r->a[4] + 6u) == 2u) /* 0x01641C, 0x016422, 0x016424, 0x01642A */
                {
                r->pc = 0x01642Cu;                          /* goes on in its own file */
                return Kk_01642C(m, r);
            }
        }

L_016494:
        push_long(m, r, a3);                               /* 0x016494 movem.l d6/a1/a3,-(sp) */
        push_long(m, r, r->a[1]);
        push_long(m, r, r->d[6]);
        { /* 0x016498 */
            int st = step_0066DE(m, r, 0x01649Cu);
            if (st != 0) return st < 0 ? -1 : 0;
        }
L_01649C:
        r->d[6] = rd32(m, r->a[7]);                         /* 0x01649C */
        r->a[1] = rd32(m, r->a[7] + 4u);
        r->a[3] = rd32(m, r->a[7] + 8u);
        a3 = r->a[3];                                       /* other tasks ran in between: the entry value of A3 is not the opponent */
        r->a[7] += 12u;
        if ((uint16_t)r->d[7] == 0xFFFFu) {                 /* 0x0164A0, 0x0164A4 */
            r->d[7] = 0xFFFFFFFEu;                         /* 0x0164A8 */
            wr8(m, a2 + 2u, rd8(m, a2 + 2u) & ~4u);        /* 0x0164AA */
            wr16(m, a2 + 0x1Cu, rd16(m, a2 + 0xBCu));      /* 0x0164B0 */
        }
    }                                                      /* 0x0164B6 */
    wr8(m, a2 + 3u, rd8(m, a2 + 3u) & ~1u);                /* 0x016356 */
    wr16(m, a2 + 0x5Eu, 0u);                               /* 0x01635C */
    r->pc = 0x005D4Au;                                    /* 0x016360 jmp $5d4a */
    return 0;
}
