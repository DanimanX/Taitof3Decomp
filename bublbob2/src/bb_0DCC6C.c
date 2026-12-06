/* ROM 0x0DCC6C: update the boss defeat sequence and dispatch its current step.
 * Fixed: the folded 0x0DDE8C check still pushes/releases the 0x0077 word on the stack. */
#include "bb_auto.h"

/* ROM 0x0DDCE8: start the defeat motion, heading away from the target. */
static void defeat_start(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    wr8(m, a6, rd8(m, a6) | 4u);                 /* 0x0DDCE8 */
    r->a[0] = rd32(m, a6 + 0x7Cu);              /* 0x0DDCEC */
    wr32(m, a6 + 0x68u, 0x10000u);              /* 0x0DDCF0 */
    wr32(m, a6 + 0x6Cu, 0x30000u);              /* 0x0DDCF8 */
    uint16_t target_x = rd16(m, r->a[0] + 6u);
    r->d[0] = set_word(r->d[0], target_x);       /* 0x0DDD00 */
    if (target_x < rd16(m, a6 + 6u))             /* 0x0DDD04-0x0DDD08 */
        wr32(m, a6 + 0x68u, 0u - rd32(m, a6 + 0x68u)); /* 0x0DDD0A */
    wr8(m, a6 + 0x70u, rd8(m, a6 + 0x70u) + 1u); /* 0x0DDD0E */
    r->a[7] += 4u;                              /* 0x0DDD12 */
}

/* ROM 0x0DDD14: advance the vertical motion and set up the display transition. */
static void defeat_motion(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    wr8(m, a6 + 3u, rd8(m, a6 + 3u) | 0x40u);  /* 0x0DDD14 */
    wr8(m, a6 + 2u, rd8(m, a6 + 2u) | 0x40u);  /* 0x0DDD1A */
    r->d[0] = rd32(m, a6 + 0x68u);               /* 0x0DDD20 */
    wr32(m, a6 + 6u, rd32(m, a6 + 6u) + r->d[0]); /* 0x0DDD24 */
    r->d[0] = rd32(m, a6 + 0x6Cu);               /* 0x0DDD28 */
    wr32(m, a6 + 0xAu, rd32(m, a6 + 0xAu) - r->d[0]); /* 0x0DDD2C */
    wr32(m, a6 + 0x6Cu, rd32(m, a6 + 0x6Cu) - 0x2000u); /* 0x0DDD30 */
    if ((int16_t)rd16(m, a6 + 0xAu) >= 0x120) { /* 0x0DDD38-0x0DDD3E */
        wr16(m, a5 - 0x7D78u, 0xFFA6u);         /* 0x0DDD40 */
        wr16(m, a5 - 0x7D64u, 0xFF2Eu);         /* 0x0DDD46 */
        wr32(m, a6 + 0x68u, 0u);                /* 0x0DDD4C */
        wr32(m, a6 + 0x6Cu, 0u);                /* 0x0DDD50 */
        wr16(m, a6 + 0x68u, 0x10u);             /* 0x0DDD54 */
        wr8(m, a6 + 0x62u, 0u);                 /* 0x0DDD5A */
        wr8(m, a5 + 0x6F3Cu, 0u);               /* 0x0DDD5E */
        wr16(m, a5 + 0x6D64u, 0x53u);           /* 0x0DDD62 */
        wr16(m, a5 + 0x6D66u, 0x52u);           /* 0x0DDD68 */
        if (rd16(m, a5 - 0x8000u)) {            /* 0x0DDD6E-0x0DDD72 */
            wr16(m, a5 + 0x6D64u, 0xFF00u);    /* 0x0DDD74 */
            wr16(m, a5 + 0x6D66u, 0xFF6Au);    /* 0x0DDD7A */
        }
        wr8(m, a6, rd8(m, a6) & ~4u);           /* 0x0DDD80 */
        wr8(m, a6 + 0x70u, rd8(m, a6 + 0x70u) + 1u); /* 0x0DDD84 */
    }
    r->a[7] += 4u;                              /* 0x0DDD88 */
}

