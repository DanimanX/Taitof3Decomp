/* ROM 0x0005D4: Initialize graphics and sound, check the ROM and launch task zero. */
#include "gl_auto.h"

/* ROM 0x00269C: fill D0.w + 1 sprite entries with four copies of D1 each. */
static int fill_sprites(const f3mem_t *m, f3regs_t *r)
{
    do {
        /* 0x00269C, 0x00269E, 0x0026A0, 0x0026A2 */
        for (unsigned i = 0; i < 4; ++i) {
            wr32(m, r->a[0], r->d[1]);
            r->a[0] += 4u;
        }
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u)); /* 0x0026A4 */
    } while ((uint16_t)r->d[0] != 0xFFFFu);
    r->a[7] += 4u; /* 0x0026A8 */
    return 0;
}

/* ROM 0x002678: clear both sprite buffers and initialize their control words. */
static int init_sprites(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = 0; /* 0x002678 */
    /* 0x00267A, 0x002680, 0x002684 */
    r->a[0] = 0x600000u;
    r->d[0] = set_word(r->d[0], 0x3FFu);
    push_long(m, r, 0x002688u);
    fill_sprites(m, r);
    /* 0x002688, 0x00268E, 0x002692 */
    r->a[0] = 0x608000u;
    r->d[0] = set_word(r->d[0], 0x3FFu);
    push_long(m, r, 0x002696u);
    fill_sprites(m, r);
    return Gl_00083E(m, r); /* 0x002696 */
}

/* ROM 0x0017A0: check the program ROM. */
static int checksum(const f3mem_t *m, f3regs_t *r)
{
    r->d[7] = set_word(r->d[7], 0);           /* 0x0017A0 */
    uint16_t sum = 0;                          /* 0x0017A2 */
    r->a[0] = 0;                               /* 0x0017A4 */
    do {
        sum += rd16(m, r->a[0]);               /* 0x0017A8 */
        r->a[0] += 2u;
        wr16(m, 0x4A0000u, 0);                 /* 0x0017AA */
    } while (r->a[0] <= 0xFFFFCu);             /* 0x0017B0, 0x0017B6 */
    r->d[0] = set_word(r->d[0], sum);
    wr16(m, 0x400000u, sum);                   /* 0x0017B8 */
    if (sum) {                                 /* 0x0017BE */
        r->pc = 0x0018ECu;
        return 0;
    }
    r->pc = rd32(m, r->a[7]);                  /* 0x0017C2 */
    r->a[7] += 4u;
    return 0;
}

int Gl_0005D4(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0005DAu);                /* 0x0005D4 */
    if (init_sprites(m, r) < 0) return -1;
    push_long(m, r, 0x0005DEu);                /* 0x0005DA */
    if (Gl_000656(m, r) < 0) return -1;
    push_long(m, r, 0x0005E2u);                /* 0x0005DE */
    if (Gl_000824(m, r) < 0) return -1;
    push_long(m, r, 0x0005E8u);                /* 0x0005E2 */
    if (checksum(m, r) < 0) return -1;
    if (r->pc == 0x0018ECu) return 0;
    push_long(m, r, 0x0005EEu);                /* 0x0005E8 */
    if (Gl_003380(m, r) < 0) return -1;
    push_long(m, r, 0x0005F4u);                /* 0x0005EE */
    if (Gl_0B540A(m, r) < 0) return -1;
    wr16(m, 0x4A0000u, 0);                     /* 0x0005F4 */
    push_long(m, r, 0x000600u);                /* 0x0005FA */
    if (Gl_0B55C2(m, r) < 0) return -1;
    wr16(m, 0xC80000u, 0);                     /* 0x000600 */
    wr16(m, 0x4A0000u, 0);                     /* 0x000606 */
    r->a[5] = 0x408000u;                       /* 0x00060C */
    push_long(m, r, 0x000618u);                /* 0x000612 */
    if (Gl_002B28(m, r) < 0) return -1;
    /* 0x000618..0x000624 MOVEC to CACR is outside the captured register file. */
    r->d[0] = rd8(m, 0x0FFFFBu) != 0;
    push_word(m, r, 0);                        /* 0x000628 */
    push_long(m, r, 0x000632u);                /* 0x00062C */
    if (Gl_001638(m, r) < 0) return -1;
    r->a[7] += 2u;                             /* 0x000632 */
    push_long(m, r, 0x000638u);                /* 0x000634 */
    if (Gl_00083E(m, r) < 0) return -1;

    r->sr &= 0xF0FFu;                          /* 0x000638 */
    uint32_t counter = r->a[5] - 0x7FFCu;
    do {
        wr8(m, 0x4A0000u, 0);                  /* 0x00063C */
        wr32(m, counter, rd32(m, counter) + 1u); /* 0x000642 */
    } while (rd32(m, counter) < 0x21BD30u);    /* 0x000646, 0x00064E */
    r->pc = 0x000A7Cu;                         /* 0x000650 */
    return 0;
}
