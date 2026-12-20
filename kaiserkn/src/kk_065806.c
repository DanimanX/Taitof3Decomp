/* ROM 0x065806: scripted effect stepper/starter (D0 bit31 = start script, else step channel D0>>16). The pointer
 * table at 0x065920 overlaps code, so the channel pointers are whatever those bytes say. */
#include "kk_auto.h"

/* 0x0024D6 (no capture reaches it yet, not counted): clear a playfield tile page and its line table. */
static int sKk_0024D6(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00610000u;                                          /* 0x0024D6 */
    r->d[1] = 0x00001000u;                                          /* 0x0024DC */
    push_long(m, r, 0x000024E8u);                                   /* 0x0024E2 jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0) {
        return -1;
    }
    r->a[0] = 0x0062A000u;                                          /* 0x0024E8 */
    r->d[1] = 0x00000200u;                                          /* 0x0024EE */
    r->d[0] = set_word(r->d[0], 0x003Fu);                           /* 0x0024F4 */
    return Kk_001FC6(m, r);                                         /* 0x0024F8 jmp $1fc6.l */
}

/* 0x0024FE (no capture reaches it yet, not counted): clear the other playfield tile page and its line table. */
static int sKk_0024FE(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00611000u;                                          /* 0x0024FE */
    r->d[1] = 0x00001000u;                                          /* 0x002504 */
    push_long(m, r, 0x00002510u);                                   /* 0x00250A jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0) {
        return -1;
    }
    r->a[0] = 0x0062A200u;                                          /* 0x002510 */
    r->d[1] = 0x00000200u;                                          /* 0x002516 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                           /* 0x00251C */
    return Kk_001FC6(m, r);                                         /* 0x002520 jmp $1fc6.l */
}

int Kk_065806(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0, a1, v;
    uint16_t w;

    push_long(m, r, r->a[2]);                                       /* 0x065806 movem.l d1-d3/a0-a2,-(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);

    if ((int32_t)r->d[0] < 0) {                                     /* 0x06580A..0x06580C */
        v = (r->d[0] >> 16) | (r->d[0] << 16);                      /* 0x0658BE swap */
        v = set_word(v, (uint16_t)((v & 3u) << 2));                 /* 0x0658C0..0x0658C6 */
        a1 = rd32(m, 0x00065920u + (v & 0xFFFFu));                  /* 0x0658C8 */
        r->a[1] = a1;
        v = (v >> 16) | (v << 16);                                  /* 0x0658CC swap */
        wr8(m, a1 + 9u, (v & 0x8000u) ? 0xFFu : 0u);                /* 0x0658CE..0x0658E0 */
        v = set_word(v, (uint16_t)((v & 0xFFu) << 2));              /* 0x0658EA..0x0658F0 */
        r->d[0] = v;
        r->a[2] = rd32(m, 0x00065906u + (v & 0xFFFFu));             /* 0x0658F2 */
        wr32(m, r->a[0], r->a[2]);                                  /* 0x0658F6 */
        wr32(m, r->a[0] + 4u, r->a[2]);                             /* 0x0658F8 */
        wr8(m, r->a[0] + 8u, 0u);                                   /* 0x0658FC */
        goto L_065814;
    }

    v = (r->d[0] >> 16) | (r->d[0] << 16);                          /* 0x06581A swap */
    v = set_word(v, (uint16_t)((v & 3u) << 2));                     /* 0x06581C..0x065822 */
    r->d[0] = v;
    a0 = rd32(m, 0x00065920u + (v & 0xFFFFu));                      /* 0x065824..0x065828 */
    r->a[0] = a0;
    if ((int32_t)rd32(m, a0) < 0) {                                 /* 0x06582C..0x06582E */
        goto L_065814;
    }
    a1 = rd32(m, a0 + 4u);                                          /* 0x065830 */
    r->a[1] = a1;
    w = rd16(m, a1);                                                /* 0x065834 */
    r->d[0] = set_word(r->d[0], w);
    if ((uint8_t)w != rd8(m, a0 + 8u)) {                            /* 0x065836..0x06583A */
        wr8(m, a0 + 8u, (uint8_t)(rd8(m, a0 + 8u) + 1u));           /* 0x06583E */
        goto L_065814;
    }
    /* 0x065846..0x0658B8 (no capture reaches it yet, not counted) */
    if (rd8(m, a1 + 2u) == 0xFFu) {                                 /* 0x065846..0x06584C */
        if (rd8(m, a1 + 3u) != 0u) {                                /* 0x065854..0x065858 */
            push_long(m, r, 0x00065866u);                           /* 0x065860 jsr $24fe.l */
            if (sKk_0024FE(m, r) < 0) {
                return -1;
            }
        } else {
            push_long(m, r, 0x00065870u);                           /* 0x06586A jsr $24d6.l */
            if (sKk_0024D6(m, r) < 0) {
                return -1;
            }
        }
    } else {
        r->d[0] = set_word(r->d[0], rd16(m, a1 + 2u));              /* 0x065874 */
        push_long(m, r, 0x0006587Eu);                               /* 0x065878 jsr $65640.l */
        if (Kk_065640(m, r) < 0) {
            return -1;
        }
    }
    a0 = r->a[0];
    wr8(m, a0 + 8u, 0u);                                            /* 0x06587E */
    wr32(m, a0 + 4u, rd32(m, a0 + 4u) + 4u);                        /* 0x065884 */
    a1 = rd32(m, a0 + 4u);                                          /* 0x065888 */
    r->a[1] = a1;
    if ((int16_t)rd16(m, a1) >= 0) {                                /* 0x06588C..0x06588E */
        r->d[0] = 0u;                                               /* 0x0658B8 */
    } else if ((int8_t)rd8(m, a0 + 9u) >= 0) {                      /* 0x065892..0x065896 */
        wr32(m, a0, 0xFFFFFFFFu);                                   /* 0x06589E */
        r->d[0] = set_word(r->d[0], 0xFFF7u);                       /* 0x0658A4 */
    } else {
        wr32(m, a0 + 4u, rd32(m, a0));                              /* 0x0658AC */
        r->d[0] = set_word(r->d[0], 0xFFFFu);                       /* 0x0658B0 */
    }

L_065814:
    r->d[1] = rd32(m, r->a[7]);                                     /* 0x065814 movem.l (a7)+,d1-d3/a0-a2 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->d[3] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[7] += 24u;
    r->a[7] += 4u;                                                  /* 0x065818 rts */
    return 0;
}
