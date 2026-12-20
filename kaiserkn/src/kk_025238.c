/* ROM 0x025238: initialize the fight HUD and update both health bars and scores each frame. */
#include "kk_auto.h"

static void wait_frame(const f3mem_t *m, f3regs_t *r, uint32_t resume)
{
    push_word(m, r, 1u);                           /* 0x025246 / 0x025280 / 0x025362 */
    push_long(m, r, resume);                       /* 0x02524A / 0x025284 / 0x025366 */
    r->pc = 0x000A86u;
}

static int health_changed(const f3mem_t *m, f3regs_t *r, uint32_t fighter,
                          unsigned displayed, unsigned flash)
{
    const uint16_t health = rd16(m, fighter + 0x60u); /* 0x025298..0x0252A8 / 0x0252E4..0x0252F4 */
    const uint16_t old_phase = (uint16_t)r->d[flash];
    const int flashing = rd8(m, r->a[5] + 0x13A2u) != 0u && /* 0x02528E / 0x0252DA */
                         (old_phase != 0u || (int16_t)health <= 0x22);
    if (flashing) {                                 /* 0x0252A0..0x0252A2 / 0x0252EC..0x0252EE */
        r->d[1] = set_word(r->d[1], old_phase);
        r->d[flash] = set_word(r->d[flash], (uint16_t)(old_phase + 1u));
    }

    r->d[0] = set_word(r->d[0], health);             /* 0x0252A4 / 0x0252B6 / 0x0252F0 / 0x025302 */
    const int16_t shown = (int16_t)r->d[displayed];
    if (shown != (int16_t)health) {                 /* 0x0252A8..0x0252C6 / 0x0252F4..0x025312 */
        r->d[displayed] = set_word(r->d[displayed],
            (uint16_t)(shown + (shown < (int16_t)health ? 1 : -1)));
        return 1;
    }
    if (flashing) {                                 /* 0x0252C8..0x0252D4 / 0x025314..0x025320 */
        const uint16_t phase = (uint16_t)r->d[flash] & 4u;
        const uint16_t changed = (old_phase & 4u) ^ phase;
        r->d[0] = set_word(r->d[0], phase);
        r->d[1] = set_word(r->d[1], changed);
        return changed != 0u;
    }
    return 0;
}

int Kk_025238(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a3 = r->a[3];
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x025238u: goto L_25238;
    case 0x02524Eu: goto L_2524E;
    case 0x025288u: goto L_25288;
    case 0x02536Au: goto L_2536A;
    default: return -1;
    }

L_25238:
    /* 0x025238 bne uses Z from cmpi.w #4,$13a4(a5) at 0x025232. */
    if (rd16(m, a5 + 0x13A4u) == 4u) {
        wr8(m, a3 + 0xE4u, 0xAu);                 /* 0x02523A */
        wr8(m, a4 + 0xE4u, 0xAu);                 /* 0x025240 */
    }
    wait_frame(m, r, 0x02524Eu);
    return 0;

L_2524E:
    r->a[7] += 2u;                                 /* 0x02524E */
    push_long(m, r, 0x025254u);                     /* 0x025250 */
    if (Kk_0256D0(m, r) < 0)
        return -1;
    push_long(m, r, 0x025258u);                     /* 0x025254 */
    if (Kk_02536E(m, r) < 0)
        return -1;
    push_long(m, r, 0x02525Cu);                     /* 0x025258 */
    if (Kk_025454(m, r) < 0)
        return -1;
    push_long(m, r, 0x025260u);                     /* 0x02525C */
    if (Kk_02553C(m, r) < 0)
        return -1;
    push_long(m, r, 0x025264u);                     /* 0x025260 */
    if (Kk_02555E(m, r) < 0)
        return -1;
    wr32(m, a5 + 0x40B6u, 0x3B9AC9FFu);           /* 0x025264 */
    wr32(m, a5 + 0x40BAu, 0x3B9AC9FFu);           /* 0x02526C */
    wr32(m, a5 + 0x40BEu, 0x3B9AC9FFu);           /* 0x025274 */
    r->d[5] = 0u;                                  /* 0x02527C */
    r->d[6] = 0u;                                  /* 0x02527E */
    goto L_25280;

L_25288:
    r->a[7] += 2u;                                 /* 0x025288 */
    push_long(m, r, 0x02528Eu);                     /* 0x02528A */
    if (Kk_02579E(m, r) < 0)
        return -1;
    if (health_changed(m, r, a3, 3, 5)) {          /* 0x02528E..0x0252D4 */
        push_long(m, r, 0x0252DAu);                 /* 0x0252D6 */
        if (Kk_02536E(m, r) < 0)
            return -1;
    }
    if (health_changed(m, r, a4, 4, 6)) {          /* 0x0252DA..0x025320 */
        push_long(m, r, 0x025326u);                 /* 0x025322 */
        if (Kk_025454(m, r) < 0)
            return -1;
    }
    if (rd8(m, a5 + 0x139Au) == 0u ||              /* 0x025326..0x02532A */
        (uint16_t)r->d[3] != rd16(m, a3 + 0x60u) || /* 0x02532E..0x025332 */
        (uint16_t)r->d[4] != rd16(m, a4 + 0x60u))   /* 0x025336..0x02533A */
        goto L_25280;

    r->d[5] = (int16_t)r->d[3] < 0 ? 4u : 0u;    /* 0x02533E..0x025344 */
    r->d[6] = (int16_t)r->d[4] < 0 ? 4u : 0u;    /* 0x025346..0x02534C */
    push_long(m, r, 0x025352u);                     /* 0x02534E */
    if (Kk_02536E(m, r) < 0)
        return -1;
    push_long(m, r, 0x025356u);                     /* 0x025352 */
    if (Kk_025454(m, r) < 0)
        return -1;
    goto L_25356;

L_2536A:
    r->a[7] += 2u;                                 /* 0x02536A */
L_25356:                                          /* 0x02536C */
    push_long(m, r, 0x02535Au);                     /* 0x025356 */
    if (Kk_02553C(m, r) < 0)
        return -1;
    push_long(m, r, 0x02535Eu);                     /* 0x02535A */
    if (Kk_02555E(m, r) < 0)
        return -1;
    push_long(m, r, 0x025362u);                     /* 0x02535E */
    if (Kk_02579E(m, r) < 0)
        return -1;
    wait_frame(m, r, 0x02536Au);
    return 0;

L_25280:
    wait_frame(m, r, 0x025288u);
    return 0;
}
