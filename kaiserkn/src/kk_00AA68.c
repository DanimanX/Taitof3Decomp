/* ROM 0x00AA68: tick the continue countdown and draw its prompt until the next frame. */
#include "kk_auto.h"

/* ROM 0x00AEA2: handle a continue request through its first scheduler yield. */
static int continue_request(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    if (rd8(m, r->a[2] + 1u) == 0u) {                            /* 0x00AEA2..0x00AEA6 */
        r->a[7] += 4u;                                          /* 0x00AEA0 */
        return 0;
    }
    const uint8_t pending = rd8(m, a5 + 0x139Eu)                 /* 0x00AEA8..0x00AEAC */
                          + rd8(m, a5 + 0x13A0u);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | pending;
    if (pending == 0u)                                          /* 0x00AEB0 */
        wr8(m, a5 + 0x13CFu, 0u);                               /* 0x00AEB2 */
    push_long(m, r, 0x00AEBAu);                                  /* 0x00AEB6 */
    if (Kk_00AB0C(m, r) < 0)
        return -1;
    push_word(m, r, 3u);                                        /* 0x00AEBA */
    push_long(m, r, 0x00AEC2u);                                  /* 0x00AEBE */
    r->pc = 0x000A86u;
    return 1;
}

/* Blank one 14-column prompt line that ends at A0 (0x0022B2 with its inline string at ret). */
static void blank_line(const f3mem_t *m, f3regs_t *r, uint32_t a0, uint32_t ret)
{
    uint32_t a1 = ret;
    r->a[0] = a0;
    push_long(m, r, ret);
    for (;;) {                                                  /* 0x0022B2..0x0022BA */
        const uint8_t ch = rd8(m, a1++);
        r->d[6] = (r->d[6] & 0xFFFFFF00u) | ch;
        if (ch == 0u)
            break;
        r->a[0] -= 2u;
        wr16(m, r->a[0], (uint16_t)r->d[6]);
    }
    a1 = (a1 + 1u) & ~1u;                                       /* 0x0022BC..0x0022C8 */
    wr32(m, r->a[7], a1);
    r->a[1] = a1;
    r->a[7] += 4u;
}

/* Wait one frame: the task resumes at `resume`. */
static int wait_frame(const f3mem_t *m, f3regs_t *r, uint32_t resume)
{
    push_word(m, r, 1u);
    push_long(m, r, resume);
    r->pc = 0x000A86u;
    return 0;
}

/* Draw the sprite text `id` (0x003E3C) at the prompt position. */
static int draw_banner(const f3mem_t *m, f3regs_t *r, uint16_t id, uint32_t ret)
{
    r->d[0] = set_word(r->d[0], id);
    r->d[4] = set_word(r->d[4], 0xFFu);
    r->d[5] = set_word(r->d[5], 0x340u);
    push_long(m, r, ret);
    return Kk_003E3C(m, r);
}

/* The callee refused: the ROM writes an error code and hangs at 0x003E26 (D0 not a sprite code) or 0x003E30 (list full) */
static int sprite_error(const f3mem_t *m, f3regs_t *r)
{
    r->pc = (uint16_t)r->d[0] >= 0x1527u ? 0x003E1Eu : 0x003E28u;
    return Kk_003E1E(m, r);
}

