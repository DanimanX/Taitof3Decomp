/* ROM 0x0115F0: run the paired fighter animation for move 0x59, ending at the jump state. */
#include "kk_auto.h"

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

/* ROM 0x007B64: select the victim's reaction animation and sound class. */
static void select_reaction(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    wr16(m, a3 + 0x12u, 0x10u);                        /* 0x007B64 */
    if (rd16(m, a3 + 0x14u) != 6u)                     /* 0x007B6A, 0x007B70 */
        wr16(m, a3 + 0x12u, 0x12u);                    /* 0x007B72 */
    r->a[1] = rd32(m, 0x08B250u + 4u * (uint32_t)(int16_t)r->d[0]); /* 0x007B76, 0x007B7C */
    r->d[0] = set_word(r->d[0], rd16(m, a3 + 0x56u));    /* 0x007B80 */
    r->a[1] = rd32(m, r->a[1] + 4u * (uint32_t)(int16_t)r->d[0]);   /* 0x007B84 */
    r->a[7] += 4u;                                     /* 0x007B88 */
}

int Kk_0115F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2], a3 = r->a[3];
    wr16(m, a2 + 0x5Au, 0x59u);                        /* 0x0115F0 */
    push_long(m, r, 0x0115FAu);                        /* 0x0115F6 */
    if (Kk_0066D0(m, r) != 0)
        return -1;
    push_long(m, r, r->d[0]);                          /* 0x0115FA */
    r->d[0] = set_word(r->d[0], rd16(m, a3 + 0x14u));    /* 0x0115FE */
    push_long(m, r, 0x011608u);                        /* 0x011602 */
    if (Kk_007C2E(m, r) != 0)
        return -1;
    r->d[0] = rd32(m, r->a[7]);                         /* 0x011608 */
    r->a[7] += 4u;
    push_long(m, r, r->d[0]);                          /* 0x01160C */
    r->d[0] = set_word(r->d[0], 0x3Au);                  /* 0x011610 */
    push_long(m, r, 0x01161Au);                        /* 0x011614 */
    if (Kk_007C16(m, r) != 0)
        return -1;
    r->d[0] = rd32(m, r->a[7]);                         /* 0x01161A */
    r->a[7] += 4u;
    wr8(m, a3, rd8(m, a3) | 4u);                        /* 0x01161E */
    wr8(m, a2 + 2u, rd8(m, a2 + 2u) | 4u);              /* 0x011624 */
    wr8(m, a2 + 3u, (rd8(m, a2 + 3u) & ~5u) | 8u);      /* 0x01162A, 0x011630, 0x011636 */
    wr32(m, a3 + 4u, rd32(m, a2 + 4u));                 /* 0x01163C */
    wr32(m, a2 + 8u, rd32(m, a2 + 8u) + 0x300000u);     /* 0x011642 */
    wr32(m, a2 + 0x34u, 0u);                           /* 0x01164A */
    wr32(m, a2 + 0x38u, 0u);                           /* 0x01164E */
    wr32(m, a2 + 0x3Cu, 0u);                           /* 0x011652 */
    wr32(m, a2 + 0x40u, 0xFFFF8000u);                   /* 0x011656 */
    wr16(m, a2 + 0x62u, 0u);                           /* 0x01165E */
    wr16(m, a2 + 0x10u, 0xBu);                         /* 0x011662 */
    wr16(m, a3 + 0x10u, 0xAu);                         /* 0x011668 */
    wr16(m, a2 + 0x1Eu, 0u);                           /* 0x01166E */
    r->d[7] = 0u;                                      /* 0x011672 */

    while (!rd16(m, a2 + 0x5Eu)) {                     /* 0x011674, 0x011678 */
        int update_position = 1;
        if (rd32(m, a2 + 0x40u)) {                     /* 0x011688, 0x01168C */
            if ((int32_t)rd32(m, a2 + 8u) > 0) {       /* 0x01168E, 0x011692 */
                goto update_pose;
            }
            push_long(m, r, r->d[0]);                  /* 0x011696 */
            r->d[0] = set_word(r->d[0], 0xB4u);         /* 0x01169A */
            push_long(m, r, 0x0116A4u);                /* 0x01169E */
            if (Kk_007C16(m, r) != 0)
                return -1;
            r->d[0] = rd32(m, r->a[7]);                 /* 0x0116A4 */
            r->a[7] += 4u;
            wr32(m, a2 + 0x3Cu, 0u);                   /* 0x0116A8 */
            wr32(m, a2 + 0x40u, 0u);                   /* 0x0116AC */
            r->d[0] = 6u;                              /* 0x0116B0 */
            push_long(m, r, 0x0116B6u);                /* 0x0116B2 */
            select_reaction(m, r);
            wr16(m, a2 + 0x5Au, 0x5Au);               /* 0x0116B6 */
            push_long(m, r, 0x0116C0u);                /* 0x0116BC */
            if (Kk_0066D0(m, r) != 0)
                return -1;
            wr16(m, a2 + 0x62u, 0u);                   /* 0x0116C0 */
        }
        update_position = (uint16_t)r->d[7] == 0u;     /* 0x0116C4, 0x0116C6 */
        if (update_position && rd8(m, r->a[4] + 6u) == 1u) { /* 0x0116CA, 0x0116D0 */
            uint16_t x = rd16(m, r->a[1] + 4u);        /* 0x0116D2 */
            if (rd8(m, a2 + 0xCu) & 1u)               /* 0x0116D6, 0x0116DC */
                x = (uint16_t)-x;                      /* 0x0116DE */
            r->d[0] = set_word(r->d[0], (uint16_t)(x + rd16(m, a2 + 4u))); /* 0x0116E0 */
            wr16(m, a3 + 4u, (uint16_t)r->d[0]);       /* 0x0116E4 */
            r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a2 + 8u) + rd16(m, r->a[1] + 6u))); /* 0x0116E8, 0x0116EC */
            wr16(m, a3 + 8u, (uint16_t)r->d[0]);       /* 0x0116F0 */
            wr16(m, a3 + 0x1Au, 0x23u);               /* 0x0116F4 */
            wr16(m, a3 + 0xCu, rd16(m, a2 + 0xCu));   /* 0x0116FA */
            wr16(m, a3 + 0x84u, rd16(m, a3 + 0xCu) ^ 0x100u); /* 0x011700, 0x011706 */
            r->d[0] = set_word(r->d[0], 0x3Cu);         /* 0x01170C */
            push_long(m, r, 0x011714u);                /* 0x011710 */
            wr16(m, a3 + 0xEAu, (uint16_t)(rd16(m, a3 + 0xEAu) + (uint16_t)r->d[0])); /* 0x007C68 */
            r->a[7] += 4u;                             /* 0x007C6C */
            r->d[0] = set_word(r->d[0], 0x3Cu);         /* 0x011714 */
            push_long(m, r, 0x01171Cu);                /* 0x011718 */
            wr16(m, a3 + 0xECu, (uint16_t)(rd16(m, a3 + 0xECu) + (uint16_t)r->d[0])); /* 0x007C6E */
            r->a[7] += 4u;                             /* 0x007C72 */
            push_long(m, r, a3);                       /* 0x01171C */
            push_word(m, r, rd16(m, a3 + 0x14u));      /* 0x01171E */
            push_long(m, r, 0x011726u);                /* 0x011722 */
            if (replace_task(m, r) != 0)
                return -1;
            r->a[7] += 6u;                             /* 0x011726 */
            wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u)); /* 0x011728 */
            r->d[7] = UINT32_MAX;                      /* 0x01172E */
            wr8(m, r->a[5] + 0x3C25u, 0xFFu);         /* 0x011730 */
        }

