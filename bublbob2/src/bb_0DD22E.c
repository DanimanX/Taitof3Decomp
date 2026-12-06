/* ROM 0x0DD22E: dispatch the current action phase using the byte at object +0x74. 
 * Fixed: jsr-table return 0x0DD23A push + per-case rts and the 0x0DD33A jsr return.
 */
#include "bb_auto.h"

/* ROM 0x0DD24E: initialize the action animation and advance the phase. */
static void start_action(const f3mem_t *m, f3regs_t *r, uint32_t obj)
{
    wr32(m, obj + 0x26u, 0x0DC674u);            /* 0x0DD24E */
    wr32(m, obj + 0x2Au, rd32(m, obj + 0x26u)); /* 0x0DD256 */
    wr16(m, obj + 0x2Eu, 0u);                  /* 0x0DD25C */
    wr8(m, obj + 0x74u, rd8(m, obj + 0x74u) + 1u); /* 0x0DD260 */
    r->a[7] += 4u;                              /* 0x0DD264 rts */
}

/* ROM 0x0DD33A: load the repetition counter from the indexed difficulty table. */
static void load_repetitions(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd16(m, r->a[5] + 0x6D3Cu);      /* 0x0DD33A-0x0DD33C */
    wr8(m, r->a[6] + 0x71u,
        rd8(m, 0x0DD348u + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x0DD340 */
    r->a[7] += 4u;                              /* 0x0DD346 rts */
}

int Bb_0DD22E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];
    uint16_t timer;

    r->d[0] = rd8(m, obj + 0x74u);              /* 0x0DD22E-0x0DD230 */
    push_long(m, r, 0x0DD23Au);                 /* 0x0DD234 jsr table */
    switch (r->d[0]) {                          /* 0x0DD234: table at 0x0DD23E */
    case 0:
        start_action(m, r, obj);
        break;
    case 1:                                     /* 0x0DD266-0x0DD26C */
        if (rd8(m, obj + 2u) & 0x80u) {
            r->d[0] = rd32(m, obj + 6u);        /* 0x0DD26E */
            r->d[1] = rd32(m, obj + 0xAu) - 0x500000u; /* 0x0DD272-0x0DD276 */
            wr8(m, obj + 2u, rd8(m, obj + 2u) | 0x10u); /* 0x0DD27C */
            push_long(m, r, 0x0DD286u);         /* 0x0DD282 jsr $dd33a */
            load_repetitions(m, r);
            wr16(m, obj + 0x64u, 0x10u);       /* 0x0DD286 */
            wr8(m, obj + 0x74u, rd8(m, obj + 0x74u) + 1u); /* 0x0DD28C */
        }                                       /* 0x0DD290 */
        r->a[7] += 4u;                          /* 0x0DD290 rts */
        break;
    case 2:
        wr8(m, obj + 2u, rd8(m, obj + 2u) | 0x10u); /* 0x0DD292 */
        timer = (uint16_t)(rd16(m, obj + 0x64u) - 1u);
        wr16(m, obj + 0x64u, timer);            /* 0x0DD298 */
        if (timer & 0x8000u)                   /* 0x0DD29C */
            return -1;                         /* 0x0DD2A0 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;                          /* 0x0DD312 rts */
        break;
    case 3:                                     /* 0x0DD314-0x0DD31A */
        if (rd8(m, obj + 2u) & 0x80u) {
            wr8(m, obj + 0x76u, rd8(m, obj + 0x76u) & ~0x40u); /* 0x0DD31C */
            wr8(m, obj + 0x74u, 0u);           /* 0x0DD322 */
            wr32(m, obj + 0x26u, 0x0DC630u);   /* 0x0DD326 */
            wr32(m, obj + 0x2Au, rd32(m, obj + 0x26u)); /* 0x0DD32E */
            wr16(m, obj + 0x2Eu, 0u);          /* 0x0DD334 */
        }                                       /* 0x0DD338 */
        r->a[7] += 4u;                          /* 0x0DD338 rts */
        break;
    default:
        return -1;
    }
    r->a[7] += 4u;                             /* 0x0DD23A-0x0DD23C */
    return 0;
}
