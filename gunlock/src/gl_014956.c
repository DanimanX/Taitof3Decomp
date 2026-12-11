/* ROM 0x014956: stage-4 background setup task; clear tile RAM 0x612000, clear line buffers via 0x0133FC, reset driver state via 0x013024, and exit via 0x0016D0. */
#include "gl_auto.h"

/* ROM 0x013414: clear eight chunks of tile RAM at A0, yielding via 0x0014F2 after each chunk. */
static int clear_tile_ram(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0u;                                        /* 0x013414 moveq #$0, d0 */
    r->d[2] = 7u;                                        /* 0x013416 moveq #$7, d2 */
    do {
        r->d[1] = set_word(r->d[1], 0x00FFu);            /* 0x013418 move.w #$ff, d1 */
        do {
            wr32(m, r->a[0], r->d[0]);                   /* 0x01341C move.l d0, (a0)+ */
            r->a[0] += 4u;
            r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u)); /* 0x01341E dbra d1, $1341c */
        } while ((uint16_t)r->d[1] != 0xFFFFu);
        push_word(m, r, 1u);                             /* 0x013422 move.w #$1, -(a7) */
        push_long(m, r, 0x0001342Cu);                    /* 0x013426 jsr $14f2.l */
        if (Gl_0014F2(m, r) < 0 || r->pc != 0x0001342Cu)
            return -1;
        r->a[7] += 2u;                                   /* 0x01342C addq.l #$2, a7 */
        r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - 1u)); /* 0x01342E dbra d2, $13418 */
    } while ((uint16_t)r->d[2] != 0xFFFFu);
    r->a[7] += 4u;                                       /* 0x013432 rts */
    return 0;
}

/* ROM 0x0016D0: release the current task slot and resume the scheduler. */
static int finish_task(const f3mem_t *m, f3regs_t *r)
{
    r->a[6] = rd32(m, 0x00413000u);                      /* 0x0016D0 movea.l $413000.l, a6 */
    wr16(m, r->a[6] - 2u, 0u);                           /* 0x0016D6 clr.w -$2(a6) */
    for (;;) {                                           /* 0x0016DA bra.w $1512 */
        r->a[6] += 0x1FEu;                               /* 0x001512 lea.l $1fe(a6), a6 */
        if (r->a[6] >= 0x00413000u) {                    /* 0x001516..0x00151C cmpa.l #$413000, a6 ; bcs */
            r->a[7] = rd32(m, 0x00413004u);              /* 0x001520 movea.l $413004.l, a7 */
            break;
        }
        /* 0x0014B6..0x0014F0 (no capture reaches it yet, not counted) */
        return -1;
    }

    r->sr &= 0xF0FFu;                                    /* 0x001526 andi.w #$f0ff, sr */
    r->pc = rd32(m, r->a[7]) & 0xFFFFFFu;                /* 0x00152A rts */
    r->a[7] += 4u;
    return 0;
}

static int yield1(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    push_word(m, r, 1u);
    push_long(m, r, ret_pc);
    if (Gl_0014F2(m, r) < 0 || r->pc != ret_pc)
        return -1;
    r->a[7] += 2u;
    return 0;
}

int Gl_014956(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr16(m, a5 - 0x7F1Cu, 0x5005u);                      /* 0x014956 move.w #$5005, -$7f1c(a5) */
    if (yield1(m, r, 0x00014966u) < 0)                   /* 0x01495C..0x014966 */
        return -1;

    r->a[0] = 0x00612000u;                               /* 0x014968 lea.l $612000.l, a0 */
    push_long(m, r, 0x00014974u);                        /* 0x01496E jsr $13414.l */
    if (clear_tile_ram(m, r) < 0)
        return -1;

    r->d[0] = set_word(r->d[0], 0x0080u);                /* 0x014974 move.w #$80, d0 */
    r->a[0] = rd32(m, a5 - 0x5CA8u);                     /* 0x014978 movea.l -$5ca8(a5), a0 */
    push_long(m, r, 0x00014982u);                        /* 0x01497C jsr $133fc.l */
    if (Gl_0133FC(m, r) < 0)
        return -1;
    if (yield1(m, r, 0x0001498Cu) < 0)                   /* 0x014982..0x01498C */
        return -1;

    push_long(m, r, 0x00014994u);                        /* 0x01498E jsr $133fc.l */
    if (Gl_0133FC(m, r) < 0)
        return -1;
    if (yield1(m, r, 0x0001499Eu) < 0)                   /* 0x014994..0x01499E */
        return -1;

    r->d[0] = set_word(r->d[0], 0x003Fu);                /* 0x0149A0 move.w #$3f, d0 */
    r->a[0] = rd32(m, a5 - 0x5CB8u);                     /* 0x0149A4 movea.l -$5cb8(a5), a0 */
    push_long(m, r, 0x000149AEu);                        /* 0x0149A8 jsr $133fc.l */
    if (Gl_0133FC(m, r) < 0)
        return -1;
    if (yield1(m, r, 0x000149B8u) < 0)                   /* 0x0149AE..0x0149B8 */
        return -1;

    push_long(m, r, 0x000149C0u);                        /* 0x0149BA jsr $133fc.l */
    if (Gl_0133FC(m, r) < 0)
        return -1;
    if (yield1(m, r, 0x000149CAu) < 0)                   /* 0x0149C0..0x0149CA */
        return -1;

    wr8(m, a5 - 0x5CCAu, 0x0Fu);                         /* 0x0149CC move.b #$f, -$5cca(a5) */
    wr8(m, a5 - 0x5CC8u, 0x0Fu);                         /* 0x0149D2 move.b #$f, -$5cc8(a5) */
    wr16(m, a5 - 0x7F1Cu, 0x7005u);                      /* 0x0149D8 move.w #$7005, -$7f1c(a5) */
    push_long(m, r, 0x000149E4u);                        /* 0x0149DE jsr $13024.l */
    if (Gl_013024(m, r) < 0)
        return -1;
    if (yield1(m, r, 0x000149EEu) < 0)                   /* 0x0149E4..0x0149EE */
        return -1;

    wr32(m, a5 - 0x4524u, 0x00014A04u);                  /* 0x0149F0 move.l #$14a04, -$4524(a5) */
    wr16(m, a5 - 0x7F1Cu, 0x7005u);                      /* 0x0149F8 move.w #$7005, -$7f1c(a5) */
    push_long(m, r, 0x00014A04u);                        /* 0x0149FE jsr $16d0.l */
    return finish_task(m, r);
}
