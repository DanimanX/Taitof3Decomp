/* ROM 0x0DC356: retire a finished projectile, optionally spawning a child. */
#include "bb_auto.h"

/* 0x0C95AA (no capture reaches it yet, not counted): take two timing values from the round-robin tables. */
static void next_timings(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], enemy = r->a[6];

    /* 0x0C95AA saves d0-d2. The computation below leaves them intact. */
    for (unsigned i = 0; i < 2; ++i) {
        uint32_t cursor = a5 + 0x6EC8u + i;
        uint32_t table = 0x0C94F4u + 0x2Au * i;
        uint8_t index = rd8(m, cursor);
        uint16_t value;

        if ((int8_t)index > 0x14)                /* 0x0C95B2–0x0C95C6 */
            index = 0;
        value = rd16(m, table + 2u * index);    /* 0x0C95CA–0x0C95CE, 0x0C95E4–0x0C95E8 */
        if (value & 0x80u) {                    /* 0x0C95D4–0x0C95DC, 0x0C95EE–0x0C95F6 */
            index = 0;
            value = rd16(m, table);
        }
        wr16(m, enemy + 0x7Au - 2u * i, value); /* 0x0C95E0, 0x0C95FA */
        wr8(m, cursor, index + 1u);              /* 0x0C95FE–0x0C9602 */
    }
    r->a[7] += 4u;                              /* 0x0C9606–0x0C960A */
}

/* 0x01BC70 (no capture reaches it yet, not counted): read the cached palette for this initializer. */
static int read_palette(const f3mem_t *m, f3regs_t *r)
{
    uint32_t result = r->a[7] + 4u;                   /* 0x01BC70–0x01BC74 */
    uint32_t cache = r->a[5] + 0x32Bu;
    int16_t group = (int16_t)rd16(m, result);
    uint8_t slot = rd8(m, cache + (uint32_t)(int32_t)group); /* 0x01BC78 */

    if (slot != 0u) {                                 /* 0x01BC7E */
        wr16(m, result, (uint16_t)((r->d[2] & 0xFF00u) | slot)); /* 0x01BCCA–0x01BCCE */
    } else {
        if ((uint8_t)(rd8(m, cache - 1u) - 8u) & 0x80u) /* 0x01BC80–0x01BC8A */
            return -1; /* 0x01BCC0 (no capture reaches it yet, not counted): Line-A. */
        wr16(m, result, 0u);                          /* 0x01BCD0 */
    }
    r->a[7] += 4u;                                    /* 0x01BCD6–0x01BCDA */
    return 0;
}

