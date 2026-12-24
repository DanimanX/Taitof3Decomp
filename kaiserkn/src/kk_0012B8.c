/* ROM 0x0012B8: fatal error screen: reset the video, print the text at 0x001361 and loop for ever feeding the watchdog. */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

/* 0x00041A: clear the layers and load the default palette rows */
static int sub_00041A(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x000488u;                                             /* 0x00041A lea.l $488(pc), a0 */
    r->a[1] = 0x624000u;                                             /* 0x00041E movea.l #$624000, a1 */
    r->d[3] = 7u;                                                    /* 0x000424 moveq #$7, d3 */
    r->d[0] = 2u;                                                    /* 0x000426 moveq #$2, d0 */
    if (rd8(m, r->a[5] - 0x7EFAu) != 0u) goto L_000430;              /* 0x000428 tst.b -$7efa(a5) ; 0x00042C bne.b $430 */
    r->d[0] = 0x3Eu;                                                 /* 0x00042E moveq #$3e, d0 */
L_000430:
    r->a[1] += r->d[0];                                              /* 0x000430 adda.l d0, a1 */
    wr16(m, r->a[5] - 0x7EF8u, (uint16_t)r->d[0]);                   /* 0x000432 move.w d0, -$7ef8(a5) */
L_000436:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                   /* 0x000436 move.w (a0)+, d0 */
    r->a[0] += 2u;
    CALL(Kk_000478, 0x000478u, 0x00043Au);                           /* 0x000438 bsr.b $478.l */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                   /* 0x00043A move.w (a0)+, d0 */
    r->a[0] += 2u;
    CALL(Kk_000478, 0x000478u, 0x00043Eu);                           /* 0x00043C bsr.b $478.l */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                   /* 0x00043E move.w (a0)+, d0 */
    r->a[0] += 2u;
    CALL(Kk_000478, 0x000478u, 0x000442u);                           /* 0x000440 bsr.b $478.l */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                   /* 0x000442 move.w (a0)+, d0 */
    r->a[0] += 2u;
    CALL(Kk_000478, 0x000478u, 0x000446u);                           /* 0x000444 bsr.b $478.l */
    r->a[1] = r->a[1] + 0x800u;                                      /* 0x000446 lea.l $800(a1), a1 */
    r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - 1u));           /* 0x00044A dbra d3, $436 */
    if ((uint16_t)r->d[3] != 0xFFFFu) goto L_000436;
    r->a[1] = 0x620000u;                                             /* 0x00044E movea.l #$620000, a1 */
    r->d[3] = 7u;                                                    /* 0x000454 moveq #$7, d3 */
    r->d[0] = set_word(r->d[0], 0x100Fu);                            /* 0x000456 move.w #$100f, d0 */
L_00045A:
    r->d[1] = set_word(r->d[1], 0xFFu);                              /* 0x00045A move.w #$ff, d1 */
L_00045E:
    wr16(m, r->a[1], (uint16_t)r->d[0]);                             /* 0x00045E move.w d0, (a1)+ */
    r->a[1] += 2u;
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));           /* 0x000460 dbra d1, $45e */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_00045E;
    r->d[2] = (r->d[2] >> 4) | (r->d[2] << 28);                      /* 0x000464 ror.l #$4, d2 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x400u));       /* 0x000466 addi.w #$400, d0 */
    r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - 1u));           /* 0x00046A dbra d3, $45a */
    if ((uint16_t)r->d[3] != 0xFFFFu) goto L_00045A;
    wr16(m, 0x626000u, 0x800u);                                      /* 0x00046E move.w #$800, $626000.l */
    r->pc = rd32(m, r->a[7]);                                        /* 0x000476 rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_0012B8(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0012D4u: goto L_0012D4;                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x001324u: goto L_001324;          /* the endless loop */
    case 0x00132Cu: r->pc = 0x001324u; return 0;                     /* 0x00132C bra.b $1324 */
    default: break;
    }
    CALL(Kk_002640, 0x002640u, 0x0012BCu);                           /* 0x0012B8 jsr $2640(pc) */
    CALL(Kk_0026BA, 0x0026BAu, 0x0012C2u);                           /* 0x0012BC jsr $26ba.l */
    CALL(sub_00041A, 0x00041Au, 0x0012C8u);                           /* 0x0012C2 jsr $41a.l */
    CALL(Kk_000364, 0x000364u, 0x0012CEu);                           /* 0x0012C8 jsr $364.l */
    r->a[0] = 0x001361u;                                             /* 0x0012CE lea.l $1361(pc), a0 */
    r->a[3] -= r->a[3];                                              /* 0x0012D2 suba.l a3, a3 */
