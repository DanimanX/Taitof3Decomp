/* ROM 0x00125A: memory test failed: reset the video and load the font, then print at 0x001276. */
#include "kk_auto.h"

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

int Kk_00125A(const f3mem_t *m, f3regs_t *r)
{
    r->a[3] = r->a[2];                                               /* 0x00125A movea.l a2, a3 */
    CALL(Kk_002640, 0x002640u, 0x001260u);                           /* 0x00125C jsr $2640(pc) */
    CALL(Kk_0026BA, 0x0026BAu, 0x001266u);                           /* 0x001260 jsr $26ba.l */
    CALL(sub_00041A, 0x00041Au, 0x00126Cu);                           /* 0x001266 jsr $41a.l */
    r->a[0] = 0x001276u;                                             /* 0x00126C lea.l $1276(pc), a0 */
    if (Kk_000366(m, r) < 0) return -1;                              /* 0x001270 jmp $366.l, which ends in jmp (a0) */
    r->pc = r->a[0];
    return 0;
}