int Kk_00AA68(const f3mem_t *m, f3regs_t *r)
{
    int request;
    unsigned i;

    switch (r->pc) {
    case 0x00AE90u: goto L_00AE90;
    case 0x00AE72u: goto L_00AE72;
    case 0x00AC02u: goto L_00AC02;
    case 0x00AAD2u: goto L_00AAD2;
    case 0x00AAC0u: goto L_00AAC0;
    case 0x00AA68u:
        goto compare_buttons;
    case 0x00AAC8u:                                              /* 0x00AAC8..0x00AACA */
    case 0x00AB06u:                                              /* 0x00AB06..0x00AB08 */
        r->a[7] += 2u;
        break;
    case 0x00AA88u: goto short_count;                            /* behind the region test, which this ROM (region 3) never passes */
    case 0x00AA38u: break;
    case 0x00AADAu: goto urge_continue;
    case 0x00AEC2u:                                              /* end of the wait in continue_request */
        r->a[7] += 2u;                                          /* 0x00AEC2 addq.l #$2, a7 */
        r->pc = 0x00AEC4u;                                      /* (segment ends here) */
        return 0;
    case 0x00AB86u: goto game_over;
    case 0x00ABFCu: r->a[7] += 2u; goto L_ABFE;                 /* 0x00ABFC */
    case 0x00AC06u: goto L_AC06;
    case 0x00AC10u: goto L_AC10;
    case 0x00AC3Cu: r->a[7] += 2u; goto L_AC3E;                 /* 0x00AC3C */
    case 0x00AC46u: goto L_AC46;
    case 0x00AC56u: r->a[7] += 2u; goto L_AC58;                 /* 0x00AC56 */
    case 0x00AC5Eu: goto L_AC5E;
    case 0x00AC80u: r->a[7] += 2u; goto L_AC82;                 /* 0x00AC80 */
    case 0x00ACCEu: r->a[7] += 2u; goto L_ACD0;                 /* 0x00ACCE */
    case 0x00ACE8u: r->a[7] += 2u; goto L_ACEA;                 /* 0x00ACE8 */
    case 0x00AD36u: r->a[7] += 2u; goto L_AD38;                 /* 0x00AD36 */
    case 0x00AE82u: r->a[7] += 2u; goto L_AE84;                 /* 0x00AE82 */
    case 0x00AE98u: r->a[7] += 2u; goto L_AE9A;                 /* 0x00AE98 */
    case 0x00ABAAu: goto L_ABAA;                                 /* 0x06E56A waited some frames and came back with its rts */
    /* 0x00AEA2 never comes back once it waits: 0x00AEC4..0x00AF44 is an endless WAIT A MOMENT loop that another task ends */
    default:
        return -1;
    }

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (rd8(m, r->a[3]) & 0x70u);      /* 0x00AA38, 0x00AA3E */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (rd8(m, r->a[3] + 1u) & 0x70u); /* 0x00AA3A, 0x00AA42 */
    if ((uint8_t)r->d[1] != 0x70u && (uint8_t)r->d[1] != (uint8_t)r->d[0]) { /* 0x00AA46..0x00AA4E */
        r->d[7] = 1u;                                           /* 0x00AA50 */
        goto countdown;                                        /* 0x00AA52 */
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (rd8(m, r->a[4]) & 7u);       /* 0x00AA54, 0x00AA5A */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (rd8(m, r->a[4] + 1u) & 7u);  /* 0x00AA56, 0x00AA5E */
    if ((uint8_t)r->d[0] != 7u)                                 /* 0x00AA62..0x00AA66 */
        goto countdown;

compare_buttons:
    if ((uint8_t)r->d[1] != (uint8_t)r->d[0])                    /* 0x00AA68..0x00AA6A */
        r->d[7] = 1u;                                           /* 0x00AA6C */

countdown:
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);                  /* 0x00AA6E */
    if ((uint16_t)r->d[7] == 0u) {                              /* 0x00AA70 */
        r->d[6] = set_word(r->d[6], r->d[6] - 1u);              /* 0x00AA72 */
        if ((int16_t)r->d[6] < 0) {                             /* 0x00AA74 */
            push_long(m, r, 0x00AAD2u);                         /* 0x00AACE */
            request = continue_request(m, r);
            if (request != 0)
                return request < 0 ? -1 : 0;
L_00AAD2:
            push_long(m, r, 0x00AAD6u);                         /* 0x00AAD2 */
            if (Kk_00AB0C(m, r) < 0)
                return -1;
            r->pc = 0x00AB86u;                                 /* 0x00AAD6 */
            return 0;                                          /* (segment ends here; game_over goes on) */
        }
        r->d[7] = set_word(r->d[7], 60u);                       /* 0x00AA76 */
        push_long(m, r, 0x00AA7Eu);                             /* 0x00AA7A */
        if (Kk_00AB0C(m, r) < 0)
            return -1;
    }

    if (rd16(m, 0x1FFFFEu) != 2u)                               /* 0x00AA7E, 0x00AA86 */
        goto ask;
short_count:
    if ((int16_t)r->d[7] <= 30) {                               /* 0x00AA88, 0x00AA8C */
urge_continue:
        for (i = 8; i > 0; --i)                       /* 0x00AADA */
            push_long(m, r, r->d[i - 1u]);
        if ((int16_t)r->d[7] <= 30) {                           /* 0x00AADE..0x00AAE2 */
            r->d[6] = set_word(r->d[6], 0x8700u);               /* 0x00AAE4 */
            if ((uint16_t)r->d[2] == 0x140u) {                  /* 0x00AAE8..0x00AAEC */
                push_long(m, r, 0x00AAF2u);                     /* 0x00AAEE */
                if (Kk_00AD40(m, r) < 0)
                    return -1;                                  /* 0x00AAF2 bra.w $aafa */
            } else {
                push_long(m, r, 0x00AAFAu);                     /* 0x00AAF6 */
                if (Kk_00ADC4(m, r) < 0)
                    return -1;
            }
        }
        for (i = 0; i < 8; ++i, r->a[7] += 4u)          /* 0x00AAFA */
            r->d[i] = rd32(m, r->a[7]);
        push_word(m, r, 1u);                                    /* 0x00AAFE */
        push_long(m, r, 0x00AB06u);                             /* 0x00AB02 */
        r->pc = 0x000A86u;
        return 0;
    }

ask:
    r->d[0] = set_word(r->d[0], 0x1373u);                       /* 0x00AA8E */
    r->d[4] = set_word(r->d[4], 0xFFu);                         /* 0x00AA92 */
    r->d[5] = set_word(r->d[5], 0x340u);                        /* 0x00AA96 */
    push_long(m, r, 0x00AA9Eu);                                 /* 0x00AA9A */
    if (Kk_003E3C(m, r) < 0)
        return sprite_error(m, r);
    push_long(m, r, r->d[2]);                                   /* 0x00AA9E */
    r->d[0] = set_word(r->d[0], 0x133Bu);                       /* 0x00AAA2 */
    r->d[0] = set_word(r->d[0], r->d[0] + r->d[6]);              /* 0x00AAA6 */
    r->d[2] = set_word(r->d[2], r->d[2] - 0x50u);                /* 0x00AAA8 */
    r->d[4] = set_word(r->d[4], 0xFFu);                         /* 0x00AAAC */
    r->d[5] = set_word(r->d[5], 0x340u);                        /* 0x00AAB0 */
    push_long(m, r, 0x00AAB8u);                                 /* 0x00AAB4 */
    if (Kk_003E3C(m, r) < 0)
        return sprite_error(m, r);
    r->d[2] = rd32(m, r->a[7]);                                 /* 0x00AAB8 */
    r->a[7] += 4u;
    push_long(m, r, 0x00AAC0u);                                 /* 0x00AABC */
    request = continue_request(m, r);
    if (request != 0)
        return request < 0 ? -1 : 0;
L_00AAC0:
    push_word(m, r, 1u);                                        /* 0x00AAC0 */
    push_long(m, r, 0x00AAC8u);                                 /* 0x00AAC4 */
    r->pc = 0x000A86u;
    return 0;

    /* The countdown ran out: drop the player, show GAME OVER, then alternate the prompts. */
game_over:
    wr8(m, r->a[5] + 0x13CFu, 0u);                              /* 0x00AB86 */
    if ((uint16_t)r->d[2] == 0x140u) {                          /* 0x00AB8A..0x00AB8E */
        wr8(m, r->a[5] + 0x13C9u, 0xFFu);                       /* 0x00AB90 */
        r->d[0] = 0u;                                           /* 0x00AB94..0x00AB96 */
    } else {
        wr8(m, r->a[5] + 0x13CAu, 0xFFu);                       /* 0x00AB98 */
        r->d[0] = 1u;                                           /* 0x00AB9C */
    }
    wr8(m, r->a[2], 0u);                                        /* 0x00AB9E */
    push_long(m, r, r->a[2]);                                   /* 0x00ABA0 */
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, 0x00ABAAu);                                 /* 0x00ABA4 */
    if (Kk_06E56A(m, r) < 0)
        return -1;
    if (r->pc == 0x000A86u) return 0;                             /* yielded inside the callee: the task goes on there */
