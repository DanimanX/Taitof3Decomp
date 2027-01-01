/* ROM 0x08030C: main boot/frame-loop task; enables CACR, spawns background task 0x080A2C (slot 15), initializes sound/mode/display (via 0x080374), spawns task 0x080534 (slot 2), and loops calling Pb_0803CC each frame. */
#include "pb_auto.h"

/* ROM 0x00593C: clear all text, sprite, and scroll/palette buffers via Pb_00580C..0058DA. */
static int sub_00593C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00005940u);                   /* 0x00593C jsr $580c.w */
    if (Pb_00580C(m, r) < 0) return -1;
    push_long(m, r, 0x00005944u);                   /* 0x005940 jsr $585c.w */
    if (Pb_00585C(m, r) < 0) return -1;
    push_long(m, r, 0x00005948u);                   /* 0x005944 jsr $5886.w */
    if (Pb_005886(m, r) < 0) return -1;
    push_long(m, r, 0x0000594Cu);                   /* 0x005948 jsr $58b0.w */
    if (Pb_0058B0(m, r) < 0) return -1;
    push_long(m, r, 0x00005950u);                   /* 0x00594C jsr $58da.w */
    if (Pb_0058DA(m, r) < 0) return -1;
    r->a[7] += 4u;                                  /* 0x005950 rts */
    return 0;
}

/* ROM 0x001006: TRAP #1 handler; spawn task with ID at SP+0x1C and entry PC at SP+0x18 (returns slot ID or 0 in D0). */
static int trap1_001006(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t exc_sp = sp - 8u;
    uint32_t save_sp = exc_sp - 16u;
    uint32_t a1 = a5 - 0x29B8u;                     /* 0x00100E lea.l -$29b8(a5), a1 */
    uint32_t d6 = rd32(m, a1);                      /* 0x001012 move.l (a1), d6 */
    uint32_t d0;
    uint16_t d7w = (uint16_t)r->d[7];
    uint32_t a0 = r->a[0];
    int found = 0;

    wr16(m, sp - 2u, 0x0084u);                      /* trap #1 exception frame */
    wr32(m, sp - 6u, ret_pc);
    wr16(m, sp - 8u, r->sr);
    r->sr |= 0x0700u;                               /* 0x001006 ori.w #$700, sr */

    r->a[7] = save_sp;                              /* 0x00100A movem.l d6-d7/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[6]);
    wr32(m, save_sp + 4u, r->d[7]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);

    d0 = rd32(m, save_sp + 0x1Cu);                  /* 0x001014 move.l $1c(a7), d0 */
    if (d0 == 0u) {                                 /* 0x001018 bne.b $102a */
        while ((uint16_t)d0 < 0x0010u) {            /* 0x00101A..0x001024 */
            if ((d6 & (1u << (d0 & 31u))) == 0u) {
                found = 1;
                break;
            }
            d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 1u));
        }
        if (!found) {
            d0 = 0u;                                /* 0x001026 moveq #$0, d0 */
        }
    } else if ((uint16_t)d0 < 0x0010u) {            /* 0x00102A..0x00102E */
        found = 1;
    } else {
        d0 = 0x0Fu;                                 /* 0x001030 moveq #$f, d0 */
        for (;;) {
            if ((d6 & (1u << (d0 & 31u))) == 0u) {  /* 0x001032..0x001034 */
                found = 1;
                break;
            }
            {
                uint16_t cnt = (uint16_t)((uint16_t)d0 - 1u); /* 0x001036 dbra d0, $1032 */
                d0 = set_word(d0, cnt);
                if (cnt == 0xFFFFu) {
                    break;
                }
            }
        }
        if (!found) {
            d0 = 0u;                                /* 0x00103A moveq #$0, d0 */
        }
    }

    if (found) {
        d7w = (uint16_t)d0;                         /* 0x00103E move.w d0, d7 */
        if ((d6 & (1u << (d7w & 31u))) != 0u) {     /* 0x001040..0x001042 bset d7, d6 ; beq $1048 */
            d0 = 0u;                                /* 0x001044 moveq #$0, d0 */
        } else {
            uint32_t task_sp;
            uint32_t d6_tmp;
            uint16_t off;

            d6 |= (1u << (d7w & 31u));
            wr32(m, a1, d6);                        /* 0x001048 move.l d6, (a1) */
            a0 = a5 - 0x292Cu;                      /* 0x00104A lea.l -$292c(a5), a0 */
            off = (uint16_t)(d7w + d7w);            /* 0x00104E add.w d7, d7 */
            if (off < 0x0020u) {                    /* 0x001050..0x001054 cmpi.w #$20, d7 ; bcc $105c */
                wr16(m, a0 + (uint32_t)(int32_t)(int16_t)off, 0xFFFFu); /* 0x001056 */
            }
            off = (uint16_t)(off + off);            /* 0x00105C add.w d7, d7 */
            d6_tmp = ((uint32_t)rd16(m, a5 - 0x29BAu) << 16); /* 0x00105E..0x001064 */
            d6 = d6_tmp;
            wr32(m, a1 + 0x0Cu + (uint32_t)(int32_t)(int16_t)off, d6_tmp); /* 0x001066 */
            a1 = rd32(m, 0x000014F2u + (uint32_t)(int32_t)(int16_t)off); /* 0x00106A..0x00106E */
            task_sp = a1;
            task_sp -= 4u; wr32(m, task_sp, rd32(m, save_sp + 0x20u)); /* 0x001072 */
            task_sp -= 4u; wr32(m, task_sp, 0x00000FD8u);              /* 0x001076 */
            task_sp -= 2u; wr16(m, task_sp, 0x0000u);                  /* 0x00107C */
            task_sp -= 4u; wr32(m, task_sp, rd32(m, save_sp + 0x18u)); /* 0x00107E */
            task_sp -= 2u; wr16(m, task_sp, 0x2000u);                  /* 0x001082 */
            task_sp -= 20u;                                            /* 0x001086 movem.l a2-a6, -(a1) */
            wr32(m, task_sp + 0u, r->a[2]);
            wr32(m, task_sp + 4u, r->a[3]);
            wr32(m, task_sp + 8u, r->a[4]);
            wr32(m, task_sp + 12u, r->a[5]);
            wr32(m, task_sp + 16u, r->a[6]);
            task_sp -= 4u; wr32(m, task_sp, rd32(m, save_sp + 0x0Cu)); /* 0x00108A */
            task_sp -= 4u; wr32(m, task_sp, rd32(m, save_sp + 0x08u)); /* 0x00108E */
            task_sp -= 4u; wr32(m, task_sp, rd32(m, save_sp + 0x04u)); /* 0x001092 */
            task_sp -= 4u; wr32(m, task_sp, rd32(m, save_sp + 0x00u)); /* 0x001096 */
            task_sp -= 24u;                                            /* 0x001098 movem.l d0-d5, -(a1) */
            wr32(m, task_sp + 0u, d0);
            wr32(m, task_sp + 4u, r->d[1]);
            wr32(m, task_sp + 8u, r->d[2]);
            wr32(m, task_sp + 12u, r->d[3]);
            wr32(m, task_sp + 16u, r->d[4]);
            wr32(m, task_sp + 20u, r->d[5]);
            a0 = a5 - 0x29FCu;                                         /* 0x00109C */
            wr32(m, a0 + (uint32_t)(int32_t)(int16_t)off, task_sp);    /* 0x0010A0 */
        }
    }

    r->d[0] = d0;
    r->d[6] = rd32(m, save_sp + 0u);                /* 0x0010A4 movem.l (a7)+, d6-d7/a0-a1 */
    r->d[7] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[1] = rd32(m, save_sp + 12u);
    r->sr = rd16(m, exc_sp);                        /* 0x0010A8 rte */
    r->a[7] = sp;
    return 0;
}