/* ROM 0x0DDDAE: animate the defeat tilemap and advance its timed cues. */
static int defeat_tilemap(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint8_t blink = (uint8_t)(rd8(m, a5 + 0x6F3Eu) - 1u);
    wr8(m, a5 + 0x6F3Eu, blink);                 /* 0x0DDDAE */
    if (blink & 0x80u) {                         /* 0x0DDDB2 */
        wr8(m, a5 + 0x6F3Eu, 5u);               /* 0x0DDDB4 */
        wr8(m, a6 + 0x76u, rd8(m, a6 + 0x76u) ^ 0x10u); /* 0x0DDDBA */
    }
    unsigned alternate = rd8(m, a6 + 0x76u) & 0x10u; /* 0x0DDDC0-0x0DDDC6 */
    push_long(m, r, alternate ? 0x084722u : 0x0847D8u); /* 0x0DDDC8/0x0DDDE4 */
    push_word(m, r, 0x9Cu);                      /* 0x0DDDCE/0x0DDDEA */
    push_long(m, r, 0x616000u);                  /* 0x0DDDD2/0x0DDDEE */
    push_long(m, r, alternate ? 0x0DDDDEu : 0x0DDDFAu); /* 0x0DDDD8/0x0DDDF4 */
    Bb_01B434_copy(m, r);
    r->a[7] += 0xAu;                            /* 0x0DDDDE-0x0DDDE2/0x0DDDFA */
    uint8_t scroll = (uint8_t)(rd8(m, a5 + 0x6F3Fu) - 1u);
    wr8(m, a5 + 0x6F3Fu, scroll);               /* 0x0DDDFE */
    if (scroll & 0x80u) {                        /* 0x0DDE02 */
        wr8(m, a5 + 0x6F3Fu, 1u);               /* 0x0DDE04 */
        wr8(m, a5 + 0x6D68u, rd8(m, a5 + 0x6D68u) + 2u); /* 0x0DDE0A */
        wr8(m, a5 + 0x6D69u, rd8(m, a5 + 0x6D69u) + 2u); /* 0x0DDE0E */
    }
    r->d[0] = rd8(m, a6 + 0x62u);                /* 0x0DDE12-0x0DDE14 */
    push_word(m, r, (uint16_t)r->d[0]);          /* 0x0DDE18 */
    push_word(m, r, 0x40u);                     /* 0x0DDE1A */
    push_long(m, r, 0u);                        /* 0x0DDE1E */
    push_long(m, r, 0u);                        /* 0x0DDE24 */
    push_long(m, r, 0x0DDE30u);                 /* 0x0DDE2A */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7] + 4u);            /* 0x0DDE30 */
    r->a[7] += 0xCu;                            /* 0x0DDE34 */
    wr32(m, a5 - 0x7D78u, rd32(m, a5 - 0x7D78u) + r->d[0]); /* 0x0DDE38 */
    wr32(m, a5 - 0x7D64u, rd32(m, a5 - 0x7D64u) + 0x18000u); /* 0x0DDE3C */
    wr8(m, a6 + 0x62u, rd8(m, a6 + 0x62u) + 2u); /* 0x0DDE44 */
    if (!rd16(m, a5 + 0x6D68u)) {               /* 0x0DDE48-0x0DDE4C */
        for (unsigned row = 0; row < 10u; row++) { /* 0x0DDE4E-0x0DDE5C, 0x0DDE64-0x0DDE6A */
            for (unsigned col = 0; col < 9u; col++) /* 0x0DDE5E-0x0DDE60 */
                wr32(m, 0x616000u + row * 0x100u + col * 4u, 0u);
        }
        r->a[0] = r->a[1] = 0x616A00u;
        r->d[0] = r->d[1] = 0xFFFFu;
        wr8(m, a6 + 0x70u, rd8(m, a6 + 0x70u) + 1u); /* 0x0DDE6E */
    }
    uint16_t cue = (uint16_t)(rd16(m, a6 + 0x66u) - 1u);
    wr16(m, a6 + 0x66u, cue);                   /* 0x0DDE72 */
    if (cue & 0x8000u) {                         /* 0x0DDE76 */
        if (rd8(m, a5 - 0x7E62u) || !rd8(m, a5 + 0x21Cu) ||
            rd8(m, a5 - 0x326Bu) == 2u) {        /* 0x0DDE78-0x0DDE98 */
            wr16(m, a5 - 0x32B4u, 0x77u);       /* 0x0DDE9A */
            push_word(m, r, 0x77u);              /* 0x0DDEA0 */
            push_long(m, r, 0x0DDEAAu);          /* 0x0DDEA4 */
            if (Bb_0F42E6(m, r) < 0)
                return -1;
            r->a[7] += 2u;                      /* 0x0DDEAA */
        } else {
            /* 0x0DDE8C-0x0DDE98: the folded cmpi still writes the 0x77 word at SP-2. */
            push_word(m, r, 0x77u);
            r->a[7] += 2u;
        }
        uint16_t index = rd16(m, a6 + 0x64u);
        r->d[0] = set_word(r->d[0], index);      /* 0x0DDEAC */
        wr16(m, a6 + 0x66u, rd16(m, 0x0DDEC0u + (uint32_t)(int16_t)index * 2u)); /* 0x0DDEB0 */
        wr16(m, a6 + 0x64u, index + 1u);        /* 0x0DDEBA */
    }
    r->a[7] += 4u;                              /* 0x0DDEBE */
    return 0;
}