L_ABAA:
    r->d[2] = rd32(m, r->a[7]);                                 /* 0x00ABAA */
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    if ((uint16_t)r->d[2] == 0x140u)                            /* 0x00ABAE..0x00ABB2 */
        wr8(m, r->a[5] + 0x13C9u, 0u);                          /* 0x00ABB4..0x00ABB8 */
    else
        wr8(m, r->a[5] + 0x13CAu, 0u);                          /* 0x00ABBA */
    wr8(m, r->a[2], 0u);                                        /* 0x00ABBE */
    r->a[7] -= 2u;
    if ((uint16_t)r->d[2] == 0x140u) {                          /* 0x00ABC0..0x00ABC4 */
        wr8(m, r->a[7], 0u);                                    /* 0x00ABC6 */
        push_long(m, r, 0x00ABD0u);                             /* 0x00ABCA */
        if (Kk_09752A(m, r) < 0)
            return -1;
        r->a[7] += 2u;                                          /* 0x00ABD0..0x00ABD2 */
    } else {
        wr8(m, r->a[7], 1u);                                    /* 0x00ABD4 */
        push_long(m, r, 0x00ABDEu);                             /* 0x00ABD8 */
        if (Kk_09752A(m, r) < 0)
            return -1;
        r->a[7] += 2u;                                          /* 0x00ABDE */
    }
    r->d[7] = set_word(r->d[7], 0x77u);                         /* 0x00ABE0 */