/* 0x0DA830 (no capture reaches it yet, not counted): initialize the variant using its palette, timers and script. */
static int init_variant_one(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6], a5 = r->a[5], sp = r->a[7];
    uint32_t saved_d0 = r->d[0], saved_d1 = r->d[1];
    uint16_t palette, sequence, timing;

    push_movem(m, r, 0x0003u);                  /* 0x0DA830 */
    push_long(m, r, 0x0DA932u);                 /* 0x0DA834 */
    push_word(m, r, 6u);                        /* 0x0DA838 */
    push_long(m, r, 0x0DA842u);                 /* 0x0DA83C */
    if (read_palette(m, r) < 0)
        return -1;
    palette = rd16(m, r->a[7]);                 /* 0x0DA842 */
    r->d[0] = set_word(r->d[0], palette);
    r->a[7] += 6u;                              /* 0x0DA844 */
    if (palette == 0u) {                        /* 0x0DA848–0x0DA84A */
        wr32(m, enemy, 0);                      /* 0x0DA84E */
        goto done;                              /* 0x0DA850 */
    }
    wr8(m, enemy + 0xEu, palette);              /* 0x0DA854 */
    wr8(m, enemy + 0x5Eu, palette);             /* 0x0DA858 */
    wr16(m, enemy + 4u, 0x14u);                 /* 0x0DA85C */
    wr16(m, enemy + 0x10u, 0);                  /* 0x0DA862 */
    wr16(m, enemy + 0x12u, 0x100u);             /* 0x0DA868 */
    sequence = rd16(m, a5 + 0x6E7Au);           /* 0x0DA86E */
    r->d[0] = set_word(r->d[0], sequence & 0x3Fu); /* 0x0DA872 */
    wr16(m, enemy + 0x12u, 0x100u + (sequence & 0x3Fu)); /* 0x0DA876 */
    wr16(m, a5 + 0x6E7Au, sequence + 2u);       /* 0x0DA87A */
    wr8(m, enemy + 0xEu, 0);                    /* 0x0DA87E */
    wr16(m, enemy + 0x18u, 0x7F81u);            /* 0x0DA884 */
    push_long(m, r, 0x0DA890u);                 /* 0x0DA88A */
    next_timings(m, r);
    wr16(m, enemy + 0x76u, 0);                  /* 0x0DA890 */
    wr8(m, a5 + 0x6F2Au, 0);                    /* 0x0DA894 */
    wr16(m, enemy + 0x60u, 0);                  /* 0x0DA898 */
    wr16(m, enemy + 0x62u, 0);                  /* 0x0DA89C */
    for (unsigned offset = 0x64u; offset <= 0x6Fu; ++offset)
        wr8(m, enemy + offset, 0);              /* 0x0DA8A0–0x0DA8CC */
    wr32(m, enemy + 0x70u, 0);                  /* 0x0DA8D0 */
    wr8(m, enemy + 0x67u, 0);                   /* 0x0DA8D4 */
    wr16(m, enemy + 0x62u, 0);                  /* 0x0DA8DA */
    wr8(m, enemy + 0x64u, 0);                   /* 0x0DA8DE */
    wr8(m, enemy + 0x65u, 0x40u);               /* 0x0DA8E2 */
    wr8(m, enemy + 0x68u, 0x10u);               /* 0x0DA8E8 */
    wr8(m, enemy + 0x69u, 0);                   /* 0x0DA8EE */
    wr8(m, enemy + 0x6Au, 0);                   /* 0x0DA8F2 */
    timing = (uint16_t)(rd16(m, enemy + 0x7Au) << 2); /* 0x0DA8F6–0x0DA8FA */
    wr16(m, enemy + 0x60u, timing);             /* 0x0DA8FC */
    wr16(m, enemy + 0x74u, rd16(m, enemy + 0x7Au)); /* 0x0DA900 */
    r->d[0] = set_word(r->d[0], timing >> 3);   /* 0x0DA906 */
    wr16(m, enemy + 0x76u, r->d[0]);            /* 0x0DA908 */
    wr8(m, enemy + 0x66u, rd8(m, enemy) & 1u);  /* 0x0DA90C–0x0DA916 */
    push_long(m, r, enemy);                     /* 0x0DA91C */
    push_word(m, r, 1u);                        /* 0x0DA91E */
    push_long(m, r, 0x0DA928u);                 /* 0x0DA922 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                              /* 0x0DA928 */

done:
    r->d[0] = saved_d0;
    r->d[1] = saved_d1;                         /* 0x0DA92C */
    r->a[7] = sp + 4u;                          /* 0x0DA930 */
    return 0;
}

/* ROM 0x0DC426: initialize a child at the parent position using the next enemy descriptor. */
static int init_child(const f3mem_t *m, f3regs_t *r)
{
    uint32_t child = r->a[0], parent = r->a[6], a5 = r->a[5], sp = r->a[7];
    uint32_t saved_d0 = r->d[0];
    uint8_t index, next;
    int result;

    push_movem(m, r, 0x0101u);                 /* 0x0DC426 */
    wr32(m, child + 0x6Eu, parent);            /* 0x0DC42A */
    wr32(m, child, 0);                         /* 0x0DC42E */
    wr8(m, child, 0x8Cu);                      /* 0x0DC434 */
    wr16(m, child + 4u, 0x14u);                /* 0x0DC438 */
    wr16(m, child + 0x10u, 0);                 /* 0x0DC43E */
    wr8(m, child + 0xEu, 0);                   /* 0x0DC444 */
    wr16(m, child + 0x12u, 0x100u);            /* 0x0DC44A */
    wr32(m, child + 6u, rd32(m, parent + 6u)); /* 0x0DC450 */
    wr32(m, child + 0x1Au, rd32(m, parent + 6u)); /* 0x0DC456 */
    wr32(m, child + 0xAu, rd32(m, parent + 0xAu)); /* 0x0DC45C */
    wr32(m, child + 0x1Eu, rd32(m, parent + 0xAu)); /* 0x0DC462 */
    wr16(m, child + 0x5Au, rd16(m, parent + 0xAu)); /* 0x0DC468 */
    index = rd8(m, a5 + 0x6F42u);              /* 0x0DC46E–0x0DC470 */
    r->d[0] = index;
    next = (uint8_t)(index - 1u);               /* 0x0DC474 */
    wr8(m, a5 + 0x6F42u, next & 0x80u ? 3u : next); /* 0x0DC478–0x0DC47A */
    wr16(m, child + 0x4Eu, rd16(m, 0x0DC4E8u + 2u * index)); /* 0x0DC480 */
    wr32(m, child + 0x22u, rd32(m, 0x0DC4C8u + 8u * index)); /* 0x0DC48A */
    r->a[2] = rd32(m, 0x0DC4CCu + 8u * index); /* 0x0DC494 */
    r->a[3] = rd32(m, r->a[2]);                /* 0x0DC49C */
    r->a[2] += 4u;
    wr32(m, child + 0x32u, r->a[2]);           /* 0x0DC49E */
    push_movem(m, r, 0x4100u);                 /* 0x0DC4A2 */
    r->a[6] = child;                           /* 0x0DC4A6 */
    push_long(m, r, 0x0DC4AAu);                /* 0x0DC4A8 */
    switch (r->a[3]) {
    case 0x0BD5A8u: result = Bb_0BD5A8(m, r); break;
    case 0x0DA830u: result = init_variant_one(m, r); break;
    case 0x0BEA6Cu: result = Bb_0BEA6C(m, r); break;
    case 0x0D4F38u: result = Bb_0D4F38(m, r); break;
    default: return -1;
    }
    if (result < 0)
        return -1;
    r->a[0] = child;
    r->a[6] = parent;
    r->a[7] += 8u;                             /* 0x0DC4AA */
    wr16(m, child + 0x54u, rd16(m, child + 0x3Eu)); /* 0x0DC4AE */
    wr16(m, child + 0x58u, 0);                 /* 0x0DC4B4 */
    wr32(m, child + 0x40u, 0);                 /* 0x0DC4BA */
    r->d[0] = saved_d0;                        /* 0x0DC4C2 */
    r->a[7] = sp + 4u;                         /* 0x0DC4C6 */
    return 0;
}