update_pose:
        if (update_position) {
            r->d[0] = set_word(r->d[0], rd16(m, r->a[4])); /* 0x011734 */
            if ((uint16_t)r->d[0] == rd16(m, a2 + 0x62u)) { /* 0x011738, 0x01173C */
                r->a[1] += 0xCu;                           /* 0x01173E */
                if ((int16_t)rd16(m, r->a[1]) < 0)          /* 0x011742, 0x011744 */
                    r->a[1] = rd32(m, r->a[1] + 2u);        /* 0x011746 */
            }
            wr16(m, a2 + 0x1Cu, rd16(m, r->a[1] + 8u));    /* 0x01174A */
            wr16(m, a3 + 0x10u, rd16(m, r->a[1] + 0xAu));  /* 0x011750 */
            r->a[0] = rd32(m, a2 + 0xAAu);                 /* 0x011756 */
            push_long(m, r, 0x01175Eu);                    /* 0x01175A */
            if (Kk_0075F8(m, r) != 0)
                return -1;
            if (!(rd8(m, a2 + 3u) & 1u) && rd8(m, r->a[4] + 6u) == 2u) /* 0x01175E, 0x011764, 0x011766, 0x01176C */
                return -1; /* 0x01176E (no capture reaches it yet, not counted) */
        }

        push_long(m, r, a3);                               /* 0x0117D6 movem.l d6/a1/a3,-(sp) */
        push_long(m, r, r->a[1]);
        push_long(m, r, r->d[6]);
        push_long(m, r, 0x0117DEu);                        /* 0x0117DA */
        if (Kk_0066DE(m, r) != 0)
            return -1;
        r->d[6] = rd32(m, r->a[7]);                         /* 0x0117DE */
        r->a[1] = rd32(m, r->a[7] + 4u);
        r->a[3] = rd32(m, r->a[7] + 8u);
        r->a[7] += 12u;
        if ((uint16_t)r->d[7] == 0xFFFFu) {                 /* 0x0117E2, 0x0117E6 */
            r->d[7] = 0xFFFFFFFEu;                         /* 0x0117EA */
            wr8(m, a2 + 2u, rd8(m, a2 + 2u) & ~4u);        /* 0x0117EC */
            wr16(m, a2 + 0x1Cu, rd16(m, a2 + 0xBCu));      /* 0x0117F2 */
        }
    }                                                      /* 0x0117F8 */
    wr8(m, a2 + 3u, rd8(m, a2 + 3u) & ~1u);                /* 0x01167A */
    wr16(m, a2 + 0x5Eu, 0u);                               /* 0x011680 */
    r->pc = 0x005D4Au;                                    /* 0x011684 jmp $5d4a */
    return 0;
}