L_ABE4:
    if (draw_banner(m, r, 0x1372u, 0x00ABF4u) < 0)              /* 0x00ABE4..0x00ABF0 */
        return -1;
    return wait_frame(m, r, 0x00ABFCu);                         /* 0x00ABF4..0x00ABF8 */
L_ABFE:
    push_long(m, r, 0x00AC02u);                                 /* 0x00ABFE */
    request = continue_request(m, r);
    if (request != 0)
        return request < 0 ? -1 : 0;
L_00AC02:
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);                  /* 0x00AC02 */
    if ((uint16_t)r->d[7] != 0xFFFFu)
        goto L_ABE4;

L_AC06:
    if (rd16(m, 0x1FFFFEu) == 2u) {                             /* 0x00AC06..0x00AC0E */
L_AC10:
        if (rd16(m, r->a[5] - 0x1E84u) != 1u)                   /* 0x00AC10..0x00AC16 */
            goto L_AC5E;
    }
    r->d[7] = set_word(r->d[7], 0x1Du);                         /* 0x00AC18 */
L_AC1C:
    if (rd16(m, r->a[5] - 0x1E8Cu) != 0u)                       /* 0x00AC1C..0x00AC20 */
        goto L_AE5A;
    if (draw_banner(m, r, 0x1374u, 0x00AC34u) < 0)              /* 0x00AC24..0x00AC30 */
        return -1;
    return wait_frame(m, r, 0x00AC3Cu);                         /* 0x00AC34..0x00AC38 */
L_AC3E:
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);                  /* 0x00AC3E */
    if ((uint16_t)r->d[7] != 0xFFFFu)
        goto L_AC1C;
    r->d[7] = set_word(r->d[7], 0x1Du);                         /* 0x00AC42 */
L_AC46:
    if (rd16(m, r->a[5] - 0x1E8Cu) != 0u)                       /* 0x00AC46..0x00AC4A */
        goto L_AE5A;
    return wait_frame(m, r, 0x00AC56u);                         /* 0x00AC4E..0x00AC52 */
L_AC58:
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);                  /* 0x00AC58 */
    if ((uint16_t)r->d[7] != 0xFFFFu)
        goto L_AC46;
    goto L_AC06;                                                /* 0x00AC5C */

    /* Two-coin start (region 2 only): blink the TO CONTINUE text instead of the banner. */
L_AC5E:
    r->d[6] = set_word(r->d[6], 0x8700u);                       /* 0x00AC5E */
    r->d[7] = set_word(r->d[7], 0x1Du);                         /* 0x00AC62 */
    if ((uint16_t)r->d[2] != 0x140u)                            /* 0x00AC66..0x00AC6A */
        goto L_ACD6;
L_AC6E:
    if (rd16(m, r->a[5] - 0x1E8Cu) == 0u) {                     /* 0x00AC6E..0x00AC72 */
        push_long(m, r, 0x00AC78u);                             /* 0x00AC74 */
        if (Kk_00AD66(m, r) < 0)
            return -1;
        return wait_frame(m, r, 0x00AC80u);                     /* 0x00AC78..0x00AC7C */
L_AC82:
        r->d[7] = set_word(r->d[7], r->d[7] - 1u);              /* 0x00AC82 */
        if ((uint16_t)r->d[7] != 0xFFFFu)
            goto L_AC6E;
    }
    r->d[7] = set_word(r->d[7], 0x1Du);                         /* 0x00AC86 */