/* ROM 0x0174B2: find the first inactive slot and return its address and index. */
static void find_free_slot(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    push_movem(m, r, 0x0107u);                 /* 0x0174B2 */
    uint32_t slot = rd32(m, sp + 12u);         /* 0x0174B6 */
    uint16_t remaining = rd16(m, sp + 8u);     /* 0x0174BA */
    int16_t stride = (int16_t)rd16(m, sp + 10u); /* 0x0174BE */
    uint16_t index = 0;                        /* 0x0174C2 */

    do {
        if (!(rd8(m, slot) & 0x80u)) {         /* 0x0174C4–0x0174C8 */
            wr8(m, slot, 0);                   /* 0x0174CA */
            wr8(m, slot + 1u, 0);              /* 0x0174CE */
            wr8(m, slot + 2u, 0);              /* 0x0174D4 */
            wr8(m, slot + 3u, 0);              /* 0x0174DA */
            wr8(m, slot + 0xFu, 0);            /* 0x0174E0 */
            wr32(m, sp + 4u, slot);            /* 0x0174E6 */
            wr16(m, sp + 8u, index);           /* 0x0174EA–0x0174EE */
            break;
        }
        slot += (uint32_t)(int32_t)stride;      /* 0x0174F0 */
        ++index;                               /* 0x0174F2 */
    } while (remaining-- != 0u);               /* 0x0174F4 */
    r->a[7] = sp + 4u;                         /* 0x0174F8–0x0174FC */
}

/* ROM 0x0DC3F8: allocate a slot and spawn the next child enemy. */
static int spawn_child(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x404148u);                /* 0x0DC3F8 */
    push_word(m, r, 0x80u);                    /* 0x0DC3FE */
    push_word(m, r, 0x10u);                    /* 0x0DC402 */
    push_long(m, r, 0);                        /* 0x0DC406 */
    push_long(m, r, 0x0DC412u);                /* 0x0DC40C */
    find_free_slot(m, r);
    r->a[0] = rd32(m, r->a[7]);                /* 0x0DC412 */
    r->a[7] += 12u;                            /* 0x0DC414 */
    if (r->a[0] != 0) {                        /* 0x0DC418–0x0DC41E */
        push_long(m, r, 0x0DC424u);            /* 0x0DC420 */
        if (init_child(m, r) < 0)
            return -1;
    }
    r->a[7] += 4u;                             /* 0x0DC424 */
    return 0;
}