int Bb_0DCC6C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    wr8(m, a6 + 2u, rd8(m, a6 + 2u) & ~0x18u); /* 0x0DCC6C-0x0DCC72 */
    wr8(m, a6 + 1u, rd8(m, a6 + 1u) | 0x80u);  /* 0x0DCC78 */
    wr16(m, a6 + 0x16u, 6u);                    /* 0x0DCC7E */
    wr8(m, a6 + 0xEu, 0xACu);                   /* 0x0DCC84 */
    r->d[0] = rd8(m, a6 + 0x70u);               /* 0x0DCC8A-0x0DCC8C */
    push_long(m, r, 0x0DCC96u);                 /* 0x0DCC90 */
    switch (rd32(m, 0x0DCC9Au + 4u * r->d[0])) {
    case 0x0DDCE8u:
        defeat_start(m, r);
        break;
    case 0x0DDD14u:
        defeat_motion(m, r);
        break;
    case 0x0DDD8Au:                             /* 0x0DDD8A: initialize the wait timer. */
        wr16(m, a6 + 0x6Cu, 0x1Eu);             /* 0x0DDD8A */
        wr8(m, a6 + 0x70u, rd8(m, a6 + 0x70u) + 1u); /* 0x0DDD90 */
        r->a[7] += 4u;                          /* 0x0DDD94 */
        break;
    case 0x0DDD96u: {                           /* 0x0DDD96: step the wait timer. */
        uint16_t timer = (uint16_t)(rd16(m, a6 + 0x6Cu) - 1u);
        wr16(m, a6 + 0x6Cu, timer);             /* 0x0DDD96 */
        if (timer & 0x8000u) {                  /* 0x0DDD9A */
            wr32(m, a6 + 0x6Cu, 0u);            /* 0x0DDD9C */
            wr16(m, a6 + 0x66u, 0u);            /* 0x0DDDA0 */
            wr16(m, a6 + 0x64u, 0u);            /* 0x0DDDA4 */
            wr8(m, a6 + 0x70u, rd8(m, a6 + 0x70u) + 1u); /* 0x0DDDA8 */
        }
        r->a[7] += 4u;                          /* 0x0DDDAC */
        break;
    }
    case 0x0DDDAEu:
        if (defeat_tilemap(m, r) < 0)
            return -1;
        break;
    case 0x0DDEE8u:                             /* 0x0DDEE8: spawn the defeat reward. */
        push_word(m, r, 0x14Bu);                /* 0x0DDEE8 */
        push_word(m, r, 0xA0u);                 /* 0x0DDEEC */
        push_word(m, r, 0x50u);                 /* 0x0DDEF0 */
        push_long(m, r, 0x0DDEFAu);             /* 0x0DDEF4 */
        if (Bb_0AFC24(m, r) < 0)
            return -1;
        r->a[7] += 6u;                          /* 0x0DDEFA */
        wr32(m, a6, 0u);                        /* 0x0DDEFE */
        wr8(m, a6 + 0x70u, rd8(m, a6 + 0x70u) + 1u); /* 0x0DDF00 */
        r->a[7] += 4u;                          /* 0x0DDF04 */
        break;
    case 0x0DDF06u:
        r->a[7] += 4u;                          /* 0x0DDF06 */
        break;
    default:
        return -1;
    }
    r->a[7] += 4u;                              /* 0x0DCC98 */
    return 0;
}