L_0012D4:
    r->a[1] = 0x440000u;                                             /* 0x0012D4 lea.l $440000.l, a1 */
    wr16(m, r->a[1], 0u);                                            /* 0x0012DA move.w #$0, (a1) */
    wr16(m, r->a[1] + 2u, 0u);                                       /* 0x0012DE move.w #$0, $2(a1) */
    r->a[1] = 0x440040u;                                             /* 0x0012E4 lea.l $440040.l, a1 */
    r->d[0] = 0xFFFFFFFFu;                                           /* 0x0012EA moveq #$ff, d0 */
    wr32(m, r->a[1], 0u);                                            /* 0x0012EC clr.l (a1)+ */
    r->a[1] += 4u;
    r->d[1] = 8u;                                                    /* 0x0012EE moveq #$8, d1 */
L_0012F0:
    wr32(m, r->a[1], r->d[0]);                                       /* 0x0012F0 move.l d0, (a1)+ */
    r->a[1] += 4u;
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));           /* 0x0012F2 dbra d1, $12f0 */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_0012F0;
    r->d[1] = 5u;                                                    /* 0x0012F6 moveq #$5, d1 */
L_0012F8:
    wr32(m, r->a[1], 0u);                                            /* 0x0012F8 clr.l (a1)+ */
    r->a[1] += 4u;
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));           /* 0x0012FA dbra d1, $12f8 */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_0012F8;
    r->d[0] = set_word(r->d[0], 0u);                                 /* 0x0012FE clr.w d0 */
    r->a[1] = 0x61C000u;                                             /* 0x001300 lea.l $61c000.l, a1 */
    r->d[1] = 0xFFFu;                                                /* 0x001306 move.l #$fff, d1 */
L_00130C:
    wr16(m, r->a[1], (uint16_t)r->d[0]);                             /* 0x00130C move.w d0, (a1)+ */
    r->a[1] += 2u;
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));           /* 0x00130E dbra d1, $130c */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_00130C;
    r->a[1] = 0x61C718u;                                             /* 0x001312 movea.l #$61c718, a1 */
    r->d[0] = set_word(r->d[0], 0x200u);                             /* 0x001318 move.w #$200, d0 */
L_00131C:
    r->d[0] = set_byte(r->d[0], (uint8_t)(rd8(m, r->a[0])));         /* 0x00131C move.b (a0)+, d0 */
    r->a[0] += 1u;
    wr16(m, r->a[1], (uint16_t)r->d[0]);                             /* 0x00131E move.w d0, (a1)+ */
    r->a[1] += 2u;
    if ((uint8_t)r->d[0] != 0u) goto L_00131C;                       /* 0x001320 tst.b d0 ; 0x001322 bne.b $131c */
    r->pc = 0x001324u; return 0;
L_001324:                          /* endless loop, one turn per call */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3]));                   /* 0x001324 move.w (a3), d0 */
    wr16(m, 0x4A0000u, (uint16_t)r->d[0]);                           /* 0x001326 move.w d0, $4a0000.l */
    r->pc = 0x00132Cu;                                               /* 0x00132C bra.b $1324 */
    return 0;
}