/* ROM 0x042694: dispatch the removal effect through descriptor 0x2E. */
static int dispatch_effect(const f3mem_t *m, f3regs_t *r)
{
    f3regs_t saved = *r;
    uint32_t sp = r->a[7];
    uint16_t command = rd16(m, sp + 4u);
    uint32_t descriptor = 0x0426DEu + (uint32_t)((int32_t)(int16_t)command * 8);

    push_movem(m, r, 0x471Fu);                 /* 0x042694 */
    r->a[6] = rd32(m, sp + 6u);                /* 0x042698 */
    r->d[0] = set_word(r->d[0], command);      /* 0x04269C */
    r->a[0] = descriptor;                      /* 0x0426A0 */
    r->a[1] = rd32(m, r->a[0]);               /* 0x0426A4 */
    r->a[0] += 4u;
    r->d[1] = rd32(m, sp + 14u);               /* 0x0426A6 */
    r->d[2] = rd32(m, sp + 10u);               /* 0x0426AA */
    r->a[2] = sp + 18u;                        /* 0x0426AE */
    r->d[4] = set_word(r->d[4], 18u);          /* 0x0426B2 */
    if (rd16(m, r->a[2]) != 0)                /* 0x0426B6–0x0426BA */
        return -1; /* 0x0426BC (no capture reaches it yet, not counted): extra arguments. */
    r->a[2] += 2u;
    r->d[3] = set_word(r->d[3], 0xFFFFu);      /* 0x0426B8 */
    push_long(m, r, r->a[6]);                  /* 0x0426C8 */
    push_long(m, r, r->a[1]);                  /* 0x0426CA */
    push_long(m, r, r->d[1]);                  /* 0x0426CC */
    push_long(m, r, r->d[2]);                  /* 0x0426CE */
    push_word(m, r, command);                  /* 0x0426D0 */
    push_long(m, r, 0x0426D6u);                /* 0x0426D2 */
    if (rd32(m, r->a[0]) != 0x0C8F16u || Bb_0C8F16(m, r) < 0)
        return -1;
    r->a[7] += 18u;                            /* 0x0426D6 */
    for (unsigned i = 0; i < 5; ++i)          /* 0x0426D8 */
        r->d[i] = saved.d[i];
    for (unsigned i = 0; i < 3; ++i)
        r->a[i] = saved.a[i];
    r->a[6] = saved.a[6];
    r->a[7] = sp + 4u;                         /* 0x0426DC */
    return 0;
}

/* ROM 0x0DC4F0: spawn a removal effect for visible projectiles of either eligible variant. */
static int spawn_removal_effect(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    int16_t x = (int16_t)rd16(m, enemy + 6u);
    int16_t y = (int16_t)rd16(m, enemy + 0xAu);

    if (x > -16 && x < 0x150 && y > -16 && y < 0xF0) {   /* 0x0DC4F0–0x0DC50E */
        r->d[0] = rd8(m, enemy + 0x72u);                  /* 0x0DC510–0x0DC512 */
        r->d[0] = rd8(m, 0x0DC540u + r->d[0]);           /* 0x0DC516 */
        if (r->d[0] != 0) {                               /* 0x0DC51A–0x0DC51C */
            wr8(m, enemy + 0x73u, r->d[0]);               /* 0x0DC51E */
            push_word(m, r, 0);                          /* 0x0DC522 */
            push_long(m, r, rd32(m, enemy + 6u));        /* 0x0DC526 */
            push_long(m, r, rd32(m, enemy + 0xAu));      /* 0x0DC52A */
            push_long(m, r, enemy);                      /* 0x0DC52E */
            push_word(m, r, 0x2Eu);                      /* 0x0DC530 */
            push_long(m, r, 0x0DC53Au);                   /* 0x0DC534 */
            if (dispatch_effect(m, r) < 0)
                return -1;
            r->a[7] += 16u;                               /* 0x0DC53A */
        }
    }
    r->a[7] += 4u;                                       /* 0x0DC53E */
    return 0;
}

int Bb_0DC356(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6], a5 = r->a[5];

    if (rd8(m, enemy + 2u) & 0x80u) {          /* 0x0DC356–0x0DC35C */
        push_long(m, r, 0x0DC362u);             /* 0x0DC35E */
        if (spawn_removal_effect(m, r) < 0)
            return -1;
        wr32(m, enemy, 0);                      /* 0x0DC362 */
        wr8(m, a5 + 0x6E97u, rd8(m, a5 + 0x6E97u) - 1u); /* 0x0DC364 */
        if ((int16_t)rd16(m, a5 + 0x6D3Cu) >= 0x19 &&
            rd8(m, enemy + 0x72u) == 3u) {      /* 0x0DC368–0x0DC376 */
            push_long(m, r, 0x0DC37Cu);         /* 0x0DC378 */
            if (spawn_child(m, r) < 0)
                return -1;
        }
    }
    r->a[7] += 4u;                              /* 0x0DC37C */
    return 0;
}