/* partial 0x080374: clear screens, print startup notice, and yield 0x168 frames (first trap #5 reaches 0x001108). */
static int sub_080374(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp;

    push_long(m, r, 0x0008037Au);                   /* 0x080374 jsr $593c.l */
    if (sub_00593C(m, r) < 0) return -1;

    push_word(m, r, 8u);                            /* 0x08037A move.w #$8, -(a7) */
    push_long(m, r, 0x0061C71Cu);                   /* 0x08037E pea.l $61c71c.l */
    push_long(m, r, 0x000804FCu);                   /* 0x080384 move.l #$804fc, -(a7) */
    push_long(m, r, 0x00080390u);                   /* 0x08038A jsr $5688.l */
    if (Pb_005688(m, r) < 0) return -1;
    r->a[7] += 0x0Au;                               /* 0x080390 lea.l $a(a7), a7 */

    r->d[7] = set_word(r->d[7], 0x0167u);           /* 0x080394 move.w #$167, d7 */
    r->sr &= 0xFFE0u;                               /* 0x00569C add.w d7,d7 cleared X; 0x080394 cleared N/Z/V/C */
    sp = r->a[7];                                   /* 0x080398 trap #$5 -> 0x001108 */
    wr16(m, sp - 2u, 0x0094u);
    wr32(m, sp - 6u, 0x0008039Au);
    wr16(m, sp - 8u, r->sr);
    r->a[7] = sp - 8u;
    r->sr = (r->sr & 0x3FFFu) | 0x2000u;
    r->pc = 0x00001108u;
    return 0;
}

