/* ROM 0x00A43E: boot check for a stuck test (bit 1), service (bit 2) or tilt (bit 3) switch at 0x4A0002:
 * play its alarm, show SERVICE SWITCH ERROR for 181 frames and restart the game (trap #10). */
#include "kk_auto.h"

static int alarm_sound(const f3mem_t *m, f3regs_t *r, uint8_t id, uint32_t ret)
{
    r->a[7] -= 2u;
    wr8(m, r->a[7], id);
    push_long(m, r, ret);
    if (Kk_09764A(m, r) < 0)
        return -1;
    r->a[7] += 2u;
    return 0;
}

/* TRAP #10: format 0 frame on the supervisor stack (its handler 0x0000EC only replaces the stacked SR, so the
 * RTE stays in supervisor mode). `reset` only pulses the RESET line of the external devices. */
static int trap10(const f3mem_t *m, f3regs_t *r, uint32_t next)
{
    r->a[7] = rd32(m, 0x000000u) - 8u;
    wr32(m, r->a[7] + 2u, next);
    wr16(m, r->a[7] + 6u, 0x00A8u);
    if (Kk_0000EC(m, r) < 0) return -1;
    r->sr = rd16(m, r->a[7]);
    r->a[7] += 8u;
    return 0;
}

int Kk_00A43E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1;
    uint8_t ch;

    switch (r->pc) {
    case 0x00A43Eu: break;
    case 0x00A44Eu: goto L_A44E;
    case 0x00A48Cu: goto L_A48C;
    case 0x00A4E6u: goto L_A4E6;
    case 0x00A4ECu: goto L_A4EC;
    default: return -1;
    }

    wr16(m, r->a[5] + 0x1396u, 0u);                             /* 0x00A43E */
    if (rd8(m, r->a[5] + 0x314Au) != 0u)                        /* 0x00A442..0x00A446 */
        goto done;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, 0x4A0002u);      /* 0x00A448: (not run in this copy, not counted here: validated in another file) */
L_A44E:
    if (!(r->d[0] & 2u)) {                                      /* 0x00A44E..0x00A452 */
        if (alarm_sound(m, r, 0x11u, 0x00A46Cu) < 0)            /* 0x00A462..0x00A46E */
            return -1;
    } else if (!(r->d[0] & 4u)) {                               /* 0x00A454..0x00A458 */
        if (alarm_sound(m, r, 0x13u, 0x00A47Au) < 0)            /* 0x00A470..0x00A47C */
            return -1;
    } else if (!(r->d[0] & 8u)) {                               /* 0x00A45A..0x00A45E */
        if (alarm_sound(m, r, 0x14u, 0x00A488u) < 0)            /* 0x00A47E..0x00A488 */
            return -1;
    } else {
        goto done;                                              /* 0x00A460 */
    }
    r->a[7] -= 2u;                                              /* 0x00A48A */
L_A48C:
    push_long(m, r, 0x00A492u);                                 /* 0x00A48C */
    if (Kk_002640(m, r) < 0)
        return -1;
    wr16(m, r->a[5] - 0x1E8Cu, 9u);                             /* 0x00A492: credits and coin counters = 9 */
    wr16(m, r->a[5] - 0x1E8Au, 9u);                             /* 0x00A498 */
    wr16(m, r->a[5] - 0x1E88u, 9u);                             /* 0x00A49E */
    wr16(m, r->a[5] - 0x1E86u, 9u);                             /* 0x00A4A4 */
    push_long(m, r, 0x00A4B0u);                                 /* 0x00A4AA */
    if (Kk_002640(m, r) < 0)
        return -1;
    push_long(m, r, 0x00A4B6u);                                 /* 0x00A4B0 */
    if (Kk_0026BA(m, r) < 0)
        return -1;
    r->d[6] = set_word(r->d[6], 0x8300u);                       /* 0x00A4B6 */
    r->a[0] = 0x0061C8BCu;                                      /* 0x00A4BA */
    a1 = 0x00A4C4u;                                             /* 0x00A4C0; DATA 0x00A4C4-0x00A4D9: "SERVICE SWITCH ERROR", NUL, pad 0xFF */
    push_long(m, r, a1);
    while ((ch = rd8(m, a1++)) != 0u) {                         /* 0x0022B2..0x0022BA */
        r->d[6] = (r->d[6] & 0xFFFFFF00u) | ch;
        r->a[0] -= 2u;
        wr16(m, r->a[0], (uint16_t)r->d[6]);
    }
    r->d[6] &= 0xFFFFFF00u;
    r->a[1] = (a1 + 1u) & ~1u;                                  /* 0x0022BC..0x0022C8 */
    wr32(m, r->a[7], r->a[1]);
    r->a[7] += 4u;
    r->d[0] = set_word(r->d[0], 0x00B4u);                       /* 0x00A4DA */
L_A4DE:
    push_word(m, r, 1u);                                        /* 0x00A4DE */
    push_long(m, r, 0x00A4E6u);                                 /* 0x00A4E2 */
    r->pc = 0x000A86u;
    return 0;
L_A4E6:
    r->a[7] += 2u;                                              /* 0x00A4E6 */
    r->d[0] = set_word(r->d[0], r->d[0] - 1u);                  /* 0x00A4E8 */
    if ((uint16_t)r->d[0] != 0xFFFFu)
        goto L_A4DE;
    r->pc = 0x00A4ECu;                                          /* the restart below is a step of its own */
    return 0;
L_A4EC:
    if (trap10(m, r, 0x00A4EEu) < 0)                            /* 0x00A4EC trap #$a */
        return -1;
    r->pc = 0x0000F2u;                                          /* 0x00A4EE reset ; 0x00A4F0 jmp $f2.l */
    return 0;

done:
    r->pc = rd32(m, r->a[7]);                                   /* 0x00A43C rts */
    r->a[7] += 4u;
    return 0;
}