L_AC8A:
    blank_line(m, r, 0x0061CED2u, 0x00AC94u);                   /* 0x00AC8A..0x00AC90 */
    blank_line(m, r, 0x0061CE52u, 0x00ACAEu);                   /* 0x00ACA4..0x00ACAA */
    if (rd16(m, r->a[5] - 0x1E8Cu) != 0u)                       /* 0x00ACBE..0x00ACC2 */
        goto L_AE5A;
    return wait_frame(m, r, 0x00ACCEu);                         /* 0x00ACC6..0x00ACCA */
L_ACD0:
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);                  /* 0x00ACD0 */
    if ((uint16_t)r->d[7] != 0xFFFFu)
        goto L_AC8A;
    goto L_AC5E;                                                /* 0x00ACD4 */

L_ACD6:
    if (rd16(m, r->a[5] - 0x1E8Cu) == 0u) {                     /* 0x00ACD6..0x00ACDA */
        push_long(m, r, 0x00ACE0u);                             /* 0x00ACDC */
        if (Kk_00ADEA(m, r) < 0)
            return -1;
        return wait_frame(m, r, 0x00ACE8u);                     /* 0x00ACE0..0x00ACE4 */
L_ACEA:
        r->d[7] = set_word(r->d[7], r->d[7] - 1u);              /* 0x00ACEA */
        if ((uint16_t)r->d[7] != 0xFFFFu)
            goto L_ACD6;
    }
    r->d[7] = set_word(r->d[7], 0x1Du);                         /* 0x00ACEE */
L_ACF2:
    blank_line(m, r, 0x0061CE9Au, 0x00ACFCu);                   /* 0x00ACF2..0x00ACF8 */
    blank_line(m, r, 0x0061CE1Au, 0x00AD16u);                   /* 0x00AD0C..0x00AD12 */
    if (rd16(m, r->a[5] - 0x1E8Cu) != 0u)                       /* 0x00AD26..0x00AD2A */
        goto L_AE5A;
    return wait_frame(m, r, 0x00AD36u);                         /* 0x00AD2E..0x00AD32 */
L_AD38:
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);                  /* 0x00AD38 */
    if ((uint16_t)r->d[7] != 0xFFFFu)
        goto L_ACF2;
    goto L_AC5E;                                                /* 0x00AD3C */

    /* Credits are in: PRESS START, 30 frames on and 30 off. */
L_AE5A:
    r->d[7] = set_word(r->d[7], 0x1Du);                         /* 0x00AE5A */
L_AE5E:
    if (draw_banner(m, r, 0x1375u, 0x00AE6Eu) < 0)              /* 0x00AE5E..0x00AE6A */
        return -1;
    push_long(m, r, 0x00AE72u);                                 /* 0x00AE6E */
    request = continue_request(m, r);
    if (request != 0)
        return request < 0 ? -1 : 0;
L_00AE72:
    if (rd16(m, r->a[5] - 0x1E8Cu) == 0u)                       /* 0x00AE72..0x00AE76 */
        goto L_AC06;
    return wait_frame(m, r, 0x00AE82u);                         /* 0x00AE7A..0x00AE7E */
L_AE84:
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);                  /* 0x00AE84 */
    if ((uint16_t)r->d[7] != 0xFFFFu)
        goto L_AE5E;
    r->d[7] = set_word(r->d[7], 0x1Du);                         /* 0x00AE88 */
L_AE8C:
    push_long(m, r, 0x00AE90u);                                 /* 0x00AE8C */
    request = continue_request(m, r);
    if (request != 0)
        return request < 0 ? -1 : 0;
L_00AE90:
    return wait_frame(m, r, 0x00AE98u);                         /* 0x00AE90..0x00AE94 */
L_AE9A:
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);                  /* 0x00AE9A */
    if ((uint16_t)r->d[7] != 0xFFFFu)
        goto L_AE8C;
    goto L_AE5A;                                                /* 0x00AE9E */
}