int Pb_08030C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    switch (r->pc) {
    case 0x08030Cu: goto L_08030C;
    case 0x08030Eu: goto L_08030E;
    case 0x08032Eu: goto L_08032E;
    case 0x08036Cu: goto L_08036C;
    case 0x08036Eu: goto L_08036E;
    default: return -1;
    }

L_08030C:
    {
        uint32_t sp = r->a[7];                      /* 0x08030C trap #$5 -> 0x001108 */
        wr16(m, sp - 2u, 0x0094u);
        wr32(m, sp - 6u, 0x0008030Eu);
        wr16(m, sp - 8u, r->sr);
        r->a[7] = sp - 8u;
        r->sr = (r->sr & 0x3FFFu) | 0x2000u;
        r->pc = 0x00001108u;
        return 0;
    }

L_08030E:
    r->d[0] = 1u;                                   /* 0x08030E moveq #$1, d0 */
    r->sr &= 0xFFF0u;                               /* moveq clears N/Z/V/C, preserves X */
    /* 0x080310 movec d0, cacr (enable 68020 instruction cache) */
    push_long(m, r, 0x0Fu);                         /* 0x080314 move.l #$f, -(a7) */
    push_long(m, r, 0x00080A2Cu);                   /* 0x08031A pea.l $80a2c.l */
    trap1_001006(m, r, 0x00080322u);                /* 0x080320 trap #$1 */
    r->a[7] += 8u;                                  /* 0x080322 addq.l #$8, a7 */

    if (rd8(m, a5 - 0x0697u) == 0u) {               /* 0x080324..0x080328 tst.b -$697(a5) ; beq.w $80496 */
        /* 0x080496..0x0804F6 (no capture reaches it yet, not counted) */
        return -1;
    }
    r->pc = 0x08032Cu;                              /* 0x08032C trap #$5 */
    return 0;

L_08032E:
    push_word(m, r, 0u);                            /* 0x08032E move.w #$0, -(a7) */
    push_long(m, r, 0x00080338u);                   /* 0x080332 jsr $3c72.l */
    if ((rc = Pb_003C72(m, r)) < 0) return rc;
    r->a[7] += 2u;                                  /* 0x080338 lea.l $2(a7), a7 */

    push_word(m, r, rd16(m, a5 - 0x1AC4u));         /* 0x08033C move.w -$1ac4(a5), -(a7) */
    push_word(m, r, rd16(m, a5 - 0x1AC4u));         /* 0x080340 move.w -$1ac4(a5), -(a7) */
    push_word(m, r, rd16(m, a5 - 0x1AC4u));         /* 0x080344 move.w -$1ac4(a5), -(a7) */
    push_word(m, r, rd16(m, a5 - 0x1AC4u));         /* 0x080348 move.w -$1ac4(a5), -(a7) */
    push_long(m, r, 0x00080352u);                   /* 0x08034C jsr $3faa.l */
    if ((rc = Pb_003FAA(m, r)) < 0) return rc;
    r->a[7] += 8u;                                  /* 0x080352 lea.l $8(a7), a7 */

    push_long(m, r, 0x0008035Au);                   /* 0x080356 bsr.w $80374 */
    if ((rc = sub_080374(m, r)) < 0) return rc;
    if (r->pc == 0x00001108u) return 0;

    /* 0x08035A..0x08036A (no capture reaches it yet, not counted) */
    push_long(m, r, 2u);                            /* 0x08035A move.l #$2, -(a7) */
    push_long(m, r, 0x00080534u);                   /* 0x080360 pea.l $80534.l */
    trap1_001006(m, r, 0x00080368u);                /* 0x080366 trap #$1 */
    r->a[7] += 8u;                                  /* 0x080368 addq.l #$8, a7 */
    r->pc = 0x08036Au;                              /* 0x08036A trap #$5 */
    return 0;

L_08036C:
    {
        uint32_t sp = r->a[7];                      /* 0x08036C trap #$5 -> 0x001108 */
        wr16(m, sp - 2u, 0x0094u);
        wr32(m, sp - 6u, 0x0008036Eu);
        wr16(m, sp - 8u, r->sr);
        r->a[7] = sp - 8u;
        r->sr = (r->sr & 0x3FFFu) | 0x2000u;
        r->pc = 0x00001108u;
        return 0;
    }

L_08036E:
    push_long(m, r, 0x00080372u);                   /* 0x08036E bsr.w $803cc */
    if ((rc = Pb_0803CC(m, r)) < 0) return rc;
    r->pc = 0x0008036Cu;                            /* 0x080372 bra.b $8036c ; 0x08036C trap #$5 */
    return 0;
}
