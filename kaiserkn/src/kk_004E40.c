/* ROM 0x004E40: clear round counters, report active players and stop tasks 0x11 and 0x12. */
#include "kk_auto.h"

/* Captures from kaiserkn/work/tools
 * inj.py 004E40 P_play2500 000276 N=12 MAXF=80 F3_EXIT=004EE0,004376,000A86 F3_EXITPC=1 F3_INJECT_ABORT=1 F3_NOIRQ=1 F3_INJECT_REGS=A0=4131CC,A5=410000 F3_POKE8=4113CD=01,41139B=FF,41139C=FF,4132B0=12,4134B0=23,4132BE=04,4134BE=03 F3_POKE32=4113A4=0005000D,4134AC=0001E240
 * seg.py cap 004E40 004ED4 N=6 MAXF=60 STATES=P_play2500 EXIT=004EE0,000A86 F3_INJECT=004ECC F3_INJECT_AT=000276 F3_INJECT_ABORT=1 F3_NOIRQ=1 F3_POKE8=408562=FF,408563=FF,408568=00,408569=12
 */

static int report_player(const f3mem_t *m, f3regs_t *r, uint8_t player)
{
    push_word(m, r, rd16(m, r->a[5] + 0x13A6u)); /* 0x004E86 / 0x004EAC move.w */
    /* The second report uses A0 as left by the first report. */
    push_long(m, r, rd32(m, r->a[0] + 0xE0u));   /* 0x004E8A / 0x004EB0 move.l */
    r->a[7] -= 2u;                                /* 0x004E8E / 0x004EB4 move.b -(a7) */
    wr8(m, r->a[7], player);
    push_long(m, r, player ? 0x004EBEu : 0x004E98u); /* 0x004E92 / 0x004EB8 jsr */
    if (Kk_0974E8(m, r) < 0) return -1;
    r->a[7] += 8u;                                /* 0x004E98 / 0x004EBE addq.l */
    r->a[7] -= 2u;                                /* 0x004E9A / 0x004EC0 move.b -(a7) */
    wr8(m, r->a[7], player);
    push_long(m, r, player ? 0x004ECAu : 0x004EA4u); /* 0x004E9E / 0x004EC4 jsr */
    if (Kk_09752A(m, r) < 0) return -1;
    r->a[7] += 2u;                                /* 0x004EA4 / 0x004ECA addq.l */
    return 0;
}

int Kk_004E40(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    switch (r->pc) {
    case 0x004E40u: goto L_004E40;
    case 0x004ED4u: goto L_004ED4;
    case 0x004EDEu: goto L_004EDE;
    default: return -1;
    }

L_004E40:
    wr16(m, r->a[0] + 0xE4u, 0u);                /* 0x004E40 clr.w */
    r->a[0] = a5 + 0x33CCu;                      /* 0x004E44 lea */
    wr16(m, r->a[0] + 0xE4u, 0u);                /* 0x004E48 clr.w */
    wr16(m, a5 + 0x13A4u, 0u);                   /* 0x004E4C clr.w */
    if (!rd8(m, a5 + 0x13CDu) &&                 /* 0x004E50..0x004E54 */
        (int16_t)rd16(m, a5 + 0x13A6u) <= 12) {  /* 0x004E56..0x004E5C */
        r->pc = 0x004376u;
        return 0;
    }
    wr8(m, a5 + 0x32BEu, 0u);                    /* 0x004E60 clr.b */
    wr8(m, a5 + 0x32BFu, 0u);                    /* 0x004E64 clr.b */
    wr8(m, a5 + 0x32C0u, 0u);                    /* 0x004E68 clr.b */
    wr8(m, a5 + 0x34BEu, 0u);                    /* 0x004E6C clr.b */
    wr8(m, a5 + 0x34BFu, 0u);                    /* 0x004E70 clr.b */
    wr8(m, a5 + 0x34C0u, 0u);                    /* 0x004E74 clr.b */
    wr8(m, a5 + 0x13C9u, 0xFFu);                 /* 0x004E78 st */
    wr8(m, a5 + 0x13CAu, 0xFFu);                 /* 0x004E7C st */
    if (rd8(m, a5 + 0x139Bu) && report_player(m, r, 0u) < 0) return -1; /* 0x004E80..0x004E84 */
    if (rd8(m, a5 + 0x139Cu) && report_player(m, r, 1u) < 0) return -1; /* 0x004EA6..0x004EAA */

    push_word(m, r, 0x11u);                      /* 0x004ECC move.w */
    push_long(m, r, 0x004ED4u);                  /* 0x004ED0 jsr $b56 */
    if (Kk_000B56(m, r) < 0) goto yield;
L_004ED4:
    r->a[7] += 2u;                               /* 0x004ED4 addq.l */
    push_word(m, r, 0x12u);                      /* 0x004ED6 move.w */
    push_long(m, r, 0x004EDEu);                  /* 0x004EDA jsr $b56 */
    if (Kk_000B56(m, r) < 0) goto yield;
L_004EDE:
    r->a[7] += 2u;                               /* 0x004EDE addq.l */
    r->pc = 0x004EE0u;                           /* next task segment */
    return 0;

yield:
    /* 0x000B8E..0x000B94 replaces the argument with 1 and branches with the return PC still stacked. */
    r->pc = 0x000A86u;
    return 0;
}
